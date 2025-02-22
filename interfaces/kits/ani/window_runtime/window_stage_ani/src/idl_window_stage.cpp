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
#include "native/window.h"
#include "ani_window_stage.h"
#include "ani_window.h"
#include "wm_common.h"


// std::shared_ptr<WindowScene> getWindwoScene(OH_NativePointer thisPtr) {
//     return nullptr;
// }

std::shared_ptr<OHOS::Rosen::Window> getWindow(OH_NativePointer thisPtr) {
    return nullptr;
}

OH_WINDOW_WindowHandle Window_constructImpl() {
    return {};
}
void Window_destructImpl(OH_WINDOW_WindowHandle thiz) {
}
void Window_loadContentImpl(OH_NativePointer thisPtr, const OH_String* path) {
}
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type) {
    // std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    // AvoidArea avoidArea;
    // window->GetAvoidAreaByType(static_cast<AvoidAreaType>(avoidAreaType), avoidArea);
    // OH_WINDOW_AvoidArea idlAvoidArea;
    // idlAvoidArea.visible = type == OH_WINDOW_window_AvoidAreaType::OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_CUTOUT;
    // idlAvoidArea.leftRect = avoidArea.leftRect;
    // idlAvoidArea.rightRect = avoidArea.rightRect;
    // idlAvoidArea.topRect = avoidArea.topRect;
    // idlAvoidArea.bottomRect = avoidArea.bottomRect;
    // return idlAvoidArea;
    return {};
}
void Window_onWindowEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    window->RegisterLifeCycleListener(nullptr);
}
void Window_offWindowEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    window->UnregisterLifeCycleListener(nullptr);
}
void Window_onWindowSizeChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    window->RegisterWindowChangeListener(nullptr);
}
void Window_offWindowSizeChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    window->UnregisterWindowChangeListener(nullptr);
}
void Window_disableWindowDecorImpl(OH_NativePointer thisPtr) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    window->DisableAppWindowDecor();
}
void Window_setShowOnLockScreenImpl(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
}