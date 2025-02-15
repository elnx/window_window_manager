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

import { KInt, KBoolean, KFloat, KUInt, KStringPtr, KPointer, KNativePointer, KInt32ArrayPtr, KUint8ArrayPtr, KFloat32ArrayPtr, pointer, NativeBuffer, loadNativeModuleLibrary } from "@koalaui/interop"
import { int32, float32 } from "@koalaui/common"

export class WINDOWNativeModule {
    static {
        loadNativeModuleLibrary("WINDOWNativeModule")
    }
    native static _AllocateNativeBuffer(len: int32, data: KUint8ArrayPtr, init: KUint8ArrayPtr): NativeBuffer 
    native static _BaseContext_ctor(): KPointer 
    native static _BaseContext_getFinalizer(): KPointer 
    native static _BaseContext_getStageMode(ptr: KPointer): boolean 
    native static _BaseContext_setStageMode(ptr: KPointer, stageMode: KInt): void 
    native static _TransitionContext_ctor(): KPointer 
    native static _TransitionContext_getFinalizer(): KPointer 
    native static _TransitionContext_completeTransition(ptr: KPointer, isCompleted: KInt): void 
    native static _TransitionContext_setToWindow(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _TransitionController_ctor(): KPointer 
    native static _TransitionController_getFinalizer(): KPointer 
    native static _TransitionController_animationForShown(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _TransitionController_animationForHidden(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_ctor(): KPointer 
    native static _Window_getFinalizer(): KPointer 
    native static _Window_hide0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_hide1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_hideWithAnimation0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_hideWithAnimation1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_show0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_show1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_showWindow0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_showWindow1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_showWithAnimation0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_showWithAnimation1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_destroy0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_destroy1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_destroyWindow0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_destroyWindow1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_moveTo0(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_moveTo1(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_moveWindowTo0(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_moveWindowTo1(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_moveWindowToAsync(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_moveWindowToGlobal(ptr: KPointer, x: number, y: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_resetSize0(ptr: KPointer, width: number, height: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_resetSize1(ptr: KPointer, width: number, height: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_resize0(ptr: KPointer, width: number, height: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_resize1(ptr: KPointer, width: number, height: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_resizeAsync(ptr: KPointer, width: number, height: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowType0(ptr: KPointer, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowType1(ptr: KPointer, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowMode0(ptr: KPointer, mode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowMode1(ptr: KPointer, mode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getProperties0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getGlobalRect(ptr: KPointer): KPointer 
    native static _Window_getProperties1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_getWindowProperties(ptr: KPointer): KPointer 
    native static _Window_getAvoidArea0(ptr: KPointer, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getAvoidArea1(ptr: KPointer, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_getWindowAvoidArea(ptr: KPointer, type: KInt): KPointer 
    native static _Window_setFullScreen0(ptr: KPointer, isFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setFullScreen1(ptr: KPointer, isFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setLayoutFullScreen0(ptr: KPointer, isLayoutFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setLayoutFullScreen1(ptr: KPointer, isLayoutFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowLayoutFullScreen0(ptr: KPointer, isLayoutFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowLayoutFullScreen1(ptr: KPointer, isLayoutFullScreen: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setSystemBarEnable0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setSystemBarEnable1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowSystemBarEnable0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowSystemBarEnable1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setSpecificSystemBarEnabled(ptr: KPointer, name: KStringPtr, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setSystemBarProperties0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setSystemBarProperties1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowSystemBarProperties0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowSystemBarProperties1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_getWindowSystemBarProperties(ptr: KPointer): KPointer 
    native static _Window_setGestureBackEnabled(ptr: KPointer, enabled: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isGestureBackEnabled(ptr: KPointer): boolean 
    native static _Window_setPreferredOrientation0(ptr: KPointer, orientation: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setPreferredOrientation1(ptr: KPointer, orientation: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getPreferredOrientation(ptr: KPointer): KPointer 
    native static _Window_loadContent0(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_loadContent1(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_loadContent2(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_loadContent3(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setUIContent0(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setUIContent1(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_loadContentByName0(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_loadContentByName1(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_loadContentByName2(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isShowing0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_isShowing1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isWindowShowing(ptr: KPointer): boolean 
    native static _Window_onWindowSizeChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowSizeChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onSystemAvoidAreaChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offSystemAvoidAreaChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onAvoidAreaChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offAvoidAreaChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onKeyboardHeightChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offKeyboardHeightChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onTouchOutside(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offTouchOutside(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onWindowVisibilityChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowVisibilityChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onNoInteractionDetected(ptr: KPointer, timeout: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offNoInteractionDetected(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onScreenshot(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offScreenshot(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onDialogTargetTouch(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offDialogTargetTouch(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onWindowEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onWindowStatusChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowStatusChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onSubWindowClose(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offSubWindowClose(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setDialogBackGestureEnabled(ptr: KPointer, enabled: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isSupportWideGamut0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isSupportWideGamut1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_isWindowSupportWideGamut0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_isWindowSupportWideGamut1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setColorSpace0(ptr: KPointer, colorSpace: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setColorSpace1(ptr: KPointer, colorSpace: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowColorSpace0(ptr: KPointer, colorSpace: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowColorSpace1(ptr: KPointer, colorSpace: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getColorSpace0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_getColorSpace1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getWindowColorSpace(ptr: KPointer): KPointer 
    native static _Window_setBackgroundColor0(ptr: KPointer, color: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setBackgroundColor1(ptr: KPointer, color: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowBackgroundColor(ptr: KPointer, color: KStringPtr): void 
    native static _Window_setBrightness0(ptr: KPointer, brightness: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setBrightness1(ptr: KPointer, brightness: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setTopmost(ptr: KPointer, isTopmost: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowTopmost(ptr: KPointer, isWindowTopmost: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowBrightness0(ptr: KPointer, brightness: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowBrightness1(ptr: KPointer, brightness: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setDimBehind0(ptr: KPointer, dimBehindValue: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setDimBehind1(ptr: KPointer, dimBehindValue: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setFocusable0(ptr: KPointer, isFocusable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setFocusable1(ptr: KPointer, isFocusable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowFocusable0(ptr: KPointer, isFocusable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowFocusable1(ptr: KPointer, isFocusable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_requestFocus(ptr: KPointer, isFocused: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setKeepScreenOn0(ptr: KPointer, isKeepScreenOn: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setKeepScreenOn1(ptr: KPointer, isKeepScreenOn: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowKeepScreenOn0(ptr: KPointer, isKeepScreenOn: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowKeepScreenOn1(ptr: KPointer, isKeepScreenOn: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWakeUpScreen(ptr: KPointer, wakeUp: KInt): void 
    native static _Window_setOutsideTouchable0(ptr: KPointer, touchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setOutsideTouchable1(ptr: KPointer, touchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setPrivacyMode0(ptr: KPointer, isPrivacyMode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setPrivacyMode1(ptr: KPointer, isPrivacyMode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowPrivacyMode0(ptr: KPointer, isPrivacyMode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowPrivacyMode1(ptr: KPointer, isPrivacyMode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setSnapshotSkip(ptr: KPointer, isSkip: KInt): void 
    native static _Window_setTouchable0(ptr: KPointer, isTouchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setTouchable1(ptr: KPointer, isTouchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowTouchable0(ptr: KPointer, isTouchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowTouchable1(ptr: KPointer, isTouchable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setHandwritingFlag(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setForbidSplitMove0(ptr: KPointer, isForbidSplitMove: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setForbidSplitMove1(ptr: KPointer, isForbidSplitMove: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_opacity(ptr: KPointer, opacity: number): void 
    native static _Window_scale(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_rotate(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_translate(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getTransitionController(ptr: KPointer): KPointer 
    native static _Window_setBlur(ptr: KPointer, radius: number): void 
    native static _Window_setBackdropBlur(ptr: KPointer, radius: number): void 
    native static _Window_setBackdropBlurStyle(ptr: KPointer, blurStyle: KInt): void 
    native static _Window_setShadow(ptr: KPointer, radius: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setCornerRadius(ptr: KPointer, cornerRadius: number): void 
    native static _Window_raiseToAppTop0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_raiseToAppTop1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setAspectRatio0(ptr: KPointer, ratio: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setAspectRatio1(ptr: KPointer, ratio: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_resetAspectRatio0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_resetAspectRatio1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWaterMarkFlag0(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWaterMarkFlag1(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_raiseAboveTarget0(ptr: KPointer, windowId: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_raiseAboveTarget1(ptr: KPointer, windowId: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setRaiseByClickEnabled0(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setRaiseByClickEnabled1(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_minimize0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_minimize1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_maximize(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setResizeByDragEnabled0(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setResizeByDragEnabled1(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_hideNonSystemFloatingWindows0(ptr: KPointer, shouldHide: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_hideNonSystemFloatingWindows1(ptr: KPointer, shouldHide: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_getWindowLimits(ptr: KPointer): KPointer 
    native static _Window_setWindowLimits(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setSingleFrameComposerEnabled(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_keepKeyboardOnFocus(ptr: KPointer, keepKeyboardFlag: KInt): void 
    native static _Window_recover(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_restore(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowDecorVisible(ptr: KPointer, isVisible: KInt): void 
    native static _Window_setSubWindowModal0(ptr: KPointer, isModal: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setSubWindowModal1(ptr: KPointer, isModal: KInt, modalityType: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setWindowDecorHeight(ptr: KPointer, height: number): void 
    native static _Window_getWindowDecorHeight(ptr: KPointer): number 
    native static _Window_setTouchableAreas(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_getTitleButtonRect(ptr: KPointer): KPointer 
    native static _Window_setTitleButtonVisible(ptr: KPointer, isMaximizeVisible: KInt, isMinimizeVisible: KInt, isSplitVisible: KInt): void 
    native static _Window_setWindowTitleButtonVisible(ptr: KPointer, isMaximizeVisible: KInt, isMinimizeVisible: KInt): void 
    native static _Window_enableLandscapeMultiWindow(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_startMoving(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_enableDrag(ptr: KPointer, enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_disableLandscapeMultiWindow(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_onWindowTitleButtonRectChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowTitleButtonRectChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowMask(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_onWindowRectChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowRectChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_setWindowGrayScale(ptr: KPointer, grayScale: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setImmersiveModeEnabledState(ptr: KPointer, enabled: KInt): void 
    native static _Window_getImmersiveModeEnabledState(ptr: KPointer): boolean 
    native static _Window_getWindowStatus(ptr: KPointer): KPointer 
    native static _Window_isFocused(ptr: KPointer): boolean 
    native static _Window_createSubWindowWithOptions(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _Window_setTitleAndDockHoverShown(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_ctor(): KPointer 
    native static _WindowStage_getFinalizer(): KPointer 
    native static _WindowStage_getMainWindow0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_getMainWindow1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_getMainWindowSync(ptr: KPointer): KPointer 
    native static _WindowStage_createSubWindow0(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_createSubWindow1(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_createSubWindowWithOptions(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_getSubWindow0(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_getSubWindow1(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_loadContent0(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_loadContent1(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_loadContent2(ptr: KPointer, path: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_loadContentByName0(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_loadContentByName1(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_loadContentByName2(ptr: KPointer, name: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _WindowStage_onWindowStageEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_offWindowStageEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_onWindowStageClose(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_offWindowStageClose(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _WindowStage_disableWindowDecor(ptr: KPointer): void 
    native static _WindowStage_setShowOnLockScreen(ptr: KPointer, showOnLockScreen: KInt): void 
    native static _WindowStage_setDefaultDensityEnabled(ptr: KPointer, enabled: KInt): void 
    native static _GlobalScope_ohos_window_createWindow0(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_createWindow1(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_create0(id: KStringPtr, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_create1(id: KStringPtr, type: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_create2(thisArray: KUint8ArrayPtr, thisLength: int32, id: KStringPtr, type: KInt): KPointer 
    native static _GlobalScope_ohos_window_create3(thisArray: KUint8ArrayPtr, thisLength: int32, id: KStringPtr, type: KInt): void 
    native static _GlobalScope_ohos_window_find0(id: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_find1(id: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_findWindow(name: KStringPtr): KPointer 
    native static _GlobalScope_ohos_window_getTopWindow0(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_getTopWindow1(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_getTopWindow2(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_getTopWindow3(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_getLastWindow0(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_getLastWindow1(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_minimizeAll0(id: number, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_minimizeAll1(id: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_toggleShownStateForAllAppWindows0(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_toggleShownStateForAllAppWindows1(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_setWindowLayoutMode0(mode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_setWindowLayoutMode1(mode: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_setGestureNavigationEnabled0(enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_setGestureNavigationEnabled1(enable: KInt, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_shiftAppWindowFocus(sourceWindowId: number, targetWindowId: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_getVisibleWindowInfo(thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_getWindowsByCoordinate(displayId: number, thisArray: KUint8ArrayPtr, thisLength: int32): KPointer 
    native static _GlobalScope_ohos_window_onSystemBarTintChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_offSystemBarTintChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_onGestureNavigationEnabledChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_offGestureNavigationEnabledChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_onWaterMarkFlagChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _GlobalScope_ohos_window_offWaterMarkFlagChange(thisArray: KUint8ArrayPtr, thisLength: int32): void 
}