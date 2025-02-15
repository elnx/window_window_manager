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

#ifndef OH_WINDOW_H
#define OH_WINDOW_H

#ifndef _INTEROP_TYPES_H_
#define _INTEROP_TYPES_H_

#include <stdint.h>

#define INTEROP_FATAL(msg, ...) do { fprintf(stderr, msg "\n", ##__VA_ARGS__); abort(); } while (0)

typedef enum InteropTag
{
  INTEROP_TAG_UNDEFINED = 101,
  INTEROP_TAG_INT32 = 102,
  INTEROP_TAG_FLOAT32 = 103,
  INTEROP_TAG_STRING = 104,
  INTEROP_TAG_LENGTH = 105,
  INTEROP_TAG_RESOURCE = 106,
  INTEROP_TAG_OBJECT = 107,
} InteropTag;

typedef enum InteropRuntimeType
{
  INTEROP_RUNTIME_UNEXPECTED = -1,
  INTEROP_RUNTIME_NUMBER = 1,
  INTEROP_RUNTIME_STRING = 2,
  INTEROP_RUNTIME_OBJECT = 3,
  INTEROP_RUNTIME_BOOLEAN = 4,
  INTEROP_RUNTIME_UNDEFINED = 5,
  INTEROP_RUNTIME_BIGINT = 6,
  INTEROP_RUNTIME_FUNCTION = 7,
  INTEROP_RUNTIME_SYMBOL = 8,
  INTEROP_RUNTIME_MATERIALIZED = 9,
} InteropRuntimeType;

typedef float InteropFloat32;
typedef double InteropFloat64;
typedef int32_t InteropInt32;
typedef unsigned int InteropUInt32; // TODO: update unsigned int
typedef int64_t InteropInt64;
typedef uint64_t InteropUInt64;
typedef int8_t InteropInt8;
typedef uint8_t InteropUInt8;
typedef int64_t InteropDate;
typedef int8_t InteropBoolean;
typedef const char* InteropCharPtr;
typedef void* InteropNativePointer;

struct _InteropVMContext;
typedef struct _InteropVMContext* InteropVMContext;
struct _InteropPipelineContext;
typedef struct _InteropPipelineContext* InteropPipelineContext;
struct _InteropVMObject;
typedef struct _InteropVMObject* InteropVMObject;
struct _InteropNode;
typedef struct _InteropNode* InteropNodeHandle;
typedef struct InteropDeferred {
    void* handler;
    void* context;
    void (*resolve)(struct InteropDeferred* thiz, uint8_t* data, int32_t length);
    void (*reject)(struct InteropDeferred* thiz, const char* message);
} InteropDeferred;

// Binary layout of InteropString must match that of KStringPtrImpl.
typedef struct InteropString {
  const char* chars;
  InteropInt32 length;
} InteropString;

typedef struct InteropEmpty {
  InteropInt32 dummy; // Empty structs are forbidden in C.
} InteropEmpty;

typedef struct InteropNumber {
  InteropInt8 tag;
  union {
    InteropFloat32 f32;
    InteropInt32 i32;
  };
} InteropNumber;

// Binary layout of InteropLength must match that of KLength.
typedef struct InteropLength
{
  InteropInt8 type;
  InteropFloat32 value;
  InteropInt32 unit;
  InteropInt32 resource;
} InteropLength;

typedef struct InteropCustomObject {
  char kind[20];
  InteropInt32 id;
  // Data of custom object.
  union {
    InteropInt32 ints[4];
    InteropFloat32 floats[4];
    void* pointers[4];
    InteropString string;
  };
} InteropCustomObject;

typedef struct InteropUndefined {
  InteropInt32 dummy; // Empty structs are forbidden in C.
} InteropUndefined;

typedef struct InteropVoid {
  InteropInt32 dummy; // Empty structs are forbidden in C.
} InteropVoid;

typedef struct InteropFunction {
  InteropInt32 id;
} InteropFunction;
typedef InteropFunction InteropCallback;
typedef InteropFunction InteropErrorCallback;

typedef struct InteropMaterialized {
  InteropNativePointer ptr;
} InteropMaterialized;

typedef struct InteropCallbackResource {
  InteropInt32 resourceId;
  void (*hold)(InteropInt32 resourceId);
  void (*release)(InteropInt32 resourceId);
} InteropCallbackResource;

typedef struct InteropBuffer {
  InteropCallbackResource resource;
  InteropNativePointer data;
  InteropInt64 length;
} InteropBuffer;

#endif // _INTEROP_TYPES_H_


#define WINDOW_API_VERSION 1

#include <stdint.h>

/* clang-format off */

#ifdef __cplusplus
extern "C" {
#endif

typedef InteropTag OH_Tag;
typedef InteropRuntimeType OH_WINDOW_RuntimeType;

typedef InteropFloat32 OH_Float32;
typedef InteropFloat64 OH_Float64;
typedef InteropInt32 OH_Int32;
typedef InteropUInt32 OH_UInt32;
typedef InteropInt64 OH_Int64;
typedef InteropUInt64 OH_UInt64;
typedef InteropInt8 OH_Int8;
typedef InteropBoolean OH_Boolean;
typedef InteropCharPtr OH_CharPtr;
typedef InteropNativePointer OH_NativePointer;
typedef InteropString OH_String;
typedef InteropCallbackResource OH_WINDOW_CallbackResource;
typedef InteropNumber OH_Number;
typedef InteropMaterialized OH_Materialized;
typedef InteropCustomObject OH_CustomObject;
typedef InteropUndefined OH_Undefined;
// typedef InteropAPIKind OH_APIKind;
typedef InteropVMContext OH_WINDOW_VMContext;
typedef InteropBuffer OH_Buffer;
typedef InteropLength OH_Length;
typedef InteropFunction OH_Function;

typedef enum OH_APIKind {
    OH_WINDOW_API_KIND = 100
} OH_APIKind;

typedef struct OH_AnyAPI {
    OH_Int32 version;
} OH_AnyAPI;

typedef struct OH_WINDOW_Rect OH_WINDOW_Rect;
typedef struct Opt_Rect Opt_Rect;
typedef struct WINDOW_BaseContextPeer WINDOW_BaseContextPeer;
typedef struct WINDOW_BaseContextPeer* OH_WINDOW_BaseContext;
typedef struct Opt_BaseContext Opt_BaseContext;
typedef struct WINDOW_WindowPeer WINDOW_WindowPeer;
typedef struct WINDOW_WindowPeer* OH_WINDOW_Window;
typedef struct Opt_Window Opt_Window;
typedef struct OH_WINDOW_WindowProperties OH_WINDOW_WindowProperties;
typedef struct Opt_WindowProperties Opt_WindowProperties;
typedef struct OH_WINDOW_WindowLimits OH_WINDOW_WindowLimits;
typedef struct Opt_WindowLimits Opt_WindowLimits;
typedef struct OH_WINDOW_AvoidArea OH_WINDOW_AvoidArea;
typedef struct Opt_AvoidArea Opt_AvoidArea;
typedef struct WINDOW_Callback_Boolean_Void WINDOW_Callback_Boolean_Void;
typedef struct Opt_WINDOW_Callback_Boolean_Void Opt_WINDOW_Callback_Boolean_Void;
typedef struct WINDOW_Callback_SystemBarTintState_Void WINDOW_Callback_SystemBarTintState_Void;
typedef struct Opt_WINDOW_Callback_SystemBarTintState_Void Opt_WINDOW_Callback_SystemBarTintState_Void;
typedef struct WINDOW_AsyncCallback_Void WINDOW_AsyncCallback_Void;
typedef struct Opt_WINDOW_AsyncCallback_Void Opt_WINDOW_AsyncCallback_Void;
typedef struct WINDOW_AsyncCallback_Window_Void WINDOW_AsyncCallback_Window_Void;
typedef struct Opt_WINDOW_AsyncCallback_Window_Void Opt_WINDOW_AsyncCallback_Window_Void;
typedef struct OH_WINDOW_Configuration OH_WINDOW_Configuration;
typedef struct Opt_Configuration Opt_Configuration;
typedef struct OH_WINDOW_SystemWindowOptions OH_WINDOW_SystemWindowOptions;
typedef struct Opt_SystemWindowOptions Opt_SystemWindowOptions;
typedef struct OH_WINDOW_SubWindowOptions OH_WINDOW_SubWindowOptions;
typedef struct Opt_SubWindowOptions Opt_SubWindowOptions;
typedef struct WINDOW_Callback_Void WINDOW_Callback_Void;
typedef struct Opt_WINDOW_Callback_Void Opt_WINDOW_Callback_Void;
typedef struct WINDOW_Callback_WindowStageEventType_Void WINDOW_Callback_WindowStageEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowStageEventType_Void Opt_WINDOW_Callback_WindowStageEventType_Void;
typedef struct WINDOW_AsyncCallback_Array_Window_Void WINDOW_AsyncCallback_Array_Window_Void;
typedef struct Opt_WINDOW_AsyncCallback_Array_Window_Void Opt_WINDOW_AsyncCallback_Array_Window_Void;
typedef struct WINDOW_Callback_RectChangeOptions_Void WINDOW_Callback_RectChangeOptions_Void;
typedef struct Opt_WINDOW_Callback_RectChangeOptions_Void Opt_WINDOW_Callback_RectChangeOptions_Void;
typedef struct WINDOW_Callback_TitleButtonRect_Void WINDOW_Callback_TitleButtonRect_Void;
typedef struct Opt_WINDOW_Callback_TitleButtonRect_Void Opt_WINDOW_Callback_TitleButtonRect_Void;
typedef struct OH_WINDOW_TitleButtonRect OH_WINDOW_TitleButtonRect;
typedef struct Opt_TitleButtonRect Opt_TitleButtonRect;
typedef struct WINDOW_TransitionControllerPeer WINDOW_TransitionControllerPeer;
typedef struct WINDOW_TransitionControllerPeer* OH_WINDOW_TransitionController;
typedef struct Opt_TransitionController Opt_TransitionController;
typedef struct OH_WINDOW_TranslateOptions OH_WINDOW_TranslateOptions;
typedef struct Opt_TranslateOptions Opt_TranslateOptions;
typedef struct OH_WINDOW_RotateOptions OH_WINDOW_RotateOptions;
typedef struct Opt_RotateOptions Opt_RotateOptions;
typedef struct OH_WINDOW_ScaleOptions OH_WINDOW_ScaleOptions;
typedef struct Opt_ScaleOptions Opt_ScaleOptions;
typedef struct WINDOW_AsyncCallback_ColorSpace_Void WINDOW_AsyncCallback_ColorSpace_Void;
typedef struct Opt_WINDOW_AsyncCallback_ColorSpace_Void Opt_WINDOW_AsyncCallback_ColorSpace_Void;
typedef struct WINDOW_AsyncCallback_Boolean_Void WINDOW_AsyncCallback_Boolean_Void;
typedef struct Opt_WINDOW_AsyncCallback_Boolean_Void Opt_WINDOW_AsyncCallback_Boolean_Void;
typedef struct WINDOW_Callback_WindowStatusType_Void WINDOW_Callback_WindowStatusType_Void;
typedef struct Opt_WINDOW_Callback_WindowStatusType_Void Opt_WINDOW_Callback_WindowStatusType_Void;
typedef struct WINDOW_Callback_WindowEventType_Void WINDOW_Callback_WindowEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowEventType_Void Opt_WINDOW_Callback_WindowEventType_Void;
typedef struct WINDOW_Callback_Number_Void WINDOW_Callback_Number_Void;
typedef struct Opt_WINDOW_Callback_Number_Void Opt_WINDOW_Callback_Number_Void;
typedef struct WINDOW_Callback_AvoidAreaOptions_Void WINDOW_Callback_AvoidAreaOptions_Void;
typedef struct Opt_WINDOW_Callback_AvoidAreaOptions_Void Opt_WINDOW_Callback_AvoidAreaOptions_Void;
typedef struct WINDOW_Callback_AvoidArea_Void WINDOW_Callback_AvoidArea_Void;
typedef struct Opt_WINDOW_Callback_AvoidArea_Void Opt_WINDOW_Callback_AvoidArea_Void;
typedef struct WINDOW_Callback_Size_Void WINDOW_Callback_Size_Void;
typedef struct Opt_WINDOW_Callback_Size_Void Opt_WINDOW_Callback_Size_Void;
typedef struct OH_WINDOW_SystemBarProperties OH_WINDOW_SystemBarProperties;
typedef struct Opt_SystemBarProperties Opt_SystemBarProperties;
typedef struct WINDOW_AsyncCallback_AvoidArea_Void WINDOW_AsyncCallback_AvoidArea_Void;
typedef struct Opt_WINDOW_AsyncCallback_AvoidArea_Void Opt_WINDOW_AsyncCallback_AvoidArea_Void;
typedef struct WINDOW_AsyncCallback_WindowProperties_Void WINDOW_AsyncCallback_WindowProperties_Void;
typedef struct Opt_WINDOW_AsyncCallback_WindowProperties_Void Opt_WINDOW_AsyncCallback_WindowProperties_Void;
typedef struct WINDOW_TransitionContextPeer WINDOW_TransitionContextPeer;
typedef struct WINDOW_TransitionContextPeer* OH_WINDOW_TransitionContext;
typedef struct Opt_TransitionContext Opt_TransitionContext;
typedef struct Array_SystemBarRegionTint Array_SystemBarRegionTint;
typedef struct Opt_Array_SystemBarRegionTint Opt_Array_SystemBarRegionTint;
typedef struct Array_String Array_String;
typedef struct Opt_Array_String Opt_Array_String;
typedef struct WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Window_Opt_Array_String_Void WINDOW_Callback_Opt_Window_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void;
typedef struct Opt_Array_WindowInfo Opt_Array_WindowInfo;
typedef struct WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void;
typedef struct Opt_Array_Window Opt_Array_Window;
typedef struct WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Array_String_Void WINDOW_Callback_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_String_Void Opt_WINDOW_Callback_Opt_Array_String_Void;
typedef struct Array_Window Array_Window;
typedef struct Opt_Array_Window Opt_Array_Window;
typedef struct Array_WindowInfo Array_WindowInfo;
typedef struct Opt_Array_WindowInfo Opt_Array_WindowInfo;
typedef struct WINDOW_GlobalScope_ohos_windowPeer WINDOW_GlobalScope_ohos_windowPeer;
typedef struct WINDOW_GlobalScope_ohos_windowPeer* OH_WINDOW_GlobalScope_ohos_window;
typedef struct Opt_GlobalScope_ohos_window Opt_GlobalScope_ohos_window;
typedef struct OH_WINDOW_ExtensionWindowConfig OH_WINDOW_ExtensionWindowConfig;
typedef struct Opt_ExtensionWindowConfig Opt_ExtensionWindowConfig;
typedef struct WINDOW_WindowStagePeer WINDOW_WindowStagePeer;
typedef struct WINDOW_WindowStagePeer* OH_WINDOW_WindowStage;
typedef struct Opt_WindowStage Opt_WindowStage;
typedef struct Array_Number Array_Number;
typedef struct Opt_Array_Number Opt_Array_Number;
typedef struct Array_Array_Number Array_Array_Number;
typedef struct Opt_Array_Array_Number Opt_Array_Array_Number;
typedef struct Array_Rect Array_Rect;
typedef struct Opt_Array_Rect Opt_Array_Rect;
typedef struct Opt_String Opt_String;
typedef struct OH_WINDOW_AvoidAreaOptions OH_WINDOW_AvoidAreaOptions;
typedef struct Opt_AvoidAreaOptions Opt_AvoidAreaOptions;
typedef struct OH_WINDOW_RectChangeOptions OH_WINDOW_RectChangeOptions;
typedef struct Opt_RectChangeOptions Opt_RectChangeOptions;
typedef struct OH_WINDOW_WindowInfo OH_WINDOW_WindowInfo;
typedef struct Opt_WindowInfo Opt_WindowInfo;
typedef struct OH_WINDOW_Size OH_WINDOW_Size;
typedef struct Opt_Size Opt_Size;
typedef struct OH_WINDOW_SystemBarTintState OH_WINDOW_SystemBarTintState;
typedef struct Opt_SystemBarTintState Opt_SystemBarTintState;
typedef struct OH_WINDOW_SystemBarRegionTint OH_WINDOW_SystemBarRegionTint;
typedef struct Opt_SystemBarRegionTint Opt_SystemBarRegionTint;
typedef struct OH_WINDOW_SystemBarStyle OH_WINDOW_SystemBarStyle;
typedef struct Opt_SystemBarStyle Opt_SystemBarStyle;
typedef struct OH_WINDOW_BusinessError OH_WINDOW_BusinessError;
typedef struct Opt_BusinessError Opt_BusinessError;
typedef struct OH_WINDOW_AsyncCallback OH_WINDOW_AsyncCallback;
typedef struct Opt_AsyncCallback Opt_AsyncCallback;
typedef struct OH_WINDOW_ErrorCallback OH_WINDOW_ErrorCallback;
typedef struct Opt_ErrorCallback Opt_ErrorCallback;
typedef struct OH_WINDOW_Callback OH_WINDOW_Callback;
typedef struct Opt_Callback Opt_Callback;
typedef enum OH_WINDOW_window_WindowType {
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_APP = 0,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_SYSTEM_ALERT = 1,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_INPUT_METHOD = 2,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_STATUS_BAR = 3,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_PANEL = 4,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_KEYGUARD = 5,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_VOLUME_OVERLAY = 6,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_NAVIGATION_BAR = 7,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_FLOAT = 8,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_WALLPAPER = 9,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_DESKTOP = 10,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_LAUNCHER_RECENT = 11,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_LAUNCHER_DOCK = 12,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_VOICE_INTERACTION = 13,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_POINTER = 14,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_FLOAT_CAMERA = 15,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_DIALOG = 16,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_SCREENSHOT = 17,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_SYSTEM_TOAST = 18,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_DIVIDER = 19,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_GLOBAL_SEARCH = 20,
    OH_WINDOW_WINDOW_WINDOW_TYPE_TYPE_HANDWRITE = 21,
} OH_WINDOW_window_WindowType;
typedef struct Opt_window_WindowType {
    OH_Tag tag;
    OH_WINDOW_window_WindowType value;
} Opt_window_WindowType;
typedef enum OH_WINDOW_window_ModalityType {
    OH_WINDOW_WINDOW_MODALITY_TYPE_WINDOW_MODALITY = 0,
    OH_WINDOW_WINDOW_MODALITY_TYPE_APPLICATION_MODALITY = 1,
} OH_WINDOW_window_ModalityType;
typedef struct Opt_window_ModalityType {
    OH_Tag tag;
    OH_WINDOW_window_ModalityType value;
} Opt_window_ModalityType;
typedef enum OH_WINDOW_window_ColorSpace {
    OH_WINDOW_WINDOW_COLOR_SPACE_DEFAULT = 0,
    OH_WINDOW_WINDOW_COLOR_SPACE_WIDE_GAMUT = 1,
} OH_WINDOW_window_ColorSpace;
typedef struct Opt_window_ColorSpace {
    OH_Tag tag;
    OH_WINDOW_window_ColorSpace value;
} Opt_window_ColorSpace;
typedef enum OH_WINDOW_window_WindowLayoutMode {
    OH_WINDOW_WINDOW_WINDOW_LAYOUT_MODE_WINDOW_LAYOUT_MODE_CASCADE = 0,
    OH_WINDOW_WINDOW_WINDOW_LAYOUT_MODE_WINDOW_LAYOUT_MODE_TILE = 1,
} OH_WINDOW_window_WindowLayoutMode;
typedef struct Opt_window_WindowLayoutMode {
    OH_Tag tag;
    OH_WINDOW_window_WindowLayoutMode value;
} Opt_window_WindowLayoutMode;
typedef enum OH_WINDOW_window_ExtensionWindowAttribute {
    OH_WINDOW_WINDOW_EXTENSION_WINDOW_ATTRIBUTE_SYSTEM_WINDOW = 0,
    OH_WINDOW_WINDOW_EXTENSION_WINDOW_ATTRIBUTE_SUB_WINDOW = 1,
} OH_WINDOW_window_ExtensionWindowAttribute;
typedef struct Opt_window_ExtensionWindowAttribute {
    OH_Tag tag;
    OH_WINDOW_window_ExtensionWindowAttribute value;
} Opt_window_ExtensionWindowAttribute;
typedef enum OH_WINDOW_window_WindowStatusType {
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_UNDEFINED = 0,
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_FULL_SCREEN = 1,
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_MAXIMIZE = 2,
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_MINIMIZE = 3,
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_FLOATING = 4,
    OH_WINDOW_WINDOW_WINDOW_STATUS_TYPE_SPLIT_SCREEN = 5,
} OH_WINDOW_window_WindowStatusType;
typedef struct Opt_window_WindowStatusType {
    OH_Tag tag;
    OH_WINDOW_window_WindowStatusType value;
} Opt_window_WindowStatusType;
typedef enum OH_WINDOW_window_MaximizePresentation {
    OH_WINDOW_WINDOW_MAXIMIZE_PRESENTATION_FOLLOW_APP_IMMERSIVE_SETTING = 0,
    OH_WINDOW_WINDOW_MAXIMIZE_PRESENTATION_EXIT_IMMERSIVE = 1,
    OH_WINDOW_WINDOW_MAXIMIZE_PRESENTATION_ENTER_IMMERSIVE = 2,
    OH_WINDOW_WINDOW_MAXIMIZE_PRESENTATION_ENTER_IMMERSIVE_DISABLE_TITLE_AND_DOCK_HOVER = 3,
} OH_WINDOW_window_MaximizePresentation;
typedef struct Opt_window_MaximizePresentation {
    OH_Tag tag;
    OH_WINDOW_window_MaximizePresentation value;
} Opt_window_MaximizePresentation;
typedef enum OH_WINDOW_window_BlurStyle {
    OH_WINDOW_WINDOW_BLUR_STYLE_OFF = 0,
    OH_WINDOW_WINDOW_BLUR_STYLE_THIN = 1,
    OH_WINDOW_WINDOW_BLUR_STYLE_REGULAR = 2,
    OH_WINDOW_WINDOW_BLUR_STYLE_THICK = 3,
} OH_WINDOW_window_BlurStyle;
typedef struct Opt_window_BlurStyle {
    OH_Tag tag;
    OH_WINDOW_window_BlurStyle value;
} Opt_window_BlurStyle;
typedef enum OH_WINDOW_window_Orientation {
    OH_WINDOW_WINDOW_ORIENTATION_UNSPECIFIED = 0,
    OH_WINDOW_WINDOW_ORIENTATION_PORTRAIT = 1,
    OH_WINDOW_WINDOW_ORIENTATION_LANDSCAPE = 2,
    OH_WINDOW_WINDOW_ORIENTATION_PORTRAIT_INVERTED = 3,
    OH_WINDOW_WINDOW_ORIENTATION_LANDSCAPE_INVERTED = 4,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION = 5,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_PORTRAIT = 6,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_LANDSCAPE = 7,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_RESTRICTED = 8,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_PORTRAIT_RESTRICTED = 9,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_LANDSCAPE_RESTRICTED = 10,
    OH_WINDOW_WINDOW_ORIENTATION_LOCKED = 11,
    OH_WINDOW_WINDOW_ORIENTATION_AUTO_ROTATION_UNSPECIFIED = 12,
    OH_WINDOW_WINDOW_ORIENTATION_USER_ROTATION_PORTRAIT = 13,
    OH_WINDOW_WINDOW_ORIENTATION_USER_ROTATION_LANDSCAPE = 14,
    OH_WINDOW_WINDOW_ORIENTATION_USER_ROTATION_PORTRAIT_INVERTED = 15,
    OH_WINDOW_WINDOW_ORIENTATION_USER_ROTATION_LANDSCAPE_INVERTED = 16,
    OH_WINDOW_WINDOW_ORIENTATION_FOLLOW_DESKTOP = 17,
} OH_WINDOW_window_Orientation;
typedef struct Opt_window_Orientation {
    OH_Tag tag;
    OH_WINDOW_window_Orientation value;
} Opt_window_Orientation;
typedef enum OH_WINDOW_window_AvoidAreaType {
    OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_SYSTEM = 0,
    OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_CUTOUT = 1,
    OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_SYSTEM_GESTURE = 2,
    OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_KEYBOARD = 3,
    OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_NAVIGATION_INDICATOR = 4,
} OH_WINDOW_window_AvoidAreaType;
typedef struct Opt_window_AvoidAreaType {
    OH_Tag tag;
    OH_WINDOW_window_AvoidAreaType value;
} Opt_window_AvoidAreaType;
typedef enum OH_WINDOW_window_WindowMode {
    OH_WINDOW_WINDOW_WINDOW_MODE_UNDEFINED = 1,
    OH_WINDOW_WINDOW_WINDOW_MODE_FULLSCREEN = 2,
    OH_WINDOW_WINDOW_WINDOW_MODE_PRIMARY = 3,
    OH_WINDOW_WINDOW_WINDOW_MODE_SECONDARY = 4,
    OH_WINDOW_WINDOW_WINDOW_MODE_FLOATING = 5,
} OH_WINDOW_window_WindowMode;
typedef struct Opt_window_WindowMode {
    OH_Tag tag;
    OH_WINDOW_window_WindowMode value;
} Opt_window_WindowMode;
typedef enum OH_WINDOW_window_RectChangeReason {
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_UNDEFINED = 0,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_MAXIMIZE = 1,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_RECOVER = 2,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_MOVE = 3,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_DRAG = 4,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_DRAG_START = 5,
    OH_WINDOW_WINDOW_RECT_CHANGE_REASON_DRAG_END = 6,
} OH_WINDOW_window_RectChangeReason;
typedef struct Opt_window_RectChangeReason {
    OH_Tag tag;
    OH_WINDOW_window_RectChangeReason value;
} Opt_window_RectChangeReason;
typedef enum OH_WINDOW_window_WindowStageEventType {
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_SHOWN = 1,
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_ACTIVE = 2,
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_INACTIVE = 3,
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_HIDDEN = 4,
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_RESUMED = 5,
    OH_WINDOW_WINDOW_WINDOW_STAGE_EVENT_TYPE_PAUSED = 6,
} OH_WINDOW_window_WindowStageEventType;
typedef struct Opt_window_WindowStageEventType {
    OH_Tag tag;
    OH_WINDOW_window_WindowStageEventType value;
} Opt_window_WindowStageEventType;
typedef enum OH_WINDOW_window_WindowEventType {
    OH_WINDOW_WINDOW_WINDOW_EVENT_TYPE_WINDOW_SHOWN = 1,
    OH_WINDOW_WINDOW_WINDOW_EVENT_TYPE_WINDOW_ACTIVE = 2,
    OH_WINDOW_WINDOW_WINDOW_EVENT_TYPE_WINDOW_INACTIVE = 3,
    OH_WINDOW_WINDOW_WINDOW_EVENT_TYPE_WINDOW_HIDDEN = 4,
    OH_WINDOW_WINDOW_WINDOW_EVENT_TYPE_WINDOW_DESTROYED = 7,
} OH_WINDOW_window_WindowEventType;
typedef struct Opt_window_WindowEventType {
    OH_Tag tag;
    OH_WINDOW_window_WindowEventType value;
} Opt_window_WindowEventType;
typedef struct Opt_Int32 {
    OH_Tag tag;
    OH_Int32 value;
} Opt_Int32;
typedef struct Opt_Number {
    OH_Tag tag;
    OH_Number value;
} Opt_Number;
typedef struct Opt_Boolean {
    OH_Tag tag;
    OH_Boolean value;
} Opt_Boolean;
typedef struct OH_WINDOW_Rect {
    OH_Number left;
    OH_Number top;
    OH_Number width;
    OH_Number height;
} OH_WINDOW_Rect;
typedef struct Opt_Rect {
    OH_Tag tag;
    OH_WINDOW_Rect value;
} Opt_Rect;
typedef struct Opt_String {
    OH_Tag tag;
    OH_String value;
} Opt_String;
typedef struct Opt_BaseContext {
    OH_Tag tag;
    OH_WINDOW_BaseContext value;
} Opt_BaseContext;
typedef struct Opt_Window {
    OH_Tag tag;
    OH_WINDOW_Window value;
} Opt_Window;
typedef struct OH_WINDOW_WindowProperties {
    OH_WINDOW_Rect windowRect;
    OH_WINDOW_Rect drawableRect;
    OH_WINDOW_window_WindowType type;
    OH_Boolean isFullScreen;
    OH_Boolean isLayoutFullScreen;
    OH_Boolean focusable;
    OH_Boolean touchable;
    OH_Number brightness;
    OH_Number dimBehindValue;
    OH_Boolean isKeepScreenOn;
    OH_Boolean isPrivacyMode;
    OH_Boolean isRoundCorner;
    OH_Boolean isTransparent;
    OH_Number id;
    Opt_Number displayId;
} OH_WINDOW_WindowProperties;
typedef struct Opt_WindowProperties {
    OH_Tag tag;
    OH_WINDOW_WindowProperties value;
} Opt_WindowProperties;
typedef struct OH_WINDOW_WindowLimits {
    Opt_Number maxWidth;
    Opt_Number maxHeight;
    Opt_Number minWidth;
    Opt_Number minHeight;
} OH_WINDOW_WindowLimits;
typedef struct Opt_WindowLimits {
    OH_Tag tag;
    OH_WINDOW_WindowLimits value;
} Opt_WindowLimits;
typedef struct OH_WINDOW_AvoidArea {
    OH_Boolean visible;
    OH_WINDOW_Rect leftRect;
    OH_WINDOW_Rect topRect;
    OH_WINDOW_Rect rightRect;
    OH_WINDOW_Rect bottomRect;
} OH_WINDOW_AvoidArea;
typedef struct Opt_AvoidArea {
    OH_Tag tag;
    OH_WINDOW_AvoidArea value;
} Opt_AvoidArea;
typedef struct WINDOW_Callback_Boolean_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_Boolean parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_Boolean parameter);
} WINDOW_Callback_Boolean_Void;
typedef struct Opt_WINDOW_Callback_Boolean_Void {
    OH_Tag tag;
    WINDOW_Callback_Boolean_Void value;
} Opt_WINDOW_Callback_Boolean_Void;
typedef struct WINDOW_Callback_SystemBarTintState_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_SystemBarTintState parameter);
} WINDOW_Callback_SystemBarTintState_Void;
typedef struct Opt_WINDOW_Callback_SystemBarTintState_Void {
    OH_Tag tag;
    WINDOW_Callback_SystemBarTintState_Void value;
} Opt_WINDOW_Callback_SystemBarTintState_Void;
typedef struct WINDOW_AsyncCallback_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId);
} WINDOW_AsyncCallback_Void;
typedef struct Opt_WINDOW_AsyncCallback_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_Void value;
} Opt_WINDOW_AsyncCallback_Void;
typedef struct WINDOW_AsyncCallback_Window_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_Window result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_Window result);
} WINDOW_AsyncCallback_Window_Void;
typedef struct Opt_WINDOW_AsyncCallback_Window_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_Window_Void value;
} Opt_WINDOW_AsyncCallback_Window_Void;
typedef struct OH_WINDOW_Configuration {
    OH_String name;
    OH_WINDOW_window_WindowType windowType;
    Opt_BaseContext ctx;
    Opt_Number displayId;
    Opt_Number parentId;
    Opt_Boolean decorEnabled;
    Opt_String title;
} OH_WINDOW_Configuration;
typedef struct Opt_Configuration {
    OH_Tag tag;
    OH_WINDOW_Configuration value;
} Opt_Configuration;
typedef struct OH_WINDOW_SystemWindowOptions {
    OH_WINDOW_window_WindowType windowType;
} OH_WINDOW_SystemWindowOptions;
typedef struct Opt_SystemWindowOptions {
    OH_Tag tag;
    OH_WINDOW_SystemWindowOptions value;
} Opt_SystemWindowOptions;
typedef struct OH_WINDOW_SubWindowOptions {
    OH_String title;
    OH_Boolean decorEnabled;
    Opt_Boolean isModal;
    Opt_Boolean isTopmost;
    Opt_window_ModalityType modalityType;
} OH_WINDOW_SubWindowOptions;
typedef struct Opt_SubWindowOptions {
    OH_Tag tag;
    OH_WINDOW_SubWindowOptions value;
} Opt_SubWindowOptions;
typedef struct WINDOW_Callback_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId);
} WINDOW_Callback_Void;
typedef struct Opt_WINDOW_Callback_Void {
    OH_Tag tag;
    WINDOW_Callback_Void value;
} Opt_WINDOW_Callback_Void;
typedef struct WINDOW_Callback_WindowStageEventType_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_WindowStageEventType parameter);
} WINDOW_Callback_WindowStageEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowStageEventType_Void {
    OH_Tag tag;
    WINDOW_Callback_WindowStageEventType_Void value;
} Opt_WINDOW_Callback_WindowStageEventType_Void;
typedef struct Opt_CustomObject {
    OH_Tag tag;
    OH_CustomObject value;
} Opt_CustomObject;
typedef struct WINDOW_AsyncCallback_Array_Window_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Array_Window result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Array_Window result);
} WINDOW_AsyncCallback_Array_Window_Void;
typedef struct Opt_WINDOW_AsyncCallback_Array_Window_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_Array_Window_Void value;
} Opt_WINDOW_AsyncCallback_Array_Window_Void;
typedef struct WINDOW_Callback_RectChangeOptions_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_RectChangeOptions parameter);
} WINDOW_Callback_RectChangeOptions_Void;
typedef struct Opt_WINDOW_Callback_RectChangeOptions_Void {
    OH_Tag tag;
    WINDOW_Callback_RectChangeOptions_Void value;
} Opt_WINDOW_Callback_RectChangeOptions_Void;
typedef struct WINDOW_Callback_TitleButtonRect_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_TitleButtonRect parameter);
} WINDOW_Callback_TitleButtonRect_Void;
typedef struct Opt_WINDOW_Callback_TitleButtonRect_Void {
    OH_Tag tag;
    WINDOW_Callback_TitleButtonRect_Void value;
} Opt_WINDOW_Callback_TitleButtonRect_Void;
typedef struct OH_WINDOW_TitleButtonRect {
    OH_Number right;
    OH_Number top;
    OH_Number width;
    OH_Number height;
} OH_WINDOW_TitleButtonRect;
typedef struct Opt_TitleButtonRect {
    OH_Tag tag;
    OH_WINDOW_TitleButtonRect value;
} Opt_TitleButtonRect;
typedef struct Opt_TransitionController {
    OH_Tag tag;
    OH_WINDOW_TransitionController value;
} Opt_TransitionController;
typedef struct OH_WINDOW_TranslateOptions {
    Opt_Number x;
    Opt_Number y;
    Opt_Number z;
} OH_WINDOW_TranslateOptions;
typedef struct Opt_TranslateOptions {
    OH_Tag tag;
    OH_WINDOW_TranslateOptions value;
} Opt_TranslateOptions;
typedef struct OH_WINDOW_RotateOptions {
    Opt_Number x;
    Opt_Number y;
    Opt_Number z;
    Opt_Number pivotX;
    Opt_Number pivotY;
} OH_WINDOW_RotateOptions;
typedef struct Opt_RotateOptions {
    OH_Tag tag;
    OH_WINDOW_RotateOptions value;
} Opt_RotateOptions;
typedef struct OH_WINDOW_ScaleOptions {
    Opt_Number x;
    Opt_Number y;
    Opt_Number pivotX;
    Opt_Number pivotY;
} OH_WINDOW_ScaleOptions;
typedef struct Opt_ScaleOptions {
    OH_Tag tag;
    OH_WINDOW_ScaleOptions value;
} Opt_ScaleOptions;
typedef struct WINDOW_AsyncCallback_ColorSpace_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_ColorSpace result);
} WINDOW_AsyncCallback_ColorSpace_Void;
typedef struct Opt_WINDOW_AsyncCallback_ColorSpace_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_ColorSpace_Void value;
} Opt_WINDOW_AsyncCallback_ColorSpace_Void;
typedef struct WINDOW_AsyncCallback_Boolean_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_Boolean result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_Boolean result);
} WINDOW_AsyncCallback_Boolean_Void;
typedef struct Opt_WINDOW_AsyncCallback_Boolean_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_Boolean_Void value;
} Opt_WINDOW_AsyncCallback_Boolean_Void;
typedef struct WINDOW_Callback_WindowStatusType_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter);
} WINDOW_Callback_WindowStatusType_Void;
typedef struct Opt_WINDOW_Callback_WindowStatusType_Void {
    OH_Tag tag;
    WINDOW_Callback_WindowStatusType_Void value;
} Opt_WINDOW_Callback_WindowStatusType_Void;
typedef struct WINDOW_Callback_WindowEventType_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter);
} WINDOW_Callback_WindowEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowEventType_Void {
    OH_Tag tag;
    WINDOW_Callback_WindowEventType_Void value;
} Opt_WINDOW_Callback_WindowEventType_Void;
typedef struct WINDOW_Callback_Number_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_Number parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_Number parameter);
} WINDOW_Callback_Number_Void;
typedef struct Opt_WINDOW_Callback_Number_Void {
    OH_Tag tag;
    WINDOW_Callback_Number_Void value;
} Opt_WINDOW_Callback_Number_Void;
typedef struct WINDOW_Callback_AvoidAreaOptions_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_AvoidAreaOptions parameter);
} WINDOW_Callback_AvoidAreaOptions_Void;
typedef struct Opt_WINDOW_Callback_AvoidAreaOptions_Void {
    OH_Tag tag;
    WINDOW_Callback_AvoidAreaOptions_Void value;
} Opt_WINDOW_Callback_AvoidAreaOptions_Void;
typedef struct WINDOW_Callback_AvoidArea_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea parameter);
} WINDOW_Callback_AvoidArea_Void;
typedef struct Opt_WINDOW_Callback_AvoidArea_Void {
    OH_Tag tag;
    WINDOW_Callback_AvoidArea_Void value;
} Opt_WINDOW_Callback_AvoidArea_Void;
typedef struct WINDOW_Callback_Size_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_Size parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_Size parameter);
} WINDOW_Callback_Size_Void;
typedef struct Opt_WINDOW_Callback_Size_Void {
    OH_Tag tag;
    WINDOW_Callback_Size_Void value;
} Opt_WINDOW_Callback_Size_Void;
typedef struct OH_WINDOW_SystemBarProperties {
    Opt_String statusBarColor;
    Opt_Boolean isStatusBarLightIcon;
    Opt_String statusBarContentColor;
    Opt_String navigationBarColor;
    Opt_Boolean isNavigationBarLightIcon;
    Opt_String navigationBarContentColor;
    Opt_Boolean enableStatusBarAnimation;
    Opt_Boolean enableNavigationBarAnimation;
} OH_WINDOW_SystemBarProperties;
typedef struct Opt_SystemBarProperties {
    OH_Tag tag;
    OH_WINDOW_SystemBarProperties value;
} Opt_SystemBarProperties;
typedef struct WINDOW_AsyncCallback_AvoidArea_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_AvoidArea result);
} WINDOW_AsyncCallback_AvoidArea_Void;
typedef struct Opt_WINDOW_AsyncCallback_AvoidArea_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_AvoidArea_Void value;
} Opt_WINDOW_AsyncCallback_AvoidArea_Void;
typedef struct WINDOW_AsyncCallback_WindowProperties_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_WindowProperties result);
} WINDOW_AsyncCallback_WindowProperties_Void;
typedef struct Opt_WINDOW_AsyncCallback_WindowProperties_Void {
    OH_Tag tag;
    WINDOW_AsyncCallback_WindowProperties_Void value;
} Opt_WINDOW_AsyncCallback_WindowProperties_Void;
typedef struct Opt_TransitionContext {
    OH_Tag tag;
    OH_WINDOW_TransitionContext value;
} Opt_TransitionContext;
typedef struct Array_SystemBarRegionTint {
    OH_WINDOW_SystemBarRegionTint* array;
    OH_Int32 length;
} Array_SystemBarRegionTint;
typedef struct Opt_Array_SystemBarRegionTint {
    OH_Tag tag;
    Array_SystemBarRegionTint value;
} Opt_Array_SystemBarRegionTint;
typedef struct Array_String {
    OH_String* array;
    OH_Int32 length;
} Array_String;
typedef struct Opt_Array_String {
    OH_Tag tag;
    Array_String value;
} Opt_Array_String;
typedef struct WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_WindowProperties value, const Opt_Array_String error);
} WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_WindowLimits value, const Opt_Array_String error);
} WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Window_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_Window value, const Opt_Array_String error);
} WINDOW_Callback_Opt_Window_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_Window_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_Window_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_window_ColorSpace value, const Opt_Array_String error);
} WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_Boolean value, const Opt_Array_String error);
} WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_AvoidArea value, const Opt_Array_String error);
} WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_Array_WindowInfo value, const Opt_Array_String error);
} WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_Array_Window value, const Opt_Array_String error);
} WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void;
typedef struct WINDOW_Callback_Opt_Array_String_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const Opt_Array_String error);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const Opt_Array_String error);
} WINDOW_Callback_Opt_Array_String_Void;
typedef struct Opt_WINDOW_Callback_Opt_Array_String_Void {
    OH_Tag tag;
    WINDOW_Callback_Opt_Array_String_Void value;
} Opt_WINDOW_Callback_Opt_Array_String_Void;
typedef struct Array_Window {
    OH_WINDOW_Window* array;
    OH_Int32 length;
} Array_Window;
typedef struct Opt_Array_Window {
    OH_Tag tag;
    Array_Window value;
} Opt_Array_Window;
typedef struct Array_WindowInfo {
    OH_WINDOW_WindowInfo* array;
    OH_Int32 length;
} Array_WindowInfo;
typedef struct Opt_Array_WindowInfo {
    OH_Tag tag;
    Array_WindowInfo value;
} Opt_Array_WindowInfo;
typedef struct Opt_GlobalScope_ohos_window {
    OH_Tag tag;
    OH_WINDOW_GlobalScope_ohos_window value;
} Opt_GlobalScope_ohos_window;
typedef struct OH_WINDOW_ExtensionWindowConfig {
    OH_String windowName;
    OH_WINDOW_window_ExtensionWindowAttribute windowAttribute;
    OH_WINDOW_Rect windowRect;
    Opt_SubWindowOptions subWindowOptions;
    Opt_SystemWindowOptions systemWindowOptions;
} OH_WINDOW_ExtensionWindowConfig;
typedef struct Opt_ExtensionWindowConfig {
    OH_Tag tag;
    OH_WINDOW_ExtensionWindowConfig value;
} Opt_ExtensionWindowConfig;
typedef struct Opt_WindowStage {
    OH_Tag tag;
    OH_WINDOW_WindowStage value;
} Opt_WindowStage;
typedef struct Array_Number {
    OH_Number* array;
    OH_Int32 length;
} Array_Number;
typedef struct Opt_Array_Number {
    OH_Tag tag;
    Array_Number value;
} Opt_Array_Number;
typedef struct Array_Array_Number {
    Array_Number* array;
    OH_Int32 length;
} Array_Array_Number;
typedef struct Opt_Array_Array_Number {
    OH_Tag tag;
    Array_Array_Number value;
} Opt_Array_Array_Number;
typedef struct Array_Rect {
    OH_WINDOW_Rect* array;
    OH_Int32 length;
} Array_Rect;
typedef struct Opt_Array_Rect {
    OH_Tag tag;
    Array_Rect value;
} Opt_Array_Rect;
typedef struct OH_WINDOW_AvoidAreaOptions {
    OH_WINDOW_window_AvoidAreaType type;
    OH_WINDOW_AvoidArea area;
} OH_WINDOW_AvoidAreaOptions;
typedef struct Opt_AvoidAreaOptions {
    OH_Tag tag;
    OH_WINDOW_AvoidAreaOptions value;
} Opt_AvoidAreaOptions;
typedef struct OH_WINDOW_RectChangeOptions {
    OH_WINDOW_Rect rect;
    OH_WINDOW_window_RectChangeReason reason;
} OH_WINDOW_RectChangeOptions;
typedef struct Opt_RectChangeOptions {
    OH_Tag tag;
    OH_WINDOW_RectChangeOptions value;
} Opt_RectChangeOptions;
typedef struct OH_WINDOW_WindowInfo {
    OH_WINDOW_Rect rect;
    OH_String bundleName;
    OH_String abilityName;
    OH_Number windowId;
    OH_WINDOW_window_WindowStatusType windowStatusType;
} OH_WINDOW_WindowInfo;
typedef struct Opt_WindowInfo {
    OH_Tag tag;
    OH_WINDOW_WindowInfo value;
} Opt_WindowInfo;
typedef struct OH_WINDOW_Size {
    OH_Number width;
    OH_Number height;
} OH_WINDOW_Size;
typedef struct Opt_Size {
    OH_Tag tag;
    OH_WINDOW_Size value;
} Opt_Size;
typedef struct OH_WINDOW_SystemBarTintState {
    OH_Number displayId;
    Array_SystemBarRegionTint regionTint;
} OH_WINDOW_SystemBarTintState;
typedef struct Opt_SystemBarTintState {
    OH_Tag tag;
    OH_WINDOW_SystemBarTintState value;
} Opt_SystemBarTintState;
typedef struct OH_WINDOW_SystemBarRegionTint {
    OH_WINDOW_window_WindowType type;
    Opt_Boolean isEnable;
    Opt_Rect region;
    Opt_String backgroundColor;
    Opt_String contentColor;
} OH_WINDOW_SystemBarRegionTint;
typedef struct Opt_SystemBarRegionTint {
    OH_Tag tag;
    OH_WINDOW_SystemBarRegionTint value;
} Opt_SystemBarRegionTint;
typedef struct OH_WINDOW_SystemBarStyle {
    Opt_String statusBarContentColor;
} OH_WINDOW_SystemBarStyle;
typedef struct Opt_SystemBarStyle {
    OH_Tag tag;
    OH_WINDOW_SystemBarStyle value;
} Opt_SystemBarStyle;
typedef struct OH_WINDOW_BusinessError {
    OH_Number code;
    Opt_CustomObject data;
} OH_WINDOW_BusinessError;
typedef struct Opt_BusinessError {
    OH_Tag tag;
    OH_WINDOW_BusinessError value;
} Opt_BusinessError;
typedef struct OH_WINDOW_AsyncCallback {
    void *handle;
} OH_WINDOW_AsyncCallback;
typedef struct Opt_AsyncCallback {
    OH_Tag tag;
    OH_WINDOW_AsyncCallback value;
} Opt_AsyncCallback;
typedef struct OH_WINDOW_ErrorCallback {
    void *handle;
} OH_WINDOW_ErrorCallback;
typedef struct Opt_ErrorCallback {
    OH_Tag tag;
    OH_WINDOW_ErrorCallback value;
} Opt_ErrorCallback;
typedef struct OH_WINDOW_Callback {
    void *handle;
} OH_WINDOW_Callback;
typedef struct Opt_Callback {
    OH_Tag tag;
    OH_WINDOW_Callback value;
} Opt_Callback;
struct OH_WINDOW_BaseContextHandleOpaque;
typedef struct OH_WINDOW_BaseContextHandleOpaque* OH_WINDOW_BaseContextHandle;
typedef struct OH_WINDOW_BaseContextModifier {
    OH_WINDOW_BaseContextHandle (*construct)();
    void (*destruct)(OH_WINDOW_BaseContextHandle thiz);
    OH_Boolean (*getStageMode)(OH_NativePointer thisPtr);
    void (*setStageMode)(OH_NativePointer thisPtr, OH_Boolean value);
} OH_WINDOW_BaseContextModifier;
struct OH_WINDOW_TransitionContextHandleOpaque;
typedef struct OH_WINDOW_TransitionContextHandleOpaque* OH_WINDOW_TransitionContextHandle;
typedef struct OH_WINDOW_TransitionContextModifier {
    OH_WINDOW_TransitionContextHandle (*construct)();
    void (*destruct)(OH_WINDOW_TransitionContextHandle thiz);
    void (*completeTransition)(OH_NativePointer thisPtr, OH_Boolean isCompleted);
    OH_NativePointer (*getToWindow)(OH_NativePointer thisPtr);
    void (*setToWindow)(OH_NativePointer thisPtr, OH_WINDOW_Window value);
} OH_WINDOW_TransitionContextModifier;
struct OH_WINDOW_TransitionControllerHandleOpaque;
typedef struct OH_WINDOW_TransitionControllerHandleOpaque* OH_WINDOW_TransitionControllerHandle;
typedef struct OH_WINDOW_TransitionControllerModifier {
    OH_WINDOW_TransitionControllerHandle (*construct)();
    void (*destruct)(OH_WINDOW_TransitionControllerHandle thiz);
    void (*animationForShown)(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context);
    void (*animationForHidden)(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context);
} OH_WINDOW_TransitionControllerModifier;
struct OH_WINDOW_WindowHandleOpaque;
typedef struct OH_WINDOW_WindowHandleOpaque* OH_WINDOW_WindowHandle;
typedef struct OH_WINDOW_WindowModifier {
    OH_WINDOW_WindowHandle (*construct)();
    void (*destruct)(OH_WINDOW_WindowHandle thiz);
    void (*hide0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*hide1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*hideWithAnimation0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*hideWithAnimation1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*show0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*show1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*showWindow0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*showWindow1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*showWithAnimation0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*showWithAnimation1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*destroy0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*destroy1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*destroyWindow0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*destroyWindow1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*moveTo0)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*moveTo1)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_);
    void (*moveWindowTo0)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*moveWindowTo1)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_);
    void (*moveWindowToAsync)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*moveWindowToGlobal)(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*resetSize0)(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*resetSize1)(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_);
    void (*resize0)(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*resize1)(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_);
    void (*resizeAsync)(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowType0)(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowType1)(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowMode0)(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowMode1)(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_AsyncCallback_Void* callback_);
    void (*getProperties0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_WindowProperties_Void* callback_);
    OH_WINDOW_Rect (*getGlobalRect)(OH_NativePointer thisPtr);
    void (*getProperties1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_WINDOW_WindowProperties (*getWindowProperties)(OH_NativePointer thisPtr);
    void (*getAvoidArea0)(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_AsyncCallback_AvoidArea_Void* callback_);
    void (*getAvoidArea1)(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_WINDOW_AvoidArea (*getWindowAvoidArea)(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type);
    void (*setFullScreen0)(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_AsyncCallback_Void* callback_);
    void (*setFullScreen1)(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setLayoutFullScreen0)(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_);
    void (*setLayoutFullScreen1)(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowLayoutFullScreen0)(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowLayoutFullScreen1)(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setSystemBarEnable0)(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_);
    void (*setSystemBarEnable1)(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowSystemBarEnable0)(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowSystemBarEnable1)(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setSpecificSystemBarEnabled)(OH_NativePointer thisPtr, const OH_String* name, OH_Boolean enable, const Opt_Boolean* enableAnimation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setSystemBarProperties0)(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_);
    void (*setSystemBarProperties1)(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowSystemBarProperties0)(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowSystemBarProperties1)(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_WINDOW_SystemBarProperties (*getWindowSystemBarProperties)(OH_NativePointer thisPtr);
    void (*setGestureBackEnabled)(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_Boolean (*isGestureBackEnabled)(OH_NativePointer thisPtr);
    void (*setPreferredOrientation0)(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setPreferredOrientation1)(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_AsyncCallback_Void* callback_);
    OH_WINDOW_window_Orientation (*getPreferredOrientation)(OH_NativePointer thisPtr);
    void (*loadContent0)(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContent1)(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*loadContent2)(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContent3)(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setUIContent0)(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
    void (*setUIContent1)(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*loadContentByName0)(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContentByName1)(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContentByName2)(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*isShowing0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
    void (*isShowing1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_Boolean (*isWindowShowing)(OH_NativePointer thisPtr);
    void (*onWindowSizeChange)(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_);
    void (*offWindowSizeChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_);
    void (*onSystemAvoidAreaChange)(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidArea_Void* callback_);
    void (*offSystemAvoidAreaChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidArea_Void* callback_);
    void (*onAvoidAreaChange)(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidAreaOptions_Void* callback_);
    void (*offAvoidAreaChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidAreaOptions_Void* callback_);
    void (*onKeyboardHeightChange)(OH_NativePointer thisPtr, const WINDOW_Callback_Number_Void* callback_);
    void (*offKeyboardHeightChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Number_Void* callback_);
    void (*onTouchOutside)(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
    void (*offTouchOutside)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*onWindowVisibilityChange)(OH_NativePointer thisPtr, const WINDOW_Callback_Boolean_Void* callback_);
    void (*offWindowVisibilityChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Boolean_Void* callback_);
    void (*onNoInteractionDetected)(OH_NativePointer thisPtr, const OH_Number* timeout, const WINDOW_Callback_Void* callback_);
    void (*offNoInteractionDetected)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*onScreenshot)(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
    void (*offScreenshot)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*onDialogTargetTouch)(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
    void (*offDialogTargetTouch)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*onWindowEvent)(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_);
    void (*offWindowEvent)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_);
    void (*onWindowStatusChange)(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_);
    void (*offWindowStatusChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_);
    void (*onSubWindowClose)(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
    void (*offSubWindowClose)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*setDialogBackGestureEnabled)(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*isSupportWideGamut0)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*isSupportWideGamut1)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
    void (*isWindowSupportWideGamut0)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*isWindowSupportWideGamut1)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_);
    void (*setColorSpace0)(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setColorSpace1)(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowColorSpace0)(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowColorSpace1)(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_);
    void (*getColorSpace0)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getColorSpace1)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_ColorSpace_Void* callback_);
    OH_WINDOW_window_ColorSpace (*getWindowColorSpace)(OH_NativePointer thisPtr);
    void (*setBackgroundColor0)(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setBackgroundColor1)(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowBackgroundColor)(OH_NativePointer thisPtr, const OH_String* color);
    void (*setBrightness0)(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setBrightness1)(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_);
    void (*setTopmost)(OH_NativePointer thisPtr, OH_Boolean isTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowTopmost)(OH_NativePointer thisPtr, OH_Boolean isWindowTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowBrightness0)(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowBrightness1)(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_);
    void (*setDimBehind0)(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_AsyncCallback_Void* callback_);
    void (*setDimBehind1)(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setFocusable0)(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setFocusable1)(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowFocusable0)(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowFocusable1)(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_);
    void (*requestFocus)(OH_NativePointer thisPtr, OH_Boolean isFocused, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setKeepScreenOn0)(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setKeepScreenOn1)(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowKeepScreenOn0)(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowKeepScreenOn1)(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWakeUpScreen)(OH_NativePointer thisPtr, OH_Boolean wakeUp);
    void (*setOutsideTouchable0)(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setOutsideTouchable1)(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setPrivacyMode0)(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setPrivacyMode1)(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowPrivacyMode0)(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowPrivacyMode1)(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_);
    void (*setSnapshotSkip)(OH_NativePointer thisPtr, OH_Boolean isSkip);
    void (*setTouchable0)(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setTouchable1)(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowTouchable0)(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowTouchable1)(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setHandwritingFlag)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setForbidSplitMove0)(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_AsyncCallback_Void* callback_);
    void (*setForbidSplitMove1)(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*opacity)(OH_NativePointer thisPtr, const OH_Number* opacity);
    void (*scale)(OH_NativePointer thisPtr, const OH_WINDOW_ScaleOptions* scaleOptions);
    void (*rotate)(OH_NativePointer thisPtr, const OH_WINDOW_RotateOptions* rotateOptions);
    void (*translate)(OH_NativePointer thisPtr, const OH_WINDOW_TranslateOptions* translateOptions);
    OH_NativePointer (*getTransitionController)(OH_NativePointer thisPtr);
    void (*setBlur)(OH_NativePointer thisPtr, const OH_Number* radius);
    void (*setBackdropBlur)(OH_NativePointer thisPtr, const OH_Number* radius);
    void (*setBackdropBlurStyle)(OH_NativePointer thisPtr, OH_WINDOW_window_BlurStyle blurStyle);
    void (*setShadow)(OH_NativePointer thisPtr, const OH_Number* radius, const Opt_String* color, const Opt_Number* offsetX, const Opt_Number* offsetY);
    void (*setCornerRadius)(OH_NativePointer thisPtr, const OH_Number* cornerRadius);
    void (*raiseToAppTop0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*raiseToAppTop1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setAspectRatio0)(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_AsyncCallback_Void* callback_);
    void (*setAspectRatio1)(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*resetAspectRatio0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*resetAspectRatio1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWaterMarkFlag0)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWaterMarkFlag1)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*raiseAboveTarget0)(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_AsyncCallback_Void* callback_);
    void (*raiseAboveTarget1)(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setRaiseByClickEnabled0)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setRaiseByClickEnabled1)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*minimize0)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_);
    void (*minimize1)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*maximize)(OH_NativePointer thisPtr, const Opt_window_MaximizePresentation* presentation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setResizeByDragEnabled0)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setResizeByDragEnabled1)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*hideNonSystemFloatingWindows0)(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_AsyncCallback_Void* callback_);
    void (*hideNonSystemFloatingWindows1)(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_WINDOW_WindowLimits (*getWindowLimits)(OH_NativePointer thisPtr);
    void (*setWindowLimits)(OH_NativePointer thisPtr, const OH_WINDOW_WindowLimits* windowLimits, const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setSingleFrameComposerEnabled)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*keepKeyboardOnFocus)(OH_NativePointer thisPtr, OH_Boolean keepKeyboardFlag);
    void (*recover)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*restore)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowDecorVisible)(OH_NativePointer thisPtr, OH_Boolean isVisible);
    void (*setSubWindowModal0)(OH_NativePointer thisPtr, OH_Boolean isModal, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setSubWindowModal1)(OH_NativePointer thisPtr, OH_Boolean isModal, OH_WINDOW_window_ModalityType modalityType, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowDecorHeight)(OH_NativePointer thisPtr, const OH_Number* height);
    OH_Number (*getWindowDecorHeight)(OH_NativePointer thisPtr);
    void (*setTouchableAreas)(OH_NativePointer thisPtr, const Array_Rect* rects);
    OH_WINDOW_TitleButtonRect (*getTitleButtonRect)(OH_NativePointer thisPtr);
    void (*setTitleButtonVisible)(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible, OH_Boolean isSplitVisible);
    void (*setWindowTitleButtonVisible)(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible);
    void (*enableLandscapeMultiWindow)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*startMoving)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*enableDrag)(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*disableLandscapeMultiWindow)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*onWindowTitleButtonRectChange)(OH_NativePointer thisPtr, const WINDOW_Callback_TitleButtonRect_Void* callback_);
    void (*offWindowTitleButtonRectChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_TitleButtonRect_Void* callback_);
    void (*setWindowMask)(OH_NativePointer thisPtr, const Array_Array_Number* windowMask, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*onWindowRectChange)(OH_NativePointer thisPtr, const WINDOW_Callback_RectChangeOptions_Void* callback_);
    void (*offWindowRectChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_RectChangeOptions_Void* callback_);
    void (*setWindowGrayScale)(OH_NativePointer thisPtr, const OH_Number* grayScale, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setImmersiveModeEnabledState)(OH_NativePointer thisPtr, OH_Boolean enabled);
    OH_Boolean (*getImmersiveModeEnabledState)(OH_NativePointer thisPtr);
    OH_WINDOW_window_WindowStatusType (*getWindowStatus)(OH_NativePointer thisPtr);
    OH_Boolean (*isFocused)(OH_NativePointer thisPtr);
    void (*createSubWindowWithOptions)(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setTitleAndDockHoverShown)(OH_NativePointer thisPtr, const Opt_Boolean* isTitleHoverShown, const Opt_Boolean* isDockHoverShown, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
} OH_WINDOW_WindowModifier;
struct OH_WINDOW_WindowStageHandleOpaque;
typedef struct OH_WINDOW_WindowStageHandleOpaque* OH_WINDOW_WindowStageHandle;
typedef struct OH_WINDOW_WindowStageModifier {
    OH_WINDOW_WindowStageHandle (*construct)();
    void (*destruct)(OH_WINDOW_WindowStageHandle thiz);
    void (*getMainWindow0)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getMainWindow1)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Window_Void* callback_);
    OH_NativePointer (*getMainWindowSync)(OH_NativePointer thisPtr);
    void (*createSubWindow0)(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*createSubWindow1)(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*createSubWindowWithOptions)(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getSubWindow0)(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getSubWindow1)(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Array_Window_Void* callback_);
    void (*loadContent0)(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContent1)(OH_NativePointer thisPtr, const OH_String* path, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*loadContent2)(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContentByName0)(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContentByName1)(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_);
    void (*loadContentByName2)(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*onWindowStageEvent)(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStageEventType_Void* callback_);
    void (*offWindowStageEvent)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStageEventType_Void* callback_);
    void (*onWindowStageClose)(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_);
    void (*offWindowStageClose)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_);
    void (*disableWindowDecor)(OH_NativePointer thisPtr);
    void (*setShowOnLockScreen)(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen);
    void (*setDefaultDensityEnabled)(OH_NativePointer thisPtr, OH_Boolean enabled);
} OH_WINDOW_WindowStageModifier;
struct OH_WINDOW_GlobalScope_ohos_windowHandleOpaque;
typedef struct OH_WINDOW_GlobalScope_ohos_windowHandleOpaque* OH_WINDOW_GlobalScope_ohos_windowHandle;
typedef struct OH_WINDOW_Modifier {
    void (*createWindow0)(const OH_WINDOW_Configuration* config, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*createWindow1)(const OH_WINDOW_Configuration* config, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*create0)(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*create1)(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*create2)(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*create3)(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*find0)(const OH_String* id, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*find1)(const OH_String* id, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    OH_NativePointer (*findWindow)(const OH_String* name);
    void (*getTopWindow0)(const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*getTopWindow1)(const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getTopWindow2)(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getTopWindow3)(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*getLastWindow0)(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_);
    void (*getLastWindow1)(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*minimizeAll0)(const OH_Number* id, const WINDOW_AsyncCallback_Void* callback_);
    void (*minimizeAll1)(const OH_Number* id, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*toggleShownStateForAllAppWindows0)(const WINDOW_AsyncCallback_Void* callback_);
    void (*toggleShownStateForAllAppWindows1)(const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setWindowLayoutMode0)(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_AsyncCallback_Void* callback_);
    void (*setWindowLayoutMode1)(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*setGestureNavigationEnabled0)(OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_);
    void (*setGestureNavigationEnabled1)(OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*shiftAppWindowFocus)(const OH_Number* sourceWindowId, const OH_Number* targetWindowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getVisibleWindowInfo)(const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*getWindowsByCoordinate)(const OH_Number* displayId, const Opt_Number* windowNumber, const Opt_Number* x, const Opt_Number* y, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise);
    void (*onSystemBarTintChange)(const WINDOW_Callback_SystemBarTintState_Void* callback_);
    void (*offSystemBarTintChange)(const Opt_WINDOW_Callback_SystemBarTintState_Void* callback_);
    void (*onGestureNavigationEnabledChange)(const WINDOW_Callback_Boolean_Void* callback_);
    void (*offGestureNavigationEnabledChange)(const Opt_WINDOW_Callback_Boolean_Void* callback_);
    void (*onWaterMarkFlagChange)(const WINDOW_Callback_Boolean_Void* callback_);
    void (*offWaterMarkFlagChange)(const Opt_WINDOW_Callback_Boolean_Void* callback_);
} OH_WINDOW_Modifier;
typedef struct OH_WINDOW_API {
    OH_Int32 version;
    const OH_WINDOW_BaseContextModifier* (*BaseContext)();
    const OH_WINDOW_TransitionContextModifier* (*TransitionContext)();
    const OH_WINDOW_TransitionControllerModifier* (*TransitionController)();
    const OH_WINDOW_WindowModifier* (*Window)();
    const OH_WINDOW_WindowStageModifier* (*WindowStage)();
    const OH_WINDOW_Modifier* (*WINDOW)();
} OH_WINDOW_API;

#ifdef __cplusplus
}  // extern "C"
#endif

#endif // OH_WINDOW_H
/* clang-format on */