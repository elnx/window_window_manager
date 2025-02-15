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


// WARNING! THIS FILE IS AUTO-GENERATED, DO NOT MAKE CHANGES, THEY WILL BE LOST ON NEXT GENERATION!

import { GlobalScope_ohos_window } from "./OHGlobalScopeOhosWindowMaterialized"
import { window, window_WindowType, window_WindowLayoutMode } from "./OHWindowNamespace"
import { BaseContext } from "./OHBaseContextMaterialized"
export function createWindow(config: window.Configuration, callback_?: ((result: window.Window) => void) | undefined): void {
    GlobalScope_ohos_window.createWindow(config, callback_)
}
export function create(ctx: string | BaseContext, id: window_WindowType | string, type?: ((result: window.Window) => void) | window_WindowType | undefined, callback_?: ((result: window.Window) => void) | undefined): void {
    GlobalScope_ohos_window.create(ctx, id, type, callback_)
}
export function find(id: string, callback_?: ((result: window.Window) => void) | undefined): void {
    GlobalScope_ohos_window.find(id, callback_)
}
export function findWindow(name: string): window.Window {
    return GlobalScope_ohos_window.findWindow(name)
}
export function getTopWindow(ctx?: ((result: window.Window) => void) | BaseContext | undefined, callback_?: ((result: window.Window) => void) | undefined): void {
    GlobalScope_ohos_window.getTopWindow(ctx, callback_)
}
export function getLastWindow(ctx: BaseContext, callback_?: ((result: window.Window) => void) | undefined): void {
    GlobalScope_ohos_window.getLastWindow(ctx, callback_)
}
export function minimizeAll(id: number, callback_?: (() => void) | undefined): void {
    GlobalScope_ohos_window.minimizeAll(id, callback_)
}
export function toggleShownStateForAllAppWindows(callback_?: (() => void) | undefined): void {
    GlobalScope_ohos_window.toggleShownStateForAllAppWindows(callback_)
}
export function setWindowLayoutMode(mode: window_WindowLayoutMode, callback_?: (() => void) | undefined): void {
    GlobalScope_ohos_window.setWindowLayoutMode(mode, callback_)
}
export function setGestureNavigationEnabled(enable: boolean, callback_?: (() => void) | undefined): void {
    GlobalScope_ohos_window.setGestureNavigationEnabled(enable, callback_)
}
export function shiftAppWindowFocus(sourceWindowId: number, targetWindowId: number): Promise<void> {
    return GlobalScope_ohos_window.shiftAppWindowFocus(sourceWindowId, targetWindowId)
}
export function getVisibleWindowInfo(): Promise<Array<window.WindowInfo>> {
    return GlobalScope_ohos_window.getVisibleWindowInfo()
}
export function getWindowsByCoordinate(displayId: number, windowNumber: number, x: number, y: number): Promise<Array<window.Window>> {
    return GlobalScope_ohos_window.getWindowsByCoordinate(displayId, windowNumber, x, y)
}
export function onSystemBarTintChange(callback_: ((parameter: window.SystemBarTintState) => void)): void {
    GlobalScope_ohos_window.onSystemBarTintChange(callback_)
}
export function offSystemBarTintChange(callback_: ((parameter: window.SystemBarTintState) => void)): void {
    GlobalScope_ohos_window.offSystemBarTintChange(callback_)
}
export function onGestureNavigationEnabledChange(callback_: ((parameter: boolean) => void)): void {
    GlobalScope_ohos_window.onGestureNavigationEnabledChange(callback_)
}
export function offGestureNavigationEnabledChange(callback_: ((parameter: boolean) => void)): void {
    GlobalScope_ohos_window.offGestureNavigationEnabledChange(callback_)
}
export function onWaterMarkFlagChange(callback_: ((parameter: boolean) => void)): void {
    GlobalScope_ohos_window.onWaterMarkFlagChange(callback_)
}
export function offWaterMarkFlagChange(callback_: ((parameter: boolean) => void)): void {
    GlobalScope_ohos_window.offWaterMarkFlagChange(callback_)
}
