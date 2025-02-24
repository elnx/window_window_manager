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
#include "window_helper.h"


std::shared_ptr<OHOS::Rosen::WindowScene> getWindwoScene(OH_NativePointer thisPtr) {
    return nullptr;
}

std::shared_ptr<OHOS::Rosen::Window> getWindow(OH_NativePointer thisPtr) {
    return nullptr;
}

OH_WINDOW_Rect ConvertToIdlWindowRect(OHOS::Rosen::Rect rect) {
    OH_WINDOW_Rect windowRect;
    windowRect.left.i32 = rect.posX_;
    windowRect.top.i32 = rect.posY_;
    windowRect.width.i32 = rect.width_;
    windowRect.height.i32 = rect.height_;
    return windowRect;
}

OH_WINDOW_WindowHandle Window_constructImpl() {
    return {};
}
void Window_destructImpl(OH_WINDOW_WindowHandle thiz) {
}
void Window_loadContentImpl(OH_NativePointer thisPtr, const OH_String* path) {
}
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type) {
    std::shared_ptr<OHOS::Rosen::Window> window = getWindow(thisPtr);
    OHOS::Rosen::AvoidArea avoidArea;
    window->GetAvoidAreaByType(static_cast<OHOS::Rosen::AvoidAreaType>(type), avoidArea);
    OH_WINDOW_AvoidArea idlAvoidArea;
    idlAvoidArea.visible = type == OH_WINDOW_window_AvoidAreaType::OH_WINDOW_WINDOW_AVOID_AREA_TYPE_TYPE_CUTOUT;
    idlAvoidArea.leftRect = ConvertToIdlWindowRect(avoidArea.leftRect_);
    idlAvoidArea.rightRect = ConvertToIdlWindowRect(avoidArea.rightRect_);
    idlAvoidArea.topRect = ConvertToIdlWindowRect(avoidArea.topRect_);
    idlAvoidArea.bottomRect = ConvertToIdlWindowRect(avoidArea.bottomRect_);
    return idlAvoidArea;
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
    std::shared_ptr<OHOS::Rosen::WindowScene> windowScene = getWindwoScene(thisPtr);
    auto mainWindow = windowScene->GetMainWindow();
    if (showOnLockScreen) {
        mainWindow->AddWindowFlag(OHOS::Rosen::WindowFlag::WINDOW_FLAG_SHOW_WHEN_LOCKED);
    } else {
        mainWindow->RemoveWindowFlag(OHOS::Rosen::WindowFlag::WINDOW_FLAG_SHOW_WHEN_LOCKED);
    }
}
OH_Number Window_getWindowDecorHeightImpl(OH_NativePointer thisPtr) {
    int32_t height = 0;
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return OH_Number {.tag = 1, .i32 = 0};
    }

    OHOS::Rosen::WMError ret = idlWindow->GetWindow()->GetDecorHeight(height);
    if (ret != OHOS::Rosen::WMError::WM_OK) {
        if (ret == OHOS::Rosen::WMError::WM_ERROR_DEVICE_NOT_SUPPORT) {
            return OH_Number {.tag = 1, .i32 = 0};
        }
        return OH_Number {.tag = 1, .i32 = 0};
    }
    return OH_Number {.tag = 1, .i32 = height};
}
void Window_setWindowBackgroundColorImpl(OH_NativePointer thisPtr, const OH_String* color) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    idlWindow->GetWindow()->SetBackgroundColor(std::string{color->chars, color->length});
}
void Window_setImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr, OH_Boolean enabled) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    if (!OHOS::Rosen::WindowHelper::IsMainWindow(idlWindow->GetWindow()->GetType()) &&
        !OHOS::Rosen::WindowHelper::IsSubWindow(idlWindow->GetWindow()->GetType())) {
            return;
    }

    if (idlWindow->GetWindow()->IsPcOrPadFreeMultiWindowMode()) {
        return;
    }

    idlWindow->GetWindow()->SetImmersiveModeEnabledState(static_cast<bool>(enabled));
}
OH_WINDOW_WindowProperties Window_getWindowPropertiesImpl(OH_NativePointer thisPtr) {
    return {};
}

void Window_setWindowDecorVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isVisible) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    idlWindow->GetWindow()->SetDecorVisible(isVisible);
}

void Window_setWindowDecorHeightImpl(OH_NativePointer thisPtr, const OH_Number* height) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    idlWindow->GetWindow()->SetDecorHeight(static_cast<int32_t>(height->i32));
}

void Window_onWindowStatusChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    OHOS::sptr<OHOS::Rosen::IWindowStatusChangeListener> listener {};
    idlWindow->GetWindow()->RegisterWindowStatusChangeListener(listener);
}

void Window_offWindowStatusChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_) {
    OHOS::Rosen::AniWindow* idlWindow = OHOS::Rosen::GetWindowObjectFromAni(thisPtr);
    if (idlWindow == nullptr) {
        return;
    }

    OHOS::sptr<OHOS::Rosen::IWindowStatusChangeListener> listener {};
    idlWindow->GetWindow()->UnregisterWindowStatusChangeListener(listener);
}