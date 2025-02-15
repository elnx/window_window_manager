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

import { window, window_WindowType, window_WindowLayoutMode } from "./window"
import { BaseContext, BaseContextInternal } from "./OHBaseContextMaterialized"
import { TypeChecker } from "#components"
import { Finalizable, isResource, isInstanceOf, runtimeType, RuntimeType, SerializerBase, registerCallback, wrapCallback, KPointer, NativeBuffer } from "@koalaui/interop"
import { MaterializedBase } from "./MaterializedBase"
import { Serializer } from "./peers/Serializer"
import { unsafeCast } from "./shared/generated-utils"
import { CallbackKind } from "./peers/CallbackKind"
import { int32, float32 } from "@koalaui/common"
import { WINDOWNativeModule } from "./WINDOWNativeModule"
export class GlobalScope_ohos_window {
    public static createWindow(config: window.Configuration, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
        const config_type = runtimeType(config)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const config_casted = config as (window.Configuration)
            return GlobalScope_ohos_window.createWindow1_serialize(config_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const config_casted = config as (window.Configuration)
            const callback__casted = callback_ as (((result: window.Window) => void))
            return GlobalScope_ohos_window.createWindow0_serialize(config_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static create(ctx: string | BaseContext, id: window_WindowType | string, type?: ((result: window.Window) => void) | window_WindowType, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
        const ctx_type = runtimeType(ctx)
        const id_type = runtimeType(id)
        const type_type = runtimeType(type)
        const callback__type = runtimeType(callback_)
        if ((RuntimeType.STRING == ctx_type) && (TypeChecker.iswindow_WindowType(id)) && (RuntimeType.UNDEFINED == type_type) && (RuntimeType.UNDEFINED == callback__type)) {
            const id_casted = ctx as (string)
            const type_casted = id as (window_WindowType)
            return GlobalScope_ohos_window.create1_serialize(id_casted, type_casted)
        }
        if ((RuntimeType.STRING == ctx_type) && (TypeChecker.iswindow_WindowType(id)) && (RuntimeType.FUNCTION == type_type) && (RuntimeType.UNDEFINED == callback__type)) {
            const id_casted = ctx as (string)
            const type_casted = id as (window_WindowType)
            const callback__casted = type as (((result: window.Window) => void))
            return GlobalScope_ohos_window.create0_serialize(id_casted, type_casted, callback__casted)
        }
        if ((((RuntimeType.OBJECT) == (ctx_type)) && (TypeChecker.isBaseContext(ctx, false))) && (RuntimeType.STRING == id_type) && (TypeChecker.iswindow_WindowType(type)) && (RuntimeType.UNDEFINED == callback__type)) {
            const ctx_casted = ctx as (BaseContext)
            const id_casted = id as (string)
            const type_casted = type as (window_WindowType)
            return GlobalScope_ohos_window.create2_serialize(ctx_casted, id_casted, type_casted)
        }
        if ((((RuntimeType.OBJECT) == (ctx_type)) && (TypeChecker.isBaseContext(ctx, false))) && (RuntimeType.STRING == id_type) && (TypeChecker.iswindow_WindowType(type)) && (RuntimeType.FUNCTION == callback__type)) {
            const ctx_casted = ctx as (BaseContext)
            const id_casted = id as (string)
            const type_casted = type as (window_WindowType)
            const callback__casted = callback_ as (((result: window.Window) => void))
            return GlobalScope_ohos_window.create3_serialize(ctx_casted, id_casted, type_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static find(id: string, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
        const id_type = runtimeType(id)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const id_casted = id as (string)
            return GlobalScope_ohos_window.find1_serialize(id_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const id_casted = id as (string)
            const callback__casted = callback_ as (((result: window.Window) => void))
            return GlobalScope_ohos_window.find0_serialize(id_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static findWindow(name: string): window.Window {
        const name_casted = name as (string)
        return GlobalScope_ohos_window.findWindow_serialize(name_casted)
    }
    public static getTopWindow(ctx?: ((result: window.Window) => void) | BaseContext, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
        const ctx_type = runtimeType(ctx)
        const callback__type = runtimeType(callback_)
        if ((RuntimeType.UNDEFINED == ctx_type) && (RuntimeType.UNDEFINED == callback__type)) {
            return GlobalScope_ohos_window.getTopWindow1_serialize()
        }
        if ((RuntimeType.FUNCTION == ctx_type) && (RuntimeType.UNDEFINED == callback__type)) {
            const callback__casted = ctx as (((result: window.Window) => void))
            return GlobalScope_ohos_window.getTopWindow0_serialize(callback__casted)
        }
        if ((((RuntimeType.OBJECT) == (ctx_type)) && (TypeChecker.isBaseContext(ctx, false))) && (RuntimeType.UNDEFINED == callback__type)) {
            const ctx_casted = ctx as (BaseContext)
            return GlobalScope_ohos_window.getTopWindow2_serialize(ctx_casted)
        }
        if ((((RuntimeType.OBJECT) == (ctx_type)) && (TypeChecker.isBaseContext(ctx, false))) && (RuntimeType.FUNCTION == callback__type)) {
            const ctx_casted = ctx as (BaseContext)
            const callback__casted = callback_ as (((result: window.Window) => void))
            return GlobalScope_ohos_window.getTopWindow3_serialize(ctx_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static getLastWindow(ctx: BaseContext, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
        const ctx_type = runtimeType(ctx)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const ctx_casted = ctx as (BaseContext)
            return GlobalScope_ohos_window.getLastWindow1_serialize(ctx_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const ctx_casted = ctx as (BaseContext)
            const callback__casted = callback_ as (((result: window.Window) => void))
            return GlobalScope_ohos_window.getLastWindow0_serialize(ctx_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static minimizeAll(id: number, callback_?: (() => void)): Promise<void> | void {
        const id_type = runtimeType(id)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const id_casted = id as (number)
            return GlobalScope_ohos_window.minimizeAll1_serialize(id_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const id_casted = id as (number)
            const callback__casted = callback_ as ((() => void))
            return GlobalScope_ohos_window.minimizeAll0_serialize(id_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static toggleShownStateForAllAppWindows(callback_?: (() => void)): Promise<void> | void {
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            return GlobalScope_ohos_window.toggleShownStateForAllAppWindows1_serialize()
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const callback__casted = callback_ as ((() => void))
            return GlobalScope_ohos_window.toggleShownStateForAllAppWindows0_serialize(callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static setWindowLayoutMode(mode: window_WindowLayoutMode, callback_?: (() => void)): Promise<void> | void {
        const mode_type = runtimeType(mode)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const mode_casted = mode as (window_WindowLayoutMode)
            return GlobalScope_ohos_window.setWindowLayoutMode1_serialize(mode_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const mode_casted = mode as (window_WindowLayoutMode)
            const callback__casted = callback_ as ((() => void))
            return GlobalScope_ohos_window.setWindowLayoutMode0_serialize(mode_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static setGestureNavigationEnabled(enable: boolean, callback_?: (() => void)): Promise<void> | void {
        const enable_type = runtimeType(enable)
        const callback__type = runtimeType(callback_)
        if (RuntimeType.UNDEFINED == callback__type) {
            const enable_casted = enable as (boolean)
            return GlobalScope_ohos_window.setGestureNavigationEnabled1_serialize(enable_casted)
        }
        if (RuntimeType.FUNCTION == callback__type) {
            const enable_casted = enable as (boolean)
            const callback__casted = callback_ as ((() => void))
            return GlobalScope_ohos_window.setGestureNavigationEnabled0_serialize(enable_casted, callback__casted)
        }
        throw new Error("Can not select appropriate overload")
    }
    public static shiftAppWindowFocus(sourceWindowId: number, targetWindowId: number): Promise<void> {
        const sourceWindowId_casted = sourceWindowId as (number)
        const targetWindowId_casted = targetWindowId as (number)
        return GlobalScope_ohos_window.shiftAppWindowFocus_serialize(sourceWindowId_casted, targetWindowId_casted)
    }
    public static getVisibleWindowInfo(): Promise<Array<window.WindowInfo>> {
        return GlobalScope_ohos_window.getVisibleWindowInfo_serialize()
    }
    public static getWindowsByCoordinate(displayId: number, windowNumber?: number, x?: number, y?: number): Promise<Array<window.Window>> {
        const displayId_casted = displayId as (number)
        const windowNumber_casted = windowNumber as (number | undefined)
        const x_casted = x as (number | undefined)
        const y_casted = y as (number | undefined)
        return GlobalScope_ohos_window.getWindowsByCoordinate_serialize(displayId_casted, windowNumber_casted, x_casted, y_casted)
    }
    public static onSystemBarTintChange(callback_: ((parameter: window.SystemBarTintState) => void)): void {
        const callback__casted = callback_ as (((parameter: window.SystemBarTintState) => void))
        GlobalScope_ohos_window.onSystemBarTintChange_serialize(callback__casted)
        return
    }
    public static offSystemBarTintChange(callback_?: ((parameter: window.SystemBarTintState) => void)): void {
        const callback__casted = callback_ as (((parameter: window.SystemBarTintState) => void) | undefined)
        GlobalScope_ohos_window.offSystemBarTintChange_serialize(callback__casted)
        return
    }
    public static onGestureNavigationEnabledChange(callback_: ((parameter: boolean) => void)): void {
        const callback__casted = callback_ as (((parameter: boolean) => void))
        GlobalScope_ohos_window.onGestureNavigationEnabledChange_serialize(callback__casted)
        return
    }
    public static offGestureNavigationEnabledChange(callback_?: ((parameter: boolean) => void)): void {
        const callback__casted = callback_ as (((parameter: boolean) => void) | undefined)
        GlobalScope_ohos_window.offGestureNavigationEnabledChange_serialize(callback__casted)
        return
    }
    public static onWaterMarkFlagChange(callback_: ((parameter: boolean) => void)): void {
        const callback__casted = callback_ as (((parameter: boolean) => void))
        GlobalScope_ohos_window.onWaterMarkFlagChange_serialize(callback__casted)
        return
    }
    public static offWaterMarkFlagChange(callback_?: ((parameter: boolean) => void)): void {
        const callback__casted = callback_ as (((parameter: boolean) => void) | undefined)
        GlobalScope_ohos_window.offWaterMarkFlagChange_serialize(callback__casted)
        return
    }
    on(type: string, callback_: ((parameter: window.SystemBarTintState) => void)): void {
        throw new Error("TBD")
    }
    off(type: string, callback_: ((parameter: window.SystemBarTintState) => void)): void {
        throw new Error("TBD")
    }
    private static createWindow0_serialize(config: window.Configuration, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeConfiguration(config)
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_createWindow0(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static createWindow1_serialize(config: window.Configuration): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeConfiguration(config)
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_createWindow1(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static create0_serialize(id: string, type: window_WindowType, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_create0(id, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static create1_serialize(id: string, type: window_WindowType): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_create1(id, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static create2_serialize(ctx: BaseContext, id: string, type: window_WindowType): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_create2(thisSerializer.asArray(), thisSerializer.length(), id, (type.valueOf() as int32))
        thisSerializer.release()
        return retval
    }
    private static create3_serialize(ctx: BaseContext, id: string, type: window_WindowType, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_create3(thisSerializer.asArray(), thisSerializer.length(), id, (type.valueOf() as int32))
        thisSerializer.release()
    }
    private static find0_serialize(id: string, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_find0(id, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static find1_serialize(id: string): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_find1(id, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static findWindow_serialize(name: string): window.Window {
        const retval  = WINDOWNativeModule._GlobalScope_ohos_window_findWindow(name)
        throw new Error("Object deserialization is not implemented.")
    }
    private static getTopWindow0_serialize(callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_getTopWindow0(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static getTopWindow1_serialize(): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_getTopWindow1(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static getTopWindow2_serialize(ctx: BaseContext): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_getTopWindow2(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static getTopWindow3_serialize(ctx: BaseContext, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_getTopWindow3(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static getLastWindow0_serialize(ctx: BaseContext, callback_: ((result: window.Window) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_getLastWindow0(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static getLastWindow1_serialize(ctx: BaseContext): Promise<window.Window> {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.writeBaseContext(ctx)
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_getLastWindow1(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static minimizeAll0_serialize(id: number, callback_: (() => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_minimizeAll0(id, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static minimizeAll1_serialize(id: number): Promise<void> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_minimizeAll1(id, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static toggleShownStateForAllAppWindows0_serialize(callback_: (() => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_toggleShownStateForAllAppWindows0(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static toggleShownStateForAllAppWindows1_serialize(): Promise<void> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_toggleShownStateForAllAppWindows1(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static setWindowLayoutMode0_serialize(mode: window_WindowLayoutMode, callback_: (() => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_setWindowLayoutMode0((mode.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static setWindowLayoutMode1_serialize(mode: window_WindowLayoutMode): Promise<void> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_setWindowLayoutMode1((mode.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static setGestureNavigationEnabled0_serialize(enable: boolean, callback_: (() => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_setGestureNavigationEnabled0(enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static setGestureNavigationEnabled1_serialize(enable: boolean): Promise<void> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_setGestureNavigationEnabled1(enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static shiftAppWindowFocus_serialize(sourceWindowId: number, targetWindowId: number): Promise<void> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_shiftAppWindowFocus(sourceWindowId, targetWindowId, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static getVisibleWindowInfo_serialize(): Promise<Array<window.WindowInfo>> {
        const thisSerializer : Serializer = Serializer.hold()
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<Array<window.WindowInfo>>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_getVisibleWindowInfo(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static getWindowsByCoordinate_serialize(displayId: number, windowNumber?: number, x?: number, y?: number): Promise<Array<window.Window>> {
        const thisSerializer : Serializer = Serializer.hold()
        let windowNumber_type : int32 = RuntimeType.UNDEFINED
        windowNumber_type = runtimeType(windowNumber)
        thisSerializer.writeInt8(windowNumber_type as int32)
        if ((RuntimeType.UNDEFINED) != (windowNumber_type)) {
            const windowNumber_value  = windowNumber!
            thisSerializer.writeNumber(windowNumber_value)
        }
        let x_type : int32 = RuntimeType.UNDEFINED
        x_type = runtimeType(x)
        thisSerializer.writeInt8(x_type as int32)
        if ((RuntimeType.UNDEFINED) != (x_type)) {
            const x_value  = x!
            thisSerializer.writeNumber(x_value)
        }
        let y_type : int32 = RuntimeType.UNDEFINED
        y_type = runtimeType(y)
        thisSerializer.writeInt8(y_type as int32)
        if ((RuntimeType.UNDEFINED) != (y_type)) {
            const y_value  = y!
            thisSerializer.writeNumber(y_value)
        }
        const retval  = thisSerializer.holdAndWriteCallbackForPromise<Array<window.Window>>()[0]
        WINDOWNativeModule._GlobalScope_ohos_window_getWindowsByCoordinate(displayId, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private static onSystemBarTintChange_serialize(callback_: ((parameter: window.SystemBarTintState) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_onSystemBarTintChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static offSystemBarTintChange_serialize(callback_?: ((parameter: window.SystemBarTintState) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        let callback__type : int32 = RuntimeType.UNDEFINED
        callback__type = runtimeType(callback_)
        thisSerializer.writeInt8(callback__type as int32)
        if ((RuntimeType.UNDEFINED) != (callback__type)) {
            const callback__value  = callback_!
            thisSerializer.holdAndWriteCallback(callback__value)
        }
        WINDOWNativeModule._GlobalScope_ohos_window_offSystemBarTintChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static onGestureNavigationEnabledChange_serialize(callback_: ((parameter: boolean) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_onGestureNavigationEnabledChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static offGestureNavigationEnabledChange_serialize(callback_?: ((parameter: boolean) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        let callback__type : int32 = RuntimeType.UNDEFINED
        callback__type = runtimeType(callback_)
        thisSerializer.writeInt8(callback__type as int32)
        if ((RuntimeType.UNDEFINED) != (callback__type)) {
            const callback__value  = callback_!
            thisSerializer.holdAndWriteCallback(callback__value)
        }
        WINDOWNativeModule._GlobalScope_ohos_window_offGestureNavigationEnabledChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static onWaterMarkFlagChange_serialize(callback_: ((parameter: boolean) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        WINDOWNativeModule._GlobalScope_ohos_window_onWaterMarkFlagChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
    private static offWaterMarkFlagChange_serialize(callback_?: ((parameter: boolean) => void)): void {
        const thisSerializer : Serializer = Serializer.hold()
        let callback__type : int32 = RuntimeType.UNDEFINED
        callback__type = runtimeType(callback_)
        thisSerializer.writeInt8(callback__type as int32)
        if ((RuntimeType.UNDEFINED) != (callback__type)) {
            const callback__value  = callback_!
            thisSerializer.holdAndWriteCallback(callback__value)
        }
        WINDOWNativeModule._GlobalScope_ohos_window_offWaterMarkFlagChange(thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
    }
}
