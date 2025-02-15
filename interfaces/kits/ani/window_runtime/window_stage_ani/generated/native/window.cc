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

#include "window.h"

#define KOALA_INTEROP_MODULE WINDOWNativeModule
#include "common-interop.h"
#include "callback-resource.h"
#include "SerializerBase.h"
#include "DeserializerBase.h"
#include <unordered_map>

#if KOALA_USE_PANDA_VM
KOALA_ETS_INTEROP_MODULE_CLASSPATH(KOALA_INTEROP_MODULE, KOALA_QUOTE(ETS_MODULE_CLASSPATH_PREFIX) KOALA_QUOTE(KOALA_INTEROP_MODULE));
#endif

CustomDeserializer * DeserializerBase::customDeserializers = nullptr;

typedef enum CallbackKind {
    Kind_AsyncCallback_Array_Window_Void = 590184419,
    Kind_AsyncCallback_AvoidArea_Void = 1303304267,
    Kind_AsyncCallback_Boolean_Void = 46391693,
    Kind_AsyncCallback_ColorSpace_Void = 1106658608,
    Kind_AsyncCallback_Void = 1075219926,
    Kind_AsyncCallback_Window_Void = -356489563,
    Kind_AsyncCallback_WindowProperties_Void = -534778940,
    Kind_Callback_AvoidArea_Void = 734644141,
    Kind_Callback_AvoidAreaOptions_Void = -2028566691,
    Kind_Callback_Boolean_Void = 313269291,
    Kind_Callback_Number_Void = 36519084,
    Kind_Callback_Opt_Array_String_Void = -543655128,
    Kind_Callback_Opt_Array_Window_Opt_Array_String_Void = -1043700727,
    Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void = -1927278329,
    Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void = 416358497,
    Kind_Callback_Opt_Boolean_Opt_Array_String_Void = -814714393,
    Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void = 792618938,
    Kind_Callback_Opt_Window_Opt_Array_String_Void = 1543863439,
    Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void = -745803767,
    Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void = -1971018738,
    Kind_Callback_RectChangeOptions_Void = -1125852455,
    Kind_Callback_Size_Void = -646869686,
    Kind_Callback_SystemBarTintState_Void = -964700885,
    Kind_Callback_TitleButtonRect_Void = -1880926119,
    Kind_Callback_Void = -1867723152,
    Kind_Callback_WindowEventType_Void = -87838217,
    Kind_Callback_WindowStageEventType_Void = 1893167827,
    Kind_Callback_WindowStatusType_Void = -1741561873,
} CallbackKind;

OH_NativePointer getManagedCallbackCaller(CallbackKind kind);
OH_NativePointer getManagedCallbackCallerSync(CallbackKind kind);

struct Counter {
    int count;
    void* data;
};

static int bufferResourceId = 0;
static std::unordered_map<int, Counter> refCounterMap;

int allocate_buffer(int len, void** mem) {
    char* data = new char[len];
    (*mem) = data;
    int id = ++bufferResourceId;
    refCounterMap[id] = Counter { 1, (void*)data };
    return id;
}

void releaseBuffer(int resourceId) {
    if (refCounterMap.find(resourceId) != refCounterMap.end()) {
        Counter& record = refCounterMap[resourceId];
        --record.count;
        if (record.count <= 0) {
            delete[] (char*)record.data;
        }
    }
}

void holdBuffer(int resourceId) {
    if (refCounterMap.find(resourceId) != refCounterMap.end()) {
        Counter& record = refCounterMap[resourceId];
        ++record.count;
    }
}

void impl_AllocateNativeBuffer(KInt len, KByte* ret, KByte* init) {
    void* mem;
    int resourceId = allocate_buffer(len, &mem);
    memcpy((KByte*)mem, init, len);
    SerializerBase ser { ret, 40 }; // todo check
    ser.writeInt32(resourceId);
    ser.writePointer((void*)&holdBuffer);
    ser.writePointer((void*)&releaseBuffer);
    ser.writePointer(mem);
    ser.writeInt64(len);

}
KOALA_INTEROP_V3(AllocateNativeBuffer, KInt, KByte*, KByte*);
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_Int32& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const Opt_Int32* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Int32& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_Number& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const Opt_Number* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Number& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_Boolean& value)
{
    return INTEROP_RUNTIME_BOOLEAN;
}
template <>
inline void WriteToString(std::string* result, const Opt_Boolean* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Boolean& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowType value) {
    result->append("OH_WINDOW_window_WindowType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_Rect& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Rect* value) {
    result->append("{");
    // OH_Number left
    result->append(".left=");
    WriteToString(result, &value->left);
    // OH_Number top
    result->append(", ");
    result->append(".top=");
    WriteToString(result, &value->top);
    // OH_Number width
    result->append(", ");
    result->append(".width=");
    WriteToString(result, &value->width);
    // OH_Number height
    result->append(", ");
    result->append(".height=");
    WriteToString(result, &value->height);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Rect* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Rect& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_String& value)
{
    return INTEROP_RUNTIME_STRING;
}
template <>
inline void WriteToString(std::string* result, const Opt_String* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_String& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_BaseContext& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_BaseContext value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_BaseContext* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_BaseContext& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_ModalityType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_ModalityType value) {
    result->append("OH_WINDOW_window_ModalityType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_ModalityType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_ModalityType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_Window& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Window value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_Window* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Window& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_WindowProperties& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_WindowProperties* value) {
    result->append("{");
    // OH_WINDOW_Rect windowRect
    result->append(".windowRect=");
    WriteToString(result, &value->windowRect);
    // OH_WINDOW_Rect drawableRect
    result->append(", ");
    result->append(".drawableRect=");
    WriteToString(result, &value->drawableRect);
    // OH_WINDOW_window_WindowType type
    result->append(", ");
    result->append(".type=");
    WriteToString(result, value->type);
    // OH_Boolean isFullScreen
    result->append(", ");
    result->append(".isFullScreen=");
    WriteToString(result, value->isFullScreen);
    // OH_Boolean isLayoutFullScreen
    result->append(", ");
    result->append(".isLayoutFullScreen=");
    WriteToString(result, value->isLayoutFullScreen);
    // OH_Boolean focusable
    result->append(", ");
    result->append(".focusable=");
    WriteToString(result, value->focusable);
    // OH_Boolean touchable
    result->append(", ");
    result->append(".touchable=");
    WriteToString(result, value->touchable);
    // OH_Number brightness
    result->append(", ");
    result->append(".brightness=");
    WriteToString(result, &value->brightness);
    // OH_Number dimBehindValue
    result->append(", ");
    result->append(".dimBehindValue=");
    WriteToString(result, &value->dimBehindValue);
    // OH_Boolean isKeepScreenOn
    result->append(", ");
    result->append(".isKeepScreenOn=");
    WriteToString(result, value->isKeepScreenOn);
    // OH_Boolean isPrivacyMode
    result->append(", ");
    result->append(".isPrivacyMode=");
    WriteToString(result, value->isPrivacyMode);
    // OH_Boolean isRoundCorner
    result->append(", ");
    result->append(".isRoundCorner=");
    WriteToString(result, value->isRoundCorner);
    // OH_Boolean isTransparent
    result->append(", ");
    result->append(".isTransparent=");
    WriteToString(result, value->isTransparent);
    // OH_Number id
    result->append(", ");
    result->append(".id=");
    WriteToString(result, &value->id);
    // OH_Number displayId
    result->append(", ");
    result->append(".displayId=");
    WriteToString(result, &value->displayId);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WindowProperties* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WindowProperties& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_WindowLimits& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_WindowLimits* value) {
    result->append("{");
    // OH_Number maxWidth
    result->append(".maxWidth=");
    WriteToString(result, &value->maxWidth);
    // OH_Number maxHeight
    result->append(", ");
    result->append(".maxHeight=");
    WriteToString(result, &value->maxHeight);
    // OH_Number minWidth
    result->append(", ");
    result->append(".minWidth=");
    WriteToString(result, &value->minWidth);
    // OH_Number minHeight
    result->append(", ");
    result->append(".minHeight=");
    WriteToString(result, &value->minHeight);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WindowLimits* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WindowLimits& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_ColorSpace& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_ColorSpace value) {
    result->append("OH_WINDOW_window_ColorSpace(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_ColorSpace* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_ColorSpace& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_AvoidArea& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_AvoidArea* value) {
    result->append("{");
    // OH_Boolean visible
    result->append(".visible=");
    WriteToString(result, value->visible);
    // OH_WINDOW_Rect leftRect
    result->append(", ");
    result->append(".leftRect=");
    WriteToString(result, &value->leftRect);
    // OH_WINDOW_Rect topRect
    result->append(", ");
    result->append(".topRect=");
    WriteToString(result, &value->topRect);
    // OH_WINDOW_Rect rightRect
    result->append(", ");
    result->append(".rightRect=");
    WriteToString(result, &value->rightRect);
    // OH_WINDOW_Rect bottomRect
    result->append(", ");
    result->append(".bottomRect=");
    WriteToString(result, &value->bottomRect);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_AvoidArea* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_AvoidArea& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Boolean_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Boolean_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Boolean_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Boolean_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_SystemBarTintState_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_SystemBarTintState_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_SystemBarTintState_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_SystemBarTintState_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowLayoutMode& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowLayoutMode value) {
    result->append("OH_WINDOW_window_WindowLayoutMode(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowLayoutMode* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowLayoutMode& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_Window_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_Window_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_Window_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_Window_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_Configuration& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Configuration* value) {
    result->append("{");
    // OH_String name
    result->append(".name=");
    WriteToString(result, &value->name);
    // OH_WINDOW_window_WindowType windowType
    result->append(", ");
    result->append(".windowType=");
    WriteToString(result, value->windowType);
    // OH_WINDOW_BaseContext ctx
    result->append(", ");
    result->append(".ctx=");
    WriteToString(result, &value->ctx);
    // OH_Number displayId
    result->append(", ");
    result->append(".displayId=");
    WriteToString(result, &value->displayId);
    // OH_Number parentId
    result->append(", ");
    result->append(".parentId=");
    WriteToString(result, &value->parentId);
    // OH_Boolean decorEnabled
    result->append(", ");
    result->append(".decorEnabled=");
    WriteToString(result, &value->decorEnabled);
    // OH_String title
    result->append(", ");
    result->append(".title=");
    WriteToString(result, &value->title);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Configuration* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Configuration& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SystemWindowOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemWindowOptions* value) {
    result->append("{");
    // OH_WINDOW_window_WindowType windowType
    result->append(".windowType=");
    WriteToString(result, value->windowType);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SystemWindowOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SystemWindowOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SubWindowOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SubWindowOptions* value) {
    result->append("{");
    // OH_String title
    result->append(".title=");
    WriteToString(result, &value->title);
    // OH_Boolean decorEnabled
    result->append(", ");
    result->append(".decorEnabled=");
    WriteToString(result, value->decorEnabled);
    // OH_Boolean isModal
    result->append(", ");
    result->append(".isModal=");
    WriteToString(result, &value->isModal);
    // OH_Boolean isTopmost
    result->append(", ");
    result->append(".isTopmost=");
    WriteToString(result, &value->isTopmost);
    // OH_WINDOW_window_ModalityType modalityType
    result->append(", ");
    result->append(".modalityType=");
    WriteToString(result, &value->modalityType);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SubWindowOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SubWindowOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_ExtensionWindowAttribute& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_ExtensionWindowAttribute value) {
    result->append("OH_WINDOW_window_ExtensionWindowAttribute(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_ExtensionWindowAttribute* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_ExtensionWindowAttribute& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_WindowStageEventType_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_WindowStageEventType_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_WindowStageEventType_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_WindowStageEventType_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline void WriteToString(std::string* result, const Opt_CustomObject* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_CustomObject& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_Array_Window_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_Array_Window_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_Array_Window_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_Array_Window_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowStatusType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowStatusType value) {
    result->append("OH_WINDOW_window_WindowStatusType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowStatusType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowStatusType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_RectChangeOptions_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_RectChangeOptions_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_RectChangeOptions_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_RectChangeOptions_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_TitleButtonRect_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_TitleButtonRect_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_TitleButtonRect_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_TitleButtonRect_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_TitleButtonRect& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_TitleButtonRect* value) {
    result->append("{");
    // OH_Number right
    result->append(".right=");
    WriteToString(result, &value->right);
    // OH_Number top
    result->append(", ");
    result->append(".top=");
    WriteToString(result, &value->top);
    // OH_Number width
    result->append(", ");
    result->append(".width=");
    WriteToString(result, &value->width);
    // OH_Number height
    result->append(", ");
    result->append(".height=");
    WriteToString(result, &value->height);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_TitleButtonRect* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_TitleButtonRect& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_MaximizePresentation& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_MaximizePresentation value) {
    result->append("OH_WINDOW_window_MaximizePresentation(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_MaximizePresentation* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_MaximizePresentation& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_BlurStyle& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_BlurStyle value) {
    result->append("OH_WINDOW_window_BlurStyle(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_BlurStyle* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_BlurStyle& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_TransitionController& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_TransitionController value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_TransitionController* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_TransitionController& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_TranslateOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_TranslateOptions* value) {
    result->append("{");
    // OH_Number x
    result->append(".x=");
    WriteToString(result, &value->x);
    // OH_Number y
    result->append(", ");
    result->append(".y=");
    WriteToString(result, &value->y);
    // OH_Number z
    result->append(", ");
    result->append(".z=");
    WriteToString(result, &value->z);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_TranslateOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_TranslateOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_RotateOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_RotateOptions* value) {
    result->append("{");
    // OH_Number x
    result->append(".x=");
    WriteToString(result, &value->x);
    // OH_Number y
    result->append(", ");
    result->append(".y=");
    WriteToString(result, &value->y);
    // OH_Number z
    result->append(", ");
    result->append(".z=");
    WriteToString(result, &value->z);
    // OH_Number pivotX
    result->append(", ");
    result->append(".pivotX=");
    WriteToString(result, &value->pivotX);
    // OH_Number pivotY
    result->append(", ");
    result->append(".pivotY=");
    WriteToString(result, &value->pivotY);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_RotateOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_RotateOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_ScaleOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_ScaleOptions* value) {
    result->append("{");
    // OH_Number x
    result->append(".x=");
    WriteToString(result, &value->x);
    // OH_Number y
    result->append(", ");
    result->append(".y=");
    WriteToString(result, &value->y);
    // OH_Number pivotX
    result->append(", ");
    result->append(".pivotX=");
    WriteToString(result, &value->pivotX);
    // OH_Number pivotY
    result->append(", ");
    result->append(".pivotY=");
    WriteToString(result, &value->pivotY);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_ScaleOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_ScaleOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_ColorSpace_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_ColorSpace_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_ColorSpace_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_ColorSpace_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_Boolean_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_Boolean_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_Boolean_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_Boolean_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_WindowStatusType_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_WindowStatusType_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_WindowStatusType_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_WindowStatusType_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_WindowEventType_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_WindowEventType_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_WindowEventType_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_WindowEventType_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Number_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Number_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Number_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Number_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_AvoidAreaOptions_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_AvoidAreaOptions_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_AvoidAreaOptions_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_AvoidAreaOptions_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_AvoidArea_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_AvoidArea_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_AvoidArea_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_AvoidArea_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Size_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Size_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Size_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Size_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_Orientation& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_Orientation value) {
    result->append("OH_WINDOW_window_Orientation(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_Orientation* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_Orientation& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SystemBarProperties& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemBarProperties* value) {
    result->append("{");
    // OH_String statusBarColor
    result->append(".statusBarColor=");
    WriteToString(result, &value->statusBarColor);
    // OH_Boolean isStatusBarLightIcon
    result->append(", ");
    result->append(".isStatusBarLightIcon=");
    WriteToString(result, &value->isStatusBarLightIcon);
    // OH_String statusBarContentColor
    result->append(", ");
    result->append(".statusBarContentColor=");
    WriteToString(result, &value->statusBarContentColor);
    // OH_String navigationBarColor
    result->append(", ");
    result->append(".navigationBarColor=");
    WriteToString(result, &value->navigationBarColor);
    // OH_Boolean isNavigationBarLightIcon
    result->append(", ");
    result->append(".isNavigationBarLightIcon=");
    WriteToString(result, &value->isNavigationBarLightIcon);
    // OH_String navigationBarContentColor
    result->append(", ");
    result->append(".navigationBarContentColor=");
    WriteToString(result, &value->navigationBarContentColor);
    // OH_Boolean enableStatusBarAnimation
    result->append(", ");
    result->append(".enableStatusBarAnimation=");
    WriteToString(result, &value->enableStatusBarAnimation);
    // OH_Boolean enableNavigationBarAnimation
    result->append(", ");
    result->append(".enableNavigationBarAnimation=");
    WriteToString(result, &value->enableNavigationBarAnimation);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SystemBarProperties* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SystemBarProperties& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_AvoidAreaType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_AvoidAreaType value) {
    result->append("OH_WINDOW_window_AvoidAreaType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_AvoidAreaType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_AvoidAreaType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_AvoidArea_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_AvoidArea_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_AvoidArea_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_AvoidArea_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_AsyncCallback_WindowProperties_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_AsyncCallback_WindowProperties_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_AsyncCallback_WindowProperties_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_AsyncCallback_WindowProperties_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowMode& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowMode value) {
    result->append("OH_WINDOW_window_WindowMode(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowMode* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowMode& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_RectChangeReason& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_RectChangeReason value) {
    result->append("OH_WINDOW_window_RectChangeReason(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_RectChangeReason* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_RectChangeReason& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_TransitionContext& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_TransitionContext value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_TransitionContext* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_TransitionContext& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_SystemBarRegionTint& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemBarRegionTint* value);

inline void WriteToString(std::string* result, const Array_SystemBarRegionTint* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_WINDOW_SystemBarRegionTint, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const OH_WINDOW_SystemBarRegionTint*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_SystemBarRegionTint* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_SystemBarRegionTint& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_String& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_String* value);

inline void WriteToString(std::string* result, const Array_String* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_String, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const OH_String*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_String* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_String& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_Window_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const WINDOW_Callback_Opt_Array_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const WINDOW_Callback_Opt_Array_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WINDOW_Callback_Opt_Array_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WINDOW_Callback_Opt_Array_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_Window& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Window value);

inline void WriteToString(std::string* result, const Array_Window* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_WINDOW_Window, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_Window* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_Window& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_WindowInfo& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_WINDOW_WindowInfo* value);

inline void WriteToString(std::string* result, const Array_WindowInfo* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_WINDOW_WindowInfo, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const OH_WINDOW_WindowInfo*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_WindowInfo* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_WindowInfo& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_GlobalScope_ohos_window& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_GlobalScope_ohos_window value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_GlobalScope_ohos_window* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_GlobalScope_ohos_window& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_ExtensionWindowConfig& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_ExtensionWindowConfig* value) {
    result->append("{");
    // OH_String windowName
    result->append(".windowName=");
    WriteToString(result, &value->windowName);
    // OH_WINDOW_window_ExtensionWindowAttribute windowAttribute
    result->append(", ");
    result->append(".windowAttribute=");
    WriteToString(result, value->windowAttribute);
    // OH_WINDOW_Rect windowRect
    result->append(", ");
    result->append(".windowRect=");
    WriteToString(result, &value->windowRect);
    // OH_WINDOW_SubWindowOptions subWindowOptions
    result->append(", ");
    result->append(".subWindowOptions=");
    WriteToString(result, &value->subWindowOptions);
    // OH_WINDOW_SystemWindowOptions systemWindowOptions
    result->append(", ");
    result->append(".systemWindowOptions=");
    WriteToString(result, &value->systemWindowOptions);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_ExtensionWindowConfig* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_ExtensionWindowConfig& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_WindowStage& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_WindowStage value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_WindowStage* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WindowStage& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowStageEventType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowStageEventType value) {
    result->append("OH_WINDOW_window_WindowStageEventType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowStageEventType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowStageEventType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_Number& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_Number* value);

inline void WriteToString(std::string* result, const Array_Number* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_Number, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const OH_Number*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_Number* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_Number& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_Array_Number& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const Array_Number* value);

inline void WriteToString(std::string* result, const Array_Array_Number* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<Array_Number, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const Array_Number*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_Array_Number* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_Array_Number& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Array_Rect& value)
{
    return INTEROP_RUNTIME_OBJECT;
}

template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Rect* value);

inline void WriteToString(std::string* result, const Array_Rect* value) {
    int32_t count = value->length;
    result->append("{.array=allocArray<OH_WINDOW_Rect, " + std::to_string(count) + ">({{");
    for (int i = 0; i < count; i++) {
        if (i > 0) result->append(", ");
        WriteToString(result, (const OH_WINDOW_Rect*)&value->array[i]);
    }
    result->append("}})");
    result->append(", .length=");
    result->append(std::to_string(value->length));
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Array_Rect* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Array_Rect& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_window_WindowEventType& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_window_WindowEventType value) {
    result->append("OH_WINDOW_window_WindowEventType(");
    WriteToString(result, (OH_Int32) value);
    result->append(")");
}
template <>
inline void WriteToString(std::string* result, const Opt_window_WindowEventType* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_window_WindowEventType& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_AvoidAreaOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_AvoidAreaOptions* value) {
    result->append("{");
    // OH_WINDOW_window_AvoidAreaType type
    result->append(".type=");
    WriteToString(result, value->type);
    // OH_WINDOW_AvoidArea area
    result->append(", ");
    result->append(".area=");
    WriteToString(result, &value->area);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_AvoidAreaOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_AvoidAreaOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_RectChangeOptions& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_RectChangeOptions* value) {
    result->append("{");
    // OH_WINDOW_Rect rect
    result->append(".rect=");
    WriteToString(result, &value->rect);
    // OH_WINDOW_window_RectChangeReason reason
    result->append(", ");
    result->append(".reason=");
    WriteToString(result, value->reason);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_RectChangeOptions* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_RectChangeOptions& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_WindowInfo& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_WindowInfo* value) {
    result->append("{");
    // OH_WINDOW_Rect rect
    result->append(".rect=");
    WriteToString(result, &value->rect);
    // OH_String bundleName
    result->append(", ");
    result->append(".bundleName=");
    WriteToString(result, &value->bundleName);
    // OH_String abilityName
    result->append(", ");
    result->append(".abilityName=");
    WriteToString(result, &value->abilityName);
    // OH_Number windowId
    result->append(", ");
    result->append(".windowId=");
    WriteToString(result, &value->windowId);
    // OH_WINDOW_window_WindowStatusType windowStatusType
    result->append(", ");
    result->append(".windowStatusType=");
    WriteToString(result, value->windowStatusType);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_WindowInfo* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_WindowInfo& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_Size& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Size* value) {
    result->append("{");
    // OH_Number width
    result->append(".width=");
    WriteToString(result, &value->width);
    // OH_Number height
    result->append(", ");
    result->append(".height=");
    WriteToString(result, &value->height);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Size* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Size& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SystemBarTintState& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemBarTintState* value) {
    result->append("{");
    // OH_Number displayId
    result->append(".displayId=");
    WriteToString(result, &value->displayId);
    // Array_SystemBarRegionTint regionTint
    result->append(", ");
    result->append(".regionTint=");
    WriteToString(result, &value->regionTint);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SystemBarTintState* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SystemBarTintState& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SystemBarRegionTint& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemBarRegionTint* value) {
    result->append("{");
    // OH_WINDOW_window_WindowType type
    result->append(".type=");
    WriteToString(result, value->type);
    // OH_Boolean isEnable
    result->append(", ");
    result->append(".isEnable=");
    WriteToString(result, &value->isEnable);
    // OH_WINDOW_Rect region
    result->append(", ");
    result->append(".region=");
    WriteToString(result, &value->region);
    // OH_String backgroundColor
    result->append(", ");
    result->append(".backgroundColor=");
    WriteToString(result, &value->backgroundColor);
    // OH_String contentColor
    result->append(", ");
    result->append(".contentColor=");
    WriteToString(result, &value->contentColor);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SystemBarRegionTint* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SystemBarRegionTint& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_SystemBarStyle& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_SystemBarStyle* value) {
    result->append("{");
    // OH_String statusBarContentColor
    result->append(".statusBarContentColor=");
    WriteToString(result, &value->statusBarContentColor);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_SystemBarStyle* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_SystemBarStyle& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_BusinessError& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_BusinessError* value) {
    result->append("{");
    // OH_Number code
    result->append(".code=");
    WriteToString(result, &value->code);
    // OH_CustomObject data
    result->append(", ");
    result->append(".data=");
    WriteToString(result, &value->data);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_BusinessError* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_BusinessError& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_AsyncCallback& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_AsyncCallback* value) {
    result->append("{");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_AsyncCallback* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_AsyncCallback& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_ErrorCallback& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_ErrorCallback* value) {
    result->append("{");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_ErrorCallback* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_ErrorCallback& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const OH_WINDOW_Callback& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_WINDOW_Callback* value) {
    result->append("{");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Callback* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_WINDOW_RuntimeType runtimeType(const Opt_Callback& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
class Serializer : public SerializerBase {
    public:
    Serializer(uint8_t* data, OH_UInt32 dataLength = 0, CallbackResourceHolder* resourceHolder = nullptr) : SerializerBase(data, dataLength, resourceHolder) {
    }
    void writeRect(OH_WINDOW_Rect value)
    {
        Serializer& valueSerializer = *this;
        const auto value_left = value.left;
        valueSerializer.writeNumber(value_left);
        const auto value_top = value.top;
        valueSerializer.writeNumber(value_top);
        const auto value_width = value.width;
        valueSerializer.writeNumber(value_width);
        const auto value_height = value.height;
        valueSerializer.writeNumber(value_height);
    }
    void writeBaseContext(OH_WINDOW_BaseContext value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeWindow(OH_WINDOW_Window value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeWindowProperties(OH_WINDOW_WindowProperties value)
    {
        Serializer& valueSerializer = *this;
        const auto value_windowRect = value.windowRect;
        valueSerializer.writeRect(value_windowRect);
        const auto value_drawableRect = value.drawableRect;
        valueSerializer.writeRect(value_drawableRect);
        const auto value_type = value.type;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowType>(value_type));
        const auto value_isFullScreen = value.isFullScreen;
        valueSerializer.writeBoolean(value_isFullScreen);
        const auto value_isLayoutFullScreen = value.isLayoutFullScreen;
        valueSerializer.writeBoolean(value_isLayoutFullScreen);
        const auto value_focusable = value.focusable;
        valueSerializer.writeBoolean(value_focusable);
        const auto value_touchable = value.touchable;
        valueSerializer.writeBoolean(value_touchable);
        const auto value_brightness = value.brightness;
        valueSerializer.writeNumber(value_brightness);
        const auto value_dimBehindValue = value.dimBehindValue;
        valueSerializer.writeNumber(value_dimBehindValue);
        const auto value_isKeepScreenOn = value.isKeepScreenOn;
        valueSerializer.writeBoolean(value_isKeepScreenOn);
        const auto value_isPrivacyMode = value.isPrivacyMode;
        valueSerializer.writeBoolean(value_isPrivacyMode);
        const auto value_isRoundCorner = value.isRoundCorner;
        valueSerializer.writeBoolean(value_isRoundCorner);
        const auto value_isTransparent = value.isTransparent;
        valueSerializer.writeBoolean(value_isTransparent);
        const auto value_id = value.id;
        valueSerializer.writeNumber(value_id);
        const auto value_displayId = value.displayId;
        OH_Int32 value_displayId_type = INTEROP_RUNTIME_UNDEFINED;
        value_displayId_type = runtimeType(value_displayId);
        valueSerializer.writeInt8(value_displayId_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_displayId_type)) {
            const auto value_displayId_value = value_displayId.value;
            valueSerializer.writeNumber(value_displayId_value);
        }
    }
    void writeWindowLimits(OH_WINDOW_WindowLimits value)
    {
        Serializer& valueSerializer = *this;
        const auto value_maxWidth = value.maxWidth;
        OH_Int32 value_maxWidth_type = INTEROP_RUNTIME_UNDEFINED;
        value_maxWidth_type = runtimeType(value_maxWidth);
        valueSerializer.writeInt8(value_maxWidth_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_maxWidth_type)) {
            const auto value_maxWidth_value = value_maxWidth.value;
            valueSerializer.writeNumber(value_maxWidth_value);
        }
        const auto value_maxHeight = value.maxHeight;
        OH_Int32 value_maxHeight_type = INTEROP_RUNTIME_UNDEFINED;
        value_maxHeight_type = runtimeType(value_maxHeight);
        valueSerializer.writeInt8(value_maxHeight_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_maxHeight_type)) {
            const auto value_maxHeight_value = value_maxHeight.value;
            valueSerializer.writeNumber(value_maxHeight_value);
        }
        const auto value_minWidth = value.minWidth;
        OH_Int32 value_minWidth_type = INTEROP_RUNTIME_UNDEFINED;
        value_minWidth_type = runtimeType(value_minWidth);
        valueSerializer.writeInt8(value_minWidth_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_minWidth_type)) {
            const auto value_minWidth_value = value_minWidth.value;
            valueSerializer.writeNumber(value_minWidth_value);
        }
        const auto value_minHeight = value.minHeight;
        OH_Int32 value_minHeight_type = INTEROP_RUNTIME_UNDEFINED;
        value_minHeight_type = runtimeType(value_minHeight);
        valueSerializer.writeInt8(value_minHeight_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_minHeight_type)) {
            const auto value_minHeight_value = value_minHeight.value;
            valueSerializer.writeNumber(value_minHeight_value);
        }
    }
    void writeAvoidArea(OH_WINDOW_AvoidArea value)
    {
        Serializer& valueSerializer = *this;
        const auto value_visible = value.visible;
        valueSerializer.writeBoolean(value_visible);
        const auto value_leftRect = value.leftRect;
        valueSerializer.writeRect(value_leftRect);
        const auto value_topRect = value.topRect;
        valueSerializer.writeRect(value_topRect);
        const auto value_rightRect = value.rightRect;
        valueSerializer.writeRect(value_rightRect);
        const auto value_bottomRect = value.bottomRect;
        valueSerializer.writeRect(value_bottomRect);
    }
    void writeConfiguration(OH_WINDOW_Configuration value)
    {
        Serializer& valueSerializer = *this;
        const auto value_name = value.name;
        valueSerializer.writeString(value_name);
        const auto value_windowType = value.windowType;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowType>(value_windowType));
        const auto value_ctx = value.ctx;
        OH_Int32 value_ctx_type = INTEROP_RUNTIME_UNDEFINED;
        value_ctx_type = runtimeType(value_ctx);
        valueSerializer.writeInt8(value_ctx_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_ctx_type)) {
            const auto value_ctx_value = value_ctx.value;
            valueSerializer.writeBaseContext(value_ctx_value);
        }
        const auto value_displayId = value.displayId;
        OH_Int32 value_displayId_type = INTEROP_RUNTIME_UNDEFINED;
        value_displayId_type = runtimeType(value_displayId);
        valueSerializer.writeInt8(value_displayId_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_displayId_type)) {
            const auto value_displayId_value = value_displayId.value;
            valueSerializer.writeNumber(value_displayId_value);
        }
        const auto value_parentId = value.parentId;
        OH_Int32 value_parentId_type = INTEROP_RUNTIME_UNDEFINED;
        value_parentId_type = runtimeType(value_parentId);
        valueSerializer.writeInt8(value_parentId_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_parentId_type)) {
            const auto value_parentId_value = value_parentId.value;
            valueSerializer.writeNumber(value_parentId_value);
        }
        const auto value_decorEnabled = value.decorEnabled;
        OH_Int32 value_decorEnabled_type = INTEROP_RUNTIME_UNDEFINED;
        value_decorEnabled_type = runtimeType(value_decorEnabled);
        valueSerializer.writeInt8(value_decorEnabled_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_decorEnabled_type)) {
            const auto value_decorEnabled_value = value_decorEnabled.value;
            valueSerializer.writeBoolean(value_decorEnabled_value);
        }
        const auto value_title = value.title;
        OH_Int32 value_title_type = INTEROP_RUNTIME_UNDEFINED;
        value_title_type = runtimeType(value_title);
        valueSerializer.writeInt8(value_title_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_title_type)) {
            const auto value_title_value = value_title.value;
            valueSerializer.writeString(value_title_value);
        }
    }
    void writeSystemWindowOptions(OH_WINDOW_SystemWindowOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_windowType = value.windowType;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowType>(value_windowType));
    }
    void writeSubWindowOptions(OH_WINDOW_SubWindowOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_title = value.title;
        valueSerializer.writeString(value_title);
        const auto value_decorEnabled = value.decorEnabled;
        valueSerializer.writeBoolean(value_decorEnabled);
        const auto value_isModal = value.isModal;
        OH_Int32 value_isModal_type = INTEROP_RUNTIME_UNDEFINED;
        value_isModal_type = runtimeType(value_isModal);
        valueSerializer.writeInt8(value_isModal_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_isModal_type)) {
            const auto value_isModal_value = value_isModal.value;
            valueSerializer.writeBoolean(value_isModal_value);
        }
        const auto value_isTopmost = value.isTopmost;
        OH_Int32 value_isTopmost_type = INTEROP_RUNTIME_UNDEFINED;
        value_isTopmost_type = runtimeType(value_isTopmost);
        valueSerializer.writeInt8(value_isTopmost_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_isTopmost_type)) {
            const auto value_isTopmost_value = value_isTopmost.value;
            valueSerializer.writeBoolean(value_isTopmost_value);
        }
        const auto value_modalityType = value.modalityType;
        OH_Int32 value_modalityType_type = INTEROP_RUNTIME_UNDEFINED;
        value_modalityType_type = runtimeType(value_modalityType);
        valueSerializer.writeInt8(value_modalityType_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_modalityType_type)) {
            const auto value_modalityType_value = value_modalityType.value;
            valueSerializer.writeInt32(static_cast<OH_WINDOW_window_ModalityType>(value_modalityType_value));
        }
    }
    void writeTitleButtonRect(OH_WINDOW_TitleButtonRect value)
    {
        Serializer& valueSerializer = *this;
        const auto value_right = value.right;
        valueSerializer.writeNumber(value_right);
        const auto value_top = value.top;
        valueSerializer.writeNumber(value_top);
        const auto value_width = value.width;
        valueSerializer.writeNumber(value_width);
        const auto value_height = value.height;
        valueSerializer.writeNumber(value_height);
    }
    void writeTransitionController(OH_WINDOW_TransitionController value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeTranslateOptions(OH_WINDOW_TranslateOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_x = value.x;
        OH_Int32 value_x_type = INTEROP_RUNTIME_UNDEFINED;
        value_x_type = runtimeType(value_x);
        valueSerializer.writeInt8(value_x_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_x_type)) {
            const auto value_x_value = value_x.value;
            valueSerializer.writeNumber(value_x_value);
        }
        const auto value_y = value.y;
        OH_Int32 value_y_type = INTEROP_RUNTIME_UNDEFINED;
        value_y_type = runtimeType(value_y);
        valueSerializer.writeInt8(value_y_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_y_type)) {
            const auto value_y_value = value_y.value;
            valueSerializer.writeNumber(value_y_value);
        }
        const auto value_z = value.z;
        OH_Int32 value_z_type = INTEROP_RUNTIME_UNDEFINED;
        value_z_type = runtimeType(value_z);
        valueSerializer.writeInt8(value_z_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_z_type)) {
            const auto value_z_value = value_z.value;
            valueSerializer.writeNumber(value_z_value);
        }
    }
    void writeRotateOptions(OH_WINDOW_RotateOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_x = value.x;
        OH_Int32 value_x_type = INTEROP_RUNTIME_UNDEFINED;
        value_x_type = runtimeType(value_x);
        valueSerializer.writeInt8(value_x_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_x_type)) {
            const auto value_x_value = value_x.value;
            valueSerializer.writeNumber(value_x_value);
        }
        const auto value_y = value.y;
        OH_Int32 value_y_type = INTEROP_RUNTIME_UNDEFINED;
        value_y_type = runtimeType(value_y);
        valueSerializer.writeInt8(value_y_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_y_type)) {
            const auto value_y_value = value_y.value;
            valueSerializer.writeNumber(value_y_value);
        }
        const auto value_z = value.z;
        OH_Int32 value_z_type = INTEROP_RUNTIME_UNDEFINED;
        value_z_type = runtimeType(value_z);
        valueSerializer.writeInt8(value_z_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_z_type)) {
            const auto value_z_value = value_z.value;
            valueSerializer.writeNumber(value_z_value);
        }
        const auto value_pivotX = value.pivotX;
        OH_Int32 value_pivotX_type = INTEROP_RUNTIME_UNDEFINED;
        value_pivotX_type = runtimeType(value_pivotX);
        valueSerializer.writeInt8(value_pivotX_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_pivotX_type)) {
            const auto value_pivotX_value = value_pivotX.value;
            valueSerializer.writeNumber(value_pivotX_value);
        }
        const auto value_pivotY = value.pivotY;
        OH_Int32 value_pivotY_type = INTEROP_RUNTIME_UNDEFINED;
        value_pivotY_type = runtimeType(value_pivotY);
        valueSerializer.writeInt8(value_pivotY_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_pivotY_type)) {
            const auto value_pivotY_value = value_pivotY.value;
            valueSerializer.writeNumber(value_pivotY_value);
        }
    }
    void writeScaleOptions(OH_WINDOW_ScaleOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_x = value.x;
        OH_Int32 value_x_type = INTEROP_RUNTIME_UNDEFINED;
        value_x_type = runtimeType(value_x);
        valueSerializer.writeInt8(value_x_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_x_type)) {
            const auto value_x_value = value_x.value;
            valueSerializer.writeNumber(value_x_value);
        }
        const auto value_y = value.y;
        OH_Int32 value_y_type = INTEROP_RUNTIME_UNDEFINED;
        value_y_type = runtimeType(value_y);
        valueSerializer.writeInt8(value_y_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_y_type)) {
            const auto value_y_value = value_y.value;
            valueSerializer.writeNumber(value_y_value);
        }
        const auto value_pivotX = value.pivotX;
        OH_Int32 value_pivotX_type = INTEROP_RUNTIME_UNDEFINED;
        value_pivotX_type = runtimeType(value_pivotX);
        valueSerializer.writeInt8(value_pivotX_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_pivotX_type)) {
            const auto value_pivotX_value = value_pivotX.value;
            valueSerializer.writeNumber(value_pivotX_value);
        }
        const auto value_pivotY = value.pivotY;
        OH_Int32 value_pivotY_type = INTEROP_RUNTIME_UNDEFINED;
        value_pivotY_type = runtimeType(value_pivotY);
        valueSerializer.writeInt8(value_pivotY_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_pivotY_type)) {
            const auto value_pivotY_value = value_pivotY.value;
            valueSerializer.writeNumber(value_pivotY_value);
        }
    }
    void writeSystemBarProperties(OH_WINDOW_SystemBarProperties value)
    {
        Serializer& valueSerializer = *this;
        const auto value_statusBarColor = value.statusBarColor;
        OH_Int32 value_statusBarColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_statusBarColor_type = runtimeType(value_statusBarColor);
        valueSerializer.writeInt8(value_statusBarColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_statusBarColor_type)) {
            const auto value_statusBarColor_value = value_statusBarColor.value;
            valueSerializer.writeString(value_statusBarColor_value);
        }
        const auto value_isStatusBarLightIcon = value.isStatusBarLightIcon;
        OH_Int32 value_isStatusBarLightIcon_type = INTEROP_RUNTIME_UNDEFINED;
        value_isStatusBarLightIcon_type = runtimeType(value_isStatusBarLightIcon);
        valueSerializer.writeInt8(value_isStatusBarLightIcon_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_isStatusBarLightIcon_type)) {
            const auto value_isStatusBarLightIcon_value = value_isStatusBarLightIcon.value;
            valueSerializer.writeBoolean(value_isStatusBarLightIcon_value);
        }
        const auto value_statusBarContentColor = value.statusBarContentColor;
        OH_Int32 value_statusBarContentColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_statusBarContentColor_type = runtimeType(value_statusBarContentColor);
        valueSerializer.writeInt8(value_statusBarContentColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_statusBarContentColor_type)) {
            const auto value_statusBarContentColor_value = value_statusBarContentColor.value;
            valueSerializer.writeString(value_statusBarContentColor_value);
        }
        const auto value_navigationBarColor = value.navigationBarColor;
        OH_Int32 value_navigationBarColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_navigationBarColor_type = runtimeType(value_navigationBarColor);
        valueSerializer.writeInt8(value_navigationBarColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_navigationBarColor_type)) {
            const auto value_navigationBarColor_value = value_navigationBarColor.value;
            valueSerializer.writeString(value_navigationBarColor_value);
        }
        const auto value_isNavigationBarLightIcon = value.isNavigationBarLightIcon;
        OH_Int32 value_isNavigationBarLightIcon_type = INTEROP_RUNTIME_UNDEFINED;
        value_isNavigationBarLightIcon_type = runtimeType(value_isNavigationBarLightIcon);
        valueSerializer.writeInt8(value_isNavigationBarLightIcon_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_isNavigationBarLightIcon_type)) {
            const auto value_isNavigationBarLightIcon_value = value_isNavigationBarLightIcon.value;
            valueSerializer.writeBoolean(value_isNavigationBarLightIcon_value);
        }
        const auto value_navigationBarContentColor = value.navigationBarContentColor;
        OH_Int32 value_navigationBarContentColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_navigationBarContentColor_type = runtimeType(value_navigationBarContentColor);
        valueSerializer.writeInt8(value_navigationBarContentColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_navigationBarContentColor_type)) {
            const auto value_navigationBarContentColor_value = value_navigationBarContentColor.value;
            valueSerializer.writeString(value_navigationBarContentColor_value);
        }
        const auto value_enableStatusBarAnimation = value.enableStatusBarAnimation;
        OH_Int32 value_enableStatusBarAnimation_type = INTEROP_RUNTIME_UNDEFINED;
        value_enableStatusBarAnimation_type = runtimeType(value_enableStatusBarAnimation);
        valueSerializer.writeInt8(value_enableStatusBarAnimation_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_enableStatusBarAnimation_type)) {
            const auto value_enableStatusBarAnimation_value = value_enableStatusBarAnimation.value;
            valueSerializer.writeBoolean(value_enableStatusBarAnimation_value);
        }
        const auto value_enableNavigationBarAnimation = value.enableNavigationBarAnimation;
        OH_Int32 value_enableNavigationBarAnimation_type = INTEROP_RUNTIME_UNDEFINED;
        value_enableNavigationBarAnimation_type = runtimeType(value_enableNavigationBarAnimation);
        valueSerializer.writeInt8(value_enableNavigationBarAnimation_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_enableNavigationBarAnimation_type)) {
            const auto value_enableNavigationBarAnimation_value = value_enableNavigationBarAnimation.value;
            valueSerializer.writeBoolean(value_enableNavigationBarAnimation_value);
        }
    }
    void writeTransitionContext(OH_WINDOW_TransitionContext value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeExtensionWindowConfig(OH_WINDOW_ExtensionWindowConfig value)
    {
        Serializer& valueSerializer = *this;
        const auto value_windowName = value.windowName;
        valueSerializer.writeString(value_windowName);
        const auto value_windowAttribute = value.windowAttribute;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_ExtensionWindowAttribute>(value_windowAttribute));
        const auto value_windowRect = value.windowRect;
        valueSerializer.writeRect(value_windowRect);
        const auto value_subWindowOptions = value.subWindowOptions;
        OH_Int32 value_subWindowOptions_type = INTEROP_RUNTIME_UNDEFINED;
        value_subWindowOptions_type = runtimeType(value_subWindowOptions);
        valueSerializer.writeInt8(value_subWindowOptions_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_subWindowOptions_type)) {
            const auto value_subWindowOptions_value = value_subWindowOptions.value;
            valueSerializer.writeSubWindowOptions(value_subWindowOptions_value);
        }
        const auto value_systemWindowOptions = value.systemWindowOptions;
        OH_Int32 value_systemWindowOptions_type = INTEROP_RUNTIME_UNDEFINED;
        value_systemWindowOptions_type = runtimeType(value_systemWindowOptions);
        valueSerializer.writeInt8(value_systemWindowOptions_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_systemWindowOptions_type)) {
            const auto value_systemWindowOptions_value = value_systemWindowOptions.value;
            valueSerializer.writeSystemWindowOptions(value_systemWindowOptions_value);
        }
    }
    void writeWindowStage(OH_WINDOW_WindowStage value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeAvoidAreaOptions(OH_WINDOW_AvoidAreaOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_type = value.type;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_AvoidAreaType>(value_type));
        const auto value_area = value.area;
        valueSerializer.writeAvoidArea(value_area);
    }
    void writeRectChangeOptions(OH_WINDOW_RectChangeOptions value)
    {
        Serializer& valueSerializer = *this;
        const auto value_rect = value.rect;
        valueSerializer.writeRect(value_rect);
        const auto value_reason = value.reason;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_RectChangeReason>(value_reason));
    }
    void writeWindowInfo(OH_WINDOW_WindowInfo value)
    {
        Serializer& valueSerializer = *this;
        const auto value_rect = value.rect;
        valueSerializer.writeRect(value_rect);
        const auto value_bundleName = value.bundleName;
        valueSerializer.writeString(value_bundleName);
        const auto value_abilityName = value.abilityName;
        valueSerializer.writeString(value_abilityName);
        const auto value_windowId = value.windowId;
        valueSerializer.writeNumber(value_windowId);
        const auto value_windowStatusType = value.windowStatusType;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowStatusType>(value_windowStatusType));
    }
    void writeSize(OH_WINDOW_Size value)
    {
        Serializer& valueSerializer = *this;
        const auto value_width = value.width;
        valueSerializer.writeNumber(value_width);
        const auto value_height = value.height;
        valueSerializer.writeNumber(value_height);
    }
    void writeSystemBarTintState(OH_WINDOW_SystemBarTintState value)
    {
        Serializer& valueSerializer = *this;
        const auto value_displayId = value.displayId;
        valueSerializer.writeNumber(value_displayId);
        const auto value_regionTint = value.regionTint;
        valueSerializer.writeInt32(value_regionTint.length);
        for (int i = 0; i < value_regionTint.length; i++) {
            const OH_WINDOW_SystemBarRegionTint value_regionTint_element = value_regionTint.array[i];
            valueSerializer.writeSystemBarRegionTint(value_regionTint_element);
        }
    }
    void writeSystemBarRegionTint(OH_WINDOW_SystemBarRegionTint value)
    {
        Serializer& valueSerializer = *this;
        const auto value_type = value.type;
        valueSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowType>(value_type));
        const auto value_isEnable = value.isEnable;
        OH_Int32 value_isEnable_type = INTEROP_RUNTIME_UNDEFINED;
        value_isEnable_type = runtimeType(value_isEnable);
        valueSerializer.writeInt8(value_isEnable_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_isEnable_type)) {
            const auto value_isEnable_value = value_isEnable.value;
            valueSerializer.writeBoolean(value_isEnable_value);
        }
        const auto value_region = value.region;
        OH_Int32 value_region_type = INTEROP_RUNTIME_UNDEFINED;
        value_region_type = runtimeType(value_region);
        valueSerializer.writeInt8(value_region_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_region_type)) {
            const auto value_region_value = value_region.value;
            valueSerializer.writeRect(value_region_value);
        }
        const auto value_backgroundColor = value.backgroundColor;
        OH_Int32 value_backgroundColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_backgroundColor_type = runtimeType(value_backgroundColor);
        valueSerializer.writeInt8(value_backgroundColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_backgroundColor_type)) {
            const auto value_backgroundColor_value = value_backgroundColor.value;
            valueSerializer.writeString(value_backgroundColor_value);
        }
        const auto value_contentColor = value.contentColor;
        OH_Int32 value_contentColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_contentColor_type = runtimeType(value_contentColor);
        valueSerializer.writeInt8(value_contentColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_contentColor_type)) {
            const auto value_contentColor_value = value_contentColor.value;
            valueSerializer.writeString(value_contentColor_value);
        }
    }
    void writeSystemBarStyle(OH_WINDOW_SystemBarStyle value)
    {
        Serializer& valueSerializer = *this;
        const auto value_statusBarContentColor = value.statusBarContentColor;
        OH_Int32 value_statusBarContentColor_type = INTEROP_RUNTIME_UNDEFINED;
        value_statusBarContentColor_type = runtimeType(value_statusBarContentColor);
        valueSerializer.writeInt8(value_statusBarContentColor_type);
        if ((INTEROP_RUNTIME_UNDEFINED) != (value_statusBarContentColor_type)) {
            const auto value_statusBarContentColor_value = value_statusBarContentColor.value;
            valueSerializer.writeString(value_statusBarContentColor_value);
        }
    }
};

class Deserializer : public DeserializerBase {
    public:
    Deserializer(uint8_t* data, OH_Int32 length) : DeserializerBase(data, length) {
    }
    OH_WINDOW_Rect readRect()
    {
        OH_WINDOW_Rect value = {};
        Deserializer& valueDeserializer = *this;
        value.left = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.top = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.width = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.height = static_cast<OH_Number>(valueDeserializer.readNumber());
        return value;
    }
    OH_WINDOW_BaseContext readBaseContext()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_BaseContext>(ptr);
    }
    OH_WINDOW_Window readWindow()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_Window>(ptr);
    }
    OH_WINDOW_WindowProperties readWindowProperties()
    {
        OH_WINDOW_WindowProperties value = {};
        Deserializer& valueDeserializer = *this;
        value.windowRect = valueDeserializer.readRect();
        value.drawableRect = valueDeserializer.readRect();
        value.type = static_cast<OH_WINDOW_window_WindowType>(valueDeserializer.readInt32());
        value.isFullScreen = valueDeserializer.readBoolean();
        value.isLayoutFullScreen = valueDeserializer.readBoolean();
        value.focusable = valueDeserializer.readBoolean();
        value.touchable = valueDeserializer.readBoolean();
        value.brightness = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.dimBehindValue = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.isKeepScreenOn = valueDeserializer.readBoolean();
        value.isPrivacyMode = valueDeserializer.readBoolean();
        value.isRoundCorner = valueDeserializer.readBoolean();
        value.isTransparent = valueDeserializer.readBoolean();
        value.id = static_cast<OH_Number>(valueDeserializer.readNumber());
        const auto displayId_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number displayId_buf = {};
        displayId_buf.tag = displayId_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (displayId_buf_runtimeType))
        {
            displayId_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.displayId = displayId_buf;
        return value;
    }
    OH_WINDOW_WindowLimits readWindowLimits()
    {
        OH_WINDOW_WindowLimits value = {};
        Deserializer& valueDeserializer = *this;
        const auto maxWidth_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number maxWidth_buf = {};
        maxWidth_buf.tag = maxWidth_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (maxWidth_buf_runtimeType))
        {
            maxWidth_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.maxWidth = maxWidth_buf;
        const auto maxHeight_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number maxHeight_buf = {};
        maxHeight_buf.tag = maxHeight_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (maxHeight_buf_runtimeType))
        {
            maxHeight_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.maxHeight = maxHeight_buf;
        const auto minWidth_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number minWidth_buf = {};
        minWidth_buf.tag = minWidth_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (minWidth_buf_runtimeType))
        {
            minWidth_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.minWidth = minWidth_buf;
        const auto minHeight_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number minHeight_buf = {};
        minHeight_buf.tag = minHeight_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (minHeight_buf_runtimeType))
        {
            minHeight_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.minHeight = minHeight_buf;
        return value;
    }
    OH_WINDOW_AvoidArea readAvoidArea()
    {
        OH_WINDOW_AvoidArea value = {};
        Deserializer& valueDeserializer = *this;
        value.visible = valueDeserializer.readBoolean();
        value.leftRect = valueDeserializer.readRect();
        value.topRect = valueDeserializer.readRect();
        value.rightRect = valueDeserializer.readRect();
        value.bottomRect = valueDeserializer.readRect();
        return value;
    }
    OH_WINDOW_Configuration readConfiguration()
    {
        OH_WINDOW_Configuration value = {};
        Deserializer& valueDeserializer = *this;
        value.name = static_cast<OH_String>(valueDeserializer.readString());
        value.windowType = static_cast<OH_WINDOW_window_WindowType>(valueDeserializer.readInt32());
        const auto ctx_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_BaseContext ctx_buf = {};
        ctx_buf.tag = ctx_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (ctx_buf_runtimeType))
        {
            ctx_buf.value = static_cast<OH_WINDOW_BaseContext>(valueDeserializer.readBaseContext());
        }
        value.ctx = ctx_buf;
        const auto displayId_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number displayId_buf = {};
        displayId_buf.tag = displayId_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (displayId_buf_runtimeType))
        {
            displayId_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.displayId = displayId_buf;
        const auto parentId_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number parentId_buf = {};
        parentId_buf.tag = parentId_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (parentId_buf_runtimeType))
        {
            parentId_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.parentId = parentId_buf;
        const auto decorEnabled_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean decorEnabled_buf = {};
        decorEnabled_buf.tag = decorEnabled_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (decorEnabled_buf_runtimeType))
        {
            decorEnabled_buf.value = valueDeserializer.readBoolean();
        }
        value.decorEnabled = decorEnabled_buf;
        const auto title_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String title_buf = {};
        title_buf.tag = title_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (title_buf_runtimeType))
        {
            title_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.title = title_buf;
        return value;
    }
    OH_WINDOW_SystemWindowOptions readSystemWindowOptions()
    {
        OH_WINDOW_SystemWindowOptions value = {};
        Deserializer& valueDeserializer = *this;
        value.windowType = static_cast<OH_WINDOW_window_WindowType>(valueDeserializer.readInt32());
        return value;
    }
    OH_WINDOW_SubWindowOptions readSubWindowOptions()
    {
        OH_WINDOW_SubWindowOptions value = {};
        Deserializer& valueDeserializer = *this;
        value.title = static_cast<OH_String>(valueDeserializer.readString());
        value.decorEnabled = valueDeserializer.readBoolean();
        const auto isModal_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean isModal_buf = {};
        isModal_buf.tag = isModal_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isModal_buf_runtimeType))
        {
            isModal_buf.value = valueDeserializer.readBoolean();
        }
        value.isModal = isModal_buf;
        const auto isTopmost_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean isTopmost_buf = {};
        isTopmost_buf.tag = isTopmost_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isTopmost_buf_runtimeType))
        {
            isTopmost_buf.value = valueDeserializer.readBoolean();
        }
        value.isTopmost = isTopmost_buf;
        const auto modalityType_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_window_ModalityType modalityType_buf = {};
        modalityType_buf.tag = modalityType_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (modalityType_buf_runtimeType))
        {
            modalityType_buf.value = static_cast<OH_WINDOW_window_ModalityType>(valueDeserializer.readInt32());
        }
        value.modalityType = modalityType_buf;
        return value;
    }
    OH_WINDOW_TitleButtonRect readTitleButtonRect()
    {
        OH_WINDOW_TitleButtonRect value = {};
        Deserializer& valueDeserializer = *this;
        value.right = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.top = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.width = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.height = static_cast<OH_Number>(valueDeserializer.readNumber());
        return value;
    }
    OH_WINDOW_TransitionController readTransitionController()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_TransitionController>(ptr);
    }
    OH_WINDOW_TranslateOptions readTranslateOptions()
    {
        OH_WINDOW_TranslateOptions value = {};
        Deserializer& valueDeserializer = *this;
        const auto x_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number x_buf = {};
        x_buf.tag = x_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.x = x_buf;
        const auto y_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number y_buf = {};
        y_buf.tag = y_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.y = y_buf;
        const auto z_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number z_buf = {};
        z_buf.tag = z_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (z_buf_runtimeType))
        {
            z_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.z = z_buf;
        return value;
    }
    OH_WINDOW_RotateOptions readRotateOptions()
    {
        OH_WINDOW_RotateOptions value = {};
        Deserializer& valueDeserializer = *this;
        const auto x_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number x_buf = {};
        x_buf.tag = x_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.x = x_buf;
        const auto y_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number y_buf = {};
        y_buf.tag = y_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.y = y_buf;
        const auto z_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number z_buf = {};
        z_buf.tag = z_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (z_buf_runtimeType))
        {
            z_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.z = z_buf;
        const auto pivotX_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number pivotX_buf = {};
        pivotX_buf.tag = pivotX_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (pivotX_buf_runtimeType))
        {
            pivotX_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.pivotX = pivotX_buf;
        const auto pivotY_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number pivotY_buf = {};
        pivotY_buf.tag = pivotY_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (pivotY_buf_runtimeType))
        {
            pivotY_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.pivotY = pivotY_buf;
        return value;
    }
    OH_WINDOW_ScaleOptions readScaleOptions()
    {
        OH_WINDOW_ScaleOptions value = {};
        Deserializer& valueDeserializer = *this;
        const auto x_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number x_buf = {};
        x_buf.tag = x_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.x = x_buf;
        const auto y_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number y_buf = {};
        y_buf.tag = y_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.y = y_buf;
        const auto pivotX_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number pivotX_buf = {};
        pivotX_buf.tag = pivotX_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (pivotX_buf_runtimeType))
        {
            pivotX_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.pivotX = pivotX_buf;
        const auto pivotY_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Number pivotY_buf = {};
        pivotY_buf.tag = pivotY_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (pivotY_buf_runtimeType))
        {
            pivotY_buf.value = static_cast<OH_Number>(valueDeserializer.readNumber());
        }
        value.pivotY = pivotY_buf;
        return value;
    }
    OH_WINDOW_SystemBarProperties readSystemBarProperties()
    {
        OH_WINDOW_SystemBarProperties value = {};
        Deserializer& valueDeserializer = *this;
        const auto statusBarColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String statusBarColor_buf = {};
        statusBarColor_buf.tag = statusBarColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (statusBarColor_buf_runtimeType))
        {
            statusBarColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.statusBarColor = statusBarColor_buf;
        const auto isStatusBarLightIcon_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean isStatusBarLightIcon_buf = {};
        isStatusBarLightIcon_buf.tag = isStatusBarLightIcon_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isStatusBarLightIcon_buf_runtimeType))
        {
            isStatusBarLightIcon_buf.value = valueDeserializer.readBoolean();
        }
        value.isStatusBarLightIcon = isStatusBarLightIcon_buf;
        const auto statusBarContentColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String statusBarContentColor_buf = {};
        statusBarContentColor_buf.tag = statusBarContentColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (statusBarContentColor_buf_runtimeType))
        {
            statusBarContentColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.statusBarContentColor = statusBarContentColor_buf;
        const auto navigationBarColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String navigationBarColor_buf = {};
        navigationBarColor_buf.tag = navigationBarColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (navigationBarColor_buf_runtimeType))
        {
            navigationBarColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.navigationBarColor = navigationBarColor_buf;
        const auto isNavigationBarLightIcon_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean isNavigationBarLightIcon_buf = {};
        isNavigationBarLightIcon_buf.tag = isNavigationBarLightIcon_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isNavigationBarLightIcon_buf_runtimeType))
        {
            isNavigationBarLightIcon_buf.value = valueDeserializer.readBoolean();
        }
        value.isNavigationBarLightIcon = isNavigationBarLightIcon_buf;
        const auto navigationBarContentColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String navigationBarContentColor_buf = {};
        navigationBarContentColor_buf.tag = navigationBarContentColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (navigationBarContentColor_buf_runtimeType))
        {
            navigationBarContentColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.navigationBarContentColor = navigationBarContentColor_buf;
        const auto enableStatusBarAnimation_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean enableStatusBarAnimation_buf = {};
        enableStatusBarAnimation_buf.tag = enableStatusBarAnimation_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (enableStatusBarAnimation_buf_runtimeType))
        {
            enableStatusBarAnimation_buf.value = valueDeserializer.readBoolean();
        }
        value.enableStatusBarAnimation = enableStatusBarAnimation_buf;
        const auto enableNavigationBarAnimation_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean enableNavigationBarAnimation_buf = {};
        enableNavigationBarAnimation_buf.tag = enableNavigationBarAnimation_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (enableNavigationBarAnimation_buf_runtimeType))
        {
            enableNavigationBarAnimation_buf.value = valueDeserializer.readBoolean();
        }
        value.enableNavigationBarAnimation = enableNavigationBarAnimation_buf;
        return value;
    }
    OH_WINDOW_TransitionContext readTransitionContext()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_TransitionContext>(ptr);
    }
    OH_WINDOW_ExtensionWindowConfig readExtensionWindowConfig()
    {
        OH_WINDOW_ExtensionWindowConfig value = {};
        Deserializer& valueDeserializer = *this;
        value.windowName = static_cast<OH_String>(valueDeserializer.readString());
        value.windowAttribute = static_cast<OH_WINDOW_window_ExtensionWindowAttribute>(valueDeserializer.readInt32());
        value.windowRect = valueDeserializer.readRect();
        const auto subWindowOptions_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_SubWindowOptions subWindowOptions_buf = {};
        subWindowOptions_buf.tag = subWindowOptions_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (subWindowOptions_buf_runtimeType))
        {
            subWindowOptions_buf.value = valueDeserializer.readSubWindowOptions();
        }
        value.subWindowOptions = subWindowOptions_buf;
        const auto systemWindowOptions_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_SystemWindowOptions systemWindowOptions_buf = {};
        systemWindowOptions_buf.tag = systemWindowOptions_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (systemWindowOptions_buf_runtimeType))
        {
            systemWindowOptions_buf.value = valueDeserializer.readSystemWindowOptions();
        }
        value.systemWindowOptions = systemWindowOptions_buf;
        return value;
    }
    OH_WINDOW_WindowStage readWindowStage()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_WindowStage>(ptr);
    }
    OH_WINDOW_AvoidAreaOptions readAvoidAreaOptions()
    {
        OH_WINDOW_AvoidAreaOptions value = {};
        Deserializer& valueDeserializer = *this;
        value.type = static_cast<OH_WINDOW_window_AvoidAreaType>(valueDeserializer.readInt32());
        value.area = valueDeserializer.readAvoidArea();
        return value;
    }
    OH_WINDOW_RectChangeOptions readRectChangeOptions()
    {
        OH_WINDOW_RectChangeOptions value = {};
        Deserializer& valueDeserializer = *this;
        value.rect = valueDeserializer.readRect();
        value.reason = static_cast<OH_WINDOW_window_RectChangeReason>(valueDeserializer.readInt32());
        return value;
    }
    OH_WINDOW_WindowInfo readWindowInfo()
    {
        OH_WINDOW_WindowInfo value = {};
        Deserializer& valueDeserializer = *this;
        value.rect = valueDeserializer.readRect();
        value.bundleName = static_cast<OH_String>(valueDeserializer.readString());
        value.abilityName = static_cast<OH_String>(valueDeserializer.readString());
        value.windowId = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.windowStatusType = static_cast<OH_WINDOW_window_WindowStatusType>(valueDeserializer.readInt32());
        return value;
    }
    OH_WINDOW_Size readSize()
    {
        OH_WINDOW_Size value = {};
        Deserializer& valueDeserializer = *this;
        value.width = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.height = static_cast<OH_Number>(valueDeserializer.readNumber());
        return value;
    }
    OH_WINDOW_SystemBarTintState readSystemBarTintState()
    {
        OH_WINDOW_SystemBarTintState value = {};
        Deserializer& valueDeserializer = *this;
        value.displayId = static_cast<OH_Number>(valueDeserializer.readNumber());
        const OH_Int32 regionTint_buf_length = valueDeserializer.readInt32();
        Array_SystemBarRegionTint regionTint_buf = {};
        valueDeserializer.resizeArray<std::decay<decltype(regionTint_buf)>::type,
        std::decay<decltype(*regionTint_buf.array)>::type>(&regionTint_buf, regionTint_buf_length);
        for (int regionTint_buf_i = 0; regionTint_buf_i < regionTint_buf_length; regionTint_buf_i++) {
            regionTint_buf.array[regionTint_buf_i] = valueDeserializer.readSystemBarRegionTint();
        }
        value.regionTint = regionTint_buf;
        return value;
    }
    OH_WINDOW_SystemBarRegionTint readSystemBarRegionTint()
    {
        OH_WINDOW_SystemBarRegionTint value = {};
        Deserializer& valueDeserializer = *this;
        value.type = static_cast<OH_WINDOW_window_WindowType>(valueDeserializer.readInt32());
        const auto isEnable_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Boolean isEnable_buf = {};
        isEnable_buf.tag = isEnable_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isEnable_buf_runtimeType))
        {
            isEnable_buf.value = valueDeserializer.readBoolean();
        }
        value.isEnable = isEnable_buf;
        const auto region_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_Rect region_buf = {};
        region_buf.tag = region_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (region_buf_runtimeType))
        {
            region_buf.value = valueDeserializer.readRect();
        }
        value.region = region_buf;
        const auto backgroundColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String backgroundColor_buf = {};
        backgroundColor_buf.tag = backgroundColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (backgroundColor_buf_runtimeType))
        {
            backgroundColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.backgroundColor = backgroundColor_buf;
        const auto contentColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String contentColor_buf = {};
        contentColor_buf.tag = contentColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (contentColor_buf_runtimeType))
        {
            contentColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.contentColor = contentColor_buf;
        return value;
    }
    OH_WINDOW_SystemBarStyle readSystemBarStyle()
    {
        OH_WINDOW_SystemBarStyle value = {};
        Deserializer& valueDeserializer = *this;
        const auto statusBarContentColor_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(valueDeserializer.readInt8());
        Opt_String statusBarContentColor_buf = {};
        statusBarContentColor_buf.tag = statusBarContentColor_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (statusBarContentColor_buf_runtimeType))
        {
            statusBarContentColor_buf.value = static_cast<OH_String>(valueDeserializer.readString());
        }
        value.statusBarContentColor = statusBarContentColor_buf;
        return value;
    }
};
OH_WINDOW_BaseContextHandle BaseContext_constructImpl();
void BaseContext_destructImpl(OH_WINDOW_BaseContextHandle thiz);
OH_Boolean BaseContext_getStageModeImpl(OH_NativePointer thisPtr);
void BaseContext_setStageModeImpl(OH_NativePointer thisPtr, OH_Boolean value);
OH_WINDOW_TransitionContextHandle TransitionContext_constructImpl();
void TransitionContext_destructImpl(OH_WINDOW_TransitionContextHandle thiz);
void TransitionContext_completeTransitionImpl(OH_NativePointer thisPtr, OH_Boolean isCompleted);
OH_NativePointer TransitionContext_getToWindowImpl(OH_NativePointer thisPtr);
void TransitionContext_setToWindowImpl(OH_NativePointer thisPtr, OH_WINDOW_Window value);
OH_WINDOW_TransitionControllerHandle TransitionController_constructImpl();
void TransitionController_destructImpl(OH_WINDOW_TransitionControllerHandle thiz);
void TransitionController_animationForShownImpl(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context);
void TransitionController_animationForHiddenImpl(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context);
OH_WINDOW_WindowHandle Window_constructImpl();
void Window_destructImpl(OH_WINDOW_WindowHandle thiz);
void Window_hide0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_hide1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_hideWithAnimation0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_hideWithAnimation1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_show0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_show1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_showWindow0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_showWindow1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_showWithAnimation0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_showWithAnimation1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_destroy0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_destroy1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_destroyWindow0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_destroyWindow1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_moveTo0Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_moveTo1Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_);
void Window_moveWindowTo0Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_moveWindowTo1Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_);
void Window_moveWindowToAsyncImpl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_moveWindowToGlobalImpl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_resetSize0Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_resetSize1Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_);
void Window_resize0Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_resize1Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_);
void Window_resizeAsyncImpl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowType0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowType1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowMode0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowMode1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_AsyncCallback_Void* callback_);
void Window_getProperties0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_WindowProperties_Void* callback_);
OH_WINDOW_Rect Window_getGlobalRectImpl(OH_NativePointer thisPtr);
void Window_getProperties1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_WINDOW_WindowProperties Window_getWindowPropertiesImpl(OH_NativePointer thisPtr);
void Window_getAvoidArea0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_AsyncCallback_AvoidArea_Void* callback_);
void Window_getAvoidArea1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type);
void Window_setFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_AsyncCallback_Void* callback_);
void Window_setFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setLayoutFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_);
void Window_setLayoutFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowLayoutFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowLayoutFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setSystemBarEnable0Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_);
void Window_setSystemBarEnable1Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowSystemBarEnable0Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowSystemBarEnable1Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setSpecificSystemBarEnabledImpl(OH_NativePointer thisPtr, const OH_String* name, OH_Boolean enable, const Opt_Boolean* enableAnimation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setSystemBarProperties0Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_);
void Window_setSystemBarProperties1Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowSystemBarProperties0Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowSystemBarProperties1Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_WINDOW_SystemBarProperties Window_getWindowSystemBarPropertiesImpl(OH_NativePointer thisPtr);
void Window_setGestureBackEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_Boolean Window_isGestureBackEnabledImpl(OH_NativePointer thisPtr);
void Window_setPreferredOrientation0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setPreferredOrientation1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_AsyncCallback_Void* callback_);
OH_WINDOW_window_Orientation Window_getPreferredOrientationImpl(OH_NativePointer thisPtr);
void Window_loadContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
void Window_loadContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_loadContent2Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
void Window_loadContent3Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setUIContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
void Window_setUIContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_loadContentByName0Impl(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
void Window_loadContentByName1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_);
void Window_loadContentByName2Impl(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_isShowing0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
void Window_isShowing1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_Boolean Window_isWindowShowingImpl(OH_NativePointer thisPtr);
void Window_onWindowSizeChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_);
void Window_offWindowSizeChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_);
void Window_onSystemAvoidAreaChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidArea_Void* callback_);
void Window_offSystemAvoidAreaChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidArea_Void* callback_);
void Window_onAvoidAreaChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidAreaOptions_Void* callback_);
void Window_offAvoidAreaChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidAreaOptions_Void* callback_);
void Window_onKeyboardHeightChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Number_Void* callback_);
void Window_offKeyboardHeightChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Number_Void* callback_);
void Window_onTouchOutsideImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
void Window_offTouchOutsideImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void Window_onWindowVisibilityChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Boolean_Void* callback_);
void Window_offWindowVisibilityChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Boolean_Void* callback_);
void Window_onNoInteractionDetectedImpl(OH_NativePointer thisPtr, const OH_Number* timeout, const WINDOW_Callback_Void* callback_);
void Window_offNoInteractionDetectedImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void Window_onScreenshotImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
void Window_offScreenshotImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void Window_onDialogTargetTouchImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
void Window_offDialogTargetTouchImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void Window_onWindowEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_);
void Window_offWindowEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_);
void Window_onWindowStatusChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_);
void Window_offWindowStatusChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_);
void Window_onSubWindowCloseImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
void Window_offSubWindowCloseImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void Window_setDialogBackGestureEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_isSupportWideGamut0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_isSupportWideGamut1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
void Window_isWindowSupportWideGamut0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_isWindowSupportWideGamut1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
void Window_setColorSpace0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setColorSpace1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowColorSpace0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowColorSpace1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_);
void Window_getColorSpace0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_getColorSpace1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_ColorSpace_Void* callback_);
OH_WINDOW_window_ColorSpace Window_getWindowColorSpaceImpl(OH_NativePointer thisPtr);
void Window_setBackgroundColor0Impl(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setBackgroundColor1Impl(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowBackgroundColorImpl(OH_NativePointer thisPtr, const OH_String* color);
void Window_setBrightness0Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setBrightness1Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_);
void Window_setTopmostImpl(OH_NativePointer thisPtr, OH_Boolean isTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowTopmostImpl(OH_NativePointer thisPtr, OH_Boolean isWindowTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowBrightness0Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowBrightness1Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_);
void Window_setDimBehind0Impl(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_AsyncCallback_Void* callback_);
void Window_setDimBehind1Impl(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setFocusable0Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setFocusable1Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowFocusable0Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowFocusable1Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_);
void Window_requestFocusImpl(OH_NativePointer thisPtr, OH_Boolean isFocused, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setKeepScreenOn0Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setKeepScreenOn1Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowKeepScreenOn0Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowKeepScreenOn1Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWakeUpScreenImpl(OH_NativePointer thisPtr, OH_Boolean wakeUp);
void Window_setOutsideTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setOutsideTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setPrivacyMode0Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setPrivacyMode1Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowPrivacyMode0Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowPrivacyMode1Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_);
void Window_setSnapshotSkipImpl(OH_NativePointer thisPtr, OH_Boolean isSkip);
void Window_setTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWindowTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setHandwritingFlagImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setForbidSplitMove0Impl(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_AsyncCallback_Void* callback_);
void Window_setForbidSplitMove1Impl(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_opacityImpl(OH_NativePointer thisPtr, const OH_Number* opacity);
void Window_scaleImpl(OH_NativePointer thisPtr, const OH_WINDOW_ScaleOptions* scaleOptions);
void Window_rotateImpl(OH_NativePointer thisPtr, const OH_WINDOW_RotateOptions* rotateOptions);
void Window_translateImpl(OH_NativePointer thisPtr, const OH_WINDOW_TranslateOptions* translateOptions);
OH_NativePointer Window_getTransitionControllerImpl(OH_NativePointer thisPtr);
void Window_setBlurImpl(OH_NativePointer thisPtr, const OH_Number* radius);
void Window_setBackdropBlurImpl(OH_NativePointer thisPtr, const OH_Number* radius);
void Window_setBackdropBlurStyleImpl(OH_NativePointer thisPtr, OH_WINDOW_window_BlurStyle blurStyle);
void Window_setShadowImpl(OH_NativePointer thisPtr, const OH_Number* radius, const Opt_String* color, const Opt_Number* offsetX, const Opt_Number* offsetY);
void Window_setCornerRadiusImpl(OH_NativePointer thisPtr, const OH_Number* cornerRadius);
void Window_raiseToAppTop0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_raiseToAppTop1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setAspectRatio0Impl(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_AsyncCallback_Void* callback_);
void Window_setAspectRatio1Impl(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_resetAspectRatio0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_resetAspectRatio1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWaterMarkFlag0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setWaterMarkFlag1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_raiseAboveTarget0Impl(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_AsyncCallback_Void* callback_);
void Window_raiseAboveTarget1Impl(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setRaiseByClickEnabled0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setRaiseByClickEnabled1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_minimize0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
void Window_minimize1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_maximizeImpl(OH_NativePointer thisPtr, const Opt_window_MaximizePresentation* presentation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setResizeByDragEnabled0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
void Window_setResizeByDragEnabled1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_hideNonSystemFloatingWindows0Impl(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_AsyncCallback_Void* callback_);
void Window_hideNonSystemFloatingWindows1Impl(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_WINDOW_WindowLimits Window_getWindowLimitsImpl(OH_NativePointer thisPtr);
void Window_setWindowLimitsImpl(OH_NativePointer thisPtr, const OH_WINDOW_WindowLimits* windowLimits, const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setSingleFrameComposerEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_keepKeyboardOnFocusImpl(OH_NativePointer thisPtr, OH_Boolean keepKeyboardFlag);
void Window_recoverImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_restoreImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowDecorVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isVisible);
void Window_setSubWindowModal0Impl(OH_NativePointer thisPtr, OH_Boolean isModal, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setSubWindowModal1Impl(OH_NativePointer thisPtr, OH_Boolean isModal, OH_WINDOW_window_ModalityType modalityType, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setWindowDecorHeightImpl(OH_NativePointer thisPtr, const OH_Number* height);
OH_Number Window_getWindowDecorHeightImpl(OH_NativePointer thisPtr);
void Window_setTouchableAreasImpl(OH_NativePointer thisPtr, const Array_Rect* rects);
OH_WINDOW_TitleButtonRect Window_getTitleButtonRectImpl(OH_NativePointer thisPtr);
void Window_setTitleButtonVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible, OH_Boolean isSplitVisible);
void Window_setWindowTitleButtonVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible);
void Window_enableLandscapeMultiWindowImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_startMovingImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_enableDragImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_disableLandscapeMultiWindowImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_onWindowTitleButtonRectChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_TitleButtonRect_Void* callback_);
void Window_offWindowTitleButtonRectChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_TitleButtonRect_Void* callback_);
void Window_setWindowMaskImpl(OH_NativePointer thisPtr, const Array_Array_Number* windowMask, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_onWindowRectChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_RectChangeOptions_Void* callback_);
void Window_offWindowRectChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_RectChangeOptions_Void* callback_);
void Window_setWindowGrayScaleImpl(OH_NativePointer thisPtr, const OH_Number* grayScale, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr, OH_Boolean enabled);
OH_Boolean Window_getImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr);
OH_WINDOW_window_WindowStatusType Window_getWindowStatusImpl(OH_NativePointer thisPtr);
OH_Boolean Window_isFocusedImpl(OH_NativePointer thisPtr);
void Window_createSubWindowWithOptionsImpl(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void Window_setTitleAndDockHoverShownImpl(OH_NativePointer thisPtr, const Opt_Boolean* isTitleHoverShown, const Opt_Boolean* isDockHoverShown, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_WINDOW_WindowStageHandle WindowStage_constructImpl();
void WindowStage_destructImpl(OH_WINDOW_WindowStageHandle thiz);
void WindowStage_getMainWindow0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_getMainWindow1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Window_Void* callback_);
OH_NativePointer WindowStage_getMainWindowSyncImpl(OH_NativePointer thisPtr);
void WindowStage_createSubWindow0Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_createSubWindow1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Window_Void* callback_);
void WindowStage_createSubWindowWithOptionsImpl(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_getSubWindow0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_getSubWindow1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Array_Window_Void* callback_);
void WindowStage_loadContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
void WindowStage_loadContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_loadContent2Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
void WindowStage_loadContentByName0Impl(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
void WindowStage_loadContentByName1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_);
void WindowStage_loadContentByName2Impl(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void WindowStage_onWindowStageEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStageEventType_Void* callback_);
void WindowStage_offWindowStageEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStageEventType_Void* callback_);
void WindowStage_onWindowStageCloseImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
void WindowStage_offWindowStageCloseImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
void WindowStage_disableWindowDecorImpl(OH_NativePointer thisPtr);
void WindowStage_setShowOnLockScreenImpl(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen);
void WindowStage_setDefaultDensityEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled);
void GlobalScope_ohos_window_createWindow0Impl(const OH_WINDOW_Configuration* config, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_createWindow1Impl(const OH_WINDOW_Configuration* config, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_create0Impl(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_create1Impl(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_create2Impl(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_create3Impl(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_find0Impl(const OH_String* id, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_find1Impl(const OH_String* id, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
OH_NativePointer GlobalScope_ohos_window_findWindowImpl(const OH_String* name);
void GlobalScope_ohos_window_getTopWindow0Impl(const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_getTopWindow1Impl(const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_getTopWindow2Impl(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_getTopWindow3Impl(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_getLastWindow0Impl(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_);
void GlobalScope_ohos_window_getLastWindow1Impl(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_minimizeAll0Impl(const OH_Number* id, const WINDOW_AsyncCallback_Void* callback_);
void GlobalScope_ohos_window_minimizeAll1Impl(const OH_Number* id, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_toggleShownStateForAllAppWindows0Impl(const WINDOW_AsyncCallback_Void* callback_);
void GlobalScope_ohos_window_toggleShownStateForAllAppWindows1Impl(const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_setWindowLayoutMode0Impl(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_AsyncCallback_Void* callback_);
void GlobalScope_ohos_window_setWindowLayoutMode1Impl(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_setGestureNavigationEnabled0Impl(OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
void GlobalScope_ohos_window_setGestureNavigationEnabled1Impl(OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_shiftAppWindowFocusImpl(const OH_Number* sourceWindowId, const OH_Number* targetWindowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_getVisibleWindowInfoImpl(const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_getWindowsByCoordinateImpl(const OH_Number* displayId, const Opt_Number* windowNumber, const Opt_Number* x, const Opt_Number* y, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
void GlobalScope_ohos_window_onSystemBarTintChangeImpl(const WINDOW_Callback_SystemBarTintState_Void* callback_);
void GlobalScope_ohos_window_offSystemBarTintChangeImpl(const Opt_WINDOW_Callback_SystemBarTintState_Void* callback_);
void GlobalScope_ohos_window_onGestureNavigationEnabledChangeImpl(const WINDOW_Callback_Boolean_Void* callback_);
void GlobalScope_ohos_window_offGestureNavigationEnabledChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_);
void GlobalScope_ohos_window_onWaterMarkFlagChangeImpl(const WINDOW_Callback_Boolean_Void* callback_);
void GlobalScope_ohos_window_offWaterMarkFlagChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_);
const OH_WINDOW_BaseContextModifier* OH_WINDOW_BaseContextModifierImpl() {
    const static OH_WINDOW_BaseContextModifier instance = {
        &BaseContext_constructImpl,
        &BaseContext_destructImpl,
        &BaseContext_getStageModeImpl,
        &BaseContext_setStageModeImpl,
    };
    return &instance;
}
const OH_WINDOW_TransitionContextModifier* OH_WINDOW_TransitionContextModifierImpl() {
    const static OH_WINDOW_TransitionContextModifier instance = {
        &TransitionContext_constructImpl,
        &TransitionContext_destructImpl,
        &TransitionContext_completeTransitionImpl,
        &TransitionContext_getToWindowImpl,
        &TransitionContext_setToWindowImpl,
    };
    return &instance;
}
const OH_WINDOW_TransitionControllerModifier* OH_WINDOW_TransitionControllerModifierImpl() {
    const static OH_WINDOW_TransitionControllerModifier instance = {
        &TransitionController_constructImpl,
        &TransitionController_destructImpl,
        &TransitionController_animationForShownImpl,
        &TransitionController_animationForHiddenImpl,
    };
    return &instance;
}
const OH_WINDOW_WindowModifier* OH_WINDOW_WindowModifierImpl() {
    const static OH_WINDOW_WindowModifier instance = {
        &Window_constructImpl,
        &Window_destructImpl,
        &Window_hide0Impl,
        &Window_hide1Impl,
        &Window_hideWithAnimation0Impl,
        &Window_hideWithAnimation1Impl,
        &Window_show0Impl,
        &Window_show1Impl,
        &Window_showWindow0Impl,
        &Window_showWindow1Impl,
        &Window_showWithAnimation0Impl,
        &Window_showWithAnimation1Impl,
        &Window_destroy0Impl,
        &Window_destroy1Impl,
        &Window_destroyWindow0Impl,
        &Window_destroyWindow1Impl,
        &Window_moveTo0Impl,
        &Window_moveTo1Impl,
        &Window_moveWindowTo0Impl,
        &Window_moveWindowTo1Impl,
        &Window_moveWindowToAsyncImpl,
        &Window_moveWindowToGlobalImpl,
        &Window_resetSize0Impl,
        &Window_resetSize1Impl,
        &Window_resize0Impl,
        &Window_resize1Impl,
        &Window_resizeAsyncImpl,
        &Window_setWindowType0Impl,
        &Window_setWindowType1Impl,
        &Window_setWindowMode0Impl,
        &Window_setWindowMode1Impl,
        &Window_getProperties0Impl,
        &Window_getGlobalRectImpl,
        &Window_getProperties1Impl,
        &Window_getWindowPropertiesImpl,
        &Window_getAvoidArea0Impl,
        &Window_getAvoidArea1Impl,
        &Window_getWindowAvoidAreaImpl,
        &Window_setFullScreen0Impl,
        &Window_setFullScreen1Impl,
        &Window_setLayoutFullScreen0Impl,
        &Window_setLayoutFullScreen1Impl,
        &Window_setWindowLayoutFullScreen0Impl,
        &Window_setWindowLayoutFullScreen1Impl,
        &Window_setSystemBarEnable0Impl,
        &Window_setSystemBarEnable1Impl,
        &Window_setWindowSystemBarEnable0Impl,
        &Window_setWindowSystemBarEnable1Impl,
        &Window_setSpecificSystemBarEnabledImpl,
        &Window_setSystemBarProperties0Impl,
        &Window_setSystemBarProperties1Impl,
        &Window_setWindowSystemBarProperties0Impl,
        &Window_setWindowSystemBarProperties1Impl,
        &Window_getWindowSystemBarPropertiesImpl,
        &Window_setGestureBackEnabledImpl,
        &Window_isGestureBackEnabledImpl,
        &Window_setPreferredOrientation0Impl,
        &Window_setPreferredOrientation1Impl,
        &Window_getPreferredOrientationImpl,
        &Window_loadContent0Impl,
        &Window_loadContent1Impl,
        &Window_loadContent2Impl,
        &Window_loadContent3Impl,
        &Window_setUIContent0Impl,
        &Window_setUIContent1Impl,
        &Window_loadContentByName0Impl,
        &Window_loadContentByName1Impl,
        &Window_loadContentByName2Impl,
        &Window_isShowing0Impl,
        &Window_isShowing1Impl,
        &Window_isWindowShowingImpl,
        &Window_onWindowSizeChangeImpl,
        &Window_offWindowSizeChangeImpl,
        &Window_onSystemAvoidAreaChangeImpl,
        &Window_offSystemAvoidAreaChangeImpl,
        &Window_onAvoidAreaChangeImpl,
        &Window_offAvoidAreaChangeImpl,
        &Window_onKeyboardHeightChangeImpl,
        &Window_offKeyboardHeightChangeImpl,
        &Window_onTouchOutsideImpl,
        &Window_offTouchOutsideImpl,
        &Window_onWindowVisibilityChangeImpl,
        &Window_offWindowVisibilityChangeImpl,
        &Window_onNoInteractionDetectedImpl,
        &Window_offNoInteractionDetectedImpl,
        &Window_onScreenshotImpl,
        &Window_offScreenshotImpl,
        &Window_onDialogTargetTouchImpl,
        &Window_offDialogTargetTouchImpl,
        &Window_onWindowEventImpl,
        &Window_offWindowEventImpl,
        &Window_onWindowStatusChangeImpl,
        &Window_offWindowStatusChangeImpl,
        &Window_onSubWindowCloseImpl,
        &Window_offSubWindowCloseImpl,
        &Window_setDialogBackGestureEnabledImpl,
        &Window_isSupportWideGamut0Impl,
        &Window_isSupportWideGamut1Impl,
        &Window_isWindowSupportWideGamut0Impl,
        &Window_isWindowSupportWideGamut1Impl,
        &Window_setColorSpace0Impl,
        &Window_setColorSpace1Impl,
        &Window_setWindowColorSpace0Impl,
        &Window_setWindowColorSpace1Impl,
        &Window_getColorSpace0Impl,
        &Window_getColorSpace1Impl,
        &Window_getWindowColorSpaceImpl,
        &Window_setBackgroundColor0Impl,
        &Window_setBackgroundColor1Impl,
        &Window_setWindowBackgroundColorImpl,
        &Window_setBrightness0Impl,
        &Window_setBrightness1Impl,
        &Window_setTopmostImpl,
        &Window_setWindowTopmostImpl,
        &Window_setWindowBrightness0Impl,
        &Window_setWindowBrightness1Impl,
        &Window_setDimBehind0Impl,
        &Window_setDimBehind1Impl,
        &Window_setFocusable0Impl,
        &Window_setFocusable1Impl,
        &Window_setWindowFocusable0Impl,
        &Window_setWindowFocusable1Impl,
        &Window_requestFocusImpl,
        &Window_setKeepScreenOn0Impl,
        &Window_setKeepScreenOn1Impl,
        &Window_setWindowKeepScreenOn0Impl,
        &Window_setWindowKeepScreenOn1Impl,
        &Window_setWakeUpScreenImpl,
        &Window_setOutsideTouchable0Impl,
        &Window_setOutsideTouchable1Impl,
        &Window_setPrivacyMode0Impl,
        &Window_setPrivacyMode1Impl,
        &Window_setWindowPrivacyMode0Impl,
        &Window_setWindowPrivacyMode1Impl,
        &Window_setSnapshotSkipImpl,
        &Window_setTouchable0Impl,
        &Window_setTouchable1Impl,
        &Window_setWindowTouchable0Impl,
        &Window_setWindowTouchable1Impl,
        &Window_setHandwritingFlagImpl,
        &Window_setForbidSplitMove0Impl,
        &Window_setForbidSplitMove1Impl,
        &Window_opacityImpl,
        &Window_scaleImpl,
        &Window_rotateImpl,
        &Window_translateImpl,
        &Window_getTransitionControllerImpl,
        &Window_setBlurImpl,
        &Window_setBackdropBlurImpl,
        &Window_setBackdropBlurStyleImpl,
        &Window_setShadowImpl,
        &Window_setCornerRadiusImpl,
        &Window_raiseToAppTop0Impl,
        &Window_raiseToAppTop1Impl,
        &Window_setAspectRatio0Impl,
        &Window_setAspectRatio1Impl,
        &Window_resetAspectRatio0Impl,
        &Window_resetAspectRatio1Impl,
        &Window_setWaterMarkFlag0Impl,
        &Window_setWaterMarkFlag1Impl,
        &Window_raiseAboveTarget0Impl,
        &Window_raiseAboveTarget1Impl,
        &Window_setRaiseByClickEnabled0Impl,
        &Window_setRaiseByClickEnabled1Impl,
        &Window_minimize0Impl,
        &Window_minimize1Impl,
        &Window_maximizeImpl,
        &Window_setResizeByDragEnabled0Impl,
        &Window_setResizeByDragEnabled1Impl,
        &Window_hideNonSystemFloatingWindows0Impl,
        &Window_hideNonSystemFloatingWindows1Impl,
        &Window_getWindowLimitsImpl,
        &Window_setWindowLimitsImpl,
        &Window_setSingleFrameComposerEnabledImpl,
        &Window_keepKeyboardOnFocusImpl,
        &Window_recoverImpl,
        &Window_restoreImpl,
        &Window_setWindowDecorVisibleImpl,
        &Window_setSubWindowModal0Impl,
        &Window_setSubWindowModal1Impl,
        &Window_setWindowDecorHeightImpl,
        &Window_getWindowDecorHeightImpl,
        &Window_setTouchableAreasImpl,
        &Window_getTitleButtonRectImpl,
        &Window_setTitleButtonVisibleImpl,
        &Window_setWindowTitleButtonVisibleImpl,
        &Window_enableLandscapeMultiWindowImpl,
        &Window_startMovingImpl,
        &Window_enableDragImpl,
        &Window_disableLandscapeMultiWindowImpl,
        &Window_onWindowTitleButtonRectChangeImpl,
        &Window_offWindowTitleButtonRectChangeImpl,
        &Window_setWindowMaskImpl,
        &Window_onWindowRectChangeImpl,
        &Window_offWindowRectChangeImpl,
        &Window_setWindowGrayScaleImpl,
        &Window_setImmersiveModeEnabledStateImpl,
        &Window_getImmersiveModeEnabledStateImpl,
        &Window_getWindowStatusImpl,
        &Window_isFocusedImpl,
        &Window_createSubWindowWithOptionsImpl,
        &Window_setTitleAndDockHoverShownImpl,
    };
    return &instance;
}
const OH_WINDOW_WindowStageModifier* OH_WINDOW_WindowStageModifierImpl() {
    const static OH_WINDOW_WindowStageModifier instance = {
        &WindowStage_constructImpl,
        &WindowStage_destructImpl,
        &WindowStage_getMainWindow0Impl,
        &WindowStage_getMainWindow1Impl,
        &WindowStage_getMainWindowSyncImpl,
        &WindowStage_createSubWindow0Impl,
        &WindowStage_createSubWindow1Impl,
        &WindowStage_createSubWindowWithOptionsImpl,
        &WindowStage_getSubWindow0Impl,
        &WindowStage_getSubWindow1Impl,
        &WindowStage_loadContent0Impl,
        &WindowStage_loadContent1Impl,
        &WindowStage_loadContent2Impl,
        &WindowStage_loadContentByName0Impl,
        &WindowStage_loadContentByName1Impl,
        &WindowStage_loadContentByName2Impl,
        &WindowStage_onWindowStageEventImpl,
        &WindowStage_offWindowStageEventImpl,
        &WindowStage_onWindowStageCloseImpl,
        &WindowStage_offWindowStageCloseImpl,
        &WindowStage_disableWindowDecorImpl,
        &WindowStage_setShowOnLockScreenImpl,
        &WindowStage_setDefaultDensityEnabledImpl,
    };
    return &instance;
}
const OH_WINDOW_Modifier* OH_WINDOW_ModifierImpl() {
    const static OH_WINDOW_Modifier instance = {
        &GlobalScope_ohos_window_createWindow0Impl,
        &GlobalScope_ohos_window_createWindow1Impl,
        &GlobalScope_ohos_window_create0Impl,
        &GlobalScope_ohos_window_create1Impl,
        &GlobalScope_ohos_window_create2Impl,
        &GlobalScope_ohos_window_create3Impl,
        &GlobalScope_ohos_window_find0Impl,
        &GlobalScope_ohos_window_find1Impl,
        &GlobalScope_ohos_window_findWindowImpl,
        &GlobalScope_ohos_window_getTopWindow0Impl,
        &GlobalScope_ohos_window_getTopWindow1Impl,
        &GlobalScope_ohos_window_getTopWindow2Impl,
        &GlobalScope_ohos_window_getTopWindow3Impl,
        &GlobalScope_ohos_window_getLastWindow0Impl,
        &GlobalScope_ohos_window_getLastWindow1Impl,
        &GlobalScope_ohos_window_minimizeAll0Impl,
        &GlobalScope_ohos_window_minimizeAll1Impl,
        &GlobalScope_ohos_window_toggleShownStateForAllAppWindows0Impl,
        &GlobalScope_ohos_window_toggleShownStateForAllAppWindows1Impl,
        &GlobalScope_ohos_window_setWindowLayoutMode0Impl,
        &GlobalScope_ohos_window_setWindowLayoutMode1Impl,
        &GlobalScope_ohos_window_setGestureNavigationEnabled0Impl,
        &GlobalScope_ohos_window_setGestureNavigationEnabled1Impl,
        &GlobalScope_ohos_window_shiftAppWindowFocusImpl,
        &GlobalScope_ohos_window_getVisibleWindowInfoImpl,
        &GlobalScope_ohos_window_getWindowsByCoordinateImpl,
        &GlobalScope_ohos_window_onSystemBarTintChangeImpl,
        &GlobalScope_ohos_window_offSystemBarTintChangeImpl,
        &GlobalScope_ohos_window_onGestureNavigationEnabledChangeImpl,
        &GlobalScope_ohos_window_offGestureNavigationEnabledChangeImpl,
        &GlobalScope_ohos_window_onWaterMarkFlagChangeImpl,
        &GlobalScope_ohos_window_offWaterMarkFlagChangeImpl,
    };
    return &instance;
}
const OH_WINDOW_API* GetWINDOWAPIImpl(int version) {
    const static OH_WINDOW_API api = {
        1, // version
        &OH_WINDOW_BaseContextModifierImpl,
        &OH_WINDOW_TransitionContextModifierImpl,
        &OH_WINDOW_TransitionControllerModifierImpl,
        &OH_WINDOW_WindowModifierImpl,
        &OH_WINDOW_WindowStageModifierImpl,
        &OH_WINDOW_ModifierImpl,
    };
    if (version != api.version) return nullptr;
    return &api;
}

// Accessors

OH_NativePointer impl_BaseContext_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->BaseContext()->construct();
}
KOALA_INTEROP_0(BaseContext_ctor, OH_NativePointer)
OH_NativePointer impl_BaseContext_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->BaseContext()->destruct;
}
KOALA_INTEROP_0(BaseContext_getFinalizer, OH_NativePointer)
OH_Boolean impl_BaseContext_getStageMode(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->BaseContext()->getStageMode(thisPtr);
}
KOALA_INTEROP_1(BaseContext_getStageMode, OH_Boolean, OH_NativePointer)
void impl_BaseContext_setStageMode(OH_NativePointer thisPtr, OH_Boolean stageMode) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->BaseContext()->setStageMode(thisPtr, stageMode);
}
KOALA_INTEROP_V2(BaseContext_setStageMode, OH_NativePointer, OH_Boolean)
OH_NativePointer impl_TransitionContext_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionContext()->construct();
}
KOALA_INTEROP_0(TransitionContext_ctor, OH_NativePointer)
OH_NativePointer impl_TransitionContext_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionContext()->destruct;
}
KOALA_INTEROP_0(TransitionContext_getFinalizer, OH_NativePointer)
void impl_TransitionContext_completeTransition(OH_NativePointer thisPtr, OH_Boolean isCompleted) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionContext()->completeTransition(thisPtr, isCompleted);
}
KOALA_INTEROP_V2(TransitionContext_completeTransition, OH_NativePointer, OH_Boolean)
void impl_TransitionContext_setToWindow(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_Window toWindow_value = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionContext()->setToWindow(thisPtr,     toWindow_value);
}
KOALA_INTEROP_V3(TransitionContext_setToWindow, OH_NativePointer, uint8_t*, int32_t)
OH_NativePointer impl_TransitionController_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionController()->construct();
}
KOALA_INTEROP_0(TransitionController_ctor, OH_NativePointer)
OH_NativePointer impl_TransitionController_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionController()->destruct;
}
KOALA_INTEROP_0(TransitionController_getFinalizer, OH_NativePointer)
void impl_TransitionController_animationForShown(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_TransitionContext context_value = static_cast<OH_WINDOW_TransitionContext>(thisDeserializer.readTransitionContext());;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionController()->animationForShown(thisPtr,     context_value);
}
KOALA_INTEROP_V3(TransitionController_animationForShown, OH_NativePointer, uint8_t*, int32_t)
void impl_TransitionController_animationForHidden(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_TransitionContext context_value = static_cast<OH_WINDOW_TransitionContext>(thisDeserializer.readTransitionContext());;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->TransitionController()->animationForHidden(thisPtr,     context_value);
}
KOALA_INTEROP_V3(TransitionController_animationForHidden, OH_NativePointer, uint8_t*, int32_t)
OH_NativePointer impl_Window_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->construct();
}
KOALA_INTEROP_0(Window_ctor, OH_NativePointer)
OH_NativePointer impl_Window_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destruct;
}
KOALA_INTEROP_0(Window_getFinalizer, OH_NativePointer)
void impl_Window_hide0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hide0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_hide0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_hide1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hide1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_hide1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_hideWithAnimation0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hideWithAnimation0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_hideWithAnimation0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_hideWithAnimation1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hideWithAnimation1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_hideWithAnimation1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_show0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->show0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_show0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_show1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->show1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_show1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_showWindow0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->showWindow0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_showWindow0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_showWindow1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->showWindow1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_showWindow1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_showWithAnimation0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->showWithAnimation0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_showWithAnimation0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_showWithAnimation1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->showWithAnimation1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_showWithAnimation1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_destroy0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destroy0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_destroy0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_destroy1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destroy1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_destroy1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_destroyWindow0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destroyWindow0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_destroyWindow0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_destroyWindow1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destroyWindow1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_destroyWindow1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_moveTo0(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveTo0(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_moveTo0, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_moveTo1(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveTo1(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V5(Window_moveTo1, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_moveWindowTo0(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveWindowTo0(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_moveWindowTo0, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_moveWindowTo1(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveWindowTo1(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V5(Window_moveWindowTo1, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_moveWindowToAsync(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveWindowToAsync(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_moveWindowToAsync, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_moveWindowToGlobal(OH_NativePointer thisPtr, KInteropNumber x, KInteropNumber y, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->moveWindowToGlobal(thisPtr, (const OH_Number*) (&x), (const OH_Number*) (&y), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_moveWindowToGlobal, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resetSize0(OH_NativePointer thisPtr, KInteropNumber width, KInteropNumber height, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resetSize0(thisPtr, (const OH_Number*) (&width), (const OH_Number*) (&height), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_resetSize0, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resetSize1(OH_NativePointer thisPtr, KInteropNumber width, KInteropNumber height, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resetSize1(thisPtr, (const OH_Number*) (&width), (const OH_Number*) (&height), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V5(Window_resetSize1, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resize0(OH_NativePointer thisPtr, KInteropNumber width, KInteropNumber height, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resize0(thisPtr, (const OH_Number*) (&width), (const OH_Number*) (&height), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_resize0, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resize1(OH_NativePointer thisPtr, KInteropNumber width, KInteropNumber height, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resize1(thisPtr, (const OH_Number*) (&width), (const OH_Number*) (&height), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V5(Window_resize1, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resizeAsync(OH_NativePointer thisPtr, KInteropNumber width, KInteropNumber height, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resizeAsync(thisPtr, (const OH_Number*) (&width), (const OH_Number*) (&height), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_resizeAsync, OH_NativePointer, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setWindowType0(OH_NativePointer thisPtr, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowType0(thisPtr, static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowType0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowType1(OH_NativePointer thisPtr, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowType1(thisPtr, static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowType1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowMode0(OH_NativePointer thisPtr, OH_Int32 mode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowMode0(thisPtr, static_cast<OH_WINDOW_window_WindowMode>(mode), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowMode0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowMode1(OH_NativePointer thisPtr, OH_Int32 mode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowMode1(thisPtr, static_cast<OH_WINDOW_window_WindowMode>(mode), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowMode1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_getProperties0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_WindowProperties_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_WindowProperties_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_WindowProperties_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getProperties0(thisPtr, (const WINDOW_AsyncCallback_WindowProperties_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_getProperties0, OH_NativePointer, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getGlobalRect(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getGlobalRect(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getGlobalRect, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_getProperties1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getProperties1(thisPtr, (const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_getProperties1, OH_NativePointer, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getWindowProperties(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowProperties(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowProperties, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_getAvoidArea0(OH_NativePointer thisPtr, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_AvoidArea_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_AvoidArea_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_AvoidArea_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getAvoidArea0(thisPtr, static_cast<OH_WINDOW_window_AvoidAreaType>(type), (const WINDOW_AsyncCallback_AvoidArea_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_getAvoidArea0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_getAvoidArea1(OH_NativePointer thisPtr, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getAvoidArea1(thisPtr, static_cast<OH_WINDOW_window_AvoidAreaType>(type), (const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_getAvoidArea1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getWindowAvoidArea(OH_NativePointer thisPtr, OH_Int32 type) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowAvoidArea(thisPtr, static_cast<OH_WINDOW_window_AvoidAreaType>(type));
        return {};
}
KOALA_INTEROP_2(Window_getWindowAvoidArea, KInteropReturnBuffer, OH_NativePointer, OH_Int32)
void impl_Window_setFullScreen0(OH_NativePointer thisPtr, OH_Boolean isFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setFullScreen0(thisPtr, isFullScreen, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setFullScreen0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setFullScreen1(OH_NativePointer thisPtr, OH_Boolean isFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setFullScreen1(thisPtr, isFullScreen, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setFullScreen1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setLayoutFullScreen0(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setLayoutFullScreen0(thisPtr, isLayoutFullScreen, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setLayoutFullScreen0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setLayoutFullScreen1(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setLayoutFullScreen1(thisPtr, isLayoutFullScreen, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setLayoutFullScreen1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowLayoutFullScreen0(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowLayoutFullScreen0(thisPtr, isLayoutFullScreen, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowLayoutFullScreen0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowLayoutFullScreen1(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowLayoutFullScreen1(thisPtr, isLayoutFullScreen, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowLayoutFullScreen1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setSystemBarEnable0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 names_value_buf_length = thisDeserializer.readInt32();
        Array_String names_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(names_value_buf)>::type,
        std::decay<decltype(*names_value_buf.array)>::type>(&names_value_buf, names_value_buf_length);
        for (int names_value_buf_i = 0; names_value_buf_i < names_value_buf_length; names_value_buf_i++) {
            names_value_buf.array[names_value_buf_i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        Array_String names_value = names_value_buf;;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSystemBarEnable0(thisPtr, (const Array_String*)&names_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_setSystemBarEnable0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setSystemBarEnable1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 names_value_buf_length = thisDeserializer.readInt32();
        Array_String names_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(names_value_buf)>::type,
        std::decay<decltype(*names_value_buf.array)>::type>(&names_value_buf, names_value_buf_length);
        for (int names_value_buf_i = 0; names_value_buf_i < names_value_buf_length; names_value_buf_i++) {
            names_value_buf.array[names_value_buf_i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        Array_String names_value = names_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSystemBarEnable1(thisPtr, (const Array_String*)&names_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setSystemBarEnable1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowSystemBarEnable0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 names_value_buf_length = thisDeserializer.readInt32();
        Array_String names_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(names_value_buf)>::type,
        std::decay<decltype(*names_value_buf.array)>::type>(&names_value_buf, names_value_buf_length);
        for (int names_value_buf_i = 0; names_value_buf_i < names_value_buf_length; names_value_buf_i++) {
            names_value_buf.array[names_value_buf_i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        Array_String names_value = names_value_buf;;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowSystemBarEnable0(thisPtr, (const Array_String*)&names_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_setWindowSystemBarEnable0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowSystemBarEnable1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 names_value_buf_length = thisDeserializer.readInt32();
        Array_String names_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(names_value_buf)>::type,
        std::decay<decltype(*names_value_buf.array)>::type>(&names_value_buf, names_value_buf_length);
        for (int names_value_buf_i = 0; names_value_buf_i < names_value_buf_length; names_value_buf_i++) {
            names_value_buf.array[names_value_buf_i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        Array_String names_value = names_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowSystemBarEnable1(thisPtr, (const Array_String*)&names_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setWindowSystemBarEnable1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setSpecificSystemBarEnabled(OH_NativePointer thisPtr, const KStringPtr& name, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto enableAnimation_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Boolean enableAnimation_value_buf = {};
        enableAnimation_value_buf.tag = enableAnimation_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (enableAnimation_value_buf_runtimeType))
        {
            enableAnimation_value_buf.value = thisDeserializer.readBoolean();
        }
        Opt_Boolean enableAnimation_value = enableAnimation_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSpecificSystemBarEnabled(thisPtr, (const OH_String*) (&name), enable, (const Opt_Boolean*)&enableAnimation_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_setSpecificSystemBarEnabled, OH_NativePointer, KStringPtr, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setSystemBarProperties0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SystemBarProperties systemBarProperties_value = thisDeserializer.readSystemBarProperties();;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSystemBarProperties0(thisPtr, (const OH_WINDOW_SystemBarProperties*)&systemBarProperties_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_setSystemBarProperties0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setSystemBarProperties1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SystemBarProperties systemBarProperties_value = thisDeserializer.readSystemBarProperties();;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSystemBarProperties1(thisPtr, (const OH_WINDOW_SystemBarProperties*)&systemBarProperties_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setSystemBarProperties1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowSystemBarProperties0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SystemBarProperties systemBarProperties_value = thisDeserializer.readSystemBarProperties();;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowSystemBarProperties0(thisPtr, (const OH_WINDOW_SystemBarProperties*)&systemBarProperties_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_setWindowSystemBarProperties0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowSystemBarProperties1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SystemBarProperties systemBarProperties_value = thisDeserializer.readSystemBarProperties();;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowSystemBarProperties1(thisPtr, (const OH_WINDOW_SystemBarProperties*)&systemBarProperties_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setWindowSystemBarProperties1, OH_NativePointer, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getWindowSystemBarProperties(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowSystemBarProperties(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowSystemBarProperties, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_setGestureBackEnabled(OH_NativePointer thisPtr, OH_Boolean enabled, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setGestureBackEnabled(thisPtr, enabled, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setGestureBackEnabled, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
OH_Boolean impl_Window_isGestureBackEnabled(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isGestureBackEnabled(thisPtr);
}
KOALA_INTEROP_1(Window_isGestureBackEnabled, OH_Boolean, OH_NativePointer)
void impl_Window_setPreferredOrientation0(OH_NativePointer thisPtr, OH_Int32 orientation, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setPreferredOrientation0(thisPtr, static_cast<OH_WINDOW_window_Orientation>(orientation), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setPreferredOrientation0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setPreferredOrientation1(OH_NativePointer thisPtr, OH_Int32 orientation, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setPreferredOrientation1(thisPtr, static_cast<OH_WINDOW_window_Orientation>(orientation), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setPreferredOrientation1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getPreferredOrientation(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getPreferredOrientation(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getPreferredOrientation, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_loadContent0(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_CustomObject storage_value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContent0(thisPtr, (const OH_String*) (&path), (const OH_CustomObject*)&storage_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_loadContent0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContent1(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_CustomObject storage_value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContent1(thisPtr, (const OH_String*) (&path), (const OH_CustomObject*)&storage_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_loadContent1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContent2(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContent2(thisPtr, (const OH_String*) (&path), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_loadContent2, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContent3(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContent3(thisPtr, (const OH_String*) (&path), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_loadContent3, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_setUIContent0(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setUIContent0(thisPtr, (const OH_String*) (&path), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setUIContent0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_setUIContent1(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setUIContent1(thisPtr, (const OH_String*) (&path), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setUIContent1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContentByName0(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_CustomObject storage_value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContentByName0(thisPtr, (const OH_String*) (&name), (const OH_CustomObject*)&storage_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_loadContentByName0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContentByName1(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContentByName1(thisPtr, (const OH_String*) (&name), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_loadContentByName1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_loadContentByName2(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto storage_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_CustomObject storage_value_buf = {};
        storage_value_buf.tag = storage_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (storage_value_buf_runtimeType))
        {
            storage_value_buf.value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));
        }
        Opt_CustomObject storage_value = storage_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContentByName2(thisPtr, (const OH_String*) (&name), (const Opt_CustomObject*)&storage_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_loadContentByName2, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_isShowing0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isShowing0(thisPtr, (const WINDOW_AsyncCallback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_isShowing0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_isShowing1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Boolean_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Boolean_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isShowing1(thisPtr, (const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_isShowing1, OH_NativePointer, uint8_t*, int32_t)
OH_Boolean impl_Window_isWindowShowing(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isWindowShowing(thisPtr);
}
KOALA_INTEROP_1(Window_isWindowShowing, OH_Boolean, OH_NativePointer)
void impl_Window_onWindowSizeChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Size_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Size_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Size_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowSizeChange(thisPtr, (const WINDOW_Callback_Size_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowSizeChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowSizeChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Size_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Size_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Size_Void))))};
        }
        Opt_WINDOW_Callback_Size_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowSizeChange(thisPtr, (const Opt_WINDOW_Callback_Size_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowSizeChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onSystemAvoidAreaChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_AvoidArea_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_AvoidArea_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_AvoidArea_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onSystemAvoidAreaChange(thisPtr, (const WINDOW_Callback_AvoidArea_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onSystemAvoidAreaChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offSystemAvoidAreaChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_AvoidArea_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_AvoidArea_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_AvoidArea_Void))))};
        }
        Opt_WINDOW_Callback_AvoidArea_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offSystemAvoidAreaChange(thisPtr, (const Opt_WINDOW_Callback_AvoidArea_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offSystemAvoidAreaChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onAvoidAreaChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_AvoidAreaOptions_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_AvoidAreaOptions_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_AvoidAreaOptions_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onAvoidAreaChange(thisPtr, (const WINDOW_Callback_AvoidAreaOptions_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onAvoidAreaChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offAvoidAreaChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_AvoidAreaOptions_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_AvoidAreaOptions_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_AvoidAreaOptions_Void))))};
        }
        Opt_WINDOW_Callback_AvoidAreaOptions_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offAvoidAreaChange(thisPtr, (const Opt_WINDOW_Callback_AvoidAreaOptions_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offAvoidAreaChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onKeyboardHeightChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Number_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Number_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Number_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onKeyboardHeightChange(thisPtr, (const WINDOW_Callback_Number_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onKeyboardHeightChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offKeyboardHeightChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Number_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Number_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Number_Void))))};
        }
        Opt_WINDOW_Callback_Number_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offKeyboardHeightChange(thisPtr, (const Opt_WINDOW_Callback_Number_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offKeyboardHeightChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onTouchOutside(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onTouchOutside(thisPtr, (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onTouchOutside, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offTouchOutside(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offTouchOutside(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offTouchOutside, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onWindowVisibilityChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowVisibilityChange(thisPtr, (const WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowVisibilityChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowVisibilityChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Boolean_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};
        }
        Opt_WINDOW_Callback_Boolean_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowVisibilityChange(thisPtr, (const Opt_WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowVisibilityChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onNoInteractionDetected(OH_NativePointer thisPtr, KInteropNumber timeout, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onNoInteractionDetected(thisPtr, (const OH_Number*) (&timeout), (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_onNoInteractionDetected, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_offNoInteractionDetected(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offNoInteractionDetected(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offNoInteractionDetected, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onScreenshot(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onScreenshot(thisPtr, (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onScreenshot, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offScreenshot(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offScreenshot(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offScreenshot, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onDialogTargetTouch(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onDialogTargetTouch(thisPtr, (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onDialogTargetTouch, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offDialogTargetTouch(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offDialogTargetTouch(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offDialogTargetTouch, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onWindowEvent(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_WindowEventType_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowEventType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowEventType_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowEvent(thisPtr, (const WINDOW_Callback_WindowEventType_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowEvent, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowEvent(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_WindowEventType_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowEventType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowEventType_Void))))};
        }
        Opt_WINDOW_Callback_WindowEventType_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowEvent(thisPtr, (const Opt_WINDOW_Callback_WindowEventType_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowEvent, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onWindowStatusChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_WindowStatusType_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowStatusType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowStatusType_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowStatusChange(thisPtr, (const WINDOW_Callback_WindowStatusType_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowStatusChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowStatusChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_WindowStatusType_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowStatusType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowStatusType_Void))))};
        }
        Opt_WINDOW_Callback_WindowStatusType_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowStatusChange(thisPtr, (const Opt_WINDOW_Callback_WindowStatusType_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowStatusChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onSubWindowClose(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onSubWindowClose(thisPtr, (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onSubWindowClose, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offSubWindowClose(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offSubWindowClose(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offSubWindowClose, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setDialogBackGestureEnabled(OH_NativePointer thisPtr, OH_Boolean enabled, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setDialogBackGestureEnabled(thisPtr, enabled, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setDialogBackGestureEnabled, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_isSupportWideGamut0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Boolean_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Boolean_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isSupportWideGamut0(thisPtr, (const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_isSupportWideGamut0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_isSupportWideGamut1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isSupportWideGamut1(thisPtr, (const WINDOW_AsyncCallback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_isSupportWideGamut1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_isWindowSupportWideGamut0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Boolean_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Boolean_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isWindowSupportWideGamut0(thisPtr, (const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_isWindowSupportWideGamut0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_isWindowSupportWideGamut1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isWindowSupportWideGamut1(thisPtr, (const WINDOW_AsyncCallback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_isWindowSupportWideGamut1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setColorSpace0(OH_NativePointer thisPtr, OH_Int32 colorSpace, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setColorSpace0(thisPtr, static_cast<OH_WINDOW_window_ColorSpace>(colorSpace), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setColorSpace0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setColorSpace1(OH_NativePointer thisPtr, OH_Int32 colorSpace, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setColorSpace1(thisPtr, static_cast<OH_WINDOW_window_ColorSpace>(colorSpace), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setColorSpace1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowColorSpace0(OH_NativePointer thisPtr, OH_Int32 colorSpace, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowColorSpace0(thisPtr, static_cast<OH_WINDOW_window_ColorSpace>(colorSpace), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowColorSpace0, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowColorSpace1(OH_NativePointer thisPtr, OH_Int32 colorSpace, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowColorSpace1(thisPtr, static_cast<OH_WINDOW_window_ColorSpace>(colorSpace), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowColorSpace1, OH_NativePointer, OH_Int32, uint8_t*, int32_t)
void impl_Window_getColorSpace0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getColorSpace0(thisPtr, (const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_getColorSpace0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_getColorSpace1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_ColorSpace_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_ColorSpace_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_ColorSpace_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getColorSpace1(thisPtr, (const WINDOW_AsyncCallback_ColorSpace_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_getColorSpace1, OH_NativePointer, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getWindowColorSpace(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowColorSpace(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowColorSpace, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_setBackgroundColor0(OH_NativePointer thisPtr, const KStringPtr& color, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBackgroundColor0(thisPtr, (const OH_String*) (&color), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setBackgroundColor0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_setBackgroundColor1(OH_NativePointer thisPtr, const KStringPtr& color, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBackgroundColor1(thisPtr, (const OH_String*) (&color), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setBackgroundColor1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_setWindowBackgroundColor(OH_NativePointer thisPtr, const KStringPtr& color) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowBackgroundColor(thisPtr, (const OH_String*) (&color));
}
KOALA_INTEROP_V2(Window_setWindowBackgroundColor, OH_NativePointer, KStringPtr)
void impl_Window_setBrightness0(OH_NativePointer thisPtr, KInteropNumber brightness, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBrightness0(thisPtr, (const OH_Number*) (&brightness), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setBrightness0, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setBrightness1(OH_NativePointer thisPtr, KInteropNumber brightness, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBrightness1(thisPtr, (const OH_Number*) (&brightness), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setBrightness1, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setTopmost(OH_NativePointer thisPtr, OH_Boolean isTopmost, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTopmost(thisPtr, isTopmost, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setTopmost, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowTopmost(OH_NativePointer thisPtr, OH_Boolean isWindowTopmost, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowTopmost(thisPtr, isWindowTopmost, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowTopmost, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowBrightness0(OH_NativePointer thisPtr, KInteropNumber brightness, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowBrightness0(thisPtr, (const OH_Number*) (&brightness), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowBrightness0, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setWindowBrightness1(OH_NativePointer thisPtr, KInteropNumber brightness, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowBrightness1(thisPtr, (const OH_Number*) (&brightness), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowBrightness1, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setDimBehind0(OH_NativePointer thisPtr, KInteropNumber dimBehindValue, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setDimBehind0(thisPtr, (const OH_Number*) (&dimBehindValue), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setDimBehind0, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setDimBehind1(OH_NativePointer thisPtr, KInteropNumber dimBehindValue, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setDimBehind1(thisPtr, (const OH_Number*) (&dimBehindValue), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setDimBehind1, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setFocusable0(OH_NativePointer thisPtr, OH_Boolean isFocusable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setFocusable0(thisPtr, isFocusable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setFocusable0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setFocusable1(OH_NativePointer thisPtr, OH_Boolean isFocusable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setFocusable1(thisPtr, isFocusable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setFocusable1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowFocusable0(OH_NativePointer thisPtr, OH_Boolean isFocusable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowFocusable0(thisPtr, isFocusable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowFocusable0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowFocusable1(OH_NativePointer thisPtr, OH_Boolean isFocusable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowFocusable1(thisPtr, isFocusable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowFocusable1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_requestFocus(OH_NativePointer thisPtr, OH_Boolean isFocused, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->requestFocus(thisPtr, isFocused, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_requestFocus, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setKeepScreenOn0(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setKeepScreenOn0(thisPtr, isKeepScreenOn, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setKeepScreenOn0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setKeepScreenOn1(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setKeepScreenOn1(thisPtr, isKeepScreenOn, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setKeepScreenOn1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowKeepScreenOn0(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowKeepScreenOn0(thisPtr, isKeepScreenOn, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowKeepScreenOn0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowKeepScreenOn1(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowKeepScreenOn1(thisPtr, isKeepScreenOn, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowKeepScreenOn1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWakeUpScreen(OH_NativePointer thisPtr, OH_Boolean wakeUp) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWakeUpScreen(thisPtr, wakeUp);
}
KOALA_INTEROP_V2(Window_setWakeUpScreen, OH_NativePointer, OH_Boolean)
void impl_Window_setOutsideTouchable0(OH_NativePointer thisPtr, OH_Boolean touchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setOutsideTouchable0(thisPtr, touchable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setOutsideTouchable0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setOutsideTouchable1(OH_NativePointer thisPtr, OH_Boolean touchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setOutsideTouchable1(thisPtr, touchable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setOutsideTouchable1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setPrivacyMode0(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setPrivacyMode0(thisPtr, isPrivacyMode, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setPrivacyMode0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setPrivacyMode1(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setPrivacyMode1(thisPtr, isPrivacyMode, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setPrivacyMode1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowPrivacyMode0(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowPrivacyMode0(thisPtr, isPrivacyMode, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowPrivacyMode0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowPrivacyMode1(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowPrivacyMode1(thisPtr, isPrivacyMode, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowPrivacyMode1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setSnapshotSkip(OH_NativePointer thisPtr, OH_Boolean isSkip) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSnapshotSkip(thisPtr, isSkip);
}
KOALA_INTEROP_V2(Window_setSnapshotSkip, OH_NativePointer, OH_Boolean)
void impl_Window_setTouchable0(OH_NativePointer thisPtr, OH_Boolean isTouchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTouchable0(thisPtr, isTouchable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setTouchable0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setTouchable1(OH_NativePointer thisPtr, OH_Boolean isTouchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTouchable1(thisPtr, isTouchable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setTouchable1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowTouchable0(OH_NativePointer thisPtr, OH_Boolean isTouchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowTouchable0(thisPtr, isTouchable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowTouchable0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWindowTouchable1(OH_NativePointer thisPtr, OH_Boolean isTouchable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowTouchable1(thisPtr, isTouchable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWindowTouchable1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setHandwritingFlag(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setHandwritingFlag(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setHandwritingFlag, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setForbidSplitMove0(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setForbidSplitMove0(thisPtr, isForbidSplitMove, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setForbidSplitMove0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setForbidSplitMove1(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setForbidSplitMove1(thisPtr, isForbidSplitMove, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setForbidSplitMove1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_opacity(OH_NativePointer thisPtr, KInteropNumber opacity) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->opacity(thisPtr, (const OH_Number*) (&opacity));
}
KOALA_INTEROP_V2(Window_opacity, OH_NativePointer, KInteropNumber)
void impl_Window_scale(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_ScaleOptions scaleOptions_value = thisDeserializer.readScaleOptions();;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->scale(thisPtr, (const OH_WINDOW_ScaleOptions*)&scaleOptions_value);
}
KOALA_INTEROP_V3(Window_scale, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_rotate(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_RotateOptions rotateOptions_value = thisDeserializer.readRotateOptions();;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->rotate(thisPtr, (const OH_WINDOW_RotateOptions*)&rotateOptions_value);
}
KOALA_INTEROP_V3(Window_rotate, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_translate(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_TranslateOptions translateOptions_value = thisDeserializer.readTranslateOptions();;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->translate(thisPtr, (const OH_WINDOW_TranslateOptions*)&translateOptions_value);
}
KOALA_INTEROP_V3(Window_translate, OH_NativePointer, uint8_t*, int32_t)
OH_NativePointer impl_Window_getTransitionController(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getTransitionController(thisPtr);
}
KOALA_INTEROP_1(Window_getTransitionController, OH_NativePointer, OH_NativePointer)
void impl_Window_setBlur(OH_NativePointer thisPtr, KInteropNumber radius) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBlur(thisPtr, (const OH_Number*) (&radius));
}
KOALA_INTEROP_V2(Window_setBlur, OH_NativePointer, KInteropNumber)
void impl_Window_setBackdropBlur(OH_NativePointer thisPtr, KInteropNumber radius) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBackdropBlur(thisPtr, (const OH_Number*) (&radius));
}
KOALA_INTEROP_V2(Window_setBackdropBlur, OH_NativePointer, KInteropNumber)
void impl_Window_setBackdropBlurStyle(OH_NativePointer thisPtr, OH_Int32 blurStyle) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setBackdropBlurStyle(thisPtr, static_cast<OH_WINDOW_window_BlurStyle>(blurStyle));
}
KOALA_INTEROP_V2(Window_setBackdropBlurStyle, OH_NativePointer, OH_Int32)
void impl_Window_setShadow(OH_NativePointer thisPtr, KInteropNumber radius, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto color_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_String color_value_buf = {};
        color_value_buf.tag = color_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (color_value_buf_runtimeType))
        {
            color_value_buf.value = static_cast<OH_String>(thisDeserializer.readString());
        }
        Opt_String color_value = color_value_buf;;
        const auto offsetX_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Number offsetX_value_buf = {};
        offsetX_value_buf.tag = offsetX_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (offsetX_value_buf_runtimeType))
        {
            offsetX_value_buf.value = static_cast<OH_Number>(thisDeserializer.readNumber());
        }
        Opt_Number offsetX_value = offsetX_value_buf;;
        const auto offsetY_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Number offsetY_value_buf = {};
        offsetY_value_buf.tag = offsetY_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (offsetY_value_buf_runtimeType))
        {
            offsetY_value_buf.value = static_cast<OH_Number>(thisDeserializer.readNumber());
        }
        Opt_Number offsetY_value = offsetY_value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setShadow(thisPtr, (const OH_Number*) (&radius), (const Opt_String*)&color_value, (const Opt_Number*)&offsetX_value, (const Opt_Number*)&offsetY_value);
}
KOALA_INTEROP_V4(Window_setShadow, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setCornerRadius(OH_NativePointer thisPtr, KInteropNumber cornerRadius) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setCornerRadius(thisPtr, (const OH_Number*) (&cornerRadius));
}
KOALA_INTEROP_V2(Window_setCornerRadius, OH_NativePointer, KInteropNumber)
void impl_Window_raiseToAppTop0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->raiseToAppTop0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_raiseToAppTop0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_raiseToAppTop1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->raiseToAppTop1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_raiseToAppTop1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setAspectRatio0(OH_NativePointer thisPtr, KInteropNumber ratio, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setAspectRatio0(thisPtr, (const OH_Number*) (&ratio), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setAspectRatio0, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setAspectRatio1(OH_NativePointer thisPtr, KInteropNumber ratio, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setAspectRatio1(thisPtr, (const OH_Number*) (&ratio), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setAspectRatio1, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_resetAspectRatio0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resetAspectRatio0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_resetAspectRatio0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_resetAspectRatio1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->resetAspectRatio1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_resetAspectRatio1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWaterMarkFlag0(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWaterMarkFlag0(thisPtr, enable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setWaterMarkFlag0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setWaterMarkFlag1(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWaterMarkFlag1(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWaterMarkFlag1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_raiseAboveTarget0(OH_NativePointer thisPtr, KInteropNumber windowId, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->raiseAboveTarget0(thisPtr, (const OH_Number*) (&windowId), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_raiseAboveTarget0, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_raiseAboveTarget1(OH_NativePointer thisPtr, KInteropNumber windowId, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->raiseAboveTarget1(thisPtr, (const OH_Number*) (&windowId), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_raiseAboveTarget1, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setRaiseByClickEnabled0(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setRaiseByClickEnabled0(thisPtr, enable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setRaiseByClickEnabled0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setRaiseByClickEnabled1(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setRaiseByClickEnabled1(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setRaiseByClickEnabled1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_minimize0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->minimize0(thisPtr, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_minimize0, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_minimize1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->minimize1(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_minimize1, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_maximize(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto presentation_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_window_MaximizePresentation presentation_value_buf = {};
        presentation_value_buf.tag = presentation_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (presentation_value_buf_runtimeType))
        {
            presentation_value_buf.value = static_cast<OH_WINDOW_window_MaximizePresentation>(thisDeserializer.readInt32());
        }
        Opt_window_MaximizePresentation presentation_value = presentation_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->maximize(thisPtr, (const Opt_window_MaximizePresentation*)&presentation_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_maximize, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setResizeByDragEnabled0(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setResizeByDragEnabled0(thisPtr, enable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_setResizeByDragEnabled0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setResizeByDragEnabled1(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setResizeByDragEnabled1(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setResizeByDragEnabled1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_hideNonSystemFloatingWindows0(OH_NativePointer thisPtr, OH_Boolean shouldHide, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hideNonSystemFloatingWindows0(thisPtr, shouldHide, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(Window_hideNonSystemFloatingWindows0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_hideNonSystemFloatingWindows1(OH_NativePointer thisPtr, OH_Boolean shouldHide, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->hideNonSystemFloatingWindows1(thisPtr, shouldHide, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_hideNonSystemFloatingWindows1, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getWindowLimits(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowLimits(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowLimits, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_setWindowLimits(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_WindowLimits windowLimits_value = thisDeserializer.readWindowLimits();;
        WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowLimits(thisPtr, (const OH_WINDOW_WindowLimits*)&windowLimits_value, (const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setWindowLimits, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setSingleFrameComposerEnabled(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSingleFrameComposerEnabled(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setSingleFrameComposerEnabled, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_keepKeyboardOnFocus(OH_NativePointer thisPtr, OH_Boolean keepKeyboardFlag) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->keepKeyboardOnFocus(thisPtr, keepKeyboardFlag);
}
KOALA_INTEROP_V2(Window_keepKeyboardOnFocus, OH_NativePointer, OH_Boolean)
void impl_Window_recover(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->recover(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_recover, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_restore(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->restore(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_restore, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowDecorVisible(OH_NativePointer thisPtr, OH_Boolean isVisible) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowDecorVisible(thisPtr, isVisible);
}
KOALA_INTEROP_V2(Window_setWindowDecorVisible, OH_NativePointer, OH_Boolean)
void impl_Window_setSubWindowModal0(OH_NativePointer thisPtr, OH_Boolean isModal, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSubWindowModal0(thisPtr, isModal, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setSubWindowModal0, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_setSubWindowModal1(OH_NativePointer thisPtr, OH_Boolean isModal, OH_Int32 modalityType, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setSubWindowModal1(thisPtr, isModal, static_cast<OH_WINDOW_window_ModalityType>(modalityType), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V5(Window_setSubWindowModal1, OH_NativePointer, OH_Boolean, OH_Int32, uint8_t*, int32_t)
void impl_Window_setWindowDecorHeight(OH_NativePointer thisPtr, KInteropNumber height) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowDecorHeight(thisPtr, (const OH_Number*) (&height));
}
KOALA_INTEROP_V2(Window_setWindowDecorHeight, OH_NativePointer, KInteropNumber)
OH_Int32 impl_Window_getWindowDecorHeight(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowDecorHeight(thisPtr).i32;
}
KOALA_INTEROP_1(Window_getWindowDecorHeight, OH_Int32, OH_NativePointer)
void impl_Window_setTouchableAreas(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 rects_value_buf_length = thisDeserializer.readInt32();
        Array_Rect rects_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(rects_value_buf)>::type,
        std::decay<decltype(*rects_value_buf.array)>::type>(&rects_value_buf, rects_value_buf_length);
        for (int rects_value_buf_i = 0; rects_value_buf_i < rects_value_buf_length; rects_value_buf_i++) {
            rects_value_buf.array[rects_value_buf_i] = thisDeserializer.readRect();
        }
        Array_Rect rects_value = rects_value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTouchableAreas(thisPtr, (const Array_Rect*)&rects_value);
}
KOALA_INTEROP_V3(Window_setTouchableAreas, OH_NativePointer, uint8_t*, int32_t)
KInteropReturnBuffer impl_Window_getTitleButtonRect(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getTitleButtonRect(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getTitleButtonRect, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_setTitleButtonVisible(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible, OH_Boolean isSplitVisible) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTitleButtonVisible(thisPtr, isMaximizeVisible, isMinimizeVisible, isSplitVisible);
}
KOALA_INTEROP_V4(Window_setTitleButtonVisible, OH_NativePointer, OH_Boolean, OH_Boolean, OH_Boolean)
void impl_Window_setWindowTitleButtonVisible(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowTitleButtonVisible(thisPtr, isMaximizeVisible, isMinimizeVisible);
}
KOALA_INTEROP_V3(Window_setWindowTitleButtonVisible, OH_NativePointer, OH_Boolean, OH_Boolean)
void impl_Window_enableLandscapeMultiWindow(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->enableLandscapeMultiWindow(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_enableLandscapeMultiWindow, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_startMoving(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->startMoving(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_startMoving, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_enableDrag(OH_NativePointer thisPtr, OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->enableDrag(thisPtr, enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_enableDrag, OH_NativePointer, OH_Boolean, uint8_t*, int32_t)
void impl_Window_disableLandscapeMultiWindow(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->disableLandscapeMultiWindow(thisPtr, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_disableLandscapeMultiWindow, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onWindowTitleButtonRectChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_TitleButtonRect_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_TitleButtonRect_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_TitleButtonRect_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowTitleButtonRectChange(thisPtr, (const WINDOW_Callback_TitleButtonRect_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowTitleButtonRectChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowTitleButtonRectChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_TitleButtonRect_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_TitleButtonRect_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_TitleButtonRect_Void))))};
        }
        Opt_WINDOW_Callback_TitleButtonRect_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowTitleButtonRectChange(thisPtr, (const Opt_WINDOW_Callback_TitleButtonRect_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowTitleButtonRectChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowMask(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const OH_Int32 windowMask_value_buf_length = thisDeserializer.readInt32();
        Array_Array_Number windowMask_value_buf = {};
        thisDeserializer.resizeArray<std::decay<decltype(windowMask_value_buf)>::type,
        std::decay<decltype(*windowMask_value_buf.array)>::type>(&windowMask_value_buf, windowMask_value_buf_length);
        for (int windowMask_value_buf_i = 0; windowMask_value_buf_i < windowMask_value_buf_length; windowMask_value_buf_i++) {
            const OH_Int32 windowMask_value_buf_buf_length = thisDeserializer.readInt32();
            Array_Number windowMask_value_buf_buf = {};
            thisDeserializer.resizeArray<std::decay<decltype(windowMask_value_buf_buf)>::type,
        std::decay<decltype(*windowMask_value_buf_buf.array)>::type>(&windowMask_value_buf_buf, windowMask_value_buf_buf_length);
            for (int windowMask_value_buf_buf_i = 0; windowMask_value_buf_buf_i < windowMask_value_buf_buf_length; windowMask_value_buf_buf_i++) {
                windowMask_value_buf_buf.array[windowMask_value_buf_buf_i] = static_cast<OH_Number>(thisDeserializer.readNumber());
            }
            windowMask_value_buf.array[windowMask_value_buf_i] = windowMask_value_buf_buf;
        }
        Array_Array_Number windowMask_value = windowMask_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowMask(thisPtr, (const Array_Array_Number*)&windowMask_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setWindowMask, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_onWindowRectChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_RectChangeOptions_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_RectChangeOptions_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_RectChangeOptions_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->onWindowRectChange(thisPtr, (const WINDOW_Callback_RectChangeOptions_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_onWindowRectChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_offWindowRectChange(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_RectChangeOptions_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_RectChangeOptions_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_RectChangeOptions_Void))))};
        }
        Opt_WINDOW_Callback_RectChangeOptions_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->offWindowRectChange(thisPtr, (const Opt_WINDOW_Callback_RectChangeOptions_Void*)&callback__value);
}
KOALA_INTEROP_V3(Window_offWindowRectChange, OH_NativePointer, uint8_t*, int32_t)
void impl_Window_setWindowGrayScale(OH_NativePointer thisPtr, KInteropNumber grayScale, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowGrayScale(thisPtr, (const OH_Number*) (&grayScale), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_setWindowGrayScale, OH_NativePointer, KInteropNumber, uint8_t*, int32_t)
void impl_Window_setImmersiveModeEnabledState(OH_NativePointer thisPtr, OH_Boolean enabled) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setImmersiveModeEnabledState(thisPtr, enabled);
}
KOALA_INTEROP_V2(Window_setImmersiveModeEnabledState, OH_NativePointer, OH_Boolean)
OH_Boolean impl_Window_getImmersiveModeEnabledState(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getImmersiveModeEnabledState(thisPtr);
}
KOALA_INTEROP_1(Window_getImmersiveModeEnabledState, OH_Boolean, OH_NativePointer)
KInteropReturnBuffer impl_Window_getWindowStatus(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowStatus(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowStatus, KInteropReturnBuffer, OH_NativePointer)
OH_Boolean impl_Window_isFocused(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->isFocused(thisPtr);
}
KOALA_INTEROP_1(Window_isFocused, OH_Boolean, OH_NativePointer)
void impl_Window_createSubWindowWithOptions(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SubWindowOptions options_value = thisDeserializer.readSubWindowOptions();;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->createSubWindowWithOptions(thisPtr, (const OH_String*) (&name), (const OH_WINDOW_SubWindowOptions*)&options_value, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(Window_createSubWindowWithOptions, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_Window_setTitleAndDockHoverShown(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto isTitleHoverShown_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Boolean isTitleHoverShown_value_buf = {};
        isTitleHoverShown_value_buf.tag = isTitleHoverShown_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isTitleHoverShown_value_buf_runtimeType))
        {
            isTitleHoverShown_value_buf.value = thisDeserializer.readBoolean();
        }
        Opt_Boolean isTitleHoverShown_value = isTitleHoverShown_value_buf;;
        const auto isDockHoverShown_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Boolean isDockHoverShown_value_buf = {};
        isDockHoverShown_value_buf.tag = isDockHoverShown_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (isDockHoverShown_value_buf_runtimeType))
        {
            isDockHoverShown_value_buf.value = thisDeserializer.readBoolean();
        }
        Opt_Boolean isDockHoverShown_value = isDockHoverShown_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setTitleAndDockHoverShown(thisPtr, (const Opt_Boolean*)&isTitleHoverShown_value, (const Opt_Boolean*)&isDockHoverShown_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(Window_setTitleAndDockHoverShown, OH_NativePointer, uint8_t*, int32_t)
OH_NativePointer impl_WindowStage_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->construct();
}
KOALA_INTEROP_0(WindowStage_ctor, OH_NativePointer)
OH_NativePointer impl_WindowStage_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->destruct;
}
KOALA_INTEROP_0(WindowStage_getFinalizer, OH_NativePointer)
void impl_WindowStage_getMainWindow0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->getMainWindow0(thisPtr, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(WindowStage_getMainWindow0, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_getMainWindow1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->getMainWindow1(thisPtr, (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_getMainWindow1, OH_NativePointer, uint8_t*, int32_t)
OH_NativePointer impl_WindowStage_getMainWindowSync(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->getMainWindowSync(thisPtr);
}
KOALA_INTEROP_1(WindowStage_getMainWindowSync, OH_NativePointer, OH_NativePointer)
void impl_WindowStage_createSubWindow0(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->createSubWindow0(thisPtr, (const OH_String*) (&name), (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(WindowStage_createSubWindow0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_createSubWindow1(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->createSubWindow1(thisPtr, (const OH_String*) (&name), (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V4(WindowStage_createSubWindow1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_createSubWindowWithOptions(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_SubWindowOptions options_value = thisDeserializer.readSubWindowOptions();;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->createSubWindowWithOptions(thisPtr, (const OH_String*) (&name), (const OH_WINDOW_SubWindowOptions*)&options_value, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(WindowStage_createSubWindowWithOptions, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_getSubWindow0(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->getSubWindow0(thisPtr, (const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(WindowStage_getSubWindow0, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_getSubWindow1(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Array_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Array_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Array_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Array_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Array_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->getSubWindow1(thisPtr, (const WINDOW_AsyncCallback_Array_Window_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_getSubWindow1, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_loadContent0(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_CustomObject storage_value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContent0(thisPtr, (const OH_String*) (&path), (const OH_CustomObject*)&storage_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(WindowStage_loadContent0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_loadContent1(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto storage_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_CustomObject storage_value_buf = {};
        storage_value_buf.tag = storage_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (storage_value_buf_runtimeType))
        {
            storage_value_buf.value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));
        }
        Opt_CustomObject storage_value = storage_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContent1(thisPtr, (const OH_String*) (&path), (const Opt_CustomObject*)&storage_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(WindowStage_loadContent1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_loadContent2(OH_NativePointer thisPtr, const KStringPtr& path, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContent2(thisPtr, (const OH_String*) (&path), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(WindowStage_loadContent2, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_loadContentByName0(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_CustomObject storage_value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));;
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContentByName0(thisPtr, (const OH_String*) (&name), (const OH_CustomObject*)&storage_value, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(WindowStage_loadContentByName0, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_loadContentByName1(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContentByName1(thisPtr, (const OH_String*) (&name), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V4(WindowStage_loadContentByName1, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_loadContentByName2(OH_NativePointer thisPtr, const KStringPtr& name, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto storage_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_CustomObject storage_value_buf = {};
        storage_value_buf.tag = storage_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (storage_value_buf_runtimeType))
        {
            storage_value_buf.value = static_cast<OH_CustomObject>(thisDeserializer.readCustomObject("LocalStorage"));
        }
        Opt_CustomObject storage_value = storage_value_buf;;
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->loadContentByName2(thisPtr, (const OH_String*) (&name), (const Opt_CustomObject*)&storage_value, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(WindowStage_loadContentByName2, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_WindowStage_onWindowStageEvent(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_WindowStageEventType_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowStageEventType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowStageEventType_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->onWindowStageEvent(thisPtr, (const WINDOW_Callback_WindowStageEventType_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_onWindowStageEvent, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_offWindowStageEvent(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_WindowStageEventType_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_WindowStageEventType_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_WindowStageEventType_Void))))};
        }
        Opt_WINDOW_Callback_WindowStageEventType_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->offWindowStageEvent(thisPtr, (const Opt_WINDOW_Callback_WindowStageEventType_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_offWindowStageEvent, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_onWindowStageClose(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->onWindowStageClose(thisPtr, (const WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_onWindowStageClose, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_offWindowStageClose(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Void))))};
        }
        Opt_WINDOW_Callback_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->offWindowStageClose(thisPtr, (const Opt_WINDOW_Callback_Void*)&callback__value);
}
KOALA_INTEROP_V3(WindowStage_offWindowStageClose, OH_NativePointer, uint8_t*, int32_t)
void impl_WindowStage_disableWindowDecor(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->disableWindowDecor(thisPtr);
}
KOALA_INTEROP_V1(WindowStage_disableWindowDecor, OH_NativePointer)
void impl_WindowStage_setShowOnLockScreen(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->setShowOnLockScreen(thisPtr, showOnLockScreen);
}
KOALA_INTEROP_V2(WindowStage_setShowOnLockScreen, OH_NativePointer, OH_Boolean)
void impl_WindowStage_setDefaultDensityEnabled(OH_NativePointer thisPtr, OH_Boolean enabled) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WindowStage()->setDefaultDensityEnabled(thisPtr, enabled);
}
KOALA_INTEROP_V2(WindowStage_setDefaultDensityEnabled, OH_NativePointer, OH_Boolean)
void impl_GlobalScope_ohos_window_createWindow0(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_Configuration config_value = thisDeserializer.readConfiguration();;
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->createWindow0((const OH_WINDOW_Configuration*)&config_value, (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_createWindow0, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_createWindow1(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_Configuration config_value = thisDeserializer.readConfiguration();;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->createWindow1((const OH_WINDOW_Configuration*)&config_value, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_createWindow1, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_create0(const KStringPtr& id, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->create0((const OH_String*) (&id), static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V4(GlobalScope_ohos_window_create0, KStringPtr, OH_Int32, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_create1(const KStringPtr& id, OH_Int32 type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->create1((const OH_String*) (&id), static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(GlobalScope_ohos_window_create1, KStringPtr, OH_Int32, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_create2(uint8_t* thisArray, int32_t thisLength, const KStringPtr& id, OH_Int32 type) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->create2(    ctx_value, (const OH_String*) (&id), static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(GlobalScope_ohos_window_create2, uint8_t*, int32_t, KStringPtr, OH_Int32)
void impl_GlobalScope_ohos_window_create3(uint8_t* thisArray, int32_t thisLength, const KStringPtr& id, OH_Int32 type) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->create3(    ctx_value, (const OH_String*) (&id), static_cast<OH_WINDOW_window_WindowType>(type), (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V4(GlobalScope_ohos_window_create3, uint8_t*, int32_t, KStringPtr, OH_Int32)
void impl_GlobalScope_ohos_window_find0(const KStringPtr& id, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->find0((const OH_String*) (&id), (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_find0, KStringPtr, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_find1(const KStringPtr& id, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->find1((const OH_String*) (&id), (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_find1, KStringPtr, uint8_t*, int32_t)
OH_NativePointer impl_GlobalScope_ohos_window_findWindow(const KStringPtr& name) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->findWindow((const OH_String*) (&name));
}
KOALA_INTEROP_1(GlobalScope_ohos_window_findWindow, OH_NativePointer, KStringPtr)
void impl_GlobalScope_ohos_window_getTopWindow0(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getTopWindow0((const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getTopWindow0, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getTopWindow1(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getTopWindow1((const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getTopWindow1, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getTopWindow2(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getTopWindow2(    ctx_value, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getTopWindow2, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getTopWindow3(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getTopWindow3(    ctx_value, (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getTopWindow3, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getLastWindow0(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_AsyncCallback_Window_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Window_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Window_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getLastWindow0(    ctx_value, (const WINDOW_AsyncCallback_Window_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getLastWindow0, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getLastWindow1(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OH_WINDOW_BaseContext ctx_value = static_cast<OH_WINDOW_BaseContext>(thisDeserializer.readBaseContext());;
        WINDOW_Callback_Opt_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getLastWindow1(    ctx_value, (const WINDOW_Callback_Opt_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getLastWindow1, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_minimizeAll0(KInteropNumber id, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->minimizeAll0((const OH_Number*) (&id), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_minimizeAll0, KInteropNumber, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_minimizeAll1(KInteropNumber id, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->minimizeAll1((const OH_Number*) (&id), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_minimizeAll1, KInteropNumber, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_toggleShownStateForAllAppWindows0(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->toggleShownStateForAllAppWindows0((const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_toggleShownStateForAllAppWindows0, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_toggleShownStateForAllAppWindows1(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->toggleShownStateForAllAppWindows1((const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_toggleShownStateForAllAppWindows1, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_setWindowLayoutMode0(OH_Int32 mode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->setWindowLayoutMode0(static_cast<OH_WINDOW_window_WindowLayoutMode>(mode), (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_setWindowLayoutMode0, OH_Int32, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_setWindowLayoutMode1(OH_Int32 mode, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->setWindowLayoutMode1(static_cast<OH_WINDOW_window_WindowLayoutMode>(mode), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_setWindowLayoutMode1, OH_Int32, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_setGestureNavigationEnabled0(OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_AsyncCallback_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->setGestureNavigationEnabled0(enable, (const WINDOW_AsyncCallback_Void*)&callback__value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_setGestureNavigationEnabled0, OH_Boolean, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_setGestureNavigationEnabled1(OH_Boolean enable, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->setGestureNavigationEnabled1(enable, (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_setGestureNavigationEnabled1, OH_Boolean, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_shiftAppWindowFocus(KInteropNumber sourceWindowId, KInteropNumber targetWindowId, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->shiftAppWindowFocus((const OH_Number*) (&sourceWindowId), (const OH_Number*) (&targetWindowId), (const WINDOW_Callback_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V4(GlobalScope_ohos_window_shiftAppWindowFocus, KInteropNumber, KInteropNumber, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getVisibleWindowInfo(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getVisibleWindowInfo((const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_getVisibleWindowInfo, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_getWindowsByCoordinate(KInteropNumber displayId, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto windowNumber_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Number windowNumber_value_buf = {};
        windowNumber_value_buf.tag = windowNumber_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (windowNumber_value_buf_runtimeType))
        {
            windowNumber_value_buf.value = static_cast<OH_Number>(thisDeserializer.readNumber());
        }
        Opt_Number windowNumber_value = windowNumber_value_buf;;
        const auto x_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Number x_value_buf = {};
        x_value_buf.tag = x_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (x_value_buf_runtimeType))
        {
            x_value_buf.value = static_cast<OH_Number>(thisDeserializer.readNumber());
        }
        Opt_Number x_value = x_value_buf;;
        const auto y_value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_Number y_value_buf = {};
        y_value_buf.tag = y_value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (y_value_buf_runtimeType))
        {
            y_value_buf.value = static_cast<OH_Number>(thisDeserializer.readNumber());
        }
        Opt_Number y_value = y_value_buf;;
        WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void outputArgumentForReturningPromise_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->getWindowsByCoordinate((const OH_Number*) (&displayId), (const Opt_Number*)&windowNumber_value, (const Opt_Number*)&x_value, (const Opt_Number*)&y_value, (const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void*)&outputArgumentForReturningPromise_value);
}
KOALA_INTEROP_V3(GlobalScope_ohos_window_getWindowsByCoordinate, KInteropNumber, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_onSystemBarTintChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_SystemBarTintState_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_SystemBarTintState_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_SystemBarTintState_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->onSystemBarTintChange((const WINDOW_Callback_SystemBarTintState_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_onSystemBarTintChange, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_offSystemBarTintChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_SystemBarTintState_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_SystemBarTintState_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_SystemBarTintState_Void))))};
        }
        Opt_WINDOW_Callback_SystemBarTintState_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->offSystemBarTintChange((const Opt_WINDOW_Callback_SystemBarTintState_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_offSystemBarTintChange, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_onGestureNavigationEnabledChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->onGestureNavigationEnabledChange((const WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_onGestureNavigationEnabledChange, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_offGestureNavigationEnabledChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Boolean_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};
        }
        Opt_WINDOW_Callback_Boolean_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->offGestureNavigationEnabledChange((const Opt_WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_offGestureNavigationEnabledChange, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_onWaterMarkFlagChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        WINDOW_Callback_Boolean_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->onWaterMarkFlagChange((const WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_onWaterMarkFlagChange, uint8_t*, int32_t)
void impl_GlobalScope_ohos_window_offWaterMarkFlagChange(uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        const auto callback__value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
        Opt_WINDOW_Callback_Boolean_Void callback__value_buf = {};
        callback__value_buf.tag = callback__value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
        if ((INTEROP_RUNTIME_UNDEFINED) != (callback__value_buf_runtimeType))
        {
            callback__value_buf.value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_Boolean_Void)))), reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_Boolean_Void))))};
        }
        Opt_WINDOW_Callback_Boolean_Void callback__value = callback__value_buf;;
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->WINDOW()->offWaterMarkFlagChange((const Opt_WINDOW_Callback_Boolean_Void*)&callback__value);
}
KOALA_INTEROP_V2(GlobalScope_ohos_window_offWaterMarkFlagChange, uint8_t*, int32_t)
void deserializeAndCallAsyncCallback_Array_Window_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Array_Window result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const OH_Int32 result_buf_length = thisDeserializer.readInt32();
    Array_Window result_buf = {};
    thisDeserializer.resizeArray<std::decay<decltype(result_buf)>::type,
        std::decay<decltype(*result_buf.array)>::type>(&result_buf, result_buf_length);
    for (int result_buf_i = 0; result_buf_i < result_buf_length; result_buf_i++) {
        result_buf.array[result_buf_i] = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    }
    Array_Window result = result_buf;
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_Array_Window_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Array_Window result)>(thisDeserializer.readPointer());
    const OH_Int32 result_buf_length = thisDeserializer.readInt32();
    Array_Window result_buf = {};
    thisDeserializer.resizeArray<std::decay<decltype(result_buf)>::type,
        std::decay<decltype(*result_buf.array)>::type>(&result_buf, result_buf_length);
    for (int result_buf_i = 0; result_buf_i < result_buf_length; result_buf_i++) {
        result_buf.array[result_buf_i] = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    }
    Array_Window result = result_buf;
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallAsyncCallback_AvoidArea_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_AvoidArea result = thisDeserializer.readAvoidArea();
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_AvoidArea_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result)>(thisDeserializer.readPointer());
    OH_WINDOW_AvoidArea result = thisDeserializer.readAvoidArea();
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallAsyncCallback_Boolean_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_Boolean result = thisDeserializer.readBoolean();
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_Boolean_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean result)>(thisDeserializer.readPointer());
    OH_Boolean result = thisDeserializer.readBoolean();
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallAsyncCallback_ColorSpace_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_window_ColorSpace result = static_cast<OH_WINDOW_window_ColorSpace>(thisDeserializer.readInt32());
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_ColorSpace_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)>(thisDeserializer.readPointer());
    OH_WINDOW_window_ColorSpace result = static_cast<OH_WINDOW_window_ColorSpace>(thisDeserializer.readInt32());
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallAsyncCallback_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    _call(_resourceId);
}
void deserializeAndCallSyncAsyncCallback_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    _callSync(vmContext, _resourceId);
}
void deserializeAndCallAsyncCallback_Window_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_Window result = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_Window_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Window result)>(thisDeserializer.readPointer());
    OH_WINDOW_Window result = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallAsyncCallback_WindowProperties_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_WindowProperties result = thisDeserializer.readWindowProperties();
    _call(_resourceId, result);
}
void deserializeAndCallSyncAsyncCallback_WindowProperties_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result)>(thisDeserializer.readPointer());
    OH_WINDOW_WindowProperties result = thisDeserializer.readWindowProperties();
    _callSync(vmContext, _resourceId, result);
}
void deserializeAndCallCallback_AvoidArea_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_AvoidArea parameter = thisDeserializer.readAvoidArea();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_AvoidArea_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_AvoidArea parameter = thisDeserializer.readAvoidArea();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_AvoidAreaOptions_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_AvoidAreaOptions parameter = thisDeserializer.readAvoidAreaOptions();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_AvoidAreaOptions_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_AvoidAreaOptions parameter = thisDeserializer.readAvoidAreaOptions();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Boolean_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_Boolean parameter = thisDeserializer.readBoolean();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_Boolean_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Boolean parameter)>(thisDeserializer.readPointer());
    OH_Boolean parameter = thisDeserializer.readBoolean();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Number_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_Number parameter = static_cast<OH_Number>(thisDeserializer.readNumber());
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_Number_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_Number parameter)>(thisDeserializer.readPointer());
    OH_Number parameter = static_cast<OH_Number>(thisDeserializer.readNumber());
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, error);
}
void deserializeAndCallSyncCallback_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, error);
}
void deserializeAndCallCallback_Opt_Array_Window_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_Window value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        const OH_Int32 value_buf__length = thisDeserializer.readInt32();
        Array_Window value_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(value_buf_)>::type,
        std::decay<decltype(*value_buf_.array)>::type>(&value_buf_, value_buf__length);
        for (int value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_.array[value_buf__i] = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
        }
        value_buf.value = value_buf_;
    }
    Opt_Array_Window value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_Array_Window_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_Window value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        const OH_Int32 value_buf__length = thisDeserializer.readInt32();
        Array_Window value_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(value_buf_)>::type,
        std::decay<decltype(*value_buf_.array)>::type>(&value_buf_, value_buf__length);
        for (int value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_.array[value_buf__i] = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
        }
        value_buf.value = value_buf_;
    }
    Opt_Array_Window value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_WindowInfo value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        const OH_Int32 value_buf__length = thisDeserializer.readInt32();
        Array_WindowInfo value_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(value_buf_)>::type,
        std::decay<decltype(*value_buf_.array)>::type>(&value_buf_, value_buf__length);
        for (int value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_.array[value_buf__i] = thisDeserializer.readWindowInfo();
        }
        value_buf.value = value_buf_;
    }
    Opt_Array_WindowInfo value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_WindowInfo value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        const OH_Int32 value_buf__length = thisDeserializer.readInt32();
        Array_WindowInfo value_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(value_buf_)>::type,
        std::decay<decltype(*value_buf_.array)>::type>(&value_buf_, value_buf__length);
        for (int value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_.array[value_buf__i] = thisDeserializer.readWindowInfo();
        }
        value_buf.value = value_buf_;
    }
    Opt_Array_WindowInfo value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_AvoidArea_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_AvoidArea value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readAvoidArea();
    }
    Opt_AvoidArea value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_AvoidArea_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_AvoidArea value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readAvoidArea();
    }
    Opt_AvoidArea value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_Boolean_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Boolean value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readBoolean();
    }
    Opt_Boolean value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_Boolean_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Boolean value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readBoolean();
    }
    Opt_Boolean value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_ColorSpace_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_window_ColorSpace value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = static_cast<OH_WINDOW_window_ColorSpace>(thisDeserializer.readInt32());
    }
    Opt_window_ColorSpace value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_ColorSpace_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_window_ColorSpace value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = static_cast<OH_WINDOW_window_ColorSpace>(thisDeserializer.readInt32());
    }
    Opt_window_ColorSpace value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_Window_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Window value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    }
    Opt_Window value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_Window_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Window value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = static_cast<OH_WINDOW_Window>(thisDeserializer.readWindow());
    }
    Opt_Window value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_WindowLimits_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_WindowLimits value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readWindowLimits();
    }
    Opt_WindowLimits value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_WindowLimits_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_WindowLimits value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readWindowLimits();
    }
    Opt_WindowLimits value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_Opt_WindowProperties_Opt_Array_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_WindowProperties value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readWindowProperties();
    }
    Opt_WindowProperties value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _call(_resourceId, value, error);
}
void deserializeAndCallSyncCallback_Opt_WindowProperties_Opt_Array_String_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error)>(thisDeserializer.readPointer());
    const auto value_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_WindowProperties value_buf = {};
    value_buf.tag = value_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf.value = thisDeserializer.readWindowProperties();
    }
    Opt_WindowProperties value = value_buf;
    const auto error_buf_runtimeType = static_cast<OH_WINDOW_RuntimeType>(thisDeserializer.readInt8());
    Opt_Array_String error_buf = {};
    error_buf.tag = error_buf_runtimeType == INTEROP_RUNTIME_UNDEFINED ? INTEROP_TAG_UNDEFINED : INTEROP_TAG_OBJECT;
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_buf_runtimeType))
    {
        const OH_Int32 error_buf__length = thisDeserializer.readInt32();
        Array_String error_buf_ = {};
        thisDeserializer.resizeArray<std::decay<decltype(error_buf_)>::type,
        std::decay<decltype(*error_buf_.array)>::type>(&error_buf_, error_buf__length);
        for (int error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_.array[error_buf__i] = static_cast<OH_String>(thisDeserializer.readString());
        }
        error_buf.value = error_buf_;
    }
    Opt_Array_String error = error_buf;
    _callSync(vmContext, _resourceId, value, error);
}
void deserializeAndCallCallback_RectChangeOptions_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_RectChangeOptions parameter = thisDeserializer.readRectChangeOptions();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_RectChangeOptions_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_RectChangeOptions parameter = thisDeserializer.readRectChangeOptions();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Size_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_Size parameter = thisDeserializer.readSize();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_Size_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_Size parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_Size parameter = thisDeserializer.readSize();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_SystemBarTintState_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_SystemBarTintState parameter = thisDeserializer.readSystemBarTintState();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_SystemBarTintState_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_SystemBarTintState parameter = thisDeserializer.readSystemBarTintState();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_TitleButtonRect_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_TitleButtonRect parameter = thisDeserializer.readTitleButtonRect();
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_TitleButtonRect_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_TitleButtonRect parameter = thisDeserializer.readTitleButtonRect();
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    _call(_resourceId);
}
void deserializeAndCallSyncCallback_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    _callSync(vmContext, _resourceId);
}
void deserializeAndCallCallback_WindowEventType_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_window_WindowEventType parameter = static_cast<OH_WINDOW_window_WindowEventType>(thisDeserializer.readInt32());
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_WindowEventType_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_window_WindowEventType parameter = static_cast<OH_WINDOW_window_WindowEventType>(thisDeserializer.readInt32());
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_WindowStageEventType_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_window_WindowStageEventType parameter = static_cast<OH_WINDOW_window_WindowStageEventType>(thisDeserializer.readInt32());
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_WindowStageEventType_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_window_WindowStageEventType parameter = static_cast<OH_WINDOW_window_WindowStageEventType>(thisDeserializer.readInt32());
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_WindowStatusType_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_WINDOW_window_WindowStatusType parameter = static_cast<OH_WINDOW_window_WindowStatusType>(thisDeserializer.readInt32());
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_WindowStatusType_Void(OH_WINDOW_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_WINDOW_VMContext vmContext, const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)>(thisDeserializer.readPointer());
    OH_WINDOW_window_WindowStatusType parameter = static_cast<OH_WINDOW_window_WindowStatusType>(thisDeserializer.readInt32());
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback(OH_Int32 kind, uint8_t* thisArray, OH_Int32 thisLength)
{
    switch (kind) {
        case 590184419/*Kind_AsyncCallback_Array_Window_Void*/: return deserializeAndCallAsyncCallback_Array_Window_Void(thisArray, thisLength);
        case 1303304267/*Kind_AsyncCallback_AvoidArea_Void*/: return deserializeAndCallAsyncCallback_AvoidArea_Void(thisArray, thisLength);
        case 46391693/*Kind_AsyncCallback_Boolean_Void*/: return deserializeAndCallAsyncCallback_Boolean_Void(thisArray, thisLength);
        case 1106658608/*Kind_AsyncCallback_ColorSpace_Void*/: return deserializeAndCallAsyncCallback_ColorSpace_Void(thisArray, thisLength);
        case 1075219926/*Kind_AsyncCallback_Void*/: return deserializeAndCallAsyncCallback_Void(thisArray, thisLength);
        case -356489563/*Kind_AsyncCallback_Window_Void*/: return deserializeAndCallAsyncCallback_Window_Void(thisArray, thisLength);
        case -534778940/*Kind_AsyncCallback_WindowProperties_Void*/: return deserializeAndCallAsyncCallback_WindowProperties_Void(thisArray, thisLength);
        case 734644141/*Kind_Callback_AvoidArea_Void*/: return deserializeAndCallCallback_AvoidArea_Void(thisArray, thisLength);
        case -2028566691/*Kind_Callback_AvoidAreaOptions_Void*/: return deserializeAndCallCallback_AvoidAreaOptions_Void(thisArray, thisLength);
        case 313269291/*Kind_Callback_Boolean_Void*/: return deserializeAndCallCallback_Boolean_Void(thisArray, thisLength);
        case 36519084/*Kind_Callback_Number_Void*/: return deserializeAndCallCallback_Number_Void(thisArray, thisLength);
        case -543655128/*Kind_Callback_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_String_Void(thisArray, thisLength);
        case -1043700727/*Kind_Callback_Opt_Array_Window_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_Window_Opt_Array_String_Void(thisArray, thisLength);
        case -1927278329/*Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(thisArray, thisLength);
        case 416358497/*Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_AvoidArea_Opt_Array_String_Void(thisArray, thisLength);
        case -814714393/*Kind_Callback_Opt_Boolean_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Boolean_Opt_Array_String_Void(thisArray, thisLength);
        case 792618938/*Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_ColorSpace_Opt_Array_String_Void(thisArray, thisLength);
        case 1543863439/*Kind_Callback_Opt_Window_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Window_Opt_Array_String_Void(thisArray, thisLength);
        case -745803767/*Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_WindowLimits_Opt_Array_String_Void(thisArray, thisLength);
        case -1971018738/*Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_WindowProperties_Opt_Array_String_Void(thisArray, thisLength);
        case -1125852455/*Kind_Callback_RectChangeOptions_Void*/: return deserializeAndCallCallback_RectChangeOptions_Void(thisArray, thisLength);
        case -646869686/*Kind_Callback_Size_Void*/: return deserializeAndCallCallback_Size_Void(thisArray, thisLength);
        case -964700885/*Kind_Callback_SystemBarTintState_Void*/: return deserializeAndCallCallback_SystemBarTintState_Void(thisArray, thisLength);
        case -1880926119/*Kind_Callback_TitleButtonRect_Void*/: return deserializeAndCallCallback_TitleButtonRect_Void(thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallCallback_Void(thisArray, thisLength);
        case -87838217/*Kind_Callback_WindowEventType_Void*/: return deserializeAndCallCallback_WindowEventType_Void(thisArray, thisLength);
        case 1893167827/*Kind_Callback_WindowStageEventType_Void*/: return deserializeAndCallCallback_WindowStageEventType_Void(thisArray, thisLength);
        case -1741561873/*Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallCallback_WindowStatusType_Void(thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
}
void deserializeAndCallCallbackSync(OH_WINDOW_VMContext vmContext, OH_Int32 kind, uint8_t* thisArray, OH_Int32 thisLength)
{
    switch (kind) {
        case 590184419/*Kind_AsyncCallback_Array_Window_Void*/: return deserializeAndCallSyncAsyncCallback_Array_Window_Void(vmContext, thisArray, thisLength);
        case 1303304267/*Kind_AsyncCallback_AvoidArea_Void*/: return deserializeAndCallSyncAsyncCallback_AvoidArea_Void(vmContext, thisArray, thisLength);
        case 46391693/*Kind_AsyncCallback_Boolean_Void*/: return deserializeAndCallSyncAsyncCallback_Boolean_Void(vmContext, thisArray, thisLength);
        case 1106658608/*Kind_AsyncCallback_ColorSpace_Void*/: return deserializeAndCallSyncAsyncCallback_ColorSpace_Void(vmContext, thisArray, thisLength);
        case 1075219926/*Kind_AsyncCallback_Void*/: return deserializeAndCallSyncAsyncCallback_Void(vmContext, thisArray, thisLength);
        case -356489563/*Kind_AsyncCallback_Window_Void*/: return deserializeAndCallSyncAsyncCallback_Window_Void(vmContext, thisArray, thisLength);
        case -534778940/*Kind_AsyncCallback_WindowProperties_Void*/: return deserializeAndCallSyncAsyncCallback_WindowProperties_Void(vmContext, thisArray, thisLength);
        case 734644141/*Kind_Callback_AvoidArea_Void*/: return deserializeAndCallSyncCallback_AvoidArea_Void(vmContext, thisArray, thisLength);
        case -2028566691/*Kind_Callback_AvoidAreaOptions_Void*/: return deserializeAndCallSyncCallback_AvoidAreaOptions_Void(vmContext, thisArray, thisLength);
        case 313269291/*Kind_Callback_Boolean_Void*/: return deserializeAndCallSyncCallback_Boolean_Void(vmContext, thisArray, thisLength);
        case 36519084/*Kind_Callback_Number_Void*/: return deserializeAndCallSyncCallback_Number_Void(vmContext, thisArray, thisLength);
        case -543655128/*Kind_Callback_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -1043700727/*Kind_Callback_Opt_Array_Window_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_Array_Window_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -1927278329/*Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case 416358497/*Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_AvoidArea_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -814714393/*Kind_Callback_Opt_Boolean_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_Boolean_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case 792618938/*Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_ColorSpace_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case 1543863439/*Kind_Callback_Opt_Window_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_Window_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -745803767/*Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_WindowLimits_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -1971018738/*Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void*/: return deserializeAndCallSyncCallback_Opt_WindowProperties_Opt_Array_String_Void(vmContext, thisArray, thisLength);
        case -1125852455/*Kind_Callback_RectChangeOptions_Void*/: return deserializeAndCallSyncCallback_RectChangeOptions_Void(vmContext, thisArray, thisLength);
        case -646869686/*Kind_Callback_Size_Void*/: return deserializeAndCallSyncCallback_Size_Void(vmContext, thisArray, thisLength);
        case -964700885/*Kind_Callback_SystemBarTintState_Void*/: return deserializeAndCallSyncCallback_SystemBarTintState_Void(vmContext, thisArray, thisLength);
        case -1880926119/*Kind_Callback_TitleButtonRect_Void*/: return deserializeAndCallSyncCallback_TitleButtonRect_Void(vmContext, thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallSyncCallback_Void(vmContext, thisArray, thisLength);
        case -87838217/*Kind_Callback_WindowEventType_Void*/: return deserializeAndCallSyncCallback_WindowEventType_Void(vmContext, thisArray, thisLength);
        case 1893167827/*Kind_Callback_WindowStageEventType_Void*/: return deserializeAndCallSyncCallback_WindowStageEventType_Void(vmContext, thisArray, thisLength);
        case -1741561873/*Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallSyncCallback_WindowStatusType_Void(vmContext, thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
}
void callManagedAsyncCallback_Array_Window_Void(OH_Int32 resourceId, Array_Window result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_Array_Window_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(result.length);
    for (int i = 0; i < result.length; i++) {
        const OH_WINDOW_Window result_element = result.array[i];
        argsSerializer.writeWindow(result_element);
    }
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_Array_Window_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Array_Window result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_Array_Window_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(result.length);
    for (int i = 0; i < result.length; i++) {
        const OH_WINDOW_Window result_element = result.array[i];
        argsSerializer.writeWindow(result_element);
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_AvoidArea_Void(OH_Int32 resourceId, OH_WINDOW_AvoidArea result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_AvoidArea_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidArea(result);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_AvoidArea_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_AvoidArea result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_AvoidArea_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidArea(result);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_Boolean_Void(OH_Int32 resourceId, OH_Boolean result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_Boolean_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeBoolean(result);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_Boolean_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_Boolean result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_Boolean_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeBoolean(result);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_ColorSpace_Void(OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_ColorSpace_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_ColorSpace>(result));
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_ColorSpace_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_ColorSpace_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_ColorSpace>(result));
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_Void(OH_Int32 resourceId)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_Void);
    argsSerializer.writeInt32(resourceId);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_Void);
    argsSerializer.writeInt32(resourceId);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_Window_Void(OH_Int32 resourceId, OH_WINDOW_Window result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_Window_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeWindow(result);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_Window_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_Window result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_Window_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeWindow(result);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedAsyncCallback_WindowProperties_Void(OH_Int32 resourceId, OH_WINDOW_WindowProperties result)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_WindowProperties_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeWindowProperties(result);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_WindowProperties_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_WindowProperties result)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_WindowProperties_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeWindowProperties(result);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_AvoidArea_Void(OH_Int32 resourceId, OH_WINDOW_AvoidArea parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_AvoidArea_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidArea(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_AvoidArea_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_AvoidArea parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_AvoidArea_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidArea(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_AvoidAreaOptions_Void(OH_Int32 resourceId, OH_WINDOW_AvoidAreaOptions parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_AvoidAreaOptions_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidAreaOptions(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_AvoidAreaOptions_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_AvoidAreaOptions parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_AvoidAreaOptions_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeAvoidAreaOptions(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Boolean_Void(OH_Int32 resourceId, OH_Boolean parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Boolean_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeBoolean(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_Boolean_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_Boolean parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Boolean_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeBoolean(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Number_Void(OH_Int32 resourceId, OH_Number parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Number_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeNumber(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_Number_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_Number parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Number_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeNumber(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_Array_String_Void(OH_Int32 resourceId, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_Array_Window_Opt_Array_String_Void(OH_Int32 resourceId, Opt_Array_Window value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(value_value.length);
        for (int i = 0; i < value_value.length; i++) {
            const OH_WINDOW_Window value_value_element = value_value.array[i];
            argsSerializer.writeWindow(value_value_element);
        }
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_Array_Window_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_Array_Window value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_Window_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(value_value.length);
        for (int i = 0; i < value_value.length; i++) {
            const OH_WINDOW_Window value_value_element = value_value.array[i];
            argsSerializer.writeWindow(value_value_element);
        }
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(OH_Int32 resourceId, Opt_Array_WindowInfo value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(value_value.length);
        for (int i = 0; i < value_value.length; i++) {
            const OH_WINDOW_WindowInfo value_value_element = value_value.array[i];
            argsSerializer.writeWindowInfo(value_value_element);
        }
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_Array_WindowInfo_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_Array_WindowInfo value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(value_value.length);
        for (int i = 0; i < value_value.length; i++) {
            const OH_WINDOW_WindowInfo value_value_element = value_value.array[i];
            argsSerializer.writeWindowInfo(value_value_element);
        }
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_AvoidArea_Opt_Array_String_Void(OH_Int32 resourceId, Opt_AvoidArea value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeAvoidArea(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_AvoidArea_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_AvoidArea value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeAvoidArea(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_Boolean_Opt_Array_String_Void(OH_Int32 resourceId, Opt_Boolean value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_Boolean_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeBoolean(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_Boolean_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_Boolean value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_Boolean_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeBoolean(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_ColorSpace_Opt_Array_String_Void(OH_Int32 resourceId, Opt_window_ColorSpace value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(static_cast<OH_WINDOW_window_ColorSpace>(value_value));
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_ColorSpace_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_window_ColorSpace value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeInt32(static_cast<OH_WINDOW_window_ColorSpace>(value_value));
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_Window_Opt_Array_String_Void(OH_Int32 resourceId, Opt_Window value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_Window_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindow(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_Window_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_Window value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_Window_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindow(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_WindowLimits_Opt_Array_String_Void(OH_Int32 resourceId, Opt_WindowLimits value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindowLimits(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_WindowLimits_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_WindowLimits value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindowLimits(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Opt_WindowProperties_Opt_Array_String_Void(OH_Int32 resourceId, Opt_WindowProperties value, Opt_Array_String error)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindowProperties(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    enqueueCallback(&_buffer);
}
void callManagedCallback_Opt_WindowProperties_Opt_Array_String_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, Opt_WindowProperties value, Opt_Array_String error)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void);
    argsSerializer.writeInt32(resourceId);
    OH_Int32 value_type = INTEROP_RUNTIME_UNDEFINED;
    value_type = runtimeType(value);
    argsSerializer.writeInt8(value_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (value_type)) {
        const auto value_value = value.value;
        argsSerializer.writeWindowProperties(value_value);
    }
    OH_Int32 error_type = INTEROP_RUNTIME_UNDEFINED;
    error_type = runtimeType(error);
    argsSerializer.writeInt8(error_type);
    if ((INTEROP_RUNTIME_UNDEFINED) != (error_type)) {
        const auto error_value = error.value;
        argsSerializer.writeInt32(error_value.length);
        for (int i = 0; i < error_value.length; i++) {
            const OH_String error_value_element = error_value.array[i];
            argsSerializer.writeString(error_value_element);
        }
    }
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_RectChangeOptions_Void(OH_Int32 resourceId, OH_WINDOW_RectChangeOptions parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_RectChangeOptions_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeRectChangeOptions(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_RectChangeOptions_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_RectChangeOptions parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_RectChangeOptions_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeRectChangeOptions(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Size_Void(OH_Int32 resourceId, OH_WINDOW_Size parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Size_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeSize(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_Size_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_Size parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Size_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeSize(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_SystemBarTintState_Void(OH_Int32 resourceId, OH_WINDOW_SystemBarTintState parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_SystemBarTintState_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeSystemBarTintState(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_SystemBarTintState_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_SystemBarTintState parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_SystemBarTintState_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeSystemBarTintState(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_TitleButtonRect_Void(OH_Int32 resourceId, OH_WINDOW_TitleButtonRect parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_TitleButtonRect_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeTitleButtonRect(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_TitleButtonRect_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_TitleButtonRect parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_TitleButtonRect_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeTitleButtonRect(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Void(OH_Int32 resourceId)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Void);
    argsSerializer.writeInt32(resourceId);
    enqueueCallback(&_buffer);
}
void callManagedCallback_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Void);
    argsSerializer.writeInt32(resourceId);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_WindowEventType_Void(OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_WindowEventType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowEventType>(parameter));
    enqueueCallback(&_buffer);
}
void callManagedCallback_WindowEventType_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_WindowEventType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowEventType>(parameter));
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_WindowStageEventType_Void(OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_WindowStageEventType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowStageEventType>(parameter));
    enqueueCallback(&_buffer);
}
void callManagedCallback_WindowStageEventType_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_WindowStageEventType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowStageEventType>(parameter));
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_WindowStatusType_Void(OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_WINDOW_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_WindowStatusType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowStatusType>(parameter));
    enqueueCallback(&_buffer);
}
void callManagedCallback_WindowStatusType_VoidSync(OH_WINDOW_VMContext vmContext, OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_WindowStatusType_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeInt32(static_cast<OH_WINDOW_window_WindowStatusType>(parameter));
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
OH_NativePointer getManagedCallbackCaller(CallbackKind kind)
{
    switch (kind) {
        case Kind_AsyncCallback_Array_Window_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Array_Window_Void);
        case Kind_AsyncCallback_AvoidArea_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_AvoidArea_Void);
        case Kind_AsyncCallback_Boolean_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Boolean_Void);
        case Kind_AsyncCallback_ColorSpace_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_ColorSpace_Void);
        case Kind_AsyncCallback_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Void);
        case Kind_AsyncCallback_Window_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Window_Void);
        case Kind_AsyncCallback_WindowProperties_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_WindowProperties_Void);
        case Kind_Callback_AvoidArea_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_AvoidArea_Void);
        case Kind_Callback_AvoidAreaOptions_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_AvoidAreaOptions_Void);
        case Kind_Callback_Boolean_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Boolean_Void);
        case Kind_Callback_Number_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Number_Void);
        case Kind_Callback_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_String_Void);
        case Kind_Callback_Opt_Array_Window_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_Window_Opt_Array_String_Void);
        case Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_WindowInfo_Opt_Array_String_Void);
        case Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_AvoidArea_Opt_Array_String_Void);
        case Kind_Callback_Opt_Boolean_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Boolean_Opt_Array_String_Void);
        case Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_ColorSpace_Opt_Array_String_Void);
        case Kind_Callback_Opt_Window_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Window_Opt_Array_String_Void);
        case Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_WindowLimits_Opt_Array_String_Void);
        case Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_WindowProperties_Opt_Array_String_Void);
        case Kind_Callback_RectChangeOptions_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_RectChangeOptions_Void);
        case Kind_Callback_Size_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Size_Void);
        case Kind_Callback_SystemBarTintState_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_SystemBarTintState_Void);
        case Kind_Callback_TitleButtonRect_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_TitleButtonRect_Void);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Void);
        case Kind_Callback_WindowEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowEventType_Void);
        case Kind_Callback_WindowStageEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowStageEventType_Void);
        case Kind_Callback_WindowStatusType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowStatusType_Void);
    }
    return nullptr;
}
OH_NativePointer getManagedCallbackCallerSync(CallbackKind kind)
{
    switch (kind) {
        case Kind_AsyncCallback_Array_Window_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Array_Window_VoidSync);
        case Kind_AsyncCallback_AvoidArea_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_AvoidArea_VoidSync);
        case Kind_AsyncCallback_Boolean_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Boolean_VoidSync);
        case Kind_AsyncCallback_ColorSpace_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_ColorSpace_VoidSync);
        case Kind_AsyncCallback_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_VoidSync);
        case Kind_AsyncCallback_Window_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Window_VoidSync);
        case Kind_AsyncCallback_WindowProperties_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_WindowProperties_VoidSync);
        case Kind_Callback_AvoidArea_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_AvoidArea_VoidSync);
        case Kind_Callback_AvoidAreaOptions_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_AvoidAreaOptions_VoidSync);
        case Kind_Callback_Boolean_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Boolean_VoidSync);
        case Kind_Callback_Number_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Number_VoidSync);
        case Kind_Callback_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_Array_Window_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_Window_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Array_WindowInfo_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_AvoidArea_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_Boolean_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Boolean_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_ColorSpace_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_Window_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_Window_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_WindowLimits_Opt_Array_String_VoidSync);
        case Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Opt_WindowProperties_Opt_Array_String_VoidSync);
        case Kind_Callback_RectChangeOptions_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_RectChangeOptions_VoidSync);
        case Kind_Callback_Size_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Size_VoidSync);
        case Kind_Callback_SystemBarTintState_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_SystemBarTintState_VoidSync);
        case Kind_Callback_TitleButtonRect_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_TitleButtonRect_VoidSync);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_VoidSync);
        case Kind_Callback_WindowEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowEventType_VoidSync);
        case Kind_Callback_WindowStageEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowStageEventType_VoidSync);
        case Kind_Callback_WindowStatusType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowStatusType_VoidSync);
    }
    return nullptr;
}
const OH_AnyAPI* impls[16] = { 0 };


const OH_AnyAPI* GetAnyAPIImpl(int kind, int version) {
    switch (kind) {
        case OH_WINDOW_API_KIND:
            return reinterpret_cast<const OH_AnyAPI*>(GetWINDOWAPIImpl(version));
        default:
            return nullptr;
    }
}

extern "C" const OH_AnyAPI* GetAnyAPI(int kind, int version) {
    if (kind < 0 || kind > 15) return nullptr;
    if (!impls[kind]) {
        impls[kind] = GetAnyAPIImpl(kind, version);
    }
    return impls[kind];
}
