/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#define KOALA_INTEROP_MODULE NotSpecifiedInteropModule
#include "window.h"

OH_WINDOW_WindowHandle Window_constructImpl() {
    return {};
}
void Window_destructImpl(OH_WINDOW_WindowHandle thiz) {
}
void Window_loadContentImpl(OH_NativePointer thisPtr, const OH_String* path) {
}
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type) {
    return {};
}
void Window_onWindowEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_) {
}
void Window_offWindowEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_) {
}
void Window_onWindowSizeChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_) {
}
void Window_offWindowSizeChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_) {
}
void Window_disableWindowDecorImpl(OH_NativePointer thisPtr) {
}
void Window_setShowOnLockScreenImpl(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen) {
}
OH_Number Window_getWindowDecorHeightImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setWindowBackgroundColorImpl(OH_NativePointer thisPtr, const OH_String* color) {
}
void Window_setImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr, OH_Boolean enabled) {
}
OH_WINDOW_WindowProperties Window_getWindowPropertiesImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setWindowDecorVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isVisible) {
}
void Window_setWindowDecorHeightImpl(OH_NativePointer thisPtr, const OH_Number* height) {
}
void Window_onWindowStatusChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_) {
}
void Window_offWindowStatusChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_) {
}