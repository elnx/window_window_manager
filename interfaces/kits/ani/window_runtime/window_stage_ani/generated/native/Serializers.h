
#include "SerializerBase.h"
#include "DeserializerBase.h"
#include "callbacks.h"
#include "ohos_api_generated.h"
#include <string>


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


// Serializers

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

// Deserializers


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

