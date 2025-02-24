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
    Kind_Callback_Size_Void = -646869686,
    Kind_Callback_Void = -1867723152,
    Kind_Callback_WindowEventType_Void = -87838217,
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
    void writeWindow(OH_WINDOW_Window value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
    void writeSize(OH_WINDOW_Size value)
    {
        Serializer& valueSerializer = *this;
        const auto value_width = value.width;
        valueSerializer.writeNumber(value_width);
        const auto value_height = value.height;
        valueSerializer.writeNumber(value_height);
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
    OH_WINDOW_Window readWindow()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_WINDOW_Window>(ptr);
    }
    OH_WINDOW_Size readSize()
    {
        OH_WINDOW_Size value = {};
        Deserializer& valueDeserializer = *this;
        value.width = static_cast<OH_Number>(valueDeserializer.readNumber());
        value.height = static_cast<OH_Number>(valueDeserializer.readNumber());
        return value;
    }
};
OH_WINDOW_WindowHandle Window_constructImpl();
void Window_destructImpl(OH_WINDOW_WindowHandle thiz);
void Window_loadContentImpl(OH_NativePointer thisPtr, const OH_String* path);
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type);
void Window_onWindowEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_);
void Window_offWindowEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_);
void Window_onWindowSizeChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_);
void Window_offWindowSizeChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_);
void Window_disableWindowDecorImpl(OH_NativePointer thisPtr);
void Window_setShowOnLockScreenImpl(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen);
OH_Number Window_getWindowDecorHeightImpl(OH_NativePointer thisPtr);
void Window_setWindowBackgroundColorImpl(OH_NativePointer thisPtr, const OH_String* color);
void Window_setImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr, OH_Boolean enabled);
OH_WINDOW_WindowProperties Window_getWindowPropertiesImpl(OH_NativePointer thisPtr);
void Window_setWindowDecorVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isVisible);
void Window_setWindowDecorHeightImpl(OH_NativePointer thisPtr, const OH_Number* height);
void Window_onWindowStatusChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_);
void Window_offWindowStatusChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_);
const OH_WINDOW_WindowModifier* OH_WINDOW_WindowModifierImpl() {
    const static OH_WINDOW_WindowModifier instance = {
        &Window_constructImpl,
        &Window_destructImpl,
        &Window_loadContentImpl,
        &Window_getWindowAvoidAreaImpl,
        &Window_onWindowEventImpl,
        &Window_offWindowEventImpl,
        &Window_onWindowSizeChangeImpl,
        &Window_offWindowSizeChangeImpl,
        &Window_disableWindowDecorImpl,
        &Window_setShowOnLockScreenImpl,
        &Window_getWindowDecorHeightImpl,
        &Window_setWindowBackgroundColorImpl,
        &Window_setImmersiveModeEnabledStateImpl,
        &Window_getWindowPropertiesImpl,
        &Window_setWindowDecorVisibleImpl,
        &Window_setWindowDecorHeightImpl,
        &Window_onWindowStatusChangeImpl,
        &Window_offWindowStatusChangeImpl,
    };
    return &instance;
}
const OH_WINDOW_API* GetWINDOWAPIImpl(int version) {
    const static OH_WINDOW_API api = {
        1, // version
        &OH_WINDOW_WindowModifierImpl,
    };
    if (version != api.version) return nullptr;
    return &api;
}

// Accessors

OH_NativePointer impl_Window_ctor() {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->construct();
}
KOALA_INTEROP_0(Window_ctor, OH_NativePointer)
OH_NativePointer impl_Window_getFinalizer() {
        return (OH_NativePointer) GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->destruct;
}
KOALA_INTEROP_0(Window_getFinalizer, OH_NativePointer)
void impl_Window_loadContent(OH_NativePointer thisPtr, const KStringPtr& path) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->loadContent(thisPtr, (const OH_String*) (&path));
}
KOALA_INTEROP_V2(Window_loadContent, OH_NativePointer, KStringPtr)
KInteropReturnBuffer impl_Window_getWindowAvoidArea(OH_NativePointer thisPtr, OH_Int32 type) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowAvoidArea(thisPtr, static_cast<OH_WINDOW_window_AvoidAreaType>(type));
        return {};
}
KOALA_INTEROP_2(Window_getWindowAvoidArea, KInteropReturnBuffer, OH_NativePointer, OH_Int32)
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
void impl_Window_disableWindowDecor(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->disableWindowDecor(thisPtr);
}
KOALA_INTEROP_V1(Window_disableWindowDecor, OH_NativePointer)
void impl_Window_setShowOnLockScreen(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setShowOnLockScreen(thisPtr, showOnLockScreen);
}
KOALA_INTEROP_V2(Window_setShowOnLockScreen, OH_NativePointer, OH_Boolean)
OH_Int32 impl_Window_getWindowDecorHeight(OH_NativePointer thisPtr) {
        return GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowDecorHeight(thisPtr).i32;
}
KOALA_INTEROP_1(Window_getWindowDecorHeight, OH_Int32, OH_NativePointer)
void impl_Window_setWindowBackgroundColor(OH_NativePointer thisPtr, const KStringPtr& color) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowBackgroundColor(thisPtr, (const OH_String*) (&color));
}
KOALA_INTEROP_V2(Window_setWindowBackgroundColor, OH_NativePointer, KStringPtr)
void impl_Window_setImmersiveModeEnabledState(OH_NativePointer thisPtr, OH_Boolean enabled) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setImmersiveModeEnabledState(thisPtr, enabled);
}
KOALA_INTEROP_V2(Window_setImmersiveModeEnabledState, OH_NativePointer, OH_Boolean)
KInteropReturnBuffer impl_Window_getWindowProperties(OH_NativePointer thisPtr) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->getWindowProperties(thisPtr);
        return {};
}
KOALA_INTEROP_1(Window_getWindowProperties, KInteropReturnBuffer, OH_NativePointer)
void impl_Window_setWindowDecorVisible(OH_NativePointer thisPtr, OH_Boolean isVisible) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowDecorVisible(thisPtr, isVisible);
}
KOALA_INTEROP_V2(Window_setWindowDecorVisible, OH_NativePointer, OH_Boolean)
void impl_Window_setWindowDecorHeight(OH_NativePointer thisPtr, KInteropNumber height) {
        GetWINDOWAPIImpl(WINDOW_API_VERSION)->Window()->setWindowDecorHeight(thisPtr, (const OH_Number*) (&height));
}
KOALA_INTEROP_V2(Window_setWindowDecorHeight, OH_NativePointer, KInteropNumber)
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
        case -646869686/*Kind_Callback_Size_Void*/: return deserializeAndCallCallback_Size_Void(thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallCallback_Void(thisArray, thisLength);
        case -87838217/*Kind_Callback_WindowEventType_Void*/: return deserializeAndCallCallback_WindowEventType_Void(thisArray, thisLength);
        case -1741561873/*Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallCallback_WindowStatusType_Void(thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
}
void deserializeAndCallCallbackSync(OH_WINDOW_VMContext vmContext, OH_Int32 kind, uint8_t* thisArray, OH_Int32 thisLength)
{
    switch (kind) {
        case -646869686/*Kind_Callback_Size_Void*/: return deserializeAndCallSyncCallback_Size_Void(vmContext, thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallSyncCallback_Void(vmContext, thisArray, thisLength);
        case -87838217/*Kind_Callback_WindowEventType_Void*/: return deserializeAndCallSyncCallback_WindowEventType_Void(vmContext, thisArray, thisLength);
        case -1741561873/*Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallSyncCallback_WindowStatusType_Void(vmContext, thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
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
        case Kind_Callback_Size_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Size_Void);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Void);
        case Kind_Callback_WindowEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowEventType_Void);
        case Kind_Callback_WindowStatusType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowStatusType_Void);
    }
    return nullptr;
}
OH_NativePointer getManagedCallbackCallerSync(CallbackKind kind)
{
    switch (kind) {
        case Kind_Callback_Size_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Size_VoidSync);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_VoidSync);
        case Kind_Callback_WindowEventType_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_WindowEventType_VoidSync);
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
