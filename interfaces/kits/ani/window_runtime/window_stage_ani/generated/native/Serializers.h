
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

