/*
 * Copyright (c) 2023-2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef OHOS_JS_EXTENSION_WINDOW_H
#define OHOS_JS_EXTENSION_WINDOW_H

#include "extension_window.h"
#include "extension_window_impl.h"
#include "js_extension_window_register_manager.h"
#include "native_engine/native_engine.h"
#include "native_engine/native_reference.h"
#include "native_engine/native_value.h"
#include "session_info.h"

namespace OHOS {
namespace Rosen {
napi_valuetype GetType(napi_env env, napi_value value);
class JsExtensionWindow {
public:
    explicit JsExtensionWindow(const std::shared_ptr<Rosen::ExtensionWindow> extensionWindow, int32_t hostWindowId);
    JsExtensionWindow(const std::shared_ptr<Rosen::ExtensionWindow> extensionWindow,
        sptr<AAFwk::SessionInfo> sessionInfo);
    ~JsExtensionWindow();
    static napi_value CreateJsExtensionWindow(napi_env env, sptr<Rosen::Window> window, int32_t hostWindowId);
    static napi_value CreateJsExtensionWindowObject(napi_env env, sptr<Rosen::Window> window,
    sptr<AAFwk::SessionInfo> sessionInfo);
    static void Finalizer(napi_env env, void* data, void* hint);
    static napi_value GetWindowAvoidArea(napi_env env, napi_callback_info info);
    static napi_value RegisterExtensionWindowCallback(napi_env env, napi_callback_info info);
    static napi_value UnRegisterExtensionWindowCallback(napi_env env, napi_callback_info info);
    static napi_value HideNonSecureWindows(napi_env env, napi_callback_info info);
    static napi_value LoadContent(napi_env env, napi_callback_info info);
    static napi_value LoadContentByName(napi_env env, napi_callback_info info);
    static napi_value ShowWindow(napi_env env, napi_callback_info info);
    static napi_value IsWindowShowingSync(napi_env env, napi_callback_info info);
    static napi_value SetUIContent(napi_env env, napi_callback_info info);
    static napi_value DestroyWindow(napi_env env, napi_callback_info info);
    static napi_value SetWindowBackgroundColorSync(napi_env env, napi_callback_info info);
    static napi_value GetWindowPropertiesSync(napi_env env, napi_callback_info info);
    static napi_value MoveWindowTo(napi_env env, napi_callback_info info);
    static napi_value ResizeWindow(napi_env env, napi_callback_info info);
    static napi_value SetSpecificSystemBarEnabled(napi_env env, napi_callback_info info);
    static napi_value SetPreferredOrientation(napi_env env, napi_callback_info info);
    static napi_value GetPreferredOrientation(napi_env env, napi_callback_info info);
    static napi_value GetUIContext(napi_env env, napi_callback_info info);
    static napi_value SetWindowBrightness(napi_env env, napi_callback_info info);
    static napi_value SetWindowKeepScreenOn(napi_env env, napi_callback_info info);
    static napi_value CreateSubWindowWithOptions(napi_env env, napi_callback_info info);
    static napi_value SetWaterMarkFlag(napi_env env, napi_callback_info info);
    static napi_value HidePrivacyContentForHost(napi_env env, napi_callback_info info);
    static napi_value OccupyEvents(napi_env env, napi_callback_info info);

    static napi_value StartMoving(napi_env env, napi_callback_info info);
    static napi_value StopMoving(napi_env env, napi_callback_info info);
    static napi_value Show(napi_env env, napi_callback_info info);
    static napi_value ShowWithAnimation(napi_env env, napi_callback_info info);
    static napi_value Destroy(napi_env env, napi_callback_info info);
    static napi_value Hide(napi_env env, napi_callback_info info);
    static napi_value HideWithAnimation(napi_env env, napi_callback_info info);
    static napi_value Recover(napi_env env, napi_callback_info info);
    static napi_value Restore(napi_env env, napi_callback_info info);
    static napi_value MoveTo(napi_env env, napi_callback_info info);
    static napi_value MoveWindowToAsync(napi_env env, napi_callback_info info);
    static napi_value MoveWindowToGlobal(napi_env env, napi_callback_info info);
    static napi_value ResetSize(napi_env env, napi_callback_info info);
    static napi_value ResizeAsync(napi_env env, napi_callback_info info);
    static napi_value SetWindowType(napi_env env, napi_callback_info info);
    static napi_value SetWindowMode(napi_env env, napi_callback_info info);
    static napi_value AtomicGetProperties(napi_env env, napi_callback_info info);
    static napi_value BindDialogTarget(napi_env env, napi_callback_info info);
    static napi_value SetDialogBackGestureEnabled(napi_env env, napi_callback_info info);
    static napi_value SetFullScreen(napi_env env, napi_callback_info info);
    static napi_value SetLayoutFullScreen(napi_env env, napi_callback_info info);
    static napi_value SetTitleAndDockHoverShown(napi_env env, napi_callback_info info);
    static napi_value SetSystemBarEnable(napi_env env, napi_callback_info info);
    static napi_value SetSystemBarProperties(napi_env env, napi_callback_info info);
    static napi_value GetWindowSystemBarProperties(napi_env env, napi_callback_info info);
    static napi_value SetWindowSystemBarProperties(napi_env env, napi_callback_info info);
    static napi_value SetStatusBarColor(napi_env env, napi_callback_info info);
    static napi_value GetStatusBarProperty(napi_env env, napi_callback_info info);
    static napi_value IsShowing(napi_env env, napi_callback_info info);
    static napi_value IsWindowShowing(napi_env env, napi_callback_info info);
    static napi_value IsSupportWideGamut(napi_env env, napi_callback_info info);
    static napi_value SetColorSpace(napi_env env, napi_callback_info info);
    static napi_value GetColorSpace(napi_env env, napi_callback_info info);
    static napi_value SetBackgroundColor(napi_env env, napi_callback_info info);
    static napi_value SetBrightness(napi_env env, napi_callback_info info);
    static napi_value SetTopmost(napi_env env, napi_callback_info info);
    static napi_value SetWindowTopmost(napi_env env, napi_callback_info info);
    static napi_value SetDimBehind(napi_env env, napi_callback_info info);
    static napi_value SetFocusable(napi_env env, napi_callback_info info);
    static napi_value SetWindowFocusable(napi_env env, napi_callback_info info);
    static napi_value SetKeepScreenOn(napi_env env, napi_callback_info info);
    static napi_value SetWakeUpScreen(napi_env env, napi_callback_info info);
    static napi_value SetOutsideTouchable(napi_env env, napi_callback_info info);
    static napi_value SetPrivacyMode(napi_env env, napi_callback_info info);
    static napi_value SetTouchable(napi_env env, napi_callback_info info);
    static napi_value SetTouchableAreas(napi_env env, napi_callback_info info);
    static napi_value SetWindowTouchable(napi_env env, napi_callback_info info);
    static napi_value SetSnapshotSkip(napi_env env, napi_callback_info info);
    static napi_value RaiseToAppTop(napi_env env, napi_callback_info info);
    static napi_value SetForbidSplitMove(napi_env env, napi_callback_info info);
    static napi_value Opacity(napi_env env, napi_callback_info info);
    static napi_value Scale(napi_env env, napi_callback_info info);
    static napi_value Rotate(napi_env env, napi_callback_info info);
    static napi_value Translate(napi_env env, napi_callback_info info);
    static napi_value GetTransitionController(napi_env env, napi_callback_info info);
    static napi_value Snapshot(napi_env env, napi_callback_info info);
    static napi_value SetCornerRadius(napi_env env, napi_callback_info info);
    static napi_value SetWindowCornerRadius(napi_env env, napi_callback_info info);
    static napi_value GetWindowCornerRadius(napi_env env, napi_callback_info info);
    static napi_value SetShadow(napi_env env, napi_callback_info info);
    static napi_value SetWindowShadowRadius(napi_env env, napi_callback_info info);
    static napi_value SetBlur(napi_env env, napi_callback_info info);
    static napi_value SetBackdropBlur(napi_env env, napi_callback_info info);
    static napi_value SetBackdropBlurStyle(napi_env env, napi_callback_info info);
    static napi_value SetAspectRatio(napi_env env, napi_callback_info info);
    static napi_value ResetAspectRatio(napi_env env, napi_callback_info info);
    static napi_value SetWaterMarkFlagForAtomicService(napi_env env, napi_callback_info info);
    static napi_value SetHandwritingFlag(napi_env env, napi_callback_info info);
    static napi_value Minimize(napi_env env, napi_callback_info info);
    static napi_value Maximize(napi_env env, napi_callback_info info);
    static napi_value SetResizeByDragEnabled(napi_env env, napi_callback_info info);
    static napi_value SetRaiseByClickEnabled(napi_env env, napi_callback_info info);
    static napi_value RaiseAboveTarget(napi_env env, napi_callback_info info);
    static napi_value HideNonSystemFloatingWindows(napi_env env, napi_callback_info info);
    static napi_value KeepKeyboardOnFocus(napi_env env, napi_callback_info info);
    static napi_value SetWindowLimits(napi_env env, napi_callback_info info);
    static napi_value GetWindowLimits(napi_env env, napi_callback_info info);
    static napi_value SetSingleFrameComposerEnabled(napi_env env, napi_callback_info info);
    static napi_value EnableLandscapeMultiWindow(napi_env env, napi_callback_info info);
    static napi_value DisableLandscapeMultiWindow(napi_env env, napi_callback_info info);
    static napi_value SetWindowTitle(napi_env env, napi_callback_info info);
    static napi_value SetWindowDecorVisible(napi_env env, napi_callback_info info);
    static napi_value SetWindowTitleMoveEnabled(napi_env env, napi_callback_info info);
    static napi_value SetSubWindowModal(napi_env env, napi_callback_info info);
    static napi_value EnableDrag(napi_env env, napi_callback_info info);
    static napi_value SetWindowDecorHeight(napi_env env, napi_callback_info info);
    static napi_value GetWindowDecorHeight(napi_env env, napi_callback_info info);
    static napi_value SetDecorButtonStyle(napi_env env, napi_callback_info info);
    static napi_value GetDecorButtonStyle(napi_env env, napi_callback_info info);
    static napi_value GetTitleButtonRect(napi_env env, napi_callback_info info);
    static napi_value SetWindowTitleButtonVisible(napi_env env, napi_callback_info info);
    static napi_value SetWindowMask(napi_env env, napi_callback_info info);
    static napi_value SetTitleButtonVisible(napi_env env, napi_callback_info info);
    static napi_value SetWindowGrayScale(napi_env env, napi_callback_info info);
    static napi_value GetWindowStatus(napi_env env, napi_callback_info info);
    static napi_value RequestFocus(napi_env env, napi_callback_info info);
    static napi_value GetWindowDensityInfo(napi_env env, napi_callback_info info);
    static napi_value SetSystemAvoidAreaEnabled(napi_env env, napi_callback_info info);
    static napi_value IsSystemAvoidAreaEnabled(napi_env env, napi_callback_info info);
    static napi_value GetWindowColorSpace(napi_env env, napi_callback_info info);
    static napi_value IsFocused(napi_env env, napi_callback_info info);
    static napi_value IsWindowSupportWideGamut(napi_env env, napi_callback_info info);
    
private:
    napi_value OnGetWindowAvoidArea(napi_env env, napi_callback_info info);
    napi_value OnRegisterRectChangeCallback(napi_env env, size_t argc, napi_value* argv,
        const sptr<Window>& windowImpl);
    napi_value OnRegisterExtensionWindowCallback(napi_env env, napi_callback_info info);
    napi_value OnUnRegisterExtensionWindowCallback(napi_env env, napi_callback_info info);
    napi_value OnHideNonSecureWindows(napi_env env, napi_callback_info info);
    napi_value OnLoadContent(napi_env env, napi_callback_info info, bool isLoadedByName);
    napi_value OnShowWindow(napi_env env, napi_callback_info info);
    napi_value OnIsWindowShowingSync(napi_env env, napi_callback_info info);
    napi_value OnSetUIContent(napi_env env, napi_callback_info info);
    napi_value OnDestroyWindow(napi_env env, napi_callback_info info);
    napi_value OnSetWindowBackgroundColorSync(napi_env env, napi_callback_info info);
    napi_value OnGetWindowPropertiesSync(napi_env env, napi_callback_info info);
    napi_value OnMoveWindowTo(napi_env env, napi_callback_info info);
    napi_value OnResizeWindow(napi_env env, napi_callback_info info);
    napi_value OnSetSpecificSystemBarEnabled(napi_env env, napi_callback_info info);
    napi_value OnSetPreferredOrientation(napi_env env, napi_callback_info info);
    napi_value OnGetPreferredOrientation(napi_env env, napi_callback_info info);
    napi_value OnGetUIContext(napi_env env, napi_callback_info info);
    napi_value OnSetWindowBrightness(napi_env env, napi_callback_info info);
    napi_value OnSetWindowKeepScreenOn(napi_env env, napi_callback_info info);
    napi_value OnSetWaterMarkFlag(napi_env env, napi_callback_info info);
    napi_value OnHidePrivacyContentForHost(napi_env env, napi_callback_info info);

    napi_value OnCreateSubWindowWithOptions(napi_env env, napi_callback_info info);
    napi_value OnOccupyEvents(napi_env env, napi_callback_info info);
    napi_value OnGetWindowColorSpace(napi_env env, napi_callback_info info);
    napi_value OnIsFocused(napi_env env, napi_callback_info info);
    napi_value OnIsWindowSupportWideGamut(napi_env env, napi_callback_info info);

    napi_value OnUnsupportSyncCall(napi_env env, napi_callback_info info);
    napi_value OnUnsupportAsyncCall(napi_env env, napi_callback_info info);
    
    static napi_value GetProperties(napi_env env, napi_callback_info info);

    std::shared_ptr<Rosen::ExtensionWindow> extensionWindow_;
    int32_t hostWindowId_ = 0;
    sptr<AAFwk::SessionInfo> sessionInfo_ = nullptr;
    std::unique_ptr<JsExtensionWindowRegisterManager> extensionRegisterManager_ = nullptr;
    static inline const std::string RECT_CHANGE = "rectChange";
};
}  // namespace Rosen
}  // namespace OHOS
#endif  // OHOS_JS_EXTENSION_WINDOW_H
