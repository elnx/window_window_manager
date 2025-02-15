/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#define _HAS_STD_BYTE 0

#include <algorithm>
#include <array>
#include <chrono>
#include <future>
#include <thread>

#include "window.h"
#include "Serializers.h"
#include "interop-logging.h"
#include "arkoala-macros.h"
#include "tree.h"
#include "logging.h"
#include "dynamic-loader.h"

#undef max

// For logging we use operations exposed via interop, SetLoggerSymbol() is called
// when library is loaded.
const GroupLogger* loggerInstance = GetDefaultLogger();

const GroupLogger* GetDummyLogger() {
    return loggerInstance;
}

void SetDummyLogger(const GroupLogger* logger) {
    loggerInstance = logger;
}

void startGroupedLog(int kind) {
    GetDummyLogger()->startGroupedLog(kind);
}
void stopGroupedLog(int kind) {
    GetDummyLogger()->stopGroupedLog(kind);
}
const char* getGroupedLog(int kind) {
    return GetDummyLogger()->getGroupedLog(kind);
}
int needGroupedLog(int kind) {
    return GetDummyLogger()->needGroupedLog(kind);
}
void appendGroupedLog(int kind, const std::string& str) {
    GetDummyLogger()->appendGroupedLog(kind, str.c_str());
}

void dummyClassFinalizer(KNativePointer* ptr) {
    char hex[20];
    std::snprintf(hex, sizeof(hex), "0x%llx", (long long)ptr);
    string out("dummyClassFinalizer(");
    out.append(hex);
    out.append(")");
    appendGroupedLog(1, out);
}

namespace TreeNodeDelays {

void busyWait(Ark_Int64 nsDelay) {
    if (nsDelay <= 0) {
        return;
    }
    using namespace std::chrono;
    auto start = steady_clock::now();
    auto now = start;
    auto deadline = now + nanoseconds(nsDelay);
    std::array<char, 8> buf;
    for (; now < deadline; now = steady_clock::now()) {
        auto nsNow = now.time_since_epoch().count();
        buf = { static_cast<char>(nsNow%100 + 20), 19, 18, 17, 16, 15, 14, static_cast<char>(nsNow%12) };
        for (int i = 0; i < 200; i++) {
            std::next_permutation(buf.begin(), buf.end());
        }
    }
    //ARKOALA_LOG("Requested wait %f ms, actual %f ms\n", nsDelay/1000000.0f, (now - start).count()/1000000.0f);
}

const int MAX_NODE_TYPE = 200;
std::array<Ark_Int64, MAX_NODE_TYPE> createNodeDelay = {};\
std::array<Ark_Int64, MAX_NODE_TYPE> measureNodeDelay = {};
std::array<Ark_Int64, MAX_NODE_TYPE> layoutNodeDelay = {};
std::array<Ark_Int64, MAX_NODE_TYPE> drawNodeDelay = {};

void CheckType(GENERATED_Ark_NodeType type) {
    if (type >= MAX_NODE_TYPE) {
        INTEROP_FATAL("Error: GENERATED_Ark_NodeType value is too big, change MAX_NODE_TYPE accordingly");
    }
}

void SetCreateNodeDelay(GENERATED_Ark_NodeType type, Ark_Int64 nanoseconds) {
    CheckType(type);
    createNodeDelay[type] = nanoseconds;
}

void SetMeasureNodeDelay(GENERATED_Ark_NodeType type, Ark_Int64 nanoseconds) {
    CheckType(type);
    measureNodeDelay[type] = nanoseconds;
}

void SetLayoutNodeDelay(GENERATED_Ark_NodeType type, Ark_Int64 nanoseconds) {
    CheckType(type);
    layoutNodeDelay[type] = nanoseconds;
}

void SetDrawNodeDelay(GENERATED_Ark_NodeType type, Ark_Int64 nanoseconds) {
    CheckType(type);
    drawNodeDelay[type] = nanoseconds;
}

}

inline Ark_NodeHandle AsNodeHandle(TreeNode* node) {
    return reinterpret_cast<Ark_NodeHandle>(node);
}

template<typename From>
constexpr TreeNode *AsNode(From ptr) {
    return reinterpret_cast<TreeNode *>(ptr);
}

void DumpTree(TreeNode *node, Ark_Int32 indent) {
    ARKOALA_LOG("%s[%s: %d]\n", string(indent * 2, ' ').c_str(), node->namePtr(), node->id());
    for (auto child: *node->children()) {
        if (child)
            DumpTree(child, indent + 1);
    }
}

// TODO: remove in favour of callbackCallerInstance!
GENERATED_Ark_APICallbackMethod *callbacks = nullptr;

int TreeNode::_globalId = 1;
string TreeNode::_noAttribute;

Ark_Float32 parseLength(Ark_Float32 parentValue, Ark_Float32 value, Ark_Int32 unit) {
    switch (unit) {
        //PX
        case 0: {
            const Ark_Float32 scale = 1; // TODO: need getting current device scale
            return value * scale;
        }
        //PERCENTAGE
        case 3: {
            return parentValue / 100 * value;
        }
        default:
            // VP, FP, LPX, UndefinedDimensionUnit: TODO: parse properly this units
            return value;
    }
}

void align(TreeNode *child, Ark_Float32 width, Ark_Float32 height, Ark_Float32* args) {
    switch (child->alignment) {
        case 0: { // Alignment.TopStart
            break;
        }
        case 3: { // Alignment.Start
            args[1] += (height - child->measureResult[1]) / 2;
            break;
        }
        case 6: { // Alignment.BottomStart
            args[1] += height - child->measureResult[1];
            break;
        }
        case 1: { // Alignment.Top
            args[0] += (width - child->measureResult[0]) / 2;
            break;
        }
        case 4: { // Alignment.Center
            args[0] += (width - child->measureResult[0]) / 2;
            args[1] += (height - child->measureResult[1]) / 2;
            break;
        }
        case 7: { // Alignment.Bottom
            args[0] += (width - child->measureResult[0]) / 2;
            args[1] += height - child->measureResult[1];
            break;
        }
        case 2: { // Alignment.TopEnd
            args[0] += width - child->measureResult[0];
            break;
        }
        case 5: { // Alignment.End
            args[0] += width - child->measureResult[0];
            args[1] += (height - child->measureResult[1]) / 2;
            break;
        }
        case 8: { // Alignment.BottomEnd
            args[0] += width - child->measureResult[0];
            args[1] += height - child->measureResult[1];
            break;
        }
    }
}

GENERATED_Ark_EventCallbackArg arg(Ark_Float32 f32) {
    GENERATED_Ark_EventCallbackArg result;
    result.f32 = f32;
    return result;
}

GENERATED_Ark_EventCallbackArg arg(Ark_Int32 i32) {
    GENERATED_Ark_EventCallbackArg result;
    result.i32 = i32;
    return result;
}

float TreeNode::measure(Ark_VMContext vmContext, float* data) {
    TreeNodeDelays::busyWait(TreeNodeDelays::measureNodeDelay[_customIntData]);

    Ark_Float32 minWidth = data[0];
    Ark_Float32 minHeight = data[1];
    Ark_Float32 maxWidth = data[2];
    Ark_Float32 maxHeight = data[3];
    if (_flags & Ark_APINodeFlags::GENERATED_CUSTOM_MEASURE) {
        GENERATED_Ark_EventCallbackArg args[] = { arg(Ark_APICustomOp::GENERATED_MEASURE), arg(minWidth), arg(minHeight), arg(maxWidth), arg(maxHeight) };
        callbacks->CallInt(vmContext, customId(), 5, &args[0]);
        _width = args[1].f32;
        _height = args[2].f32;
        return 0;
    }

    const Ark_Float32 constraintWidth = data[0];
    const Ark_Float32 constraintHeight = data[1];

    _width = parseLength(constraintWidth, dimensionWidth.value, dimensionWidth.unit);
    _height = parseLength(constraintHeight, dimensionHeight.value, dimensionHeight.unit);

    Ark_Float32 itData[] = { minWidth, minHeight, minHeight, maxHeight };
    if (dimensionWidth.unit != UndefinedDimensionUnit) {
        itData[0] = _width;
    }
    if (dimensionHeight.unit != UndefinedDimensionUnit) {
        itData[1] = _height;
    }

    const bool isWidthWrapped = dimensionWidth.unit == UndefinedDimensionUnit;
    const bool isHeightWrapped = dimensionHeight.unit == UndefinedDimensionUnit;

    for (auto* it: *children()) {
        it->measure(vmContext, &itData[0] );
        if (isWidthWrapped) {
            _width = std::max(_width, itData[0]);
        }
        if (isHeightWrapped) {
            _height = std::max(_height, itData[1]);
        }
    }

    data[0] = _width;
    data[1] = _height;

    measureResult = &data[0];

    // TODO: use return flag for dirty bits propagation.
    return 0;
}

Ark_CanvasHandle getCanvas(TreeNode* node) {
    // TODO: real canvas.
    return reinterpret_cast<Ark_CanvasHandle>(0x123456789aLL);
}

float TreeNode::layout(Ark_VMContext vmContext, float* data) {
    TreeNodeDelays::busyWait(TreeNodeDelays::layoutNodeDelay[_customIntData]);

    if (_flags & Ark_APINodeFlags::GENERATED_CUSTOM_LAYOUT) {
        GENERATED_Ark_EventCallbackArg args[] = { arg(Ark_APICustomOp::GENERATED_LAYOUT), arg(0.0f), arg(0.0f), arg(0.0f), arg(0.0f) };
        callbacks->CallInt(vmContext, customId(), 5, &args[0]);
        return 0;
    }

    _x = data[0];
    _y = data[1];

    for (auto* it: *children()) {
        Ark_Float32 itData[] = { data[0], data[1], data[2], data[3] };
        align(it, _width, _height, &itData[0]);
        it->layout(vmContext, &itData[0]);
    }

    layoutResult = &data[0];

    // TODO: use return flag for dirty bits propagation.
    return 0;
}

float TreeNode::draw(Ark_VMContext vmContext, float* data) {
    TreeNodeDelays::busyWait(TreeNodeDelays::drawNodeDelay[_customIntData]);
    if (_flags & Ark_APINodeFlags::GENERATED_CUSTOM_DRAW) {
        uintptr_t canvas = reinterpret_cast<uintptr_t>(getCanvas(this));
        GENERATED_Ark_EventCallbackArg args[] = {
            arg(Ark_APICustomOp::GENERATED_DRAW),
            arg((Ark_Int32)(canvas & 0xffffffff)),
            arg((Ark_Int32)((canvas >> 32) & 0xffffffff)),
            arg(data[0]), arg(data[1]), arg(data[2]), arg(data[3])
        };
        callbacks->CallInt(vmContext, customId(), 7, &args[0]);
        return 0;
    }
    for (auto* it: *children()) {
        Ark_Float32 itData[] = { 0.0f, 0.0f, 0.0f, 0.0f };
        it->draw(vmContext, &itData[0]);
    }
    return 0;
}

void TreeNode::setMeasureWidthValue(float value) {
    if (measureResult != nullptr) measureResult[0] = value;
    _width = value;
}

float TreeNode::getMeasureWidthValue() {
    return (measureResult == nullptr) ? 0 : measureResult[0];
}

void TreeNode::setMeasureHeightValue(float value) {
    if (measureResult != nullptr) measureResult[1] = value;
    _height = value;
}

float TreeNode::getMeasureHeightValue() {
    return (measureResult == nullptr) ? 0 : measureResult[1];
}

void TreeNode::setXValue(float value) {
    if (layoutResult != nullptr) layoutResult[0] = value;
    _x = value;
}

float TreeNode::getXValue() {
    return (layoutResult == nullptr) ? 0 : layoutResult[0];
}

void TreeNode::setYValue(float value) {
    if (layoutResult != nullptr) layoutResult[1] = value;
    _y = value;
}

float TreeNode::getYValue() {
    return (layoutResult == nullptr) ? 0 : layoutResult[1];
}

namespace OHOS::Ace::NG {

namespace GeneratedBridge {

Ark_NodeHandle CreateNode(GENERATED_Ark_NodeType type, Ark_Int32 id, Ark_Int32 flags) {
    TreeNodeDelays::CheckType(type);
    TreeNodeDelays::busyWait(TreeNodeDelays::createNodeDelay[type]);
    TreeNode *node = new TreeNode("node", id, flags);
    node->setCustomIntData(type);
    Ark_NodeHandle result = AsNodeHandle(node);

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_NodeHandle peer" + std::to_string((uintptr_t)result) + " = GetBasicNodeApi()->createNode(GENERATED_Ark_NodeType("
            + std::to_string(type) + "), " + std::to_string(id) + ", " + std::to_string(flags) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }
    string out("createNode(");
    WriteToString(&out, (Ark_Int32)type);
    out.append(", ");
    WriteToString(&out, id);
    out.append(", ");
    WriteToString(&out, flags);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}
}

namespace GeneratedApiImpl {

static int res_num = 0;

void SetCallbackMethod(GENERATED_Ark_APICallbackMethod* method) {
    callbacks = method;
}

Ark_Float32 GetDensity(Ark_Int32 deviceId) {
    Ark_Float32 result = 1.0f;

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("getDensity(");
    WriteToString(&out, deviceId);
    out.append(")");
    appendGroupedLog(1, out);

    return result;
}

Ark_Float32 GetFontScale(Ark_Int32 deviceId) {
    Ark_Float32 result = 1.0f;

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("getFontScale(");
    WriteToString(&out, deviceId);
    out.append(")");
    appendGroupedLog(1, out);

    return result;
}

Ark_Float32 GetDesignWidthScale(Ark_Int32 deviceId) {
    Ark_Float32 result = 1.0f;

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("getDesignWidthScale(");
    WriteToString(&out, deviceId);
    out.append(")");
    appendGroupedLog(1, out);

    return result;
}

Ark_NodeHandle GetNodeByViewStack() {
    Ark_NodeHandle result = (Ark_NodeHandle) 234;
    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_NodeHandle peer" + std::to_string((uintptr_t)result) + " = GetBasicNodeApi()->getNodeByViewStack();\n");
        appendGroupedLog(2, _logData);
    }
    if (!needGroupedLog(1)) {
        return result;
    }
    string out("getNodeByViewStack()");
    appendGroupedLog(1, out);
    return result;
}

void DisposeNode(Ark_NodeHandle node) {
    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  GetBasicNodeApi()->disposeNode(peer" + std::to_string((uintptr_t)node) + ");\n");
        appendGroupedLog(2, _logData);
    }
    if (needGroupedLog(1)) {
        string out("disposeNode(");
        WriteToString(&out, node);
        out.append(")");
        appendGroupedLog(1, out);
    }
    AsNode(node)->dispose();
}

void DumpTreeNode(Ark_NodeHandle node) {
    DumpTree(AsNode(node), 0);

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  GetBasicNodeApi()->dumpTreeNode(peer" + std::to_string((uintptr_t)node) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return;
    }

    string out("dumpTreeNode(");
    WriteToString(&out, node);
    out.append(")");
    appendGroupedLog(1, out);
}

Ark_Int32 AddChild(Ark_NodeHandle parent, Ark_NodeHandle child) {
    int result = AsNode(parent)->addChild(AsNode(child));

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Int32 res" + std::to_string(res_num++) + " = GetBasicNodeApi()->addChild(peer"
            + std::to_string((uintptr_t)parent) + ", peer" + std::to_string((uintptr_t)child) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("addChild(");
    WriteToString(&out, parent);
    out.append(", ");
    WriteToString(&out, child);
    out.append(")");
    appendGroupedLog(1, out);

    // TODO: implement test
    return result;
}

void RemoveChild(Ark_NodeHandle parent, Ark_NodeHandle child) {
    TreeNode *parentPtr = reinterpret_cast<TreeNode *>(parent);
    TreeNode *childPtr = reinterpret_cast<TreeNode *>(child);
    parentPtr->removeChild(childPtr);

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  GetBasicNodeApi()->removeChild(peer"
            + std::to_string((uintptr_t)parent) + ", peer" + std::to_string((uintptr_t)child) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return;
    }

    string out("removeChild(");
    WriteToString(&out, parent);
    out.append(", ");
    WriteToString(&out, child);
    out.append(")");
    appendGroupedLog(1, out);
}

Ark_Int32 InsertChildAfter(Ark_NodeHandle parent, Ark_NodeHandle child, Ark_NodeHandle sibling) {
    int result = AsNode(parent)->insertChildAfter(AsNode(child), AsNode(sibling));

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Int32 res" + std::to_string(res_num++) + " = GetBasicNodeApi()->insertChildAfter(peer"
            + std::to_string((uintptr_t)parent) + ", peer" + std::to_string((uintptr_t)child)
            + ", peer" + std::to_string((uintptr_t)sibling) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("insertChildAfter(");
    WriteToString(&out, parent);
    out.append(", ");
    WriteToString(&out, child);
    out.append(", ");
    WriteToString(&out, sibling);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

Ark_Int32 InsertChildBefore(Ark_NodeHandle parent, Ark_NodeHandle child, Ark_NodeHandle sibling) {
    int result = AsNode(parent)->insertChildBefore(AsNode(child), AsNode(sibling));

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Int32 res" + std::to_string(res_num++) + " = GetBasicNodeApi()->insertChildBefore(peer"
            + std::to_string((uintptr_t)parent) + ", peer" + std::to_string((uintptr_t)child)
            + ", peer" + std::to_string((uintptr_t)sibling) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("insertChildBefore(");
    WriteToString(&out, parent);
    out.append(", ");
    WriteToString(&out, child);
    out.append(", ");
    WriteToString(&out, sibling);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

Ark_Int32 InsertChildAt(Ark_NodeHandle parent, Ark_NodeHandle child, Ark_Int32 position) {
    int result = AsNode(parent)->insertChildAt(AsNode(child), position);

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Int32 res" + std::to_string(res_num++) + " = GetBasicNodeApi()->insertChildAt(peer"
            + std::to_string((uintptr_t)parent) + ", peer" + std::to_string((uintptr_t)child)
            + ", " + std::to_string(position) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("insertChildAt(");
    WriteToString(&out, parent);
    out.append(", ");
    WriteToString(&out, child);
    out.append(", ");
    WriteToString(&out, position);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

void ApplyModifierFinish(Ark_NodeHandle node) {

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  GetBasicNodeApi()->applyModifierFinish(peer" + std::to_string((uintptr_t)node) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return;
    }
    string out("applyModifierFinish(");
    WriteToString(&out, node);
    out.append(")");
    appendGroupedLog(1, out);
}

void MarkDirty(Ark_NodeHandle node, Ark_UInt32 flag) {

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  GetBasicNodeApi()->markDirty(peer" + std::to_string((uintptr_t)node) + ", " + std::to_string(flag) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return;
    }
    string out("markDirty(");
    WriteToString(&out, node);
    out.append(", ");
    WriteToString(&out, flag);
    out.append(")");
    appendGroupedLog(1, out);
}

Ark_Boolean IsBuilderNode(Ark_NodeHandle node) {
    Ark_Boolean result = true;

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Boolean res" + std::to_string(res_num++) + " = GetBasicNodeApi()->isBuilderNode(peer"
            + std::to_string((uintptr_t)node) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }
    string out("isBuilderNode(");
    WriteToString(&out, node);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

Ark_Float32 ConvertLengthMetricsUnit(Ark_Float32 value, Ark_Int32 originUnit, Ark_Int32 targetUnit) {
    Ark_Float32 result = value * originUnit;

    if (needGroupedLog(2)) {
        std::string _logData;
        _logData.append("  Ark_Float32 res" + std::to_string(res_num++) + " = GetBasicNodeApi()->convertLengthMetricsUnit("
            + std::to_string(value) + ", " + std::to_string(originUnit) + ", " + std::to_string(targetUnit) + ");\n");
        appendGroupedLog(2, _logData);
    }

    if (!needGroupedLog(1)) {
        return result;
    }

    string out("convertLengthMetricsUnit(");
    WriteToString(&out, value);
    out.append(", ");
    WriteToString(&out, originUnit);
    out.append(", ");
    WriteToString(&out, targetUnit);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

void EmitOnClick(Ark_NativePointer node, Ark_ClickEvent event) {
    auto frameNode = AsNode(node);
    frameNode->callClickEvent(event);
}

void SetCustomMethodFlag(Ark_NodeHandle node, Ark_Int32 flag) {}
Ark_Int32 GetCustomMethodFlag(Ark_NodeHandle node) {
    return 0;
}

void SetCustomCallback(Ark_VMContext context, Ark_NodeHandle node, Ark_Int32 callback) {}
void SetCustomNodeDestroyCallback(void (*destroy)(Ark_NodeHandle nodeId)) {}

Ark_Int32 MeasureNode(Ark_VMContext vmContext, Ark_NodeHandle node, Ark_Float32* data) {
    return AsNode(node)->measure(vmContext, data);
}

Ark_Int32 LayoutNode(Ark_VMContext vmContext, Ark_NodeHandle node, Ark_Float32 (*data)[2]) {
    return AsNode(node)->layout(vmContext, (Ark_Float32*)data);
}

Ark_Int32 DrawNode(Ark_VMContext vmContext, Ark_NodeHandle node, Ark_Float32* data) {
    return AsNode(node)->draw(vmContext, data);
}

Ark_Int32 MeasureLayoutAndDraw(Ark_VMContext vmContext, Ark_NodeHandle root) {
    Ark_Float32 rootMeasures[] = {800, 600, 800, 600};
    MeasureNode(vmContext, root, &rootMeasures[0]);
    Ark_Float32 rootLayouts[] = {0, 0, 800, 600};
    LayoutNode(vmContext, root, reinterpret_cast<Ark_Float32(*)[2]>(&rootLayouts));
    Ark_Float32 rootDraw[] = {0, 0, 800, 600};
    DrawNode(vmContext, root, &rootDraw[0]);
    Ark_Int32 result = 0;
    if (!needGroupedLog(1)) {
        return result;
    }
    string out("measureLayoutAndDraw(");
    WriteToString(&out, root);
    out.append(")");
    appendGroupedLog(1, out);
    return result;
}

void SetAttachNodePtr(Ark_NodeHandle node, void* value) {}
void* GetAttachNodePtr(Ark_NodeHandle node) {
    return nullptr;
}
void SetMeasureWidth(Ark_NodeHandle node, Ark_Int32 value) {}

Ark_Int32 GetMeasureWidth(Ark_NodeHandle node) {
    return 0;
}

void SetMeasureHeight(Ark_NodeHandle node, Ark_Int32 value) {}
Ark_Int32 GetMeasureHeight(Ark_NodeHandle node) {
    return 0;
}
void SetX(Ark_NodeHandle node, Ark_Int32 value) {}
void SetY(Ark_NodeHandle node, Ark_Int32 value) {}
Ark_Int32 GetX(Ark_NodeHandle node) {
    return 0;
}
Ark_Int32 GetY(Ark_NodeHandle node) {
    return 0;
}
void SetAlignment(Ark_NodeHandle node, Ark_Int32 value) {}
Ark_Int32 GetAlignment(Ark_NodeHandle node) {
    return 0;
}
void GetLayoutConstraint(Ark_NodeHandle node, Ark_Int32* value) {}
Ark_Int32 IndexerChecker(Ark_VMContext vmContext, Ark_NodeHandle nodePtr) {
    return 0;
}
void SetRangeUpdater(Ark_NodeHandle nodePtr, Ark_Int32 updaterId) {}
void SetLazyItemIndexer(Ark_VMContext vmContext, Ark_NodeHandle nodePtr, Ark_Int32 indexerId) {}
Ark_PipelineContext GetPipelineContext(Ark_NodeHandle node) {
    return (Ark_PipelineContext)42;
}
void SetVsyncCallback(Ark_PipelineContext pipelineContext, Ark_VsyncCallback callback) {
    using namespace std::chrono_literals;
    auto producer = std::thread([pipelineContext, callback] {
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            callback(pipelineContext);
        }
    });
    producer.detach();
}
void SetChildTotalCount(Ark_NodeHandle node, Ark_Int32 totalCount) {}
void ShowCrash(Ark_CharPtr message) {}
}

Ark_NativePointer NeedMoreElements(Ark_NativePointer node,
                                   Ark_NativePointer mark,
                                   Ark_Int32 direction) {
    return AsNode(node)->needMoreElements(mark, direction);
}

struct NodeData {
    Callback_RangeUpdate updater;
    NodeData(const Callback_RangeUpdate* updater): updater(*updater) {}
};
void OnRangeUpdate(Ark_NativePointer nodePtr,
                   Ark_Int32 totalCount,
                  const Callback_RangeUpdate* updater) {
    auto* node = AsNode(nodePtr);
    updater->resource.hold(updater->resource.resourceId);
    node->setCustomVoidData(new NodeData(updater));
}

void SetCurrentIndex(Ark_NativePointer nodePtr,
                     Ark_Int32 index) {
    auto* node = AsNode(nodePtr);
    Ark_NativePointer mark = (Ark_NativePointer)0x1;
    if (index >= 0 && index < (int)node->children()->size()) {
        mark = (*node->children())[index];
    }
    NodeData* data = (NodeData*)node->customVoidData();
    if (data) {
        data->updater.call(data->updater.resource.resourceId, index, mark, 1000);
    }
}


namespace GeneratedEvents {
    const GENERATED_ArkUIEventsAPI* g_OverriddenEventsImpl = nullptr;
    const GENERATED_ArkUIEventsAPI* GENERATED_GetArkUiEventsAPI() { return g_OverriddenEventsImpl; }
    void GENERATED_SetArkUiEventsAPI(const GENERATED_ArkUIEventsAPI* api) { g_OverriddenEventsImpl = api; }
}
}

// handWritten implementations
namespace OHOS::Ace::NG::GeneratedModifier {
    namespace LazyForEachOpsAccessor {
    void DestroyPeerImpl(LazyForEachOpsPeer* peer)
    {
        if (!needGroupedLog(1))
            return;
        string out("destroyPeer(");
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    Ark_LazyForEachOps CtorImpl()
    {
        if (!needGroupedLog(1))
            return (LazyForEachOpsPeer*) 100;
        string out("new LazyForEachOps(");
        out.append(") \n");
        out.append("[return (LazyForEachOpsPeer*) 100] \n");
        appendGroupedLog(1, out);
        return (LazyForEachOpsPeer*) 100;
    }
    Ark_NativePointer GetFinalizerImpl()
    {
        if (!needGroupedLog(1))
            return fnPtr<KNativePointer>(dummyClassFinalizer);
        string out("getFinalizer(");
        out.append(") \n");
        out.append("[return fnPtr<KNativePointer>(dummyClassFinalizer)] \n");
        appendGroupedLog(1, out);
        return fnPtr<KNativePointer>(dummyClassFinalizer);
    }
    Ark_NativePointer NeedMoreElementsImpl(Ark_NativePointer node,
                                           Ark_NativePointer mark,
                                           Ark_Int32 direction)
    {
        if (!needGroupedLog(1))
            return (void*) 300;
        string out("NeedMoreElements(");
        WriteToString(&out, node);
        out.append(", ");
        WriteToString(&out, mark);
        out.append(", ");
        WriteToString(&out, direction);
        out.append(") \n");
        out.append("[return (void*) 300] \n");
        appendGroupedLog(1, out);
        return (void*) 300;
    }
    void OnRangeUpdateImpl(Ark_NativePointer node,
                           Ark_Int32 totalCount,
                           const Callback_RangeUpdate* updater)
    {
        if (!needGroupedLog(1))
            return;
        string out("OnRangeUpdate(");
        WriteToString(&out, node);
        out.append(", ");
        WriteToString(&out, totalCount);
        out.append(", ");
        WriteToString(&out, updater);
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    void SetCurrentIndexImpl(Ark_NativePointer node,
                             Ark_Int32 index)
    {
        if (!needGroupedLog(1))
            return;
        string out("SetCurrentIndex(");
        WriteToString(&out, node);
        out.append(", ");
        WriteToString(&out, index);
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    void PrepareImpl(Ark_NativePointer node)
    {
        if (!needGroupedLog(1))
            return;
        string out("Prepare(");
        WriteToString(&out, node);
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    } // LazyForEachOpsAccessor

    namespace CommonMethodModifier {
        void OnClick0Impl(Ark_NativePointer node,
                      const Callback_ClickEvent_Void* value)
    {
        if (!needGroupedLog(1))
            return;
        string out("onClick(");
        WriteToString(&out, value);
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    void OnClick1Impl(Ark_NativePointer node,
                      const Callback_ClickEvent_Void* event,
                      const Ark_Number* distanceThreshold)
    {
        if (!needGroupedLog(1))
            return;
        string out("onClick(");
        WriteToString(&out, event);
        out.append(", ");
        WriteToString(&out, distanceThreshold);
        out.append(") \n");
        appendGroupedLog(1, out);
    }
    } // CommonMethodModifier
}

// end of handWritten implementations
namespace OHOS::Ace::NG::GeneratedModifier {
    const GENERATED_ArkUINodeModifiers* GENERATED_GetArkUINodeModifiers()
    {
        static const GENERATED_ArkUINodeModifiers modifiersImpl = {
        };
        return &modifiersImpl;
    }
    namespace BaseContextAccessor {
    void DestroyPeerImpl(Ark_BaseContext peer)
    {
        auto peerImpl = reinterpret_cast<BaseContextPeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    OH_BaseContext CtorImpl()
    {
        return new BaseContextPeer();
    }
    OH_NativePointer GetFinalizerImpl()
    {
        return reinterpret_cast<void *>(&DestroyPeerImpl);
    }
    OH_Boolean GetStageModeImpl(Ark_BaseContext peer)
    {
        return {};
    }
    void SetStageModeImpl(Ark_BaseContext peer,
                          OH_Boolean stageMode)
    {
    }
    } // BaseContextAccessor
    namespace TransitionContextAccessor {
    void DestroyPeerImpl(Ark_TransitionContext peer)
    {
        auto peerImpl = reinterpret_cast<TransitionContextPeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    OH_TransitionContext CtorImpl()
    {
        return new TransitionContextPeer();
    }
    OH_NativePointer GetFinalizerImpl()
    {
        return reinterpret_cast<void *>(&DestroyPeerImpl);
    }
    void CompleteTransitionImpl(Ark_TransitionContext peer,
                                OH_Boolean isCompleted)
    {
    }
    void SetToWindowImpl(Ark_TransitionContext peer,
                         OH_WINDOW_Window toWindow)
    {
    }
    } // TransitionContextAccessor
    namespace TransitionControllerAccessor {
    void DestroyPeerImpl(Ark_TransitionController peer)
    {
        auto peerImpl = reinterpret_cast<TransitionControllerPeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    OH_TransitionController CtorImpl()
    {
        return new TransitionControllerPeer();
    }
    OH_NativePointer GetFinalizerImpl()
    {
        return reinterpret_cast<void *>(&DestroyPeerImpl);
    }
    void AnimationForShownImpl(Ark_TransitionController peer,
                               OH_WINDOW_TransitionContext context)
    {
    }
    void AnimationForHiddenImpl(Ark_TransitionController peer,
                                OH_WINDOW_TransitionContext context)
    {
    }
    } // TransitionControllerAccessor
    namespace WindowAccessor {
    void DestroyPeerImpl(Ark_Window peer)
    {
        auto peerImpl = reinterpret_cast<WindowPeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    OH_Window CtorImpl()
    {
        return new WindowPeer();
    }
    OH_NativePointer GetFinalizerImpl()
    {
        return reinterpret_cast<void *>(&DestroyPeerImpl);
    }
    void Hide0Impl(Ark_Window peer,
                   const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void Hide1Impl(Ark_Window peer,
                   const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void HideWithAnimation0Impl(Ark_Window peer,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void HideWithAnimation1Impl(Ark_Window peer,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Show0Impl(Ark_Window peer,
                   const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void Show1Impl(Ark_Window peer,
                   const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ShowWindow0Impl(Ark_Window peer,
                         const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void ShowWindow1Impl(Ark_Window peer,
                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ShowWithAnimation0Impl(Ark_Window peer,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void ShowWithAnimation1Impl(Ark_Window peer,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Destroy0Impl(Ark_Window peer,
                      const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void Destroy1Impl(Ark_Window peer,
                      const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void DestroyWindow0Impl(Ark_Window peer,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void DestroyWindow1Impl(Ark_Window peer,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MoveTo0Impl(Ark_Window peer,
                     const OH_Number* x,
                     const OH_Number* y,
                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MoveTo1Impl(Ark_Window peer,
                     const OH_Number* x,
                     const OH_Number* y,
                     const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void MoveWindowTo0Impl(Ark_Window peer,
                           const OH_Number* x,
                           const OH_Number* y,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MoveWindowTo1Impl(Ark_Window peer,
                           const OH_Number* x,
                           const OH_Number* y,
                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void MoveWindowToAsyncImpl(Ark_Window peer,
                               const OH_Number* x,
                               const OH_Number* y,
                               const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MoveWindowToGlobalImpl(Ark_Window peer,
                                const OH_Number* x,
                                const OH_Number* y,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ResetSize0Impl(Ark_Window peer,
                        const OH_Number* width,
                        const OH_Number* height,
                        const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ResetSize1Impl(Ark_Window peer,
                        const OH_Number* width,
                        const OH_Number* height,
                        const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void Resize0Impl(Ark_Window peer,
                     const OH_Number* width,
                     const OH_Number* height,
                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Resize1Impl(Ark_Window peer,
                     const OH_Number* width,
                     const OH_Number* height,
                     const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void ResizeAsyncImpl(Ark_Window peer,
                         const OH_Number* width,
                         const OH_Number* height,
                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowType0Impl(Ark_Window peer,
                            OH_WINDOW_window_WindowType type,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowType1Impl(Ark_Window peer,
                            OH_WINDOW_window_WindowType type,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowMode0Impl(Ark_Window peer,
                            OH_WINDOW_window_WindowMode mode,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowMode1Impl(Ark_Window peer,
                            OH_WINDOW_window_WindowMode mode,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void GetProperties0Impl(Ark_Window peer,
                            const WINDOW_AsyncCallback_WindowProperties_Void* callback_)
    {
    }
    OH_WINDOW_Rect GetGlobalRectImpl(Ark_Window peer)
    {
        return {};
    }
    void GetProperties1Impl(Ark_Window peer,
                            const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_WINDOW_WindowProperties GetWindowPropertiesImpl(Ark_Window peer)
    {
        return {};
    }
    void GetAvoidArea0Impl(Ark_Window peer,
                           OH_WINDOW_window_AvoidAreaType type,
                           const WINDOW_AsyncCallback_AvoidArea_Void* callback_)
    {
    }
    void GetAvoidArea1Impl(Ark_Window peer,
                           OH_WINDOW_window_AvoidAreaType type,
                           const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_WINDOW_AvoidArea GetWindowAvoidAreaImpl(Ark_Window peer,
                                               OH_WINDOW_window_AvoidAreaType type)
    {
        return {};
    }
    void SetFullScreen0Impl(Ark_Window peer,
                            OH_Boolean isFullScreen,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetFullScreen1Impl(Ark_Window peer,
                            OH_Boolean isFullScreen,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetLayoutFullScreen0Impl(Ark_Window peer,
                                  OH_Boolean isLayoutFullScreen,
                                  const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetLayoutFullScreen1Impl(Ark_Window peer,
                                  OH_Boolean isLayoutFullScreen,
                                  const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowLayoutFullScreen0Impl(Ark_Window peer,
                                        OH_Boolean isLayoutFullScreen,
                                        const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowLayoutFullScreen1Impl(Ark_Window peer,
                                        OH_Boolean isLayoutFullScreen,
                                        const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetSystemBarEnable0Impl(Ark_Window peer,
                                 const Array_String* names,
                                 const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetSystemBarEnable1Impl(Ark_Window peer,
                                 const Array_String* names,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowSystemBarEnable0Impl(Ark_Window peer,
                                       const Array_String* names,
                                       const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowSystemBarEnable1Impl(Ark_Window peer,
                                       const Array_String* names,
                                       const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetSpecificSystemBarEnabledImpl(Ark_Window peer,
                                         const OH_String* name,
                                         OH_Boolean enable,
                                         const Opt_Boolean* enableAnimation,
                                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetSystemBarProperties0Impl(Ark_Window peer,
                                     const OH_WINDOW_SystemBarProperties* systemBarProperties,
                                     const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetSystemBarProperties1Impl(Ark_Window peer,
                                     const OH_WINDOW_SystemBarProperties* systemBarProperties,
                                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowSystemBarProperties0Impl(Ark_Window peer,
                                           const OH_WINDOW_SystemBarProperties* systemBarProperties,
                                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowSystemBarProperties1Impl(Ark_Window peer,
                                           const OH_WINDOW_SystemBarProperties* systemBarProperties,
                                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_WINDOW_SystemBarProperties GetWindowSystemBarPropertiesImpl(Ark_Window peer)
    {
        return {};
    }
    void SetGestureBackEnabledImpl(Ark_Window peer,
                                   OH_Boolean enabled,
                                   const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_Boolean IsGestureBackEnabledImpl(Ark_Window peer)
    {
        return {};
    }
    void SetPreferredOrientation0Impl(Ark_Window peer,
                                      OH_WINDOW_window_Orientation orientation,
                                      const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetPreferredOrientation1Impl(Ark_Window peer,
                                      OH_WINDOW_window_Orientation orientation,
                                      const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    OH_WINDOW_window_Orientation GetPreferredOrientationImpl(Ark_Window peer)
    {
        return {};
    }
    void LoadContent0Impl(Ark_Window peer,
                          const OH_String* path,
                          const OH_CustomObject* storage,
                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContent1Impl(Ark_Window peer,
                          const OH_String* path,
                          const OH_CustomObject* storage,
                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void LoadContent2Impl(Ark_Window peer,
                          const OH_String* path,
                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContent3Impl(Ark_Window peer,
                          const OH_String* path,
                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetUIContent0Impl(Ark_Window peer,
                           const OH_String* path,
                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetUIContent1Impl(Ark_Window peer,
                           const OH_String* path,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void LoadContentByName0Impl(Ark_Window peer,
                                const OH_String* name,
                                const OH_CustomObject* storage,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContentByName1Impl(Ark_Window peer,
                                const OH_String* name,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContentByName2Impl(Ark_Window peer,
                                const OH_String* name,
                                const Opt_CustomObject* storage,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void IsShowing0Impl(Ark_Window peer,
                        const WINDOW_AsyncCallback_Boolean_Void* callback_)
    {
    }
    void IsShowing1Impl(Ark_Window peer,
                        const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_Boolean IsWindowShowingImpl(Ark_Window peer)
    {
        return {};
    }
    void OnWindowSizeChangeImpl(Ark_Window peer,
                                const WINDOW_Callback_Size_Void* callback_)
    {
    }
    void OffWindowSizeChangeImpl(Ark_Window peer,
                                 const Opt_WINDOW_Callback_Size_Void* callback_)
    {
    }
    void OnSystemAvoidAreaChangeImpl(Ark_Window peer,
                                     const WINDOW_Callback_AvoidArea_Void* callback_)
    {
    }
    void OffSystemAvoidAreaChangeImpl(Ark_Window peer,
                                      const Opt_WINDOW_Callback_AvoidArea_Void* callback_)
    {
    }
    void OnAvoidAreaChangeImpl(Ark_Window peer,
                               const WINDOW_Callback_AvoidAreaOptions_Void* callback_)
    {
    }
    void OffAvoidAreaChangeImpl(Ark_Window peer,
                                const Opt_WINDOW_Callback_AvoidAreaOptions_Void* callback_)
    {
    }
    void OnKeyboardHeightChangeImpl(Ark_Window peer,
                                    const WINDOW_Callback_Number_Void* callback_)
    {
    }
    void OffKeyboardHeightChangeImpl(Ark_Window peer,
                                     const Opt_WINDOW_Callback_Number_Void* callback_)
    {
    }
    void OnTouchOutsideImpl(Ark_Window peer,
                            const WINDOW_Callback_Void* callback_)
    {
    }
    void OffTouchOutsideImpl(Ark_Window peer,
                             const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void OnWindowVisibilityChangeImpl(Ark_Window peer,
                                      const WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    void OffWindowVisibilityChangeImpl(Ark_Window peer,
                                       const Opt_WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    void OnNoInteractionDetectedImpl(Ark_Window peer,
                                     const OH_Number* timeout,
                                     const WINDOW_Callback_Void* callback_)
    {
    }
    void OffNoInteractionDetectedImpl(Ark_Window peer,
                                      const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void OnScreenshotImpl(Ark_Window peer,
                          const WINDOW_Callback_Void* callback_)
    {
    }
    void OffScreenshotImpl(Ark_Window peer,
                           const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void OnDialogTargetTouchImpl(Ark_Window peer,
                                 const WINDOW_Callback_Void* callback_)
    {
    }
    void OffDialogTargetTouchImpl(Ark_Window peer,
                                  const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void OnWindowEventImpl(Ark_Window peer,
                           const WINDOW_Callback_WindowEventType_Void* callback_)
    {
    }
    void OffWindowEventImpl(Ark_Window peer,
                            const Opt_WINDOW_Callback_WindowEventType_Void* callback_)
    {
    }
    void OnWindowStatusChangeImpl(Ark_Window peer,
                                  const WINDOW_Callback_WindowStatusType_Void* callback_)
    {
    }
    void OffWindowStatusChangeImpl(Ark_Window peer,
                                   const Opt_WINDOW_Callback_WindowStatusType_Void* callback_)
    {
    }
    void OnSubWindowCloseImpl(Ark_Window peer,
                              const WINDOW_Callback_Void* callback_)
    {
    }
    void OffSubWindowCloseImpl(Ark_Window peer,
                               const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void SetDialogBackGestureEnabledImpl(Ark_Window peer,
                                         OH_Boolean enabled,
                                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void IsSupportWideGamut0Impl(Ark_Window peer,
                                 const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void IsSupportWideGamut1Impl(Ark_Window peer,
                                 const WINDOW_AsyncCallback_Boolean_Void* callback_)
    {
    }
    void IsWindowSupportWideGamut0Impl(Ark_Window peer,
                                       const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void IsWindowSupportWideGamut1Impl(Ark_Window peer,
                                       const WINDOW_AsyncCallback_Boolean_Void* callback_)
    {
    }
    void SetColorSpace0Impl(Ark_Window peer,
                            OH_WINDOW_window_ColorSpace colorSpace,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetColorSpace1Impl(Ark_Window peer,
                            OH_WINDOW_window_ColorSpace colorSpace,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowColorSpace0Impl(Ark_Window peer,
                                  OH_WINDOW_window_ColorSpace colorSpace,
                                  const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowColorSpace1Impl(Ark_Window peer,
                                  OH_WINDOW_window_ColorSpace colorSpace,
                                  const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void GetColorSpace0Impl(Ark_Window peer,
                            const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetColorSpace1Impl(Ark_Window peer,
                            const WINDOW_AsyncCallback_ColorSpace_Void* callback_)
    {
    }
    OH_WINDOW_window_ColorSpace GetWindowColorSpaceImpl(Ark_Window peer)
    {
        return {};
    }
    void SetBackgroundColor0Impl(Ark_Window peer,
                                 const OH_String* color,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetBackgroundColor1Impl(Ark_Window peer,
                                 const OH_String* color,
                                 const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowBackgroundColorImpl(Ark_Window peer,
                                      const OH_String* color)
    {
    }
    void SetBrightness0Impl(Ark_Window peer,
                            const OH_Number* brightness,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetBrightness1Impl(Ark_Window peer,
                            const OH_Number* brightness,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetTopmostImpl(Ark_Window peer,
                        OH_Boolean isTopmost,
                        const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowTopmostImpl(Ark_Window peer,
                              OH_Boolean isWindowTopmost,
                              const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowBrightness0Impl(Ark_Window peer,
                                  const OH_Number* brightness,
                                  const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowBrightness1Impl(Ark_Window peer,
                                  const OH_Number* brightness,
                                  const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetDimBehind0Impl(Ark_Window peer,
                           const OH_Number* dimBehindValue,
                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetDimBehind1Impl(Ark_Window peer,
                           const OH_Number* dimBehindValue,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetFocusable0Impl(Ark_Window peer,
                           OH_Boolean isFocusable,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetFocusable1Impl(Ark_Window peer,
                           OH_Boolean isFocusable,
                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowFocusable0Impl(Ark_Window peer,
                                 OH_Boolean isFocusable,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowFocusable1Impl(Ark_Window peer,
                                 OH_Boolean isFocusable,
                                 const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void RequestFocusImpl(Ark_Window peer,
                          OH_Boolean isFocused,
                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetKeepScreenOn0Impl(Ark_Window peer,
                              OH_Boolean isKeepScreenOn,
                              const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetKeepScreenOn1Impl(Ark_Window peer,
                              OH_Boolean isKeepScreenOn,
                              const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowKeepScreenOn0Impl(Ark_Window peer,
                                    OH_Boolean isKeepScreenOn,
                                    const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowKeepScreenOn1Impl(Ark_Window peer,
                                    OH_Boolean isKeepScreenOn,
                                    const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWakeUpScreenImpl(Ark_Window peer,
                             OH_Boolean wakeUp)
    {
    }
    void SetOutsideTouchable0Impl(Ark_Window peer,
                                  OH_Boolean touchable,
                                  const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetOutsideTouchable1Impl(Ark_Window peer,
                                  OH_Boolean touchable,
                                  const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetPrivacyMode0Impl(Ark_Window peer,
                             OH_Boolean isPrivacyMode,
                             const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetPrivacyMode1Impl(Ark_Window peer,
                             OH_Boolean isPrivacyMode,
                             const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowPrivacyMode0Impl(Ark_Window peer,
                                   OH_Boolean isPrivacyMode,
                                   const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowPrivacyMode1Impl(Ark_Window peer,
                                   OH_Boolean isPrivacyMode,
                                   const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetSnapshotSkipImpl(Ark_Window peer,
                             OH_Boolean isSkip)
    {
    }
    void SetTouchable0Impl(Ark_Window peer,
                           OH_Boolean isTouchable,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetTouchable1Impl(Ark_Window peer,
                           OH_Boolean isTouchable,
                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowTouchable0Impl(Ark_Window peer,
                                 OH_Boolean isTouchable,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowTouchable1Impl(Ark_Window peer,
                                 OH_Boolean isTouchable,
                                 const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetHandwritingFlagImpl(Ark_Window peer,
                                OH_Boolean enable,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetForbidSplitMove0Impl(Ark_Window peer,
                                 OH_Boolean isForbidSplitMove,
                                 const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetForbidSplitMove1Impl(Ark_Window peer,
                                 OH_Boolean isForbidSplitMove,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void OpacityImpl(Ark_Window peer,
                     const OH_Number* opacity)
    {
    }
    void ScaleImpl(Ark_Window peer,
                   const OH_WINDOW_ScaleOptions* scaleOptions)
    {
    }
    void RotateImpl(Ark_Window peer,
                    const OH_WINDOW_RotateOptions* rotateOptions)
    {
    }
    void TranslateImpl(Ark_Window peer,
                       const OH_WINDOW_TranslateOptions* translateOptions)
    {
    }
    OH_TransitionController GetTransitionControllerImpl(Ark_Window peer)
    {
        return {};
    }
    void SetBlurImpl(Ark_Window peer,
                     const OH_Number* radius)
    {
    }
    void SetBackdropBlurImpl(Ark_Window peer,
                             const OH_Number* radius)
    {
    }
    void SetBackdropBlurStyleImpl(Ark_Window peer,
                                  OH_WINDOW_window_BlurStyle blurStyle)
    {
    }
    void SetShadowImpl(Ark_Window peer,
                       const OH_Number* radius,
                       const Opt_String* color,
                       const Opt_Number* offsetX,
                       const Opt_Number* offsetY)
    {
    }
    void SetCornerRadiusImpl(Ark_Window peer,
                             const OH_Number* cornerRadius)
    {
    }
    void RaiseToAppTop0Impl(Ark_Window peer,
                            const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void RaiseToAppTop1Impl(Ark_Window peer,
                            const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetAspectRatio0Impl(Ark_Window peer,
                             const OH_Number* ratio,
                             const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetAspectRatio1Impl(Ark_Window peer,
                             const OH_Number* ratio,
                             const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ResetAspectRatio0Impl(Ark_Window peer,
                               const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void ResetAspectRatio1Impl(Ark_Window peer,
                               const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWaterMarkFlag0Impl(Ark_Window peer,
                               OH_Boolean enable,
                               const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWaterMarkFlag1Impl(Ark_Window peer,
                               OH_Boolean enable,
                               const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void RaiseAboveTarget0Impl(Ark_Window peer,
                               const OH_Number* windowId,
                               const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void RaiseAboveTarget1Impl(Ark_Window peer,
                               const OH_Number* windowId,
                               const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetRaiseByClickEnabled0Impl(Ark_Window peer,
                                     OH_Boolean enable,
                                     const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetRaiseByClickEnabled1Impl(Ark_Window peer,
                                     OH_Boolean enable,
                                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Minimize0Impl(Ark_Window peer,
                       const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void Minimize1Impl(Ark_Window peer,
                       const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MaximizeImpl(Ark_Window peer,
                      const Opt_window_MaximizePresentation* presentation,
                      const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetResizeByDragEnabled0Impl(Ark_Window peer,
                                     OH_Boolean enable,
                                     const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetResizeByDragEnabled1Impl(Ark_Window peer,
                                     OH_Boolean enable,
                                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void HideNonSystemFloatingWindows0Impl(Ark_Window peer,
                                           OH_Boolean shouldHide,
                                           const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void HideNonSystemFloatingWindows1Impl(Ark_Window peer,
                                           OH_Boolean shouldHide,
                                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_WINDOW_WindowLimits GetWindowLimitsImpl(Ark_Window peer)
    {
        return {};
    }
    void SetWindowLimitsImpl(Ark_Window peer,
                             const OH_WINDOW_WindowLimits* windowLimits,
                             const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetSingleFrameComposerEnabledImpl(Ark_Window peer,
                                           OH_Boolean enable,
                                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void KeepKeyboardOnFocusImpl(Ark_Window peer,
                                 OH_Boolean keepKeyboardFlag)
    {
    }
    void RecoverImpl(Ark_Window peer,
                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void RestoreImpl(Ark_Window peer,
                     const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowDecorVisibleImpl(Ark_Window peer,
                                   OH_Boolean isVisible)
    {
    }
    void SetSubWindowModal0Impl(Ark_Window peer,
                                OH_Boolean isModal,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetSubWindowModal1Impl(Ark_Window peer,
                                OH_Boolean isModal,
                                OH_WINDOW_window_ModalityType modalityType,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowDecorHeightImpl(Ark_Window peer,
                                  const OH_Number* height)
    {
    }
    OH_Int32 GetWindowDecorHeightImpl(Ark_Window peer)
    {
        return {};
    }
    void SetTouchableAreasImpl(Ark_Window peer,
                               const Array_Rect* rects)
    {
    }
    OH_WINDOW_TitleButtonRect GetTitleButtonRectImpl(Ark_Window peer)
    {
        return {};
    }
    void SetTitleButtonVisibleImpl(Ark_Window peer,
                                   OH_Boolean isMaximizeVisible,
                                   OH_Boolean isMinimizeVisible,
                                   OH_Boolean isSplitVisible)
    {
    }
    void SetWindowTitleButtonVisibleImpl(Ark_Window peer,
                                         OH_Boolean isMaximizeVisible,
                                         OH_Boolean isMinimizeVisible)
    {
    }
    void EnableLandscapeMultiWindowImpl(Ark_Window peer,
                                        const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void StartMovingImpl(Ark_Window peer,
                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void EnableDragImpl(Ark_Window peer,
                        OH_Boolean enable,
                        const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void DisableLandscapeMultiWindowImpl(Ark_Window peer,
                                         const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void OnWindowTitleButtonRectChangeImpl(Ark_Window peer,
                                           const WINDOW_Callback_TitleButtonRect_Void* callback_)
    {
    }
    void OffWindowTitleButtonRectChangeImpl(Ark_Window peer,
                                            const Opt_WINDOW_Callback_TitleButtonRect_Void* callback_)
    {
    }
    void SetWindowMaskImpl(Ark_Window peer,
                           const Array_Array_Number* windowMask,
                           const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void OnWindowRectChangeImpl(Ark_Window peer,
                                const WINDOW_Callback_RectChangeOptions_Void* callback_)
    {
    }
    void OffWindowRectChangeImpl(Ark_Window peer,
                                 const Opt_WINDOW_Callback_RectChangeOptions_Void* callback_)
    {
    }
    void SetWindowGrayScaleImpl(Ark_Window peer,
                                const OH_Number* grayScale,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetImmersiveModeEnabledStateImpl(Ark_Window peer,
                                          OH_Boolean enabled)
    {
    }
    OH_Boolean GetImmersiveModeEnabledStateImpl(Ark_Window peer)
    {
        return {};
    }
    OH_WINDOW_window_WindowStatusType GetWindowStatusImpl(Ark_Window peer)
    {
        return {};
    }
    OH_Boolean IsFocusedImpl(Ark_Window peer)
    {
        return {};
    }
    void CreateSubWindowWithOptionsImpl(Ark_Window peer,
                                        const OH_String* name,
                                        const OH_WINDOW_SubWindowOptions* options,
                                        const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetTitleAndDockHoverShownImpl(Ark_Window peer,
                                       const Opt_Boolean* isTitleHoverShown,
                                       const Opt_Boolean* isDockHoverShown,
                                       const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    } // WindowAccessor
    namespace WindowStageAccessor {
    void DestroyPeerImpl(Ark_WindowStage peer)
    {
        auto peerImpl = reinterpret_cast<WindowStagePeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    OH_WindowStage CtorImpl()
    {
        return new WindowStagePeer();
    }
    OH_NativePointer GetFinalizerImpl()
    {
        return reinterpret_cast<void *>(&DestroyPeerImpl);
    }
    void GetMainWindow0Impl(Ark_WindowStage peer,
                            const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetMainWindow1Impl(Ark_WindowStage peer,
                            const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    OH_Window GetMainWindowSyncImpl(Ark_WindowStage peer)
    {
        return {};
    }
    void CreateSubWindow0Impl(Ark_WindowStage peer,
                              const OH_String* name,
                              const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void CreateSubWindow1Impl(Ark_WindowStage peer,
                              const OH_String* name,
                              const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void CreateSubWindowWithOptionsImpl(Ark_WindowStage peer,
                                        const OH_String* name,
                                        const OH_WINDOW_SubWindowOptions* options,
                                        const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetSubWindow0Impl(Ark_WindowStage peer,
                           const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetSubWindow1Impl(Ark_WindowStage peer,
                           const WINDOW_AsyncCallback_Array_Window_Void* callback_)
    {
    }
    void LoadContent0Impl(Ark_WindowStage peer,
                          const OH_String* path,
                          const OH_CustomObject* storage,
                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContent1Impl(Ark_WindowStage peer,
                          const OH_String* path,
                          const Opt_CustomObject* storage,
                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void LoadContent2Impl(Ark_WindowStage peer,
                          const OH_String* path,
                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContentByName0Impl(Ark_WindowStage peer,
                                const OH_String* name,
                                const OH_CustomObject* storage,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContentByName1Impl(Ark_WindowStage peer,
                                const OH_String* name,
                                const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void LoadContentByName2Impl(Ark_WindowStage peer,
                                const OH_String* name,
                                const Opt_CustomObject* storage,
                                const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void OnWindowStageEventImpl(Ark_WindowStage peer,
                                const WINDOW_Callback_WindowStageEventType_Void* callback_)
    {
    }
    void OffWindowStageEventImpl(Ark_WindowStage peer,
                                 const Opt_WINDOW_Callback_WindowStageEventType_Void* callback_)
    {
    }
    void OnWindowStageCloseImpl(Ark_WindowStage peer,
                                const WINDOW_Callback_Void* callback_)
    {
    }
    void OffWindowStageCloseImpl(Ark_WindowStage peer,
                                 const Opt_WINDOW_Callback_Void* callback_)
    {
    }
    void DisableWindowDecorImpl(Ark_WindowStage peer)
    {
    }
    void SetShowOnLockScreenImpl(Ark_WindowStage peer,
                                 OH_Boolean showOnLockScreen)
    {
    }
    void SetDefaultDensityEnabledImpl(Ark_WindowStage peer,
                                      OH_Boolean enabled)
    {
    }
    } // WindowStageAccessor
    namespace GlobalScope_ohos_windowAccessor {
    void DestroyPeerImpl(Ark_GlobalScope_ohos_window peer)
    {
        auto peerImpl = reinterpret_cast<GlobalScope_ohos_windowPeerImpl *>(peer);
        if (peerImpl) {
            delete peerImpl;
        }
    }
    void CreateWindow0Impl(const OH_WINDOW_Configuration* config,
                           const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void CreateWindow1Impl(const OH_WINDOW_Configuration* config,
                           const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Create0Impl(const OH_String* id,
                     OH_WINDOW_window_WindowType type,
                     const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void Create1Impl(const OH_String* id,
                     OH_WINDOW_window_WindowType type,
                     const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Create2Impl(OH_WINDOW_BaseContext ctx,
                     const OH_String* id,
                     OH_WINDOW_window_WindowType type,
                     const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void Create3Impl(OH_WINDOW_BaseContext ctx,
                     const OH_String* id,
                     OH_WINDOW_window_WindowType type,
                     const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void Find0Impl(const OH_String* id,
                   const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void Find1Impl(const OH_String* id,
                   const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    OH_Window FindWindowImpl(const OH_String* name)
    {
        return {};
    }
    void GetTopWindow0Impl(const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void GetTopWindow1Impl(const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetTopWindow2Impl(OH_WINDOW_BaseContext ctx,
                           const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetTopWindow3Impl(OH_WINDOW_BaseContext ctx,
                           const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void GetLastWindow0Impl(OH_WINDOW_BaseContext ctx,
                            const WINDOW_AsyncCallback_Window_Void* callback_)
    {
    }
    void GetLastWindow1Impl(OH_WINDOW_BaseContext ctx,
                            const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void MinimizeAll0Impl(const OH_Number* id,
                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void MinimizeAll1Impl(const OH_Number* id,
                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ToggleShownStateForAllAppWindows0Impl(const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void ToggleShownStateForAllAppWindows1Impl(const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetWindowLayoutMode0Impl(OH_WINDOW_window_WindowLayoutMode mode,
                                  const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetWindowLayoutMode1Impl(OH_WINDOW_window_WindowLayoutMode mode,
                                  const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void SetGestureNavigationEnabled0Impl(OH_Boolean enable,
                                          const WINDOW_AsyncCallback_Void* callback_)
    {
    }
    void SetGestureNavigationEnabled1Impl(OH_Boolean enable,
                                          const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void ShiftAppWindowFocusImpl(const OH_Number* sourceWindowId,
                                 const OH_Number* targetWindowId,
                                 const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetVisibleWindowInfoImpl(const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void GetWindowsByCoordinateImpl(const OH_Number* displayId,
                                    const Opt_Number* windowNumber,
                                    const Opt_Number* x,
                                    const Opt_Number* y,
                                    const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise)
    {
    }
    void OnSystemBarTintChangeImpl(const WINDOW_Callback_SystemBarTintState_Void* callback_)
    {
    }
    void OffSystemBarTintChangeImpl(const Opt_WINDOW_Callback_SystemBarTintState_Void* callback_)
    {
    }
    void OnGestureNavigationEnabledChangeImpl(const WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    void OffGestureNavigationEnabledChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    void OnWaterMarkFlagChangeImpl(const WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    void OffWaterMarkFlagChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_)
    {
    }
    } // GlobalScope_ohos_windowAccessor
    const GENERATED_ArkUIBaseContextAccessor* GetBaseContextAccessor()
    {
        static const GENERATED_ArkUIBaseContextAccessor BaseContextAccessorImpl {
            BaseContextAccessor::DestroyPeerImpl,
            BaseContextAccessor::CtorImpl,
            BaseContextAccessor::GetFinalizerImpl,
            BaseContextAccessor::GetStageModeImpl,
            BaseContextAccessor::SetStageModeImpl,
        };
        return &BaseContextAccessorImpl;
    }

    struct BaseContextPeer {
        virtual ~BaseContextPeer() = default;
    };
    const GENERATED_ArkUITransitionContextAccessor* GetTransitionContextAccessor()
    {
        static const GENERATED_ArkUITransitionContextAccessor TransitionContextAccessorImpl {
            TransitionContextAccessor::DestroyPeerImpl,
            TransitionContextAccessor::CtorImpl,
            TransitionContextAccessor::GetFinalizerImpl,
            TransitionContextAccessor::CompleteTransitionImpl,
            TransitionContextAccessor::SetToWindowImpl,
        };
        return &TransitionContextAccessorImpl;
    }

    struct TransitionContextPeer {
        virtual ~TransitionContextPeer() = default;
    };
    const GENERATED_ArkUITransitionControllerAccessor* GetTransitionControllerAccessor()
    {
        static const GENERATED_ArkUITransitionControllerAccessor TransitionControllerAccessorImpl {
            TransitionControllerAccessor::DestroyPeerImpl,
            TransitionControllerAccessor::CtorImpl,
            TransitionControllerAccessor::GetFinalizerImpl,
            TransitionControllerAccessor::AnimationForShownImpl,
            TransitionControllerAccessor::AnimationForHiddenImpl,
        };
        return &TransitionControllerAccessorImpl;
    }

    struct TransitionControllerPeer {
        virtual ~TransitionControllerPeer() = default;
    };
    const GENERATED_ArkUIWindowAccessor* GetWindowAccessor()
    {
        static const GENERATED_ArkUIWindowAccessor WindowAccessorImpl {
            WindowAccessor::DestroyPeerImpl,
            WindowAccessor::CtorImpl,
            WindowAccessor::GetFinalizerImpl,
            WindowAccessor::Hide0Impl,
            WindowAccessor::Hide1Impl,
            WindowAccessor::HideWithAnimation0Impl,
            WindowAccessor::HideWithAnimation1Impl,
            WindowAccessor::Show0Impl,
            WindowAccessor::Show1Impl,
            WindowAccessor::ShowWindow0Impl,
            WindowAccessor::ShowWindow1Impl,
            WindowAccessor::ShowWithAnimation0Impl,
            WindowAccessor::ShowWithAnimation1Impl,
            WindowAccessor::Destroy0Impl,
            WindowAccessor::Destroy1Impl,
            WindowAccessor::DestroyWindow0Impl,
            WindowAccessor::DestroyWindow1Impl,
            WindowAccessor::MoveTo0Impl,
            WindowAccessor::MoveTo1Impl,
            WindowAccessor::MoveWindowTo0Impl,
            WindowAccessor::MoveWindowTo1Impl,
            WindowAccessor::MoveWindowToAsyncImpl,
            WindowAccessor::MoveWindowToGlobalImpl,
            WindowAccessor::ResetSize0Impl,
            WindowAccessor::ResetSize1Impl,
            WindowAccessor::Resize0Impl,
            WindowAccessor::Resize1Impl,
            WindowAccessor::ResizeAsyncImpl,
            WindowAccessor::SetWindowType0Impl,
            WindowAccessor::SetWindowType1Impl,
            WindowAccessor::SetWindowMode0Impl,
            WindowAccessor::SetWindowMode1Impl,
            WindowAccessor::GetProperties0Impl,
            WindowAccessor::GetGlobalRectImpl,
            WindowAccessor::GetProperties1Impl,
            WindowAccessor::GetWindowPropertiesImpl,
            WindowAccessor::GetAvoidArea0Impl,
            WindowAccessor::GetAvoidArea1Impl,
            WindowAccessor::GetWindowAvoidAreaImpl,
            WindowAccessor::SetFullScreen0Impl,
            WindowAccessor::SetFullScreen1Impl,
            WindowAccessor::SetLayoutFullScreen0Impl,
            WindowAccessor::SetLayoutFullScreen1Impl,
            WindowAccessor::SetWindowLayoutFullScreen0Impl,
            WindowAccessor::SetWindowLayoutFullScreen1Impl,
            WindowAccessor::SetSystemBarEnable0Impl,
            WindowAccessor::SetSystemBarEnable1Impl,
            WindowAccessor::SetWindowSystemBarEnable0Impl,
            WindowAccessor::SetWindowSystemBarEnable1Impl,
            WindowAccessor::SetSpecificSystemBarEnabledImpl,
            WindowAccessor::SetSystemBarProperties0Impl,
            WindowAccessor::SetSystemBarProperties1Impl,
            WindowAccessor::SetWindowSystemBarProperties0Impl,
            WindowAccessor::SetWindowSystemBarProperties1Impl,
            WindowAccessor::GetWindowSystemBarPropertiesImpl,
            WindowAccessor::SetGestureBackEnabledImpl,
            WindowAccessor::IsGestureBackEnabledImpl,
            WindowAccessor::SetPreferredOrientation0Impl,
            WindowAccessor::SetPreferredOrientation1Impl,
            WindowAccessor::GetPreferredOrientationImpl,
            WindowAccessor::LoadContent0Impl,
            WindowAccessor::LoadContent1Impl,
            WindowAccessor::LoadContent2Impl,
            WindowAccessor::LoadContent3Impl,
            WindowAccessor::SetUIContent0Impl,
            WindowAccessor::SetUIContent1Impl,
            WindowAccessor::LoadContentByName0Impl,
            WindowAccessor::LoadContentByName1Impl,
            WindowAccessor::LoadContentByName2Impl,
            WindowAccessor::IsShowing0Impl,
            WindowAccessor::IsShowing1Impl,
            WindowAccessor::IsWindowShowingImpl,
            WindowAccessor::OnWindowSizeChangeImpl,
            WindowAccessor::OffWindowSizeChangeImpl,
            WindowAccessor::OnSystemAvoidAreaChangeImpl,
            WindowAccessor::OffSystemAvoidAreaChangeImpl,
            WindowAccessor::OnAvoidAreaChangeImpl,
            WindowAccessor::OffAvoidAreaChangeImpl,
            WindowAccessor::OnKeyboardHeightChangeImpl,
            WindowAccessor::OffKeyboardHeightChangeImpl,
            WindowAccessor::OnTouchOutsideImpl,
            WindowAccessor::OffTouchOutsideImpl,
            WindowAccessor::OnWindowVisibilityChangeImpl,
            WindowAccessor::OffWindowVisibilityChangeImpl,
            WindowAccessor::OnNoInteractionDetectedImpl,
            WindowAccessor::OffNoInteractionDetectedImpl,
            WindowAccessor::OnScreenshotImpl,
            WindowAccessor::OffScreenshotImpl,
            WindowAccessor::OnDialogTargetTouchImpl,
            WindowAccessor::OffDialogTargetTouchImpl,
            WindowAccessor::OnWindowEventImpl,
            WindowAccessor::OffWindowEventImpl,
            WindowAccessor::OnWindowStatusChangeImpl,
            WindowAccessor::OffWindowStatusChangeImpl,
            WindowAccessor::OnSubWindowCloseImpl,
            WindowAccessor::OffSubWindowCloseImpl,
            WindowAccessor::SetDialogBackGestureEnabledImpl,
            WindowAccessor::IsSupportWideGamut0Impl,
            WindowAccessor::IsSupportWideGamut1Impl,
            WindowAccessor::IsWindowSupportWideGamut0Impl,
            WindowAccessor::IsWindowSupportWideGamut1Impl,
            WindowAccessor::SetColorSpace0Impl,
            WindowAccessor::SetColorSpace1Impl,
            WindowAccessor::SetWindowColorSpace0Impl,
            WindowAccessor::SetWindowColorSpace1Impl,
            WindowAccessor::GetColorSpace0Impl,
            WindowAccessor::GetColorSpace1Impl,
            WindowAccessor::GetWindowColorSpaceImpl,
            WindowAccessor::SetBackgroundColor0Impl,
            WindowAccessor::SetBackgroundColor1Impl,
            WindowAccessor::SetWindowBackgroundColorImpl,
            WindowAccessor::SetBrightness0Impl,
            WindowAccessor::SetBrightness1Impl,
            WindowAccessor::SetTopmostImpl,
            WindowAccessor::SetWindowTopmostImpl,
            WindowAccessor::SetWindowBrightness0Impl,
            WindowAccessor::SetWindowBrightness1Impl,
            WindowAccessor::SetDimBehind0Impl,
            WindowAccessor::SetDimBehind1Impl,
            WindowAccessor::SetFocusable0Impl,
            WindowAccessor::SetFocusable1Impl,
            WindowAccessor::SetWindowFocusable0Impl,
            WindowAccessor::SetWindowFocusable1Impl,
            WindowAccessor::RequestFocusImpl,
            WindowAccessor::SetKeepScreenOn0Impl,
            WindowAccessor::SetKeepScreenOn1Impl,
            WindowAccessor::SetWindowKeepScreenOn0Impl,
            WindowAccessor::SetWindowKeepScreenOn1Impl,
            WindowAccessor::SetWakeUpScreenImpl,
            WindowAccessor::SetOutsideTouchable0Impl,
            WindowAccessor::SetOutsideTouchable1Impl,
            WindowAccessor::SetPrivacyMode0Impl,
            WindowAccessor::SetPrivacyMode1Impl,
            WindowAccessor::SetWindowPrivacyMode0Impl,
            WindowAccessor::SetWindowPrivacyMode1Impl,
            WindowAccessor::SetSnapshotSkipImpl,
            WindowAccessor::SetTouchable0Impl,
            WindowAccessor::SetTouchable1Impl,
            WindowAccessor::SetWindowTouchable0Impl,
            WindowAccessor::SetWindowTouchable1Impl,
            WindowAccessor::SetHandwritingFlagImpl,
            WindowAccessor::SetForbidSplitMove0Impl,
            WindowAccessor::SetForbidSplitMove1Impl,
            WindowAccessor::OpacityImpl,
            WindowAccessor::ScaleImpl,
            WindowAccessor::RotateImpl,
            WindowAccessor::TranslateImpl,
            WindowAccessor::GetTransitionControllerImpl,
            WindowAccessor::SetBlurImpl,
            WindowAccessor::SetBackdropBlurImpl,
            WindowAccessor::SetBackdropBlurStyleImpl,
            WindowAccessor::SetShadowImpl,
            WindowAccessor::SetCornerRadiusImpl,
            WindowAccessor::RaiseToAppTop0Impl,
            WindowAccessor::RaiseToAppTop1Impl,
            WindowAccessor::SetAspectRatio0Impl,
            WindowAccessor::SetAspectRatio1Impl,
            WindowAccessor::ResetAspectRatio0Impl,
            WindowAccessor::ResetAspectRatio1Impl,
            WindowAccessor::SetWaterMarkFlag0Impl,
            WindowAccessor::SetWaterMarkFlag1Impl,
            WindowAccessor::RaiseAboveTarget0Impl,
            WindowAccessor::RaiseAboveTarget1Impl,
            WindowAccessor::SetRaiseByClickEnabled0Impl,
            WindowAccessor::SetRaiseByClickEnabled1Impl,
            WindowAccessor::Minimize0Impl,
            WindowAccessor::Minimize1Impl,
            WindowAccessor::MaximizeImpl,
            WindowAccessor::SetResizeByDragEnabled0Impl,
            WindowAccessor::SetResizeByDragEnabled1Impl,
            WindowAccessor::HideNonSystemFloatingWindows0Impl,
            WindowAccessor::HideNonSystemFloatingWindows1Impl,
            WindowAccessor::GetWindowLimitsImpl,
            WindowAccessor::SetWindowLimitsImpl,
            WindowAccessor::SetSingleFrameComposerEnabledImpl,
            WindowAccessor::KeepKeyboardOnFocusImpl,
            WindowAccessor::RecoverImpl,
            WindowAccessor::RestoreImpl,
            WindowAccessor::SetWindowDecorVisibleImpl,
            WindowAccessor::SetSubWindowModal0Impl,
            WindowAccessor::SetSubWindowModal1Impl,
            WindowAccessor::SetWindowDecorHeightImpl,
            WindowAccessor::GetWindowDecorHeightImpl,
            WindowAccessor::SetTouchableAreasImpl,
            WindowAccessor::GetTitleButtonRectImpl,
            WindowAccessor::SetTitleButtonVisibleImpl,
            WindowAccessor::SetWindowTitleButtonVisibleImpl,
            WindowAccessor::EnableLandscapeMultiWindowImpl,
            WindowAccessor::StartMovingImpl,
            WindowAccessor::EnableDragImpl,
            WindowAccessor::DisableLandscapeMultiWindowImpl,
            WindowAccessor::OnWindowTitleButtonRectChangeImpl,
            WindowAccessor::OffWindowTitleButtonRectChangeImpl,
            WindowAccessor::SetWindowMaskImpl,
            WindowAccessor::OnWindowRectChangeImpl,
            WindowAccessor::OffWindowRectChangeImpl,
            WindowAccessor::SetWindowGrayScaleImpl,
            WindowAccessor::SetImmersiveModeEnabledStateImpl,
            WindowAccessor::GetImmersiveModeEnabledStateImpl,
            WindowAccessor::GetWindowStatusImpl,
            WindowAccessor::IsFocusedImpl,
            WindowAccessor::CreateSubWindowWithOptionsImpl,
            WindowAccessor::SetTitleAndDockHoverShownImpl,
        };
        return &WindowAccessorImpl;
    }

    struct WindowPeer {
        virtual ~WindowPeer() = default;
    };
    const GENERATED_ArkUIWindowStageAccessor* GetWindowStageAccessor()
    {
        static const GENERATED_ArkUIWindowStageAccessor WindowStageAccessorImpl {
            WindowStageAccessor::DestroyPeerImpl,
            WindowStageAccessor::CtorImpl,
            WindowStageAccessor::GetFinalizerImpl,
            WindowStageAccessor::GetMainWindow0Impl,
            WindowStageAccessor::GetMainWindow1Impl,
            WindowStageAccessor::GetMainWindowSyncImpl,
            WindowStageAccessor::CreateSubWindow0Impl,
            WindowStageAccessor::CreateSubWindow1Impl,
            WindowStageAccessor::CreateSubWindowWithOptionsImpl,
            WindowStageAccessor::GetSubWindow0Impl,
            WindowStageAccessor::GetSubWindow1Impl,
            WindowStageAccessor::LoadContent0Impl,
            WindowStageAccessor::LoadContent1Impl,
            WindowStageAccessor::LoadContent2Impl,
            WindowStageAccessor::LoadContentByName0Impl,
            WindowStageAccessor::LoadContentByName1Impl,
            WindowStageAccessor::LoadContentByName2Impl,
            WindowStageAccessor::OnWindowStageEventImpl,
            WindowStageAccessor::OffWindowStageEventImpl,
            WindowStageAccessor::OnWindowStageCloseImpl,
            WindowStageAccessor::OffWindowStageCloseImpl,
            WindowStageAccessor::DisableWindowDecorImpl,
            WindowStageAccessor::SetShowOnLockScreenImpl,
            WindowStageAccessor::SetDefaultDensityEnabledImpl,
        };
        return &WindowStageAccessorImpl;
    }

    struct WindowStagePeer {
        virtual ~WindowStagePeer() = default;
    };
    const GENERATED_ArkUIGlobalScope_ohos_windowAccessor* GetGlobalScope_ohos_windowAccessor()
    {
        static const GENERATED_ArkUIGlobalScope_ohos_windowAccessor GlobalScope_ohos_windowAccessorImpl {
            GlobalScope_ohos_windowAccessor::DestroyPeerImpl,
            GlobalScope_ohos_windowAccessor::CreateWindow0Impl,
            GlobalScope_ohos_windowAccessor::CreateWindow1Impl,
            GlobalScope_ohos_windowAccessor::Create0Impl,
            GlobalScope_ohos_windowAccessor::Create1Impl,
            GlobalScope_ohos_windowAccessor::Create2Impl,
            GlobalScope_ohos_windowAccessor::Create3Impl,
            GlobalScope_ohos_windowAccessor::Find0Impl,
            GlobalScope_ohos_windowAccessor::Find1Impl,
            GlobalScope_ohos_windowAccessor::FindWindowImpl,
            GlobalScope_ohos_windowAccessor::GetTopWindow0Impl,
            GlobalScope_ohos_windowAccessor::GetTopWindow1Impl,
            GlobalScope_ohos_windowAccessor::GetTopWindow2Impl,
            GlobalScope_ohos_windowAccessor::GetTopWindow3Impl,
            GlobalScope_ohos_windowAccessor::GetLastWindow0Impl,
            GlobalScope_ohos_windowAccessor::GetLastWindow1Impl,
            GlobalScope_ohos_windowAccessor::MinimizeAll0Impl,
            GlobalScope_ohos_windowAccessor::MinimizeAll1Impl,
            GlobalScope_ohos_windowAccessor::ToggleShownStateForAllAppWindows0Impl,
            GlobalScope_ohos_windowAccessor::ToggleShownStateForAllAppWindows1Impl,
            GlobalScope_ohos_windowAccessor::SetWindowLayoutMode0Impl,
            GlobalScope_ohos_windowAccessor::SetWindowLayoutMode1Impl,
            GlobalScope_ohos_windowAccessor::SetGestureNavigationEnabled0Impl,
            GlobalScope_ohos_windowAccessor::SetGestureNavigationEnabled1Impl,
            GlobalScope_ohos_windowAccessor::ShiftAppWindowFocusImpl,
            GlobalScope_ohos_windowAccessor::GetVisibleWindowInfoImpl,
            GlobalScope_ohos_windowAccessor::GetWindowsByCoordinateImpl,
            GlobalScope_ohos_windowAccessor::OnSystemBarTintChangeImpl,
            GlobalScope_ohos_windowAccessor::OffSystemBarTintChangeImpl,
            GlobalScope_ohos_windowAccessor::OnGestureNavigationEnabledChangeImpl,
            GlobalScope_ohos_windowAccessor::OffGestureNavigationEnabledChangeImpl,
            GlobalScope_ohos_windowAccessor::OnWaterMarkFlagChangeImpl,
            GlobalScope_ohos_windowAccessor::OffWaterMarkFlagChangeImpl,
        };
        return &GlobalScope_ohos_windowAccessorImpl;
    }

    struct GlobalScope_ohos_windowPeer {
        virtual ~GlobalScope_ohos_windowPeer() = default;
    };
    const GENERATED_ArkUIAccessors* GENERATED_GetArkUIAccessors()
    {
        static const GENERATED_ArkUIAccessors accessorsImpl = {
            GetBaseContextAccessor,
            GetTransitionContextAccessor,
            GetTransitionControllerAccessor,
            GetWindowAccessor,
            GetWindowStageAccessor,
            GetGlobalScope_ohos_windowAccessor,
        };
        return &accessorsImpl;
    }
    const GENERATED_ArkUIBasicNodeAPI* GENERATED_GetBasicAPI()
    {
        static const GENERATED_ArkUIBasicNodeAPI basicNodeAPIImpl = {
            GENERATED_ARKUI_BASIC_NODE_API_VERSION, // version
            OHOS::Ace::NG::GeneratedBridge::CreateNode,
            OHOS::Ace::NG::GeneratedApiImpl::GetNodeByViewStack,
            OHOS::Ace::NG::GeneratedApiImpl::DisposeNode,
            OHOS::Ace::NG::GeneratedApiImpl::DumpTreeNode,
            OHOS::Ace::NG::GeneratedApiImpl::AddChild,
            OHOS::Ace::NG::GeneratedApiImpl::RemoveChild,
            OHOS::Ace::NG::GeneratedApiImpl::InsertChildAfter,
            OHOS::Ace::NG::GeneratedApiImpl::InsertChildBefore,
            OHOS::Ace::NG::GeneratedApiImpl::InsertChildAt,
            OHOS::Ace::NG::GeneratedApiImpl::ApplyModifierFinish,
            OHOS::Ace::NG::GeneratedApiImpl::MarkDirty,
            OHOS::Ace::NG::GeneratedApiImpl::IsBuilderNode,
            OHOS::Ace::NG::GeneratedApiImpl::ConvertLengthMetricsUnit
        };
        return &basicNodeAPIImpl;
    }

    const GENERATED_ArkUIExtendedNodeAPI* GENERATED_GetExtendedAPI()
    {
        static const GENERATED_ArkUIExtendedNodeAPI extendedNodeAPIImpl = {
            GENERATED_ARKUI_EXTENDED_NODE_API_VERSION, // version
            OHOS::Ace::NG::GeneratedApiImpl::GetDensity,
            OHOS::Ace::NG::GeneratedApiImpl::GetFontScale,
            OHOS::Ace::NG::GeneratedApiImpl::GetDesignWidthScale,
            OHOS::Ace::NG::GeneratedApiImpl::SetCallbackMethod,
            OHOS::Ace::NG::GeneratedApiImpl::SetCustomMethodFlag,
            OHOS::Ace::NG::GeneratedApiImpl::GetCustomMethodFlag,
            OHOS::Ace::NG::GeneratedApiImpl::SetCustomCallback,
            OHOS::Ace::NG::GeneratedApiImpl::SetCustomNodeDestroyCallback,
            OHOS::Ace::NG::GeneratedApiImpl::MeasureLayoutAndDraw,
            OHOS::Ace::NG::GeneratedApiImpl::MeasureNode,
            OHOS::Ace::NG::GeneratedApiImpl::LayoutNode,
            OHOS::Ace::NG::GeneratedApiImpl::DrawNode,
            OHOS::Ace::NG::GeneratedApiImpl::SetAttachNodePtr,
            OHOS::Ace::NG::GeneratedApiImpl::GetAttachNodePtr,
            OHOS::Ace::NG::GeneratedApiImpl::SetMeasureWidth,
            OHOS::Ace::NG::GeneratedApiImpl::GetMeasureWidth,
            OHOS::Ace::NG::GeneratedApiImpl::SetMeasureHeight,
            OHOS::Ace::NG::GeneratedApiImpl::GetMeasureHeight,
            OHOS::Ace::NG::GeneratedApiImpl::SetX,
            OHOS::Ace::NG::GeneratedApiImpl::GetX,
            OHOS::Ace::NG::GeneratedApiImpl::SetY,
            OHOS::Ace::NG::GeneratedApiImpl::GetY,
            OHOS::Ace::NG::GeneratedApiImpl::GetLayoutConstraint,
            OHOS::Ace::NG::GeneratedApiImpl::SetAlignment,
            OHOS::Ace::NG::GeneratedApiImpl::GetAlignment,
            OHOS::Ace::NG::GeneratedApiImpl::IndexerChecker,
            OHOS::Ace::NG::GeneratedApiImpl::SetRangeUpdater,
            OHOS::Ace::NG::GeneratedApiImpl::SetLazyItemIndexer,
            OHOS::Ace::NG::GeneratedApiImpl::GetPipelineContext,
            OHOS::Ace::NG::GeneratedApiImpl::SetVsyncCallback,
            OHOS::Ace::NG::GeneratedApiImpl::SetChildTotalCount,
            OHOS::Ace::NG::GeneratedApiImpl::ShowCrash
        };
        return &extendedNodeAPIImpl;
    }

    // TODO: remove me!
    const GENERATED_ArkUIFullNodeAPI* GENERATED_GetFullAPI()
    {
        static const GENERATED_ArkUIFullNodeAPI fullAPIImpl = {
            GENERATED_ARKUI_FULL_API_VERSION, // version
            GENERATED_GetArkUINodeModifiers,
            GENERATED_GetArkUIAccessors,
            nullptr,
            OHOS::Ace::NG::GeneratedEvents::GENERATED_GetArkUiEventsAPI,
            OHOS::Ace::NG::GeneratedEvents::GENERATED_SetArkUiEventsAPI
        };
        return &fullAPIImpl;
    }

    void setLogger(const ServiceLogger* logger) {
        SetDummyLogger(reinterpret_cast<const GroupLogger*>(logger));
    }


    const GenericServiceAPI* GetServiceAPI()
    {
        static const GenericServiceAPI serviceAPIImpl = {
            GENERIC_SERVICE_API_VERSION, // version
            setLogger
        };
        return &serviceAPIImpl;
    }

    EXTERN_C IDLIZE_API_EXPORT const GENERATED_ArkUIAnyAPI* GENERATED_GetArkAnyAPI(
        GENERATED_Ark_APIVariantKind kind, int version)
    {
        switch (kind) {
            case GENERATED_FULL:
                if (version == GENERATED_ARKUI_FULL_API_VERSION)   {
                    return reinterpret_cast<const GENERATED_ArkUIAnyAPI*>(GENERATED_GetFullAPI());
                }
                break;
            case GENERATED_BASIC:
                if (version == GENERATED_ARKUI_BASIC_NODE_API_VERSION)   {
                    return reinterpret_cast<const GENERATED_ArkUIAnyAPI*>(GENERATED_GetBasicAPI());
                }
                break;
            case GENERATED_EXTENDED:
                if (version == GENERATED_ARKUI_EXTENDED_NODE_API_VERSION)   {
                    return reinterpret_cast<const GENERATED_ArkUIAnyAPI*>(GENERATED_GetExtendedAPI());
                }
                break;
            case GENERIC_SERVICE:
                if (version == GENERIC_SERVICE_API_VERSION)   {
                    return reinterpret_cast<const GENERATED_ArkUIAnyAPI*>(GetServiceAPI());
                }
                break;
            default:
                break;
        }
        return nullptr;
    }

}