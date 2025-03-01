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
typedef struct WINDOW_Callback_WindowStatusType_Void WINDOW_Callback_WindowStatusType_Void;
typedef struct Opt_WINDOW_Callback_WindowStatusType_Void Opt_WINDOW_Callback_WindowStatusType_Void;
typedef struct OH_WINDOW_WindowProperties OH_WINDOW_WindowProperties;
typedef struct Opt_WindowProperties Opt_WindowProperties;
typedef struct WINDOW_Callback_Size_Void WINDOW_Callback_Size_Void;
typedef struct Opt_WINDOW_Callback_Size_Void Opt_WINDOW_Callback_Size_Void;
typedef struct WINDOW_Callback_WindowEventType_Void WINDOW_Callback_WindowEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowEventType_Void Opt_WINDOW_Callback_WindowEventType_Void;
typedef struct OH_WINDOW_AvoidArea OH_WINDOW_AvoidArea;
typedef struct Opt_AvoidArea Opt_AvoidArea;
typedef struct WINDOW_Callback_Void WINDOW_Callback_Void;
typedef struct Opt_WINDOW_Callback_Void Opt_WINDOW_Callback_Void;
typedef struct WINDOW_WindowPeer WINDOW_WindowPeer;
typedef struct WINDOW_WindowPeer* OH_WINDOW_Window;
typedef struct Opt_Window Opt_Window;
typedef struct OH_WINDOW_Size OH_WINDOW_Size;
typedef struct Opt_Size Opt_Size;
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
typedef struct WINDOW_Callback_WindowStatusType_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_WindowStatusType parameter);
} WINDOW_Callback_WindowStatusType_Void;
typedef struct Opt_WINDOW_Callback_WindowStatusType_Void {
    OH_Tag tag;
    WINDOW_Callback_WindowStatusType_Void value;
} Opt_WINDOW_Callback_WindowStatusType_Void;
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
typedef struct WINDOW_Callback_Size_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, const OH_WINDOW_Size parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, const OH_WINDOW_Size parameter);
} WINDOW_Callback_Size_Void;
typedef struct Opt_WINDOW_Callback_Size_Void {
    OH_Tag tag;
    WINDOW_Callback_Size_Void value;
} Opt_WINDOW_Callback_Size_Void;
typedef struct WINDOW_Callback_WindowEventType_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId, OH_WINDOW_window_WindowEventType parameter);
} WINDOW_Callback_WindowEventType_Void;
typedef struct Opt_WINDOW_Callback_WindowEventType_Void {
    OH_Tag tag;
    WINDOW_Callback_WindowEventType_Void value;
} Opt_WINDOW_Callback_WindowEventType_Void;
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
typedef struct WINDOW_Callback_Void {
    OH_WINDOW_CallbackResource resource;
    void (*call)(const OH_Int32 resourceId);
    void (*callSync)(OH_WINDOW_VMContext context, const OH_Int32 resourceId);
} WINDOW_Callback_Void;
typedef struct Opt_WINDOW_Callback_Void {
    OH_Tag tag;
    WINDOW_Callback_Void value;
} Opt_WINDOW_Callback_Void;
typedef struct Opt_String {
    OH_Tag tag;
    OH_String value;
} Opt_String;
typedef struct Opt_Window {
    OH_Tag tag;
    OH_WINDOW_Window value;
} Opt_Window;
typedef struct OH_WINDOW_Size {
    OH_Number width;
    OH_Number height;
} OH_WINDOW_Size;
typedef struct Opt_Size {
    OH_Tag tag;
    OH_WINDOW_Size value;
} Opt_Size;
typedef struct OH_WINDOW_Callback {
    void *handle;
} OH_WINDOW_Callback;
typedef struct Opt_Callback {
    OH_Tag tag;
    OH_WINDOW_Callback value;
} Opt_Callback;
struct OH_WINDOW_WindowHandleOpaque;
typedef struct OH_WINDOW_WindowHandleOpaque* OH_WINDOW_WindowHandle;
typedef struct OH_WINDOW_WindowModifier {
    OH_WINDOW_WindowHandle (*construct)();
    void (*destruct)(OH_WINDOW_WindowHandle thiz);
    void (*loadContent)(OH_NativePointer thisPtr, const OH_String* path);
    OH_WINDOW_AvoidArea (*getWindowAvoidArea)(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type);
    void (*onWindowEvent)(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_);
    void (*offWindowEvent)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_);
    void (*onWindowSizeChange)(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_);
    void (*offWindowSizeChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_);
    void (*disableWindowDecor)(OH_NativePointer thisPtr);
    void (*setShowOnLockScreen)(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen);
    OH_Number (*getWindowDecorHeight)(OH_NativePointer thisPtr);
    void (*setWindowBackgroundColor)(OH_NativePointer thisPtr, const OH_String* color);
    void (*setImmersiveModeEnabledState)(OH_NativePointer thisPtr, OH_Boolean enabled);
    OH_WINDOW_WindowProperties (*getWindowProperties)(OH_NativePointer thisPtr);
    void (*setWindowDecorVisible)(OH_NativePointer thisPtr, OH_Boolean isVisible);
    void (*setWindowDecorHeight)(OH_NativePointer thisPtr, const OH_Number* height);
    void (*onWindowStatusChange)(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_);
    void (*offWindowStatusChange)(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_);
} OH_WINDOW_WindowModifier;
typedef struct OH_WINDOW_API {
    OH_Int32 version;
    const OH_WINDOW_WindowModifier* (*Window)();
} OH_WINDOW_API;

#ifdef __cplusplus
}  // extern "C"
#endif

#endif // OH_WINDOW_H
/* clang-format on */