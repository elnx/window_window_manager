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

OH_WINDOW_BaseContextHandle BaseContext_constructImpl() {
    return {};
}
void BaseContext_destructImpl(OH_WINDOW_BaseContextHandle thiz) {
}
OH_Boolean BaseContext_getStageModeImpl(OH_NativePointer thisPtr) {
    return {};
}
void BaseContext_setStageModeImpl(OH_NativePointer thisPtr, OH_Boolean value) {
}
OH_WINDOW_TransitionContextHandle TransitionContext_constructImpl() {
    return {};
}
void TransitionContext_destructImpl(OH_WINDOW_TransitionContextHandle thiz) {
}
void TransitionContext_completeTransitionImpl(OH_NativePointer thisPtr, OH_Boolean isCompleted) {
}
OH_NativePointer TransitionContext_getToWindowImpl(OH_NativePointer thisPtr) {
    return {};
}
void TransitionContext_setToWindowImpl(OH_NativePointer thisPtr, OH_WINDOW_Window value) {
}
OH_WINDOW_TransitionControllerHandle TransitionController_constructImpl() {
    return {};
}
void TransitionController_destructImpl(OH_WINDOW_TransitionControllerHandle thiz) {
}
void TransitionController_animationForShownImpl(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context) {
}
void TransitionController_animationForHiddenImpl(OH_NativePointer thisPtr, OH_WINDOW_TransitionContext context) {
}
OH_WINDOW_WindowHandle Window_constructImpl() {
    return {};
}
void Window_destructImpl(OH_WINDOW_WindowHandle thiz) {
}
void Window_hide0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_hide1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_hideWithAnimation0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_hideWithAnimation1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_show0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_show1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_showWindow0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_showWindow1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_showWithAnimation0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_showWithAnimation1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_destroy0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_destroy1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_destroyWindow0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_destroyWindow1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_moveTo0Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_moveTo1Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_moveWindowTo0Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_moveWindowTo1Impl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_moveWindowToAsyncImpl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_moveWindowToGlobalImpl(OH_NativePointer thisPtr, const OH_Number* x, const OH_Number* y, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_resetSize0Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_resetSize1Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_resize0Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_resize1Impl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_resizeAsyncImpl(OH_NativePointer thisPtr, const OH_Number* width, const OH_Number* height, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowType0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowType1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowMode0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowMode1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_WindowMode mode, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_getProperties0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_WindowProperties_Void* callback_) {
}
OH_WINDOW_Rect Window_getGlobalRectImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_getProperties1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_WINDOW_WindowProperties Window_getWindowPropertiesImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_getAvoidArea0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_AsyncCallback_AvoidArea_Void* callback_) {
}
void Window_getAvoidArea1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type, const WINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_WINDOW_AvoidArea Window_getWindowAvoidAreaImpl(OH_NativePointer thisPtr, OH_WINDOW_window_AvoidAreaType type) {
    return {};
}
void Window_setFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setLayoutFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setLayoutFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowLayoutFullScreen0Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowLayoutFullScreen1Impl(OH_NativePointer thisPtr, OH_Boolean isLayoutFullScreen, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setSystemBarEnable0Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setSystemBarEnable1Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowSystemBarEnable0Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowSystemBarEnable1Impl(OH_NativePointer thisPtr, const Array_String* names, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setSpecificSystemBarEnabledImpl(OH_NativePointer thisPtr, const OH_String* name, OH_Boolean enable, const Opt_Boolean* enableAnimation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setSystemBarProperties0Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setSystemBarProperties1Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowSystemBarProperties0Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowSystemBarProperties1Impl(OH_NativePointer thisPtr, const OH_WINDOW_SystemBarProperties* systemBarProperties, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_WINDOW_SystemBarProperties Window_getWindowSystemBarPropertiesImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setGestureBackEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_Boolean Window_isGestureBackEnabledImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setPreferredOrientation0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setPreferredOrientation1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_Orientation orientation, const WINDOW_AsyncCallback_Void* callback_) {
}
OH_WINDOW_window_Orientation Window_getPreferredOrientationImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_loadContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_loadContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_loadContent2Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_loadContent3Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setUIContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setUIContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_loadContentByName0Impl(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_loadContentByName1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_loadContentByName2Impl(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_isShowing0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_) {
}
void Window_isShowing1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_Boolean Window_isWindowShowingImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_onWindowSizeChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Size_Void* callback_) {
}
void Window_offWindowSizeChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Size_Void* callback_) {
}
void Window_onSystemAvoidAreaChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidArea_Void* callback_) {
}
void Window_offSystemAvoidAreaChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidArea_Void* callback_) {
}
void Window_onAvoidAreaChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_AvoidAreaOptions_Void* callback_) {
}
void Window_offAvoidAreaChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_AvoidAreaOptions_Void* callback_) {
}
void Window_onKeyboardHeightChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Number_Void* callback_) {
}
void Window_offKeyboardHeightChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Number_Void* callback_) {
}
void Window_onTouchOutsideImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_) {
}
void Window_offTouchOutsideImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void Window_onWindowVisibilityChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Boolean_Void* callback_) {
}
void Window_offWindowVisibilityChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Boolean_Void* callback_) {
}
void Window_onNoInteractionDetectedImpl(OH_NativePointer thisPtr, const OH_Number* timeout, const WINDOW_Callback_Void* callback_) {
}
void Window_offNoInteractionDetectedImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void Window_onScreenshotImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_) {
}
void Window_offScreenshotImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void Window_onDialogTargetTouchImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_) {
}
void Window_offDialogTargetTouchImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void Window_onWindowEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowEventType_Void* callback_) {
}
void Window_offWindowEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowEventType_Void* callback_) {
}
void Window_onWindowStatusChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStatusType_Void* callback_) {
}
void Window_offWindowStatusChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStatusType_Void* callback_) {
}
void Window_onSubWindowCloseImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_) {
}
void Window_offSubWindowCloseImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void Window_setDialogBackGestureEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_isSupportWideGamut0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_isSupportWideGamut1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_) {
}
void Window_isWindowSupportWideGamut0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Boolean_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_isWindowSupportWideGamut1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Boolean_Void* callback_) {
}
void Window_setColorSpace0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setColorSpace1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowColorSpace0Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowColorSpace1Impl(OH_NativePointer thisPtr, OH_WINDOW_window_ColorSpace colorSpace, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_getColorSpace0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_getColorSpace1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_ColorSpace_Void* callback_) {
}
OH_WINDOW_window_ColorSpace Window_getWindowColorSpaceImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setBackgroundColor0Impl(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setBackgroundColor1Impl(OH_NativePointer thisPtr, const OH_String* color, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowBackgroundColorImpl(OH_NativePointer thisPtr, const OH_String* color) {
}
void Window_setBrightness0Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setBrightness1Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setTopmostImpl(OH_NativePointer thisPtr, OH_Boolean isTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowTopmostImpl(OH_NativePointer thisPtr, OH_Boolean isWindowTopmost, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowBrightness0Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowBrightness1Impl(OH_NativePointer thisPtr, const OH_Number* brightness, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setDimBehind0Impl(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setDimBehind1Impl(OH_NativePointer thisPtr, const OH_Number* dimBehindValue, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setFocusable0Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setFocusable1Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowFocusable0Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowFocusable1Impl(OH_NativePointer thisPtr, OH_Boolean isFocusable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_requestFocusImpl(OH_NativePointer thisPtr, OH_Boolean isFocused, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setKeepScreenOn0Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setKeepScreenOn1Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowKeepScreenOn0Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowKeepScreenOn1Impl(OH_NativePointer thisPtr, OH_Boolean isKeepScreenOn, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWakeUpScreenImpl(OH_NativePointer thisPtr, OH_Boolean wakeUp) {
}
void Window_setOutsideTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setOutsideTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean touchable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setPrivacyMode0Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setPrivacyMode1Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowPrivacyMode0Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowPrivacyMode1Impl(OH_NativePointer thisPtr, OH_Boolean isPrivacyMode, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setSnapshotSkipImpl(OH_NativePointer thisPtr, OH_Boolean isSkip) {
}
void Window_setTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWindowTouchable0Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowTouchable1Impl(OH_NativePointer thisPtr, OH_Boolean isTouchable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setHandwritingFlagImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setForbidSplitMove0Impl(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setForbidSplitMove1Impl(OH_NativePointer thisPtr, OH_Boolean isForbidSplitMove, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_opacityImpl(OH_NativePointer thisPtr, const OH_Number* opacity) {
}
void Window_scaleImpl(OH_NativePointer thisPtr, const OH_WINDOW_ScaleOptions* scaleOptions) {
}
void Window_rotateImpl(OH_NativePointer thisPtr, const OH_WINDOW_RotateOptions* rotateOptions) {
}
void Window_translateImpl(OH_NativePointer thisPtr, const OH_WINDOW_TranslateOptions* translateOptions) {
}
OH_NativePointer Window_getTransitionControllerImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setBlurImpl(OH_NativePointer thisPtr, const OH_Number* radius) {
}
void Window_setBackdropBlurImpl(OH_NativePointer thisPtr, const OH_Number* radius) {
}
void Window_setBackdropBlurStyleImpl(OH_NativePointer thisPtr, OH_WINDOW_window_BlurStyle blurStyle) {
}
void Window_setShadowImpl(OH_NativePointer thisPtr, const OH_Number* radius, const Opt_String* color, const Opt_Number* offsetX, const Opt_Number* offsetY) {
}
void Window_setCornerRadiusImpl(OH_NativePointer thisPtr, const OH_Number* cornerRadius) {
}
void Window_raiseToAppTop0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_raiseToAppTop1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setAspectRatio0Impl(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setAspectRatio1Impl(OH_NativePointer thisPtr, const OH_Number* ratio, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_resetAspectRatio0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_resetAspectRatio1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWaterMarkFlag0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setWaterMarkFlag1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_raiseAboveTarget0Impl(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_raiseAboveTarget1Impl(OH_NativePointer thisPtr, const OH_Number* windowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setRaiseByClickEnabled0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setRaiseByClickEnabled1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_minimize0Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_minimize1Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_maximizeImpl(OH_NativePointer thisPtr, const Opt_window_MaximizePresentation* presentation, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setResizeByDragEnabled0Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_setResizeByDragEnabled1Impl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_hideNonSystemFloatingWindows0Impl(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_AsyncCallback_Void* callback_) {
}
void Window_hideNonSystemFloatingWindows1Impl(OH_NativePointer thisPtr, OH_Boolean shouldHide, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_WINDOW_WindowLimits Window_getWindowLimitsImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setWindowLimitsImpl(OH_NativePointer thisPtr, const OH_WINDOW_WindowLimits* windowLimits, const WINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setSingleFrameComposerEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_keepKeyboardOnFocusImpl(OH_NativePointer thisPtr, OH_Boolean keepKeyboardFlag) {
}
void Window_recoverImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_restoreImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowDecorVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isVisible) {
}
void Window_setSubWindowModal0Impl(OH_NativePointer thisPtr, OH_Boolean isModal, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setSubWindowModal1Impl(OH_NativePointer thisPtr, OH_Boolean isModal, OH_WINDOW_window_ModalityType modalityType, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setWindowDecorHeightImpl(OH_NativePointer thisPtr, const OH_Number* height) {
}
OH_Number Window_getWindowDecorHeightImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setTouchableAreasImpl(OH_NativePointer thisPtr, const Array_Rect* rects) {
}
OH_WINDOW_TitleButtonRect Window_getTitleButtonRectImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_setTitleButtonVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible, OH_Boolean isSplitVisible) {
}
void Window_setWindowTitleButtonVisibleImpl(OH_NativePointer thisPtr, OH_Boolean isMaximizeVisible, OH_Boolean isMinimizeVisible) {
}
void Window_enableLandscapeMultiWindowImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_startMovingImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_enableDragImpl(OH_NativePointer thisPtr, OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_disableLandscapeMultiWindowImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_onWindowTitleButtonRectChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_TitleButtonRect_Void* callback_) {
}
void Window_offWindowTitleButtonRectChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_TitleButtonRect_Void* callback_) {
}
void Window_setWindowMaskImpl(OH_NativePointer thisPtr, const Array_Array_Number* windowMask, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_onWindowRectChangeImpl(OH_NativePointer thisPtr, const WINDOW_Callback_RectChangeOptions_Void* callback_) {
}
void Window_offWindowRectChangeImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_RectChangeOptions_Void* callback_) {
}
void Window_setWindowGrayScaleImpl(OH_NativePointer thisPtr, const OH_Number* grayScale, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr, OH_Boolean enabled) {
}
OH_Boolean Window_getImmersiveModeEnabledStateImpl(OH_NativePointer thisPtr) {
    return {};
}
OH_WINDOW_window_WindowStatusType Window_getWindowStatusImpl(OH_NativePointer thisPtr) {
    return {};
}
OH_Boolean Window_isFocusedImpl(OH_NativePointer thisPtr) {
    return {};
}
void Window_createSubWindowWithOptionsImpl(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void Window_setTitleAndDockHoverShownImpl(OH_NativePointer thisPtr, const Opt_Boolean* isTitleHoverShown, const Opt_Boolean* isDockHoverShown, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_WINDOW_WindowStageHandle WindowStage_constructImpl() {
    return {};
}
void WindowStage_destructImpl(OH_WINDOW_WindowStageHandle thiz) {
}
void WindowStage_getMainWindow0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_getMainWindow1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
OH_NativePointer WindowStage_getMainWindowSyncImpl(OH_NativePointer thisPtr) {
    return {};
}
void WindowStage_createSubWindow0Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_createSubWindow1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void WindowStage_createSubWindowWithOptionsImpl(OH_NativePointer thisPtr, const OH_String* name, const OH_WINDOW_SubWindowOptions* options, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_getSubWindow0Impl(OH_NativePointer thisPtr, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_getSubWindow1Impl(OH_NativePointer thisPtr, const WINDOW_AsyncCallback_Array_Window_Void* callback_) {
}
void WindowStage_loadContent0Impl(OH_NativePointer thisPtr, const OH_String* path, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_) {
}
void WindowStage_loadContent1Impl(OH_NativePointer thisPtr, const OH_String* path, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_loadContent2Impl(OH_NativePointer thisPtr, const OH_String* path, const WINDOW_AsyncCallback_Void* callback_) {
}
void WindowStage_loadContentByName0Impl(OH_NativePointer thisPtr, const OH_String* name, const OH_CustomObject* storage, const WINDOW_AsyncCallback_Void* callback_) {
}
void WindowStage_loadContentByName1Impl(OH_NativePointer thisPtr, const OH_String* name, const WINDOW_AsyncCallback_Void* callback_) {
}
void WindowStage_loadContentByName2Impl(OH_NativePointer thisPtr, const OH_String* name, const Opt_CustomObject* storage, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void WindowStage_onWindowStageEventImpl(OH_NativePointer thisPtr, const WINDOW_Callback_WindowStageEventType_Void* callback_) {
}
void WindowStage_offWindowStageEventImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_WindowStageEventType_Void* callback_) {
}
void WindowStage_onWindowStageCloseImpl(OH_NativePointer thisPtr, const WINDOW_Callback_Void* callback_) {
}
void WindowStage_offWindowStageCloseImpl(OH_NativePointer thisPtr, const Opt_WINDOW_Callback_Void* callback_) {
}
void WindowStage_disableWindowDecorImpl(OH_NativePointer thisPtr) {
}
void WindowStage_setShowOnLockScreenImpl(OH_NativePointer thisPtr, OH_Boolean showOnLockScreen) {
}
void WindowStage_setDefaultDensityEnabledImpl(OH_NativePointer thisPtr, OH_Boolean enabled) {
}
void GlobalScope_ohos_window_createWindow0Impl(const OH_WINDOW_Configuration* config, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_createWindow1Impl(const OH_WINDOW_Configuration* config, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_create0Impl(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_create1Impl(const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_create2Impl(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_create3Impl(OH_WINDOW_BaseContext ctx, const OH_String* id, OH_WINDOW_window_WindowType type, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_find0Impl(const OH_String* id, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_find1Impl(const OH_String* id, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
OH_NativePointer GlobalScope_ohos_window_findWindowImpl(const OH_String* name) {
    return {};
}
void GlobalScope_ohos_window_getTopWindow0Impl(const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_getTopWindow1Impl(const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_getTopWindow2Impl(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_getTopWindow3Impl(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_getLastWindow0Impl(OH_WINDOW_BaseContext ctx, const WINDOW_AsyncCallback_Window_Void* callback_) {
}
void GlobalScope_ohos_window_getLastWindow1Impl(OH_WINDOW_BaseContext ctx, const WINDOW_Callback_Opt_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_minimizeAll0Impl(const OH_Number* id, const WINDOW_AsyncCallback_Void* callback_) {
}
void GlobalScope_ohos_window_minimizeAll1Impl(const OH_Number* id, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_toggleShownStateForAllAppWindows0Impl(const WINDOW_AsyncCallback_Void* callback_) {
}
void GlobalScope_ohos_window_toggleShownStateForAllAppWindows1Impl(const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_setWindowLayoutMode0Impl(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_AsyncCallback_Void* callback_) {
}
void GlobalScope_ohos_window_setWindowLayoutMode1Impl(OH_WINDOW_window_WindowLayoutMode mode, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_setGestureNavigationEnabled0Impl(OH_Boolean enable, const WINDOW_AsyncCallback_Void* callback_) {
}
void GlobalScope_ohos_window_setGestureNavigationEnabled1Impl(OH_Boolean enable, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_shiftAppWindowFocusImpl(const OH_Number* sourceWindowId, const OH_Number* targetWindowId, const WINDOW_Callback_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_getVisibleWindowInfoImpl(const WINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_getWindowsByCoordinateImpl(const OH_Number* displayId, const Opt_Number* windowNumber, const Opt_Number* x, const Opt_Number* y, const WINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void* outputArgumentForReturningPromise) {
}
void GlobalScope_ohos_window_onSystemBarTintChangeImpl(const WINDOW_Callback_SystemBarTintState_Void* callback_) {
}
void GlobalScope_ohos_window_offSystemBarTintChangeImpl(const Opt_WINDOW_Callback_SystemBarTintState_Void* callback_) {
}
void GlobalScope_ohos_window_onGestureNavigationEnabledChangeImpl(const WINDOW_Callback_Boolean_Void* callback_) {
}
void GlobalScope_ohos_window_offGestureNavigationEnabledChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_) {
}
void GlobalScope_ohos_window_onWaterMarkFlagChangeImpl(const WINDOW_Callback_Boolean_Void* callback_) {
}
void GlobalScope_ohos_window_offWaterMarkFlagChangeImpl(const Opt_WINDOW_Callback_Boolean_Void* callback_) {
}
