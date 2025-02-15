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

import { TypeChecker } from "#components"
import { Finalizable, isResource, isInstanceOf, runtimeType, RuntimeType, SerializerBase, registerCallback, wrapCallback, KPointer, NativeBuffer } from "@koalaui/interop"
import { MaterializedBase } from "./MaterializedBase"
import { Serializer } from "./peers/Serializer"
import { unsafeCast } from "./shared/generated-utils"
import { CallbackKind } from "./peers/CallbackKind"
import { int32, float32, int64 } from "@koalaui/common"
import { WINDOWNativeModule } from "./WINDOWNativeModule"
import { BaseContext } from "./OHBaseContextMaterialized"
export namespace window {
    export class TransitionContextInternal implements MaterializedBase,TransitionContext {
        peer?: Finalizable | undefined
        public getPeer(): Finalizable | undefined {
            return this.peer
        }
        get toWindow(): window.Window {
            throw new Error("Not implemented")
        }
        set toWindow(toWindow: window.Window) {
            this.setToWindow(toWindow)
        }
        static ctor(): KPointer {
            const retval  = WINDOWNativeModule._TransitionContext_ctor()
            return retval
        }
         constructor() {
            const ctorPtr : KPointer = TransitionContextInternal.ctor()
            this.peer = new Finalizable(ctorPtr, TransitionContextInternal.getFinalizer())
        }
        static getFinalizer(): KPointer {
            return WINDOWNativeModule._TransitionContext_getFinalizer()
        }
        public completeTransition(isCompleted: boolean): void {
            const isCompleted_casted = isCompleted as (boolean)
            this.completeTransition_serialize(isCompleted_casted)
            return
        }
        private setToWindow(toWindow: window.Window): void {
            const toWindow_casted = toWindow as (window.Window)
            this.setToWindow_serialize(toWindow_casted)
            return
        }
        private completeTransition_serialize(isCompleted: boolean): void {
            WINDOWNativeModule._TransitionContext_completeTransition(this.peer!.ptr, isCompleted ? 1 : 0)
        }
        private setToWindow_serialize(toWindow: window.Window): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeWindow(toWindow)
            WINDOWNativeModule._TransitionContext_setToWindow(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        public static fromPtr(ptr: KPointer): TransitionContextInternal {
            const obj : TransitionContextInternal = new TransitionContextInternal()
            obj.peer = new Finalizable(ptr, TransitionContextInternal.getFinalizer())
            return obj
        }
    }
}
export namespace window {
    export class TransitionControllerInternal implements MaterializedBase,TransitionController {
        peer?: Finalizable | undefined
        public getPeer(): Finalizable | undefined {
            return this.peer
        }
        static ctor(): KPointer {
            const retval  = WINDOWNativeModule._TransitionController_ctor()
            return retval
        }
         constructor() {
            const ctorPtr : KPointer = TransitionControllerInternal.ctor()
            this.peer = new Finalizable(ctorPtr, TransitionControllerInternal.getFinalizer())
        }
        static getFinalizer(): KPointer {
            return WINDOWNativeModule._TransitionController_getFinalizer()
        }
        public animationForShown(context: window.TransitionContext): void {
            const context_casted = context as (window.TransitionContext)
            this.animationForShown_serialize(context_casted)
            return
        }
        public animationForHidden(context: window.TransitionContext): void {
            const context_casted = context as (window.TransitionContext)
            this.animationForHidden_serialize(context_casted)
            return
        }
        private animationForShown_serialize(context: window.TransitionContext): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeTransitionContext(context)
            WINDOWNativeModule._TransitionController_animationForShown(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private animationForHidden_serialize(context: window.TransitionContext): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeTransitionContext(context)
            WINDOWNativeModule._TransitionController_animationForHidden(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        public static fromPtr(ptr: KPointer): TransitionControllerInternal {
            const obj : TransitionControllerInternal = new TransitionControllerInternal()
            obj.peer = new Finalizable(ptr, TransitionControllerInternal.getFinalizer())
            return obj
        }
    }
}
export namespace window {
    export class WindowInternal implements MaterializedBase,Window {
        setNativeObj(nativeObj: int64) {
            this.nativeObj = nativeObj;
            console.info(nativeObj);
        }
        private nativeObj : int64;

        public native loadContent(path: string): int;
        peer?: Finalizable | undefined
        public getPeer(): Finalizable | undefined {
            return this.peer
        }
        static ctor(): KPointer {
            const retval  = WINDOWNativeModule._Window_ctor()
            return retval
        }
         constructor() {
            const ctorPtr : KPointer = WindowInternal.ctor()
            this.peer = new Finalizable(ctorPtr, WindowInternal.getFinalizer())
        }
        static getFinalizer(): KPointer {
            return WINDOWNativeModule._Window_getFinalizer()
        }
        public hide(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.hide1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.hide0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public hideWithAnimation(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.hideWithAnimation1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.hideWithAnimation0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public show(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.show1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.show0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public showWindow(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.showWindow1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.showWindow0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public showWithAnimation(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.showWithAnimation1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.showWithAnimation0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public destroy(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.destroy1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.destroy0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public destroyWindow(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.destroyWindow1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.destroyWindow0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public moveTo(x: number, y: number, callback_?: (() => void)): Promise<void> | void {
            const x_type = runtimeType(x)
            const y_type = runtimeType(y)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const x_casted = x as (number)
                const y_casted = y as (number)
                return this.moveTo0_serialize(x_casted, y_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const x_casted = x as (number)
                const y_casted = y as (number)
                const callback__casted = callback_ as ((() => void))
                return this.moveTo1_serialize(x_casted, y_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public moveWindowTo(x: number, y: number, callback_?: (() => void)): Promise<void> | void {
            const x_type = runtimeType(x)
            const y_type = runtimeType(y)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const x_casted = x as (number)
                const y_casted = y as (number)
                return this.moveWindowTo0_serialize(x_casted, y_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const x_casted = x as (number)
                const y_casted = y as (number)
                const callback__casted = callback_ as ((() => void))
                return this.moveWindowTo1_serialize(x_casted, y_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public moveWindowToAsync(x: number, y: number): Promise<void> {
            const x_casted = x as (number)
            const y_casted = y as (number)
            return this.moveWindowToAsync_serialize(x_casted, y_casted)
        }
        public moveWindowToGlobal(x: number, y: number): Promise<void> {
            const x_casted = x as (number)
            const y_casted = y as (number)
            return this.moveWindowToGlobal_serialize(x_casted, y_casted)
        }
        public resetSize(width: number, height: number, callback_?: (() => void)): Promise<void> | void {
            const width_type = runtimeType(width)
            const height_type = runtimeType(height)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const width_casted = width as (number)
                const height_casted = height as (number)
                return this.resetSize0_serialize(width_casted, height_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const width_casted = width as (number)
                const height_casted = height as (number)
                const callback__casted = callback_ as ((() => void))
                return this.resetSize1_serialize(width_casted, height_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public resize(width: number, height: number, callback_?: (() => void)): Promise<void> | void {
            const width_type = runtimeType(width)
            const height_type = runtimeType(height)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const width_casted = width as (number)
                const height_casted = height as (number)
                return this.resize0_serialize(width_casted, height_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const width_casted = width as (number)
                const height_casted = height as (number)
                const callback__casted = callback_ as ((() => void))
                return this.resize1_serialize(width_casted, height_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public resizeAsync(width: number, height: number): Promise<void> {
            const width_casted = width as (number)
            const height_casted = height as (number)
            return this.resizeAsync_serialize(width_casted, height_casted)
        }
        public setWindowType(type: window_WindowType, callback_?: (() => void)): Promise<void> | void {
            const type_type = runtimeType(type)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const type_casted = type as (window_WindowType)
                return this.setWindowType0_serialize(type_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const type_casted = type as (window_WindowType)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowType1_serialize(type_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowMode(mode: window_WindowMode, callback_?: (() => void)): Promise<void> | void {
            const mode_type = runtimeType(mode)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const mode_casted = mode as (window_WindowMode)
                return this.setWindowMode0_serialize(mode_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const mode_casted = mode as (window_WindowMode)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowMode1_serialize(mode_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getProperties(callback_?: ((result: window.WindowProperties) => void)): Promise<window.WindowProperties> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.getProperties1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: window.WindowProperties) => void))
                return this.getProperties0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getGlobalRect(): window.Rect {
            return this.getGlobalRect_serialize()
        }
        public getWindowProperties(): window.WindowProperties {
            return this.getWindowProperties_serialize()
        }
        public getAvoidArea(type: window_AvoidAreaType, callback_?: ((result: window.AvoidArea) => void)): Promise<window.AvoidArea> | void {
            const type_type = runtimeType(type)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const type_casted = type as (window_AvoidAreaType)
                return this.getAvoidArea1_serialize(type_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const type_casted = type as (window_AvoidAreaType)
                const callback__casted = callback_ as (((result: window.AvoidArea) => void))
                return this.getAvoidArea0_serialize(type_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getWindowAvoidArea(type: window_AvoidAreaType): window.AvoidArea {
            const type_casted = type as (window_AvoidAreaType)
            return this.getWindowAvoidArea_serialize(type_casted)
        }
        public setFullScreen(isFullScreen: boolean, callback_?: (() => void)): Promise<void> | void {
            const isFullScreen_type = runtimeType(isFullScreen)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isFullScreen_casted = isFullScreen as (boolean)
                return this.setFullScreen1_serialize(isFullScreen_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isFullScreen_casted = isFullScreen as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setFullScreen0_serialize(isFullScreen_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setLayoutFullScreen(isLayoutFullScreen: boolean, callback_?: (() => void)): Promise<void> | void {
            const isLayoutFullScreen_type = runtimeType(isLayoutFullScreen)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isLayoutFullScreen_casted = isLayoutFullScreen as (boolean)
                return this.setLayoutFullScreen1_serialize(isLayoutFullScreen_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isLayoutFullScreen_casted = isLayoutFullScreen as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setLayoutFullScreen0_serialize(isLayoutFullScreen_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowLayoutFullScreen(isLayoutFullScreen: boolean, callback_?: (() => void)): Promise<void> | void {
            const isLayoutFullScreen_type = runtimeType(isLayoutFullScreen)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isLayoutFullScreen_casted = isLayoutFullScreen as (boolean)
                return this.setWindowLayoutFullScreen1_serialize(isLayoutFullScreen_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isLayoutFullScreen_casted = isLayoutFullScreen as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowLayoutFullScreen0_serialize(isLayoutFullScreen_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setSystemBarEnable(names: Array<string>, callback_?: (() => void)): Promise<void> | void {
            const names_type = runtimeType(names)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const names_casted = names as (Array<string>)
                return this.setSystemBarEnable1_serialize(names_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const names_casted = names as (Array<string>)
                const callback__casted = callback_ as ((() => void))
                return this.setSystemBarEnable0_serialize(names_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowSystemBarEnable(names: Array<string>, callback_?: (() => void)): Promise<void> | void {
            const names_type = runtimeType(names)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const names_casted = names as (Array<string>)
                return this.setWindowSystemBarEnable1_serialize(names_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const names_casted = names as (Array<string>)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowSystemBarEnable0_serialize(names_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setSpecificSystemBarEnabled(name: window.SpecificSystemBar, enable: boolean, enableAnimation?: boolean): Promise<void> {
            const name_casted = name as (window.SpecificSystemBar)
            const enable_casted = enable as (boolean)
            const enableAnimation_casted = enableAnimation as (boolean | undefined)
            return this.setSpecificSystemBarEnabled_serialize(name_casted, enable_casted, enableAnimation_casted)
        }
        public setSystemBarProperties(systemBarProperties: window.SystemBarProperties, callback_?: (() => void)): Promise<void> | void {
            const systemBarProperties_type = runtimeType(systemBarProperties)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const systemBarProperties_casted = systemBarProperties as (window.SystemBarProperties)
                return this.setSystemBarProperties1_serialize(systemBarProperties_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const systemBarProperties_casted = systemBarProperties as (window.SystemBarProperties)
                const callback__casted = callback_ as ((() => void))
                return this.setSystemBarProperties0_serialize(systemBarProperties_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowSystemBarProperties(systemBarProperties: window.SystemBarProperties, callback_?: (() => void)): Promise<void> | void {
            const systemBarProperties_type = runtimeType(systemBarProperties)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const systemBarProperties_casted = systemBarProperties as (window.SystemBarProperties)
                return this.setWindowSystemBarProperties1_serialize(systemBarProperties_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const systemBarProperties_casted = systemBarProperties as (window.SystemBarProperties)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowSystemBarProperties0_serialize(systemBarProperties_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getWindowSystemBarProperties(): window.SystemBarProperties {
            return this.getWindowSystemBarProperties_serialize()
        }
        public setGestureBackEnabled(enabled: boolean): Promise<void> {
            const enabled_casted = enabled as (boolean)
            return this.setGestureBackEnabled_serialize(enabled_casted)
        }
        public isGestureBackEnabled(): boolean {
            return this.isGestureBackEnabled_serialize()
        }
        public setPreferredOrientation(orientation: window_Orientation, callback_?: (() => void)): Promise<void> | void {
            const orientation_type = runtimeType(orientation)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const orientation_casted = orientation as (window_Orientation)
                return this.setPreferredOrientation0_serialize(orientation_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const orientation_casted = orientation as (window_Orientation)
                const callback__casted = callback_ as ((() => void))
                return this.setPreferredOrientation1_serialize(orientation_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getPreferredOrientation(): window_Orientation {
            return this.getPreferredOrientation_serialize()
        }
        public loadContent(path: string, storage?: LocalStorage | (() => void), callback_?: (() => void)): Promise<void> | void {
            const path_type = runtimeType(path)
            const storage_type = runtimeType(storage)
            const callback__type = runtimeType(callback_)
            if ((RuntimeType.UNDEFINED == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const path_casted = path as (string)
                return this.loadContent3_serialize(path_casted)
            }
            if ((RuntimeType.OBJECT == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const path_casted = path as (string)
                const storage_casted = storage as (LocalStorage)
                return this.loadContent1_serialize(path_casted, storage_casted)
            }
            if ((RuntimeType.FUNCTION == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const path_casted = path as (string)
                const callback__casted = storage as ((() => void))
                return this.loadContent2_serialize(path_casted, callback__casted)
            }
            if ((RuntimeType.OBJECT == storage_type) && (RuntimeType.FUNCTION == callback__type)) {
                const path_casted = path as (string)
                const storage_casted = storage as (LocalStorage)
                const callback__casted = callback_ as ((() => void))
                return this.loadContent0_serialize(path_casted, storage_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setUIContent(path: string, callback_?: (() => void)): Promise<void> | void {
            const path_type = runtimeType(path)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const path_casted = path as (string)
                return this.setUIContent1_serialize(path_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const path_casted = path as (string)
                const callback__casted = callback_ as ((() => void))
                return this.setUIContent0_serialize(path_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public loadContentByName(name: string, storage?: (() => void) | LocalStorage | LocalStorage | undefined, callback_?: (() => void)): void | Promise<void> {
            const name_type = runtimeType(name)
            const storage_type = runtimeType(storage)
            const callback__type = runtimeType(callback_)
            if ((RuntimeType.FUNCTION == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const name_casted = name as (string)
                const callback__casted = storage as ((() => void))
                return this.loadContentByName1_serialize(name_casted, callback__casted)
            }
            if ((RuntimeType.OBJECT == storage_type) && (RuntimeType.FUNCTION == callback__type)) {
                const name_casted = name as (string)
                const storage_casted = storage as (LocalStorage)
                const callback__casted = callback_ as ((() => void))
                return this.loadContentByName0_serialize(name_casted, storage_casted, callback__casted)
            }
            if (((RuntimeType.OBJECT == storage_type) || (RuntimeType.UNDEFINED == storage_type)) && (RuntimeType.UNDEFINED == callback__type)) {
                const name_casted = name as (string)
                const storage_casted = storage as (LocalStorage | undefined)
                return this.loadContentByName2_serialize(name_casted, storage_casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public isShowing(callback_?: ((result: boolean) => void)): Promise<boolean> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.isShowing1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: boolean) => void))
                return this.isShowing0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public isWindowShowing(): boolean {
            return this.isWindowShowing_serialize()
        }
        public onWindowSizeChange(callback_: ((parameter: window.Size) => void)): void {
            const callback__casted = callback_ as (((parameter: window.Size) => void))
            this.onWindowSizeChange_serialize(callback__casted)
            return
        }
        public offWindowSizeChange(callback_?: ((parameter: window.Size) => void)): void {
            const callback__casted = callback_ as (((parameter: window.Size) => void) | undefined)
            this.offWindowSizeChange_serialize(callback__casted)
            return
        }
        public onSystemAvoidAreaChange(callback_: ((parameter: window.AvoidArea) => void)): void {
            const callback__casted = callback_ as (((parameter: window.AvoidArea) => void))
            this.onSystemAvoidAreaChange_serialize(callback__casted)
            return
        }
        public offSystemAvoidAreaChange(callback_?: ((parameter: window.AvoidArea) => void)): void {
            const callback__casted = callback_ as (((parameter: window.AvoidArea) => void) | undefined)
            this.offSystemAvoidAreaChange_serialize(callback__casted)
            return
        }
        public onAvoidAreaChange(callback_: ((parameter: window.AvoidAreaOptions) => void)): void {
            const callback__casted = callback_ as (((parameter: window.AvoidAreaOptions) => void))
            this.onAvoidAreaChange_serialize(callback__casted)
            return
        }
        public offAvoidAreaChange(callback_?: ((parameter: window.AvoidAreaOptions) => void)): void {
            const callback__casted = callback_ as (((parameter: window.AvoidAreaOptions) => void) | undefined)
            this.offAvoidAreaChange_serialize(callback__casted)
            return
        }
        public onKeyboardHeightChange(callback_: ((parameter: number) => void)): void {
            const callback__casted = callback_ as (((parameter: number) => void))
            this.onKeyboardHeightChange_serialize(callback__casted)
            return
        }
        public offKeyboardHeightChange(callback_?: ((parameter: number) => void)): void {
            const callback__casted = callback_ as (((parameter: number) => void) | undefined)
            this.offKeyboardHeightChange_serialize(callback__casted)
            return
        }
        public onTouchOutside(callback_: (() => void)): void {
            const callback__casted = callback_ as ((() => void))
            this.onTouchOutside_serialize(callback__casted)
            return
        }
        public offTouchOutside(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offTouchOutside_serialize(callback__casted)
            return
        }
        public onWindowVisibilityChange(callback_: ((parameter: boolean) => void)): void {
            const callback__casted = callback_ as (((parameter: boolean) => void))
            this.onWindowVisibilityChange_serialize(callback__casted)
            return
        }
        public offWindowVisibilityChange(callback_?: ((parameter: boolean) => void)): void {
            const callback__casted = callback_ as (((parameter: boolean) => void) | undefined)
            this.offWindowVisibilityChange_serialize(callback__casted)
            return
        }
        public onNoInteractionDetected(timeout: number, callback_: (() => void)): void {
            const timeout_casted = timeout as (number)
            const callback__casted = callback_ as ((() => void))
            this.onNoInteractionDetected_serialize(timeout_casted, callback__casted)
            return
        }
        public offNoInteractionDetected(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offNoInteractionDetected_serialize(callback__casted)
            return
        }
        public onScreenshot(callback_: (() => void)): void {
            const callback__casted = callback_ as ((() => void))
            this.onScreenshot_serialize(callback__casted)
            return
        }
        public offScreenshot(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offScreenshot_serialize(callback__casted)
            return
        }
        public onDialogTargetTouch(callback_: (() => void)): void {
            const callback__casted = callback_ as ((() => void))
            this.onDialogTargetTouch_serialize(callback__casted)
            return
        }
        public offDialogTargetTouch(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offDialogTargetTouch_serialize(callback__casted)
            return
        }
        public onWindowEvent(callback_: ((parameter: window_WindowEventType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowEventType) => void))
            this.onWindowEvent_serialize(callback__casted)
            return
        }
        public offWindowEvent(callback_?: ((parameter: window_WindowEventType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowEventType) => void) | undefined)
            this.offWindowEvent_serialize(callback__casted)
            return
        }
        public onWindowStatusChange(callback_: ((parameter: window_WindowStatusType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowStatusType) => void))
            this.onWindowStatusChange_serialize(callback__casted)
            return
        }
        public offWindowStatusChange(callback_?: ((parameter: window_WindowStatusType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowStatusType) => void) | undefined)
            this.offWindowStatusChange_serialize(callback__casted)
            return
        }
        public onSubWindowClose(callback_: (() => void)): void {
            const callback__casted = callback_ as ((() => void))
            this.onSubWindowClose_serialize(callback__casted)
            return
        }
        public offSubWindowClose(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offSubWindowClose_serialize(callback__casted)
            return
        }
        public setDialogBackGestureEnabled(enabled: boolean): Promise<void> {
            const enabled_casted = enabled as (boolean)
            return this.setDialogBackGestureEnabled_serialize(enabled_casted)
        }
        public isSupportWideGamut(callback_?: ((result: boolean) => void)): Promise<boolean> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.isSupportWideGamut0_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: boolean) => void))
                return this.isSupportWideGamut1_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public isWindowSupportWideGamut(callback_?: ((result: boolean) => void)): Promise<boolean> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.isWindowSupportWideGamut0_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: boolean) => void))
                return this.isWindowSupportWideGamut1_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setColorSpace(colorSpace: window_ColorSpace, callback_?: (() => void)): Promise<void> | void {
            const colorSpace_type = runtimeType(colorSpace)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const colorSpace_casted = colorSpace as (window_ColorSpace)
                return this.setColorSpace0_serialize(colorSpace_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const colorSpace_casted = colorSpace as (window_ColorSpace)
                const callback__casted = callback_ as ((() => void))
                return this.setColorSpace1_serialize(colorSpace_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowColorSpace(colorSpace: window_ColorSpace, callback_?: (() => void)): Promise<void> | void {
            const colorSpace_type = runtimeType(colorSpace)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const colorSpace_casted = colorSpace as (window_ColorSpace)
                return this.setWindowColorSpace0_serialize(colorSpace_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const colorSpace_casted = colorSpace as (window_ColorSpace)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowColorSpace1_serialize(colorSpace_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getColorSpace(callback_?: ((result: window_ColorSpace) => void)): Promise<window_ColorSpace> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.getColorSpace0_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: window_ColorSpace) => void))
                return this.getColorSpace1_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getWindowColorSpace(): window_ColorSpace {
            return this.getWindowColorSpace_serialize()
        }
        public setBackgroundColor(color: string, callback_?: (() => void)): Promise<void> | void {
            const color_type = runtimeType(color)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const color_casted = color as (string)
                return this.setBackgroundColor0_serialize(color_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const color_casted = color as (string)
                const callback__casted = callback_ as ((() => void))
                return this.setBackgroundColor1_serialize(color_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowBackgroundColor(color: string): void {
            const color_casted = color as (string)
            this.setWindowBackgroundColor_serialize(color_casted)
            return
        }
        public setBrightness(brightness: number, callback_?: (() => void)): Promise<void> | void {
            const brightness_type = runtimeType(brightness)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const brightness_casted = brightness as (number)
                return this.setBrightness0_serialize(brightness_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const brightness_casted = brightness as (number)
                const callback__casted = callback_ as ((() => void))
                return this.setBrightness1_serialize(brightness_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setTopmost(isTopmost: boolean): Promise<void> {
            const isTopmost_casted = isTopmost as (boolean)
            return this.setTopmost_serialize(isTopmost_casted)
        }
        public setWindowTopmost(isWindowTopmost: boolean): Promise<void> {
            const isWindowTopmost_casted = isWindowTopmost as (boolean)
            return this.setWindowTopmost_serialize(isWindowTopmost_casted)
        }
        public setWindowBrightness(brightness: number, callback_?: (() => void)): Promise<void> | void {
            const brightness_type = runtimeType(brightness)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const brightness_casted = brightness as (number)
                return this.setWindowBrightness0_serialize(brightness_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const brightness_casted = brightness as (number)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowBrightness1_serialize(brightness_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setDimBehind(dimBehindValue: number, callback_?: (() => void)): Promise<void> | void {
            const dimBehindValue_type = runtimeType(dimBehindValue)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const dimBehindValue_casted = dimBehindValue as (number)
                return this.setDimBehind1_serialize(dimBehindValue_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const dimBehindValue_casted = dimBehindValue as (number)
                const callback__casted = callback_ as ((() => void))
                return this.setDimBehind0_serialize(dimBehindValue_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setFocusable(isFocusable: boolean, callback_?: (() => void)): Promise<void> | void {
            const isFocusable_type = runtimeType(isFocusable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isFocusable_casted = isFocusable as (boolean)
                return this.setFocusable0_serialize(isFocusable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isFocusable_casted = isFocusable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setFocusable1_serialize(isFocusable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowFocusable(isFocusable: boolean, callback_?: (() => void)): Promise<void> | void {
            const isFocusable_type = runtimeType(isFocusable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isFocusable_casted = isFocusable as (boolean)
                return this.setWindowFocusable0_serialize(isFocusable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isFocusable_casted = isFocusable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowFocusable1_serialize(isFocusable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public requestFocus(isFocused: boolean): Promise<void> {
            const isFocused_casted = isFocused as (boolean)
            return this.requestFocus_serialize(isFocused_casted)
        }
        public setKeepScreenOn(isKeepScreenOn: boolean, callback_?: (() => void)): Promise<void> | void {
            const isKeepScreenOn_type = runtimeType(isKeepScreenOn)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isKeepScreenOn_casted = isKeepScreenOn as (boolean)
                return this.setKeepScreenOn0_serialize(isKeepScreenOn_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isKeepScreenOn_casted = isKeepScreenOn as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setKeepScreenOn1_serialize(isKeepScreenOn_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowKeepScreenOn(isKeepScreenOn: boolean, callback_?: (() => void)): Promise<void> | void {
            const isKeepScreenOn_type = runtimeType(isKeepScreenOn)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isKeepScreenOn_casted = isKeepScreenOn as (boolean)
                return this.setWindowKeepScreenOn0_serialize(isKeepScreenOn_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isKeepScreenOn_casted = isKeepScreenOn as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowKeepScreenOn1_serialize(isKeepScreenOn_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWakeUpScreen(wakeUp: boolean): void {
            const wakeUp_casted = wakeUp as (boolean)
            this.setWakeUpScreen_serialize(wakeUp_casted)
            return
        }
        public setOutsideTouchable(touchable: boolean, callback_?: (() => void)): Promise<void> | void {
            const touchable_type = runtimeType(touchable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const touchable_casted = touchable as (boolean)
                return this.setOutsideTouchable0_serialize(touchable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const touchable_casted = touchable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setOutsideTouchable1_serialize(touchable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setPrivacyMode(isPrivacyMode: boolean, callback_?: (() => void)): Promise<void> | void {
            const isPrivacyMode_type = runtimeType(isPrivacyMode)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isPrivacyMode_casted = isPrivacyMode as (boolean)
                return this.setPrivacyMode0_serialize(isPrivacyMode_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isPrivacyMode_casted = isPrivacyMode as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setPrivacyMode1_serialize(isPrivacyMode_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowPrivacyMode(isPrivacyMode: boolean, callback_?: (() => void)): Promise<void> | void {
            const isPrivacyMode_type = runtimeType(isPrivacyMode)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isPrivacyMode_casted = isPrivacyMode as (boolean)
                return this.setWindowPrivacyMode0_serialize(isPrivacyMode_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isPrivacyMode_casted = isPrivacyMode as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowPrivacyMode1_serialize(isPrivacyMode_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setSnapshotSkip(isSkip: boolean): void {
            const isSkip_casted = isSkip as (boolean)
            this.setSnapshotSkip_serialize(isSkip_casted)
            return
        }
        public setTouchable(isTouchable: boolean, callback_?: (() => void)): Promise<void> | void {
            const isTouchable_type = runtimeType(isTouchable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isTouchable_casted = isTouchable as (boolean)
                return this.setTouchable0_serialize(isTouchable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isTouchable_casted = isTouchable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setTouchable1_serialize(isTouchable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowTouchable(isTouchable: boolean, callback_?: (() => void)): Promise<void> | void {
            const isTouchable_type = runtimeType(isTouchable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isTouchable_casted = isTouchable as (boolean)
                return this.setWindowTouchable0_serialize(isTouchable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isTouchable_casted = isTouchable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWindowTouchable1_serialize(isTouchable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setHandwritingFlag(enable: boolean): Promise<void> {
            const enable_casted = enable as (boolean)
            return this.setHandwritingFlag_serialize(enable_casted)
        }
        public setForbidSplitMove(isForbidSplitMove: boolean, callback_?: (() => void)): Promise<void> | void {
            const isForbidSplitMove_type = runtimeType(isForbidSplitMove)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const isForbidSplitMove_casted = isForbidSplitMove as (boolean)
                return this.setForbidSplitMove1_serialize(isForbidSplitMove_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const isForbidSplitMove_casted = isForbidSplitMove as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setForbidSplitMove0_serialize(isForbidSplitMove_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public opacity(opacity: number): void {
            const opacity_casted = opacity as (number)
            this.opacity_serialize(opacity_casted)
            return
        }
        public scale(scaleOptions: window.ScaleOptions): void {
            const scaleOptions_casted = scaleOptions as (window.ScaleOptions)
            this.scale_serialize(scaleOptions_casted)
            return
        }
        public rotate(rotateOptions: window.RotateOptions): void {
            const rotateOptions_casted = rotateOptions as (window.RotateOptions)
            this.rotate_serialize(rotateOptions_casted)
            return
        }
        public translate(translateOptions: window.TranslateOptions): void {
            const translateOptions_casted = translateOptions as (window.TranslateOptions)
            this.translate_serialize(translateOptions_casted)
            return
        }
        public getTransitionController(): window.TransitionController {
            return this.getTransitionController_serialize()
        }
        public setBlur(radius: number): void {
            const radius_casted = radius as (number)
            this.setBlur_serialize(radius_casted)
            return
        }
        public setBackdropBlur(radius: number): void {
            const radius_casted = radius as (number)
            this.setBackdropBlur_serialize(radius_casted)
            return
        }
        public setBackdropBlurStyle(blurStyle: window_BlurStyle): void {
            const blurStyle_casted = blurStyle as (window_BlurStyle)
            this.setBackdropBlurStyle_serialize(blurStyle_casted)
            return
        }
        public setShadow(radius: number, color?: string, offsetX?: number, offsetY?: number): void {
            const radius_casted = radius as (number)
            const color_casted = color as (string | undefined)
            const offsetX_casted = offsetX as (number | undefined)
            const offsetY_casted = offsetY as (number | undefined)
            this.setShadow_serialize(radius_casted, color_casted, offsetX_casted, offsetY_casted)
            return
        }
        public setCornerRadius(cornerRadius: number): void {
            const cornerRadius_casted = cornerRadius as (number)
            this.setCornerRadius_serialize(cornerRadius_casted)
            return
        }
        public raiseToAppTop(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.raiseToAppTop1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.raiseToAppTop0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setAspectRatio(ratio: number, callback_?: (() => void)): Promise<void> | void {
            const ratio_type = runtimeType(ratio)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const ratio_casted = ratio as (number)
                return this.setAspectRatio1_serialize(ratio_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const ratio_casted = ratio as (number)
                const callback__casted = callback_ as ((() => void))
                return this.setAspectRatio0_serialize(ratio_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public resetAspectRatio(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.resetAspectRatio1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.resetAspectRatio0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWaterMarkFlag(enable: boolean, callback_?: (() => void)): Promise<void> | void {
            const enable_type = runtimeType(enable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const enable_casted = enable as (boolean)
                return this.setWaterMarkFlag1_serialize(enable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const enable_casted = enable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setWaterMarkFlag0_serialize(enable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public raiseAboveTarget(windowId: number, callback_?: (() => void)): Promise<void> | void {
            const windowId_type = runtimeType(windowId)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const windowId_casted = windowId as (number)
                return this.raiseAboveTarget1_serialize(windowId_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const windowId_casted = windowId as (number)
                const callback__casted = callback_ as ((() => void))
                return this.raiseAboveTarget0_serialize(windowId_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setRaiseByClickEnabled(enable: boolean, callback_?: (() => void)): Promise<void> | void {
            const enable_type = runtimeType(enable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const enable_casted = enable as (boolean)
                return this.setRaiseByClickEnabled1_serialize(enable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const enable_casted = enable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setRaiseByClickEnabled0_serialize(enable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public minimize(callback_?: (() => void)): Promise<void> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.minimize1_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as ((() => void))
                return this.minimize0_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public maximize(presentation?: window_MaximizePresentation): Promise<void> {
            const presentation_casted = presentation as (window_MaximizePresentation | undefined)
            return this.maximize_serialize(presentation_casted)
        }
        public setResizeByDragEnabled(enable: boolean, callback_?: (() => void)): Promise<void> | void {
            const enable_type = runtimeType(enable)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const enable_casted = enable as (boolean)
                return this.setResizeByDragEnabled1_serialize(enable_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const enable_casted = enable as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.setResizeByDragEnabled0_serialize(enable_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public hideNonSystemFloatingWindows(shouldHide: boolean, callback_?: (() => void)): Promise<void> | void {
            const shouldHide_type = runtimeType(shouldHide)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const shouldHide_casted = shouldHide as (boolean)
                return this.hideNonSystemFloatingWindows1_serialize(shouldHide_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const shouldHide_casted = shouldHide as (boolean)
                const callback__casted = callback_ as ((() => void))
                return this.hideNonSystemFloatingWindows0_serialize(shouldHide_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getWindowLimits(): window.WindowLimits {
            return this.getWindowLimits_serialize()
        }
        public setWindowLimits(windowLimits: window.WindowLimits): Promise<window.WindowLimits> {
            const windowLimits_casted = windowLimits as (window.WindowLimits)
            return this.setWindowLimits_serialize(windowLimits_casted)
        }
        public setSingleFrameComposerEnabled(enable: boolean): Promise<void> {
            const enable_casted = enable as (boolean)
            return this.setSingleFrameComposerEnabled_serialize(enable_casted)
        }
        public keepKeyboardOnFocus(keepKeyboardFlag: boolean): void {
            const keepKeyboardFlag_casted = keepKeyboardFlag as (boolean)
            this.keepKeyboardOnFocus_serialize(keepKeyboardFlag_casted)
            return
        }
        public recover(): Promise<void> {
            return this.recover_serialize()
        }
        public restore(): Promise<void> {
            return this.restore_serialize()
        }
        public setWindowDecorVisible(isVisible: boolean): void {
            const isVisible_casted = isVisible as (boolean)
            this.setWindowDecorVisible_serialize(isVisible_casted)
            return
        }
        public setSubWindowModal(isModal: boolean, modalityType?: window_ModalityType): Promise<void> {
            const isModal_type = runtimeType(isModal)
            const modalityType_type = runtimeType(modalityType)
            if (RuntimeType.UNDEFINED == modalityType_type) {
                const isModal_casted = isModal as (boolean)
                return this.setSubWindowModal0_serialize(isModal_casted)
            }
            if (TypeChecker.iswindow_ModalityType(modalityType)) {
                const isModal_casted = isModal as (boolean)
                const modalityType_casted = modalityType as (window_ModalityType)
                return this.setSubWindowModal1_serialize(isModal_casted, modalityType_casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public setWindowDecorHeight(height: number): void {
            const height_casted = height as (number)
            this.setWindowDecorHeight_serialize(height_casted)
            return
        }
        public getWindowDecorHeight(): number {
            return this.getWindowDecorHeight_serialize()
        }
        public setTouchableAreas(rects: Array<window.Rect>): void {
            const rects_casted = rects as (Array<window.Rect>)
            this.setTouchableAreas_serialize(rects_casted)
            return
        }
        public getTitleButtonRect(): window.TitleButtonRect {
            return this.getTitleButtonRect_serialize()
        }
        public setTitleButtonVisible(isMaximizeVisible: boolean, isMinimizeVisible: boolean, isSplitVisible: boolean): void {
            const isMaximizeVisible_casted = isMaximizeVisible as (boolean)
            const isMinimizeVisible_casted = isMinimizeVisible as (boolean)
            const isSplitVisible_casted = isSplitVisible as (boolean)
            this.setTitleButtonVisible_serialize(isMaximizeVisible_casted, isMinimizeVisible_casted, isSplitVisible_casted)
            return
        }
        public setWindowTitleButtonVisible(isMaximizeVisible: boolean, isMinimizeVisible: boolean): void {
            const isMaximizeVisible_casted = isMaximizeVisible as (boolean)
            const isMinimizeVisible_casted = isMinimizeVisible as (boolean)
            this.setWindowTitleButtonVisible_serialize(isMaximizeVisible_casted, isMinimizeVisible_casted)
            return
        }
        public enableLandscapeMultiWindow(): Promise<void> {
            return this.enableLandscapeMultiWindow_serialize()
        }
        public startMoving(): Promise<void> {
            return this.startMoving_serialize()
        }
        public enableDrag(enable: boolean): Promise<void> {
            const enable_casted = enable as (boolean)
            return this.enableDrag_serialize(enable_casted)
        }
        public disableLandscapeMultiWindow(): Promise<void> {
            return this.disableLandscapeMultiWindow_serialize()
        }
        public onWindowTitleButtonRectChange(callback_: ((parameter: window.TitleButtonRect) => void)): void {
            const callback__casted = callback_ as (((parameter: window.TitleButtonRect) => void))
            this.onWindowTitleButtonRectChange_serialize(callback__casted)
            return
        }
        public offWindowTitleButtonRectChange(callback_?: ((parameter: window.TitleButtonRect) => void)): void {
            const callback__casted = callback_ as (((parameter: window.TitleButtonRect) => void) | undefined)
            this.offWindowTitleButtonRectChange_serialize(callback__casted)
            return
        }
        public setWindowMask(windowMask: Array<Array<number>>): Promise<void> {
            const windowMask_casted = windowMask as (Array<Array<number>>)
            return this.setWindowMask_serialize(windowMask_casted)
        }
        public onWindowRectChange(callback_: ((parameter: window.RectChangeOptions) => void)): void {
            const callback__casted = callback_ as (((parameter: window.RectChangeOptions) => void))
            this.onWindowRectChange_serialize(callback__casted)
            return
        }
        public offWindowRectChange(callback_?: ((parameter: window.RectChangeOptions) => void)): void {
            const callback__casted = callback_ as (((parameter: window.RectChangeOptions) => void) | undefined)
            this.offWindowRectChange_serialize(callback__casted)
            return
        }
        public setWindowGrayScale(grayScale: number): Promise<void> {
            const grayScale_casted = grayScale as (number)
            return this.setWindowGrayScale_serialize(grayScale_casted)
        }
        public setImmersiveModeEnabledState(enabled: boolean): void {
            const enabled_casted = enabled as (boolean)
            this.setImmersiveModeEnabledState_serialize(enabled_casted)
            return
        }
        public getImmersiveModeEnabledState(): boolean {
            return this.getImmersiveModeEnabledState_serialize()
        }
        public getWindowStatus(): window_WindowStatusType {
            return this.getWindowStatus_serialize()
        }
        public isFocused(): boolean {
            return this.isFocused_serialize()
        }
        public createSubWindowWithOptions(name: string, options: window.SubWindowOptions): Promise<window.Window> {
            const name_casted = name as (string)
            const options_casted = options as (window.SubWindowOptions)
            return this.createSubWindowWithOptions_serialize(name_casted, options_casted)
        }
        public setTitleAndDockHoverShown(isTitleHoverShown?: boolean, isDockHoverShown?: boolean): Promise<void> {
            const isTitleHoverShown_casted = isTitleHoverShown as (boolean | undefined)
            const isDockHoverShown_casted = isDockHoverShown as (boolean | undefined)
            return this.setTitleAndDockHoverShown_serialize(isTitleHoverShown_casted, isDockHoverShown_casted)
        }
        on(type: string, callback_: ((parameter: window.Size) => void)): void {
            throw new Error("TBD")
        }
        off(type: string, callback_: ((parameter: window.Size) => void)): void {
            throw new Error("TBD")
        }
        private hide0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_hide0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private hide1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_hide1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private hideWithAnimation0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_hideWithAnimation0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private hideWithAnimation1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_hideWithAnimation1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private show0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_show0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private show1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_show1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private showWindow0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_showWindow0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private showWindow1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_showWindow1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private showWithAnimation0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_showWithAnimation0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private showWithAnimation1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_showWithAnimation1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private destroy0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_destroy0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private destroy1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_destroy1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private destroyWindow0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_destroyWindow0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private destroyWindow1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_destroyWindow1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private moveTo0_serialize(x: number, y: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_moveTo0(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private moveTo1_serialize(x: number, y: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_moveTo1(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private moveWindowTo0_serialize(x: number, y: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_moveWindowTo0(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private moveWindowTo1_serialize(x: number, y: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_moveWindowTo1(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private moveWindowToAsync_serialize(x: number, y: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_moveWindowToAsync(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private moveWindowToGlobal_serialize(x: number, y: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_moveWindowToGlobal(this.peer!.ptr, x, y, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private resetSize0_serialize(width: number, height: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_resetSize0(this.peer!.ptr, width, height, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private resetSize1_serialize(width: number, height: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_resetSize1(this.peer!.ptr, width, height, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private resize0_serialize(width: number, height: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_resize0(this.peer!.ptr, width, height, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private resize1_serialize(width: number, height: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_resize1(this.peer!.ptr, width, height, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private resizeAsync_serialize(width: number, height: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_resizeAsync(this.peer!.ptr, width, height, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowType0_serialize(type: window_WindowType): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowType0(this.peer!.ptr, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowType1_serialize(type: window_WindowType, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowType1(this.peer!.ptr, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowMode0_serialize(mode: window_WindowMode): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowMode0(this.peer!.ptr, (mode.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowMode1_serialize(mode: window_WindowMode, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowMode1(this.peer!.ptr, (mode.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getProperties0_serialize(callback_: ((result: window.WindowProperties) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_getProperties0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getGlobalRect_serialize(): window.Rect {
            const retval  = WINDOWNativeModule._Window_getGlobalRect(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private getProperties1_serialize(): Promise<window.WindowProperties> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.WindowProperties>()[0]
            WINDOWNativeModule._Window_getProperties1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getWindowProperties_serialize(): window.WindowProperties {
            const retval  = WINDOWNativeModule._Window_getWindowProperties(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private getAvoidArea0_serialize(type: window_AvoidAreaType, callback_: ((result: window.AvoidArea) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_getAvoidArea0(this.peer!.ptr, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getAvoidArea1_serialize(type: window_AvoidAreaType): Promise<window.AvoidArea> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.AvoidArea>()[0]
            WINDOWNativeModule._Window_getAvoidArea1(this.peer!.ptr, (type.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getWindowAvoidArea_serialize(type: window_AvoidAreaType): window.AvoidArea {
            const retval  = WINDOWNativeModule._Window_getWindowAvoidArea(this.peer!.ptr, (type.valueOf() as int32))
            throw new Error("Object deserialization is not implemented.")
        }
        private setFullScreen0_serialize(isFullScreen: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setFullScreen0(this.peer!.ptr, isFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setFullScreen1_serialize(isFullScreen: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setFullScreen1(this.peer!.ptr, isFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setLayoutFullScreen0_serialize(isLayoutFullScreen: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setLayoutFullScreen0(this.peer!.ptr, isLayoutFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setLayoutFullScreen1_serialize(isLayoutFullScreen: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setLayoutFullScreen1(this.peer!.ptr, isLayoutFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowLayoutFullScreen0_serialize(isLayoutFullScreen: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowLayoutFullScreen0(this.peer!.ptr, isLayoutFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowLayoutFullScreen1_serialize(isLayoutFullScreen: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowLayoutFullScreen1(this.peer!.ptr, isLayoutFullScreen ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setSystemBarEnable0_serialize(names: Array<string>, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(names.length as int32)
            for (let i = 0; i < names.length; i++) {
                const names_element : string = names[i]
                thisSerializer.writeString(names_element)
            }
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setSystemBarEnable0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setSystemBarEnable1_serialize(names: Array<string>): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(names.length as int32)
            for (let i = 0; i < names.length; i++) {
                const names_element : string = names[i]
                thisSerializer.writeString(names_element)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSystemBarEnable1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowSystemBarEnable0_serialize(names: Array<string>, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(names.length as int32)
            for (let i = 0; i < names.length; i++) {
                const names_element : string = names[i]
                thisSerializer.writeString(names_element)
            }
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowSystemBarEnable0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowSystemBarEnable1_serialize(names: Array<string>): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(names.length as int32)
            for (let i = 0; i < names.length; i++) {
                const names_element : string = names[i]
                thisSerializer.writeString(names_element)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowSystemBarEnable1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setSpecificSystemBarEnabled_serialize(name: window.SpecificSystemBar, enable: boolean, enableAnimation?: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let enableAnimation_type : int32 = RuntimeType.UNDEFINED
            enableAnimation_type = runtimeType(enableAnimation)
            thisSerializer.writeInt8(enableAnimation_type as int32)
            if ((RuntimeType.UNDEFINED) != (enableAnimation_type)) {
                const enableAnimation_value  = enableAnimation!
                thisSerializer.writeBoolean(enableAnimation_value)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSpecificSystemBarEnabled(this.peer!.ptr, name, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setSystemBarProperties0_serialize(systemBarProperties: window.SystemBarProperties, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSystemBarProperties(systemBarProperties)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setSystemBarProperties0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setSystemBarProperties1_serialize(systemBarProperties: window.SystemBarProperties): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSystemBarProperties(systemBarProperties)
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSystemBarProperties1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowSystemBarProperties0_serialize(systemBarProperties: window.SystemBarProperties, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSystemBarProperties(systemBarProperties)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowSystemBarProperties0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowSystemBarProperties1_serialize(systemBarProperties: window.SystemBarProperties): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSystemBarProperties(systemBarProperties)
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowSystemBarProperties1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getWindowSystemBarProperties_serialize(): window.SystemBarProperties {
            const retval  = WINDOWNativeModule._Window_getWindowSystemBarProperties(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private setGestureBackEnabled_serialize(enabled: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setGestureBackEnabled(this.peer!.ptr, enabled ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isGestureBackEnabled_serialize(): boolean {
            const retval  = WINDOWNativeModule._Window_isGestureBackEnabled(this.peer!.ptr)
            return retval
        }
        private setPreferredOrientation0_serialize(orientation: window_Orientation): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setPreferredOrientation0(this.peer!.ptr, (orientation.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setPreferredOrientation1_serialize(orientation: window_Orientation, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setPreferredOrientation1(this.peer!.ptr, (orientation.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getPreferredOrientation_serialize(): window_Orientation {
            const retval  = WINDOWNativeModule._Window_getPreferredOrientation(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private loadContent0_serialize(path: string, storage: LocalStorage, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeCustomObject("LocalStorage", storage)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_loadContent0(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContent1_serialize(path: string, storage: LocalStorage): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeCustomObject("LocalStorage", storage)
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_loadContent1(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private loadContent2_serialize(path: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_loadContent2(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContent3_serialize(path: string): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_loadContent3(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setUIContent0_serialize(path: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setUIContent0(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setUIContent1_serialize(path: string): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setUIContent1(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private loadContentByName0_serialize(name: string, storage: LocalStorage, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeCustomObject("LocalStorage", storage)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_loadContentByName0(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContentByName1_serialize(name: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_loadContentByName1(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContentByName2_serialize(name: string, storage?: LocalStorage): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let storage_type : int32 = RuntimeType.UNDEFINED
            storage_type = runtimeType(storage)
            thisSerializer.writeInt8(storage_type as int32)
            if ((RuntimeType.UNDEFINED) != (storage_type)) {
                const storage_value  = storage!
                thisSerializer.writeCustomObject("LocalStorage", storage_value)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_loadContentByName2(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isShowing0_serialize(callback_: ((result: boolean) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_isShowing0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private isShowing1_serialize(): Promise<boolean> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<boolean>()[0]
            WINDOWNativeModule._Window_isShowing1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isWindowShowing_serialize(): boolean {
            const retval  = WINDOWNativeModule._Window_isWindowShowing(this.peer!.ptr)
            return retval
        }
        private onWindowSizeChange_serialize(callback_: ((parameter: window.Size) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowSizeChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowSizeChange_serialize(callback_?: ((parameter: window.Size) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowSizeChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onSystemAvoidAreaChange_serialize(callback_: ((parameter: window.AvoidArea) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onSystemAvoidAreaChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offSystemAvoidAreaChange_serialize(callback_?: ((parameter: window.AvoidArea) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offSystemAvoidAreaChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onAvoidAreaChange_serialize(callback_: ((parameter: window.AvoidAreaOptions) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onAvoidAreaChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offAvoidAreaChange_serialize(callback_?: ((parameter: window.AvoidAreaOptions) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offAvoidAreaChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onKeyboardHeightChange_serialize(callback_: ((parameter: number) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onKeyboardHeightChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offKeyboardHeightChange_serialize(callback_?: ((parameter: number) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offKeyboardHeightChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onTouchOutside_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onTouchOutside(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offTouchOutside_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offTouchOutside(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onWindowVisibilityChange_serialize(callback_: ((parameter: boolean) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowVisibilityChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowVisibilityChange_serialize(callback_?: ((parameter: boolean) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowVisibilityChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onNoInteractionDetected_serialize(timeout: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onNoInteractionDetected(this.peer!.ptr, timeout, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offNoInteractionDetected_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offNoInteractionDetected(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onScreenshot_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onScreenshot(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offScreenshot_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offScreenshot(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onDialogTargetTouch_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onDialogTargetTouch(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offDialogTargetTouch_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offDialogTargetTouch(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onWindowEvent_serialize(callback_: ((parameter: window_WindowEventType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowEvent(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowEvent_serialize(callback_?: ((parameter: window_WindowEventType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowEvent(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onWindowStatusChange_serialize(callback_: ((parameter: window_WindowStatusType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowStatusChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowStatusChange_serialize(callback_?: ((parameter: window_WindowStatusType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowStatusChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onSubWindowClose_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onSubWindowClose(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offSubWindowClose_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offSubWindowClose(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setDialogBackGestureEnabled_serialize(enabled: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setDialogBackGestureEnabled(this.peer!.ptr, enabled ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isSupportWideGamut0_serialize(): Promise<boolean> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<boolean>()[0]
            WINDOWNativeModule._Window_isSupportWideGamut0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isSupportWideGamut1_serialize(callback_: ((result: boolean) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_isSupportWideGamut1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private isWindowSupportWideGamut0_serialize(): Promise<boolean> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<boolean>()[0]
            WINDOWNativeModule._Window_isWindowSupportWideGamut0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private isWindowSupportWideGamut1_serialize(callback_: ((result: boolean) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_isWindowSupportWideGamut1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setColorSpace0_serialize(colorSpace: window_ColorSpace): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setColorSpace0(this.peer!.ptr, (colorSpace.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setColorSpace1_serialize(colorSpace: window_ColorSpace, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setColorSpace1(this.peer!.ptr, (colorSpace.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowColorSpace0_serialize(colorSpace: window_ColorSpace): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowColorSpace0(this.peer!.ptr, (colorSpace.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowColorSpace1_serialize(colorSpace: window_ColorSpace, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowColorSpace1(this.peer!.ptr, (colorSpace.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getColorSpace0_serialize(): Promise<window_ColorSpace> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window_ColorSpace>()[0]
            WINDOWNativeModule._Window_getColorSpace0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getColorSpace1_serialize(callback_: ((result: window_ColorSpace) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_getColorSpace1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getWindowColorSpace_serialize(): window_ColorSpace {
            const retval  = WINDOWNativeModule._Window_getWindowColorSpace(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private setBackgroundColor0_serialize(color: string): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setBackgroundColor0(this.peer!.ptr, color, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setBackgroundColor1_serialize(color: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setBackgroundColor1(this.peer!.ptr, color, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowBackgroundColor_serialize(color: string): void {
            WINDOWNativeModule._Window_setWindowBackgroundColor(this.peer!.ptr, color)
        }
        private setBrightness0_serialize(brightness: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setBrightness0(this.peer!.ptr, brightness, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setBrightness1_serialize(brightness: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setBrightness1(this.peer!.ptr, brightness, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setTopmost_serialize(isTopmost: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setTopmost(this.peer!.ptr, isTopmost ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowTopmost_serialize(isWindowTopmost: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowTopmost(this.peer!.ptr, isWindowTopmost ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowBrightness0_serialize(brightness: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowBrightness0(this.peer!.ptr, brightness, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowBrightness1_serialize(brightness: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowBrightness1(this.peer!.ptr, brightness, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setDimBehind0_serialize(dimBehindValue: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setDimBehind0(this.peer!.ptr, dimBehindValue, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setDimBehind1_serialize(dimBehindValue: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setDimBehind1(this.peer!.ptr, dimBehindValue, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setFocusable0_serialize(isFocusable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setFocusable0(this.peer!.ptr, isFocusable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setFocusable1_serialize(isFocusable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setFocusable1(this.peer!.ptr, isFocusable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowFocusable0_serialize(isFocusable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowFocusable0(this.peer!.ptr, isFocusable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowFocusable1_serialize(isFocusable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowFocusable1(this.peer!.ptr, isFocusable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private requestFocus_serialize(isFocused: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_requestFocus(this.peer!.ptr, isFocused ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setKeepScreenOn0_serialize(isKeepScreenOn: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setKeepScreenOn0(this.peer!.ptr, isKeepScreenOn ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setKeepScreenOn1_serialize(isKeepScreenOn: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setKeepScreenOn1(this.peer!.ptr, isKeepScreenOn ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowKeepScreenOn0_serialize(isKeepScreenOn: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowKeepScreenOn0(this.peer!.ptr, isKeepScreenOn ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowKeepScreenOn1_serialize(isKeepScreenOn: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowKeepScreenOn1(this.peer!.ptr, isKeepScreenOn ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWakeUpScreen_serialize(wakeUp: boolean): void {
            WINDOWNativeModule._Window_setWakeUpScreen(this.peer!.ptr, wakeUp ? 1 : 0)
        }
        private setOutsideTouchable0_serialize(touchable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setOutsideTouchable0(this.peer!.ptr, touchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setOutsideTouchable1_serialize(touchable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setOutsideTouchable1(this.peer!.ptr, touchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setPrivacyMode0_serialize(isPrivacyMode: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setPrivacyMode0(this.peer!.ptr, isPrivacyMode ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setPrivacyMode1_serialize(isPrivacyMode: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setPrivacyMode1(this.peer!.ptr, isPrivacyMode ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowPrivacyMode0_serialize(isPrivacyMode: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowPrivacyMode0(this.peer!.ptr, isPrivacyMode ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowPrivacyMode1_serialize(isPrivacyMode: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowPrivacyMode1(this.peer!.ptr, isPrivacyMode ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setSnapshotSkip_serialize(isSkip: boolean): void {
            WINDOWNativeModule._Window_setSnapshotSkip(this.peer!.ptr, isSkip ? 1 : 0)
        }
        private setTouchable0_serialize(isTouchable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setTouchable0(this.peer!.ptr, isTouchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setTouchable1_serialize(isTouchable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setTouchable1(this.peer!.ptr, isTouchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowTouchable0_serialize(isTouchable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowTouchable0(this.peer!.ptr, isTouchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowTouchable1_serialize(isTouchable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWindowTouchable1(this.peer!.ptr, isTouchable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setHandwritingFlag_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setHandwritingFlag(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setForbidSplitMove0_serialize(isForbidSplitMove: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setForbidSplitMove0(this.peer!.ptr, isForbidSplitMove ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setForbidSplitMove1_serialize(isForbidSplitMove: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setForbidSplitMove1(this.peer!.ptr, isForbidSplitMove ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private opacity_serialize(opacity: number): void {
            WINDOWNativeModule._Window_opacity(this.peer!.ptr, opacity)
        }
        private scale_serialize(scaleOptions: window.ScaleOptions): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeScaleOptions(scaleOptions)
            WINDOWNativeModule._Window_scale(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private rotate_serialize(rotateOptions: window.RotateOptions): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeRotateOptions(rotateOptions)
            WINDOWNativeModule._Window_rotate(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private translate_serialize(translateOptions: window.TranslateOptions): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeTranslateOptions(translateOptions)
            WINDOWNativeModule._Window_translate(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getTransitionController_serialize(): window.TransitionController {
            const retval  = WINDOWNativeModule._Window_getTransitionController(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private setBlur_serialize(radius: number): void {
            WINDOWNativeModule._Window_setBlur(this.peer!.ptr, radius)
        }
        private setBackdropBlur_serialize(radius: number): void {
            WINDOWNativeModule._Window_setBackdropBlur(this.peer!.ptr, radius)
        }
        private setBackdropBlurStyle_serialize(blurStyle: window_BlurStyle): void {
            WINDOWNativeModule._Window_setBackdropBlurStyle(this.peer!.ptr, (blurStyle.valueOf() as int32))
        }
        private setShadow_serialize(radius: number, color?: string, offsetX?: number, offsetY?: number): void {
            const thisSerializer : Serializer = Serializer.hold()
            let color_type : int32 = RuntimeType.UNDEFINED
            color_type = runtimeType(color)
            thisSerializer.writeInt8(color_type as int32)
            if ((RuntimeType.UNDEFINED) != (color_type)) {
                const color_value  = color!
                thisSerializer.writeString(color_value)
            }
            let offsetX_type : int32 = RuntimeType.UNDEFINED
            offsetX_type = runtimeType(offsetX)
            thisSerializer.writeInt8(offsetX_type as int32)
            if ((RuntimeType.UNDEFINED) != (offsetX_type)) {
                const offsetX_value  = offsetX!
                thisSerializer.writeNumber(offsetX_value)
            }
            let offsetY_type : int32 = RuntimeType.UNDEFINED
            offsetY_type = runtimeType(offsetY)
            thisSerializer.writeInt8(offsetY_type as int32)
            if ((RuntimeType.UNDEFINED) != (offsetY_type)) {
                const offsetY_value  = offsetY!
                thisSerializer.writeNumber(offsetY_value)
            }
            WINDOWNativeModule._Window_setShadow(this.peer!.ptr, radius, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setCornerRadius_serialize(cornerRadius: number): void {
            WINDOWNativeModule._Window_setCornerRadius(this.peer!.ptr, cornerRadius)
        }
        private raiseToAppTop0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_raiseToAppTop0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private raiseToAppTop1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_raiseToAppTop1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setAspectRatio0_serialize(ratio: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setAspectRatio0(this.peer!.ptr, ratio, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setAspectRatio1_serialize(ratio: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setAspectRatio1(this.peer!.ptr, ratio, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private resetAspectRatio0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_resetAspectRatio0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private resetAspectRatio1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_resetAspectRatio1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWaterMarkFlag0_serialize(enable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setWaterMarkFlag0(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWaterMarkFlag1_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWaterMarkFlag1(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private raiseAboveTarget0_serialize(windowId: number, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_raiseAboveTarget0(this.peer!.ptr, windowId, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private raiseAboveTarget1_serialize(windowId: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_raiseAboveTarget1(this.peer!.ptr, windowId, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setRaiseByClickEnabled0_serialize(enable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setRaiseByClickEnabled0(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setRaiseByClickEnabled1_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setRaiseByClickEnabled1(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private minimize0_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_minimize0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private minimize1_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_minimize1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private maximize_serialize(presentation?: window_MaximizePresentation): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let presentation_type : int32 = RuntimeType.UNDEFINED
            presentation_type = runtimeType(presentation)
            thisSerializer.writeInt8(presentation_type as int32)
            if ((RuntimeType.UNDEFINED) != (presentation_type)) {
                const presentation_value  = (presentation as window_MaximizePresentation)
                thisSerializer.writeInt32((presentation_value.valueOf() as int32))
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_maximize(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setResizeByDragEnabled0_serialize(enable: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_setResizeByDragEnabled0(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setResizeByDragEnabled1_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setResizeByDragEnabled1(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private hideNonSystemFloatingWindows0_serialize(shouldHide: boolean, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_hideNonSystemFloatingWindows0(this.peer!.ptr, shouldHide ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private hideNonSystemFloatingWindows1_serialize(shouldHide: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_hideNonSystemFloatingWindows1(this.peer!.ptr, shouldHide ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getWindowLimits_serialize(): window.WindowLimits {
            const retval  = WINDOWNativeModule._Window_getWindowLimits(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private setWindowLimits_serialize(windowLimits: window.WindowLimits): Promise<window.WindowLimits> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeWindowLimits(windowLimits)
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.WindowLimits>()[0]
            WINDOWNativeModule._Window_setWindowLimits(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setSingleFrameComposerEnabled_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSingleFrameComposerEnabled(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private keepKeyboardOnFocus_serialize(keepKeyboardFlag: boolean): void {
            WINDOWNativeModule._Window_keepKeyboardOnFocus(this.peer!.ptr, keepKeyboardFlag ? 1 : 0)
        }
        private recover_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_recover(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private restore_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_restore(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowDecorVisible_serialize(isVisible: boolean): void {
            WINDOWNativeModule._Window_setWindowDecorVisible(this.peer!.ptr, isVisible ? 1 : 0)
        }
        private setSubWindowModal0_serialize(isModal: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSubWindowModal0(this.peer!.ptr, isModal ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setSubWindowModal1_serialize(isModal: boolean, modalityType: window_ModalityType): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setSubWindowModal1(this.peer!.ptr, isModal ? 1 : 0, (modalityType.valueOf() as int32), thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setWindowDecorHeight_serialize(height: number): void {
            WINDOWNativeModule._Window_setWindowDecorHeight(this.peer!.ptr, height)
        }
        private getWindowDecorHeight_serialize(): number {
            const retval  = WINDOWNativeModule._Window_getWindowDecorHeight(this.peer!.ptr)
            return retval
        }
        private setTouchableAreas_serialize(rects: Array<window.Rect>): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(rects.length as int32)
            for (let i = 0; i < rects.length; i++) {
                const rects_element : window.Rect = rects[i]
                thisSerializer.writeRect(rects_element)
            }
            WINDOWNativeModule._Window_setTouchableAreas(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getTitleButtonRect_serialize(): window.TitleButtonRect {
            const retval  = WINDOWNativeModule._Window_getTitleButtonRect(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private setTitleButtonVisible_serialize(isMaximizeVisible: boolean, isMinimizeVisible: boolean, isSplitVisible: boolean): void {
            WINDOWNativeModule._Window_setTitleButtonVisible(this.peer!.ptr, isMaximizeVisible ? 1 : 0, isMinimizeVisible ? 1 : 0, isSplitVisible ? 1 : 0)
        }
        private setWindowTitleButtonVisible_serialize(isMaximizeVisible: boolean, isMinimizeVisible: boolean): void {
            WINDOWNativeModule._Window_setWindowTitleButtonVisible(this.peer!.ptr, isMaximizeVisible ? 1 : 0, isMinimizeVisible ? 1 : 0)
        }
        private enableLandscapeMultiWindow_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_enableLandscapeMultiWindow(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private startMoving_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_startMoving(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private enableDrag_serialize(enable: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_enableDrag(this.peer!.ptr, enable ? 1 : 0, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private disableLandscapeMultiWindow_serialize(): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_disableLandscapeMultiWindow(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private onWindowTitleButtonRectChange_serialize(callback_: ((parameter: window.TitleButtonRect) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowTitleButtonRectChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowTitleButtonRectChange_serialize(callback_?: ((parameter: window.TitleButtonRect) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowTitleButtonRectChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowMask_serialize(windowMask: Array<Array<number>>): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeInt32(windowMask.length as int32)
            for (let i = 0; i < windowMask.length; i++) {
                const windowMask_element : Array<number> = windowMask[i]
                thisSerializer.writeInt32(windowMask_element.length as int32)
                for (let i = 0; i < windowMask_element.length; i++) {
                    const windowMask_element_element : number = windowMask_element[i]
                    thisSerializer.writeNumber(windowMask_element_element)
                }
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowMask(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private onWindowRectChange_serialize(callback_: ((parameter: window.RectChangeOptions) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._Window_onWindowRectChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowRectChange_serialize(callback_?: ((parameter: window.RectChangeOptions) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._Window_offWindowRectChange(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private setWindowGrayScale_serialize(grayScale: number): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setWindowGrayScale(this.peer!.ptr, grayScale, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setImmersiveModeEnabledState_serialize(enabled: boolean): void {
            WINDOWNativeModule._Window_setImmersiveModeEnabledState(this.peer!.ptr, enabled ? 1 : 0)
        }
        private getImmersiveModeEnabledState_serialize(): boolean {
            const retval  = WINDOWNativeModule._Window_getImmersiveModeEnabledState(this.peer!.ptr)
            return retval
        }
        private getWindowStatus_serialize(): window_WindowStatusType {
            const retval  = WINDOWNativeModule._Window_getWindowStatus(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private isFocused_serialize(): boolean {
            const retval  = WINDOWNativeModule._Window_isFocused(this.peer!.ptr)
            return retval
        }
        private createSubWindowWithOptions_serialize(name: string, options: window.SubWindowOptions): Promise<window.Window> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSubWindowOptions(options)
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
            WINDOWNativeModule._Window_createSubWindowWithOptions(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private setTitleAndDockHoverShown_serialize(isTitleHoverShown?: boolean, isDockHoverShown?: boolean): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let isTitleHoverShown_type : int32 = RuntimeType.UNDEFINED
            isTitleHoverShown_type = runtimeType(isTitleHoverShown)
            thisSerializer.writeInt8(isTitleHoverShown_type as int32)
            if ((RuntimeType.UNDEFINED) != (isTitleHoverShown_type)) {
                const isTitleHoverShown_value  = isTitleHoverShown!
                thisSerializer.writeBoolean(isTitleHoverShown_value)
            }
            let isDockHoverShown_type : int32 = RuntimeType.UNDEFINED
            isDockHoverShown_type = runtimeType(isDockHoverShown)
            thisSerializer.writeInt8(isDockHoverShown_type as int32)
            if ((RuntimeType.UNDEFINED) != (isDockHoverShown_type)) {
                const isDockHoverShown_value  = isDockHoverShown!
                thisSerializer.writeBoolean(isDockHoverShown_value)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._Window_setTitleAndDockHoverShown(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        public static fromPtr(ptr: KPointer): WindowInternal {
            const obj : WindowInternal = new WindowInternal()
            obj.peer = new Finalizable(ptr, WindowInternal.getFinalizer())
            return obj
        }
    }
}
export namespace window {
    export class WindowStageInternal implements MaterializedBase,WindowStage {
        peer?: Finalizable | undefined
        public getPeer(): Finalizable | undefined {
            return this.peer
        }
        static ctor(): KPointer {
            const retval  = WINDOWNativeModule._WindowStage_ctor()
            return retval
        }
         constructor() {
            const ctorPtr : KPointer = WindowStageInternal.ctor()
            this.peer = new Finalizable(ctorPtr, WindowStageInternal.getFinalizer())
        }
        static getFinalizer(): KPointer {
            return WINDOWNativeModule._WindowStage_getFinalizer()
        }
        public getMainWindow(callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.getMainWindow0_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: window.Window) => void))
                return this.getMainWindow1_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public getMainWindowSync(): window.Window {
            return this.getMainWindowSync_serialize()
        }
        public createSubWindow(name: string, callback_?: ((result: window.Window) => void)): Promise<window.Window> | void {
            const name_type = runtimeType(name)
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                const name_casted = name as (string)
                return this.createSubWindow0_serialize(name_casted)
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const name_casted = name as (string)
                const callback__casted = callback_ as (((result: window.Window) => void))
                return this.createSubWindow1_serialize(name_casted, callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public createSubWindowWithOptions(name: string, options: window.SubWindowOptions): Promise<window.Window> {
            const name_casted = name as (string)
            const options_casted = options as (window.SubWindowOptions)
            return this.createSubWindowWithOptions_serialize(name_casted, options_casted)
        }
        public getSubWindow(callback_?: ((result: Array<window.Window>) => void)): Promise<Array<window.Window>> | void {
            const callback__type = runtimeType(callback_)
            if (RuntimeType.UNDEFINED == callback__type) {
                return this.getSubWindow0_serialize()
            }
            if (RuntimeType.FUNCTION == callback__type) {
                const callback__casted = callback_ as (((result: Array<window.Window>) => void))
                return this.getSubWindow1_serialize(callback__casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public loadContent(path: string, storage?: (() => void) | LocalStorage | LocalStorage | undefined, callback_?: (() => void)): void | Promise<void> {
            const path_type = runtimeType(path)
            const storage_type = runtimeType(storage)
            const callback__type = runtimeType(callback_)
            if ((RuntimeType.FUNCTION == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const path_casted = path as (string)
                const callback__casted = storage as ((() => void))
                return this.loadContent2_serialize(path_casted, callback__casted)
            }
            if ((RuntimeType.OBJECT == storage_type) && (RuntimeType.FUNCTION == callback__type)) {
                const path_casted = path as (string)
                const storage_casted = storage as (LocalStorage)
                const callback__casted = callback_ as ((() => void))
                return this.loadContent0_serialize(path_casted, storage_casted, callback__casted)
            }
            if (((RuntimeType.OBJECT == storage_type) || (RuntimeType.UNDEFINED == storage_type)) && (RuntimeType.UNDEFINED == callback__type)) {
                const path_casted = path as (string)
                const storage_casted = storage as (LocalStorage | undefined)
                return this.loadContent1_serialize(path_casted, storage_casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public loadContentByName(name: string, storage?: (() => void) | LocalStorage | LocalStorage | undefined, callback_?: (() => void)): void | Promise<void> {
            const name_type = runtimeType(name)
            const storage_type = runtimeType(storage)
            const callback__type = runtimeType(callback_)
            if ((RuntimeType.FUNCTION == storage_type) && (RuntimeType.UNDEFINED == callback__type)) {
                const name_casted = name as (string)
                const callback__casted = storage as ((() => void))
                return this.loadContentByName1_serialize(name_casted, callback__casted)
            }
            if ((RuntimeType.OBJECT == storage_type) && (RuntimeType.FUNCTION == callback__type)) {
                const name_casted = name as (string)
                const storage_casted = storage as (LocalStorage)
                const callback__casted = callback_ as ((() => void))
                return this.loadContentByName0_serialize(name_casted, storage_casted, callback__casted)
            }
            if (((RuntimeType.OBJECT == storage_type) || (RuntimeType.UNDEFINED == storage_type)) && (RuntimeType.UNDEFINED == callback__type)) {
                const name_casted = name as (string)
                const storage_casted = storage as (LocalStorage | undefined)
                return this.loadContentByName2_serialize(name_casted, storage_casted)
            }
            throw new Error("Can not select appropriate overload")
        }
        public onWindowStageEvent(callback_: ((parameter: window_WindowStageEventType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowStageEventType) => void))
            this.onWindowStageEvent_serialize(callback__casted)
            return
        }
        public offWindowStageEvent(callback_?: ((parameter: window_WindowStageEventType) => void)): void {
            const callback__casted = callback_ as (((parameter: window_WindowStageEventType) => void) | undefined)
            this.offWindowStageEvent_serialize(callback__casted)
            return
        }
        public onWindowStageClose(callback_: (() => void)): void {
            const callback__casted = callback_ as ((() => void))
            this.onWindowStageClose_serialize(callback__casted)
            return
        }
        public offWindowStageClose(callback_?: (() => void)): void {
            const callback__casted = callback_ as ((() => void) | undefined)
            this.offWindowStageClose_serialize(callback__casted)
            return
        }
        public disableWindowDecor(): void {
            this.disableWindowDecor_serialize()
            return
        }
        public setShowOnLockScreen(showOnLockScreen: boolean): void {
            const showOnLockScreen_casted = showOnLockScreen as (boolean)
            this.setShowOnLockScreen_serialize(showOnLockScreen_casted)
            return
        }
        public setDefaultDensityEnabled(enabled: boolean): void {
            const enabled_casted = enabled as (boolean)
            this.setDefaultDensityEnabled_serialize(enabled_casted)
            return
        }
        on(eventType: string, callback_: ((parameter: window_WindowStageEventType) => void)): void {
            throw new Error("TBD")
        }
        off(eventType: string, callback_: ((parameter: window_WindowStageEventType) => void)): void {
            throw new Error("TBD")
        }
        private getMainWindow0_serialize(): Promise<window.Window> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
            WINDOWNativeModule._WindowStage_getMainWindow0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getMainWindow1_serialize(callback_: ((result: window.Window) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_getMainWindow1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private getMainWindowSync_serialize(): window.Window {
            const retval  = WINDOWNativeModule._WindowStage_getMainWindowSync(this.peer!.ptr)
            throw new Error("Object deserialization is not implemented.")
        }
        private createSubWindow0_serialize(name: string): Promise<window.Window> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
            WINDOWNativeModule._WindowStage_createSubWindow0(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private createSubWindow1_serialize(name: string, callback_: ((result: window.Window) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_createSubWindow1(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private createSubWindowWithOptions_serialize(name: string, options: window.SubWindowOptions): Promise<window.Window> {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeSubWindowOptions(options)
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<window.Window>()[0]
            WINDOWNativeModule._WindowStage_createSubWindowWithOptions(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getSubWindow0_serialize(): Promise<Array<window.Window>> {
            const thisSerializer : Serializer = Serializer.hold()
            const retval  = thisSerializer.holdAndWriteCallbackForPromise<Array<window.Window>>()[0]
            WINDOWNativeModule._WindowStage_getSubWindow0(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private getSubWindow1_serialize(callback_: ((result: Array<window.Window>) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_getSubWindow1(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContent0_serialize(path: string, storage: LocalStorage, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeCustomObject("LocalStorage", storage)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_loadContent0(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContent1_serialize(path: string, storage?: LocalStorage): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let storage_type : int32 = RuntimeType.UNDEFINED
            storage_type = runtimeType(storage)
            thisSerializer.writeInt8(storage_type as int32)
            if ((RuntimeType.UNDEFINED) != (storage_type)) {
                const storage_value  = storage!
                thisSerializer.writeCustomObject("LocalStorage", storage_value)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._WindowStage_loadContent1(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private loadContent2_serialize(path: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_loadContent2(this.peer!.ptr, path, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContentByName0_serialize(name: string, storage: LocalStorage, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.writeCustomObject("LocalStorage", storage)
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_loadContentByName0(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContentByName1_serialize(name: string, callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_loadContentByName1(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private loadContentByName2_serialize(name: string, storage?: LocalStorage): Promise<void> {
            const thisSerializer : Serializer = Serializer.hold()
            let storage_type : int32 = RuntimeType.UNDEFINED
            storage_type = runtimeType(storage)
            thisSerializer.writeInt8(storage_type as int32)
            if ((RuntimeType.UNDEFINED) != (storage_type)) {
                const storage_value  = storage!
                thisSerializer.writeCustomObject("LocalStorage", storage_value)
            }
            const retval  = thisSerializer.holdAndWriteCallbackForPromiseVoid()[0]
            WINDOWNativeModule._WindowStage_loadContentByName2(this.peer!.ptr, name, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
            return retval
        }
        private onWindowStageEvent_serialize(callback_: ((parameter: window_WindowStageEventType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_onWindowStageEvent(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowStageEvent_serialize(callback_?: ((parameter: window_WindowStageEventType) => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._WindowStage_offWindowStageEvent(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private onWindowStageClose_serialize(callback_: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            thisSerializer.holdAndWriteCallback(callback_)
            WINDOWNativeModule._WindowStage_onWindowStageClose(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private offWindowStageClose_serialize(callback_?: (() => void)): void {
            const thisSerializer : Serializer = Serializer.hold()
            let callback__type : int32 = RuntimeType.UNDEFINED
            callback__type = runtimeType(callback_)
            thisSerializer.writeInt8(callback__type as int32)
            if ((RuntimeType.UNDEFINED) != (callback__type)) {
                const callback__value  = callback_!
                thisSerializer.holdAndWriteCallback(callback__value)
            }
            WINDOWNativeModule._WindowStage_offWindowStageClose(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
            thisSerializer.release()
        }
        private disableWindowDecor_serialize(): void {
            WINDOWNativeModule._WindowStage_disableWindowDecor(this.peer!.ptr)
        }
        private setShowOnLockScreen_serialize(showOnLockScreen: boolean): void {
            WINDOWNativeModule._WindowStage_setShowOnLockScreen(this.peer!.ptr, showOnLockScreen ? 1 : 0)
        }
        private setDefaultDensityEnabled_serialize(enabled: boolean): void {
            WINDOWNativeModule._WindowStage_setDefaultDensityEnabled(this.peer!.ptr, enabled ? 1 : 0)
        }
        public static fromPtr(ptr: KPointer): WindowStageInternal {
            const obj : WindowStageInternal = new WindowStageInternal()
            obj.peer = new Finalizable(ptr, WindowStageInternal.getFinalizer())
            return obj
        }
    }
}
export enum window_WindowType {
    TYPE_APP = 0,
    TYPE_SYSTEM_ALERT = 1,
    TYPE_INPUT_METHOD = 2,
    TYPE_STATUS_BAR = 3,
    TYPE_PANEL = 4,
    TYPE_KEYGUARD = 5,
    TYPE_VOLUME_OVERLAY = 6,
    TYPE_NAVIGATION_BAR = 7,
    TYPE_FLOAT = 8,
    TYPE_WALLPAPER = 9,
    TYPE_DESKTOP = 10,
    TYPE_LAUNCHER_RECENT = 11,
    TYPE_LAUNCHER_DOCK = 12,
    TYPE_VOICE_INTERACTION = 13,
    TYPE_POINTER = 14,
    TYPE_FLOAT_CAMERA = 15,
    TYPE_DIALOG = 16,
    TYPE_SCREENSHOT = 17,
    TYPE_SYSTEM_TOAST = 18,
    TYPE_DIVIDER = 19,
    TYPE_GLOBAL_SEARCH = 20,
    TYPE_HANDWRITE = 21
}
export enum window_AvoidAreaType {
    TYPE_SYSTEM = 0,
    TYPE_CUTOUT = 1,
    TYPE_SYSTEM_GESTURE = 2,
    TYPE_KEYBOARD = 3,
    TYPE_NAVIGATION_INDICATOR = 4
}
export enum window_WindowMode {
    UNDEFINED = 1,
    FULLSCREEN = 2,
    PRIMARY = 3,
    SECONDARY = 4,
    FLOATING = 5
}
export enum window_WindowLayoutMode {
    WINDOW_LAYOUT_MODE_CASCADE = 0,
    WINDOW_LAYOUT_MODE_TILE = 1
}
export enum window_WindowStatusType {
    UNDEFINED = 0,
    FULL_SCREEN = 1,
    MAXIMIZE = 2,
    MINIMIZE = 3,
    FLOATING = 4,
    SPLIT_SCREEN = 5
}
export namespace window {
    export interface SystemBarProperties {
        statusBarColor?: string
        isStatusBarLightIcon?: boolean
        statusBarContentColor?: string
        navigationBarColor?: string
        isNavigationBarLightIcon?: boolean
        navigationBarContentColor?: string
        enableStatusBarAnimation?: boolean
        enableNavigationBarAnimation?: boolean
    }
}
export namespace window {
    export interface SystemBarStyle {
        statusBarContentColor?: string
    }
}
export namespace window {
    export interface SystemBarRegionTint {
        type: window_WindowType
        isEnable?: boolean
        region?: window.Rect
        backgroundColor?: string
        contentColor?: string
    }
}
export namespace window {
    export interface SystemBarTintState {
        displayId: number
        regionTint: Array<window.SystemBarRegionTint>
    }
}
export namespace window {
    export interface Rect {
        left: number
        top: number
        width: number
        height: number
    }
}
export namespace window {
    export interface AvoidArea {
        visible: boolean
        leftRect: window.Rect
        topRect: window.Rect
        rightRect: window.Rect
        bottomRect: window.Rect
    }
}
export namespace window {
    export interface Size {
        width: number
        height: number
    }
}
export namespace window {
    export interface WindowInfo {
        rect: window.Rect
        bundleName: string
        abilityName: string
        windowId: number
        windowStatusType: window_WindowStatusType
    }
}
export namespace window {
    export interface WindowProperties {
        windowRect: window.Rect
        drawableRect: window.Rect
        type: window_WindowType
        isFullScreen: boolean
        isLayoutFullScreen: boolean
        focusable: boolean
        touchable: boolean
        brightness: number
        dimBehindValue: number
        isKeepScreenOn: boolean
        isPrivacyMode: boolean
        isRoundCorner: boolean
        isTransparent: boolean
        id: number
        displayId?: number
    }
}
export enum window_ColorSpace {
    DEFAULT = 0,
    WIDE_GAMUT = 1
}
export namespace window {
    export interface ScaleOptions {
        x?: number
        y?: number
        pivotX?: number
        pivotY?: number
    }
}
export namespace window {
    export interface RotateOptions {
        x?: number
        y?: number
        z?: number
        pivotX?: number
        pivotY?: number
    }
}
export namespace window {
    export interface TranslateOptions {
        x?: number
        y?: number
        z?: number
    }
}
export namespace window {
    export interface TransitionContext {
        toWindow: window.Window
        completeTransition(isCompleted: boolean): void
    }
}
export namespace window {
    export interface TransitionController {
        animationForShown(context: window.TransitionContext): void
        animationForHidden(context: window.TransitionContext): void
    }
}
export namespace window {
    export interface Configuration {
        name: string
        windowType: window_WindowType
        ctx?: BaseContext
        displayId?: number
        parentId?: number
        decorEnabled?: boolean
        title?: string
    }
}
export namespace window {
    export interface WindowLimits {
        maxWidth?: number
        maxHeight?: number
        minWidth?: number
        minHeight?: number
    }
}
export namespace window {
    export interface TitleButtonRect {
        right: number
        top: number
        width: number
        height: number
    }
}
export namespace window {
    export interface RectChangeOptions {
        rect: window.Rect
        reason: window_RectChangeReason
    }
}
export namespace window {
    export interface AvoidAreaOptions {
        type: window_AvoidAreaType
        area: window.AvoidArea
    }
}
export enum window_RectChangeReason {
    UNDEFINED = 0,
    MAXIMIZE = 1,
    RECOVER = 2,
    MOVE = 3,
    DRAG = 4,
    DRAG_START = 5,
    DRAG_END = 6
}
export enum window_Orientation {
    UNSPECIFIED = 0,
    PORTRAIT = 1,
    LANDSCAPE = 2,
    PORTRAIT_INVERTED = 3,
    LANDSCAPE_INVERTED = 4,
    AUTO_ROTATION = 5,
    AUTO_ROTATION_PORTRAIT = 6,
    AUTO_ROTATION_LANDSCAPE = 7,
    AUTO_ROTATION_RESTRICTED = 8,
    AUTO_ROTATION_PORTRAIT_RESTRICTED = 9,
    AUTO_ROTATION_LANDSCAPE_RESTRICTED = 10,
    LOCKED = 11,
    AUTO_ROTATION_UNSPECIFIED = 12,
    USER_ROTATION_PORTRAIT = 13,
    USER_ROTATION_LANDSCAPE = 14,
    USER_ROTATION_PORTRAIT_INVERTED = 15,
    USER_ROTATION_LANDSCAPE_INVERTED = 16,
    FOLLOW_DESKTOP = 17
}
export enum window_BlurStyle {
    OFF = 0,
    THIN = 1,
    REGULAR = 2,
    THICK = 3
}
export enum window_WindowEventType {
    WINDOW_SHOWN = 1,
    WINDOW_ACTIVE = 2,
    WINDOW_INACTIVE = 3,
    WINDOW_HIDDEN = 4,
    WINDOW_DESTROYED = 7
}
export enum window_MaximizePresentation {
    FOLLOW_APP_IMMERSIVE_SETTING = 0,
    EXIT_IMMERSIVE = 1,
    ENTER_IMMERSIVE = 2,
    ENTER_IMMERSIVE_DISABLE_TITLE_AND_DOCK_HOVER = 3
}
export namespace window {
    export interface Window {
        hide(callback_: (() => void)): void
        hide(): Promise<void>
        hideWithAnimation(callback_: (() => void)): void
        hideWithAnimation(): Promise<void>
        show(callback_: (() => void)): void
        show(): Promise<void>
        showWindow(callback_: (() => void)): void
        showWindow(): Promise<void>
        showWithAnimation(callback_: (() => void)): void
        showWithAnimation(): Promise<void>
        destroy(callback_: (() => void)): void
        destroy(): Promise<void>
        destroyWindow(callback_: (() => void)): void
        destroyWindow(): Promise<void>
        moveTo(x: number, y: number): Promise<void>
        moveTo(x: number, y: number, callback_: (() => void)): void
        moveWindowTo(x: number, y: number): Promise<void>
        moveWindowTo(x: number, y: number, callback_: (() => void)): void
        moveWindowToAsync(x: number, y: number): Promise<void>
        moveWindowToGlobal(x: number, y: number): Promise<void>
        resetSize(width: number, height: number): Promise<void>
        resetSize(width: number, height: number, callback_: (() => void)): void
        resize(width: number, height: number): Promise<void>
        resize(width: number, height: number, callback_: (() => void)): void
        resizeAsync(width: number, height: number): Promise<void>
        setWindowType(type: window_WindowType): Promise<void>
        setWindowType(type: window_WindowType, callback_: (() => void)): void
        setWindowMode(mode: window_WindowMode): Promise<void>
        setWindowMode(mode: window_WindowMode, callback_: (() => void)): void
        getProperties(callback_: ((result: window.WindowProperties) => void)): void
        getGlobalRect(): window.Rect
        getProperties(): Promise<window.WindowProperties>
        getWindowProperties(): window.WindowProperties
        getAvoidArea(type: window_AvoidAreaType, callback_: ((result: window.AvoidArea) => void)): void
        getAvoidArea(type: window_AvoidAreaType): Promise<window.AvoidArea>
        getWindowAvoidArea(type: window_AvoidAreaType): window.AvoidArea
        setFullScreen(isFullScreen: boolean, callback_: (() => void)): void
        setFullScreen(isFullScreen: boolean): Promise<void>
        setLayoutFullScreen(isLayoutFullScreen: boolean, callback_: (() => void)): void
        setLayoutFullScreen(isLayoutFullScreen: boolean): Promise<void>
        setWindowLayoutFullScreen(isLayoutFullScreen: boolean, callback_: (() => void)): void
        setWindowLayoutFullScreen(isLayoutFullScreen: boolean): Promise<void>
        setSystemBarEnable(names: Array<string>, callback_: (() => void)): void
        setSystemBarEnable(names: Array<string>): Promise<void>
        setWindowSystemBarEnable(names: Array<string>, callback_: (() => void)): void
        setWindowSystemBarEnable(names: Array<string>): Promise<void>
        setSpecificSystemBarEnabled(name: window.SpecificSystemBar, enable: boolean, enableAnimation?: boolean): Promise<void>
        setSystemBarProperties(systemBarProperties: window.SystemBarProperties, callback_: (() => void)): void
        setSystemBarProperties(systemBarProperties: window.SystemBarProperties): Promise<void>
        setWindowSystemBarProperties(systemBarProperties: window.SystemBarProperties, callback_: (() => void)): void
        setWindowSystemBarProperties(systemBarProperties: window.SystemBarProperties): Promise<void>
        getWindowSystemBarProperties(): window.SystemBarProperties
        setGestureBackEnabled(enabled: boolean): Promise<void>
        isGestureBackEnabled(): boolean
        setPreferredOrientation(orientation: window_Orientation): Promise<void>
        setPreferredOrientation(orientation: window_Orientation, callback_: (() => void)): void
        getPreferredOrientation(): window_Orientation
        loadContent(path: string, storage: LocalStorage, callback_: (() => void)): void
        loadContent(path: string, storage: LocalStorage): Promise<void>
        loadContent(path: string, callback_: (() => void)): void
        loadContent(path: string): Promise<void>
        setUIContent(path: string, callback_: (() => void)): void
        setUIContent(path: string): Promise<void>
        loadContentByName(name: string, storage: LocalStorage, callback_: (() => void)): void
        loadContentByName(name: string, callback_: (() => void)): void
        loadContentByName(name: string, storage?: LocalStorage): Promise<void>
        isShowing(callback_: ((result: boolean) => void)): void
        isShowing(): Promise<boolean>
        isWindowShowing(): boolean
        onWindowSizeChange(callback_: ((parameter: window.Size) => void)): void
        offWindowSizeChange(callback_?: ((parameter: window.Size) => void)): void
        onSystemAvoidAreaChange(callback_: ((parameter: window.AvoidArea) => void)): void
        offSystemAvoidAreaChange(callback_?: ((parameter: window.AvoidArea) => void)): void
        onAvoidAreaChange(callback_: ((parameter: window.AvoidAreaOptions) => void)): void
        offAvoidAreaChange(callback_?: ((parameter: window.AvoidAreaOptions) => void)): void
        onKeyboardHeightChange(callback_: ((parameter: number) => void)): void
        offKeyboardHeightChange(callback_?: ((parameter: number) => void)): void
        onTouchOutside(callback_: (() => void)): void
        offTouchOutside(callback_?: (() => void)): void
        onWindowVisibilityChange(callback_: ((parameter: boolean) => void)): void
        offWindowVisibilityChange(callback_?: ((parameter: boolean) => void)): void
        onNoInteractionDetected(timeout: number, callback_: (() => void)): void
        offNoInteractionDetected(callback_?: (() => void)): void
        onScreenshot(callback_: (() => void)): void
        offScreenshot(callback_?: (() => void)): void
        onDialogTargetTouch(callback_: (() => void)): void
        offDialogTargetTouch(callback_?: (() => void)): void
        onWindowEvent(callback_: ((parameter: window_WindowEventType) => void)): void
        offWindowEvent(callback_?: ((parameter: window_WindowEventType) => void)): void
        onWindowStatusChange(callback_: ((parameter: window_WindowStatusType) => void)): void
        offWindowStatusChange(callback_?: ((parameter: window_WindowStatusType) => void)): void
        onSubWindowClose(callback_: (() => void)): void
        offSubWindowClose(callback_?: (() => void)): void
        setDialogBackGestureEnabled(enabled: boolean): Promise<void>
        isSupportWideGamut(): Promise<boolean>
        isSupportWideGamut(callback_: ((result: boolean) => void)): void
        isWindowSupportWideGamut(): Promise<boolean>
        isWindowSupportWideGamut(callback_: ((result: boolean) => void)): void
        setColorSpace(colorSpace: window_ColorSpace): Promise<void>
        setColorSpace(colorSpace: window_ColorSpace, callback_: (() => void)): void
        setWindowColorSpace(colorSpace: window_ColorSpace): Promise<void>
        setWindowColorSpace(colorSpace: window_ColorSpace, callback_: (() => void)): void
        getColorSpace(): Promise<window_ColorSpace>
        getColorSpace(callback_: ((result: window_ColorSpace) => void)): void
        getWindowColorSpace(): window_ColorSpace
        setBackgroundColor(color: string): Promise<void>
        setBackgroundColor(color: string, callback_: (() => void)): void
        setWindowBackgroundColor(color: string): void
        setBrightness(brightness: number): Promise<void>
        setBrightness(brightness: number, callback_: (() => void)): void
        setTopmost(isTopmost: boolean): Promise<void>
        setWindowTopmost(isWindowTopmost: boolean): Promise<void>
        setWindowBrightness(brightness: number): Promise<void>
        setWindowBrightness(brightness: number, callback_: (() => void)): void
        setDimBehind(dimBehindValue: number, callback_: (() => void)): void
        setDimBehind(dimBehindValue: number): Promise<void>
        setFocusable(isFocusable: boolean): Promise<void>
        setFocusable(isFocusable: boolean, callback_: (() => void)): void
        setWindowFocusable(isFocusable: boolean): Promise<void>
        setWindowFocusable(isFocusable: boolean, callback_: (() => void)): void
        requestFocus(isFocused: boolean): Promise<void>
        setKeepScreenOn(isKeepScreenOn: boolean): Promise<void>
        setKeepScreenOn(isKeepScreenOn: boolean, callback_: (() => void)): void
        setWindowKeepScreenOn(isKeepScreenOn: boolean): Promise<void>
        setWindowKeepScreenOn(isKeepScreenOn: boolean, callback_: (() => void)): void
        setWakeUpScreen(wakeUp: boolean): void
        setOutsideTouchable(touchable: boolean): Promise<void>
        setOutsideTouchable(touchable: boolean, callback_: (() => void)): void
        setPrivacyMode(isPrivacyMode: boolean): Promise<void>
        setPrivacyMode(isPrivacyMode: boolean, callback_: (() => void)): void
        setWindowPrivacyMode(isPrivacyMode: boolean): Promise<void>
        setWindowPrivacyMode(isPrivacyMode: boolean, callback_: (() => void)): void
        setSnapshotSkip(isSkip: boolean): void
        setTouchable(isTouchable: boolean): Promise<void>
        setTouchable(isTouchable: boolean, callback_: (() => void)): void
        setWindowTouchable(isTouchable: boolean): Promise<void>
        setWindowTouchable(isTouchable: boolean, callback_: (() => void)): void
        setHandwritingFlag(enable: boolean): Promise<void>
        setForbidSplitMove(isForbidSplitMove: boolean, callback_: (() => void)): void
        setForbidSplitMove(isForbidSplitMove: boolean): Promise<void>
        opacity(opacity: number): void
        scale(scaleOptions: window.ScaleOptions): void
        rotate(rotateOptions: window.RotateOptions): void
        translate(translateOptions: window.TranslateOptions): void
        getTransitionController(): window.TransitionController
        setBlur(radius: number): void
        setBackdropBlur(radius: number): void
        setBackdropBlurStyle(blurStyle: window_BlurStyle): void
        setShadow(radius: number, color?: string, offsetX?: number, offsetY?: number): void
        setCornerRadius(cornerRadius: number): void
        raiseToAppTop(callback_: (() => void)): void
        raiseToAppTop(): Promise<void>
        setAspectRatio(ratio: number, callback_: (() => void)): void
        setAspectRatio(ratio: number): Promise<void>
        resetAspectRatio(callback_: (() => void)): void
        resetAspectRatio(): Promise<void>
        setWaterMarkFlag(enable: boolean, callback_: (() => void)): void
        setWaterMarkFlag(enable: boolean): Promise<void>
        raiseAboveTarget(windowId: number, callback_: (() => void)): void
        raiseAboveTarget(windowId: number): Promise<void>
        setRaiseByClickEnabled(enable: boolean, callback_: (() => void)): void
        setRaiseByClickEnabled(enable: boolean): Promise<void>
        minimize(callback_: (() => void)): void
        minimize(): Promise<void>
        maximize(presentation?: window_MaximizePresentation): Promise<void>
        setResizeByDragEnabled(enable: boolean, callback_: (() => void)): void
        setResizeByDragEnabled(enable: boolean): Promise<void>
        hideNonSystemFloatingWindows(shouldHide: boolean, callback_: (() => void)): void
        hideNonSystemFloatingWindows(shouldHide: boolean): Promise<void>
        getWindowLimits(): window.WindowLimits
        setWindowLimits(windowLimits: window.WindowLimits): Promise<window.WindowLimits>
        setSingleFrameComposerEnabled(enable: boolean): Promise<void>
        keepKeyboardOnFocus(keepKeyboardFlag: boolean): void
        recover(): Promise<void>
        restore(): Promise<void>
        setWindowDecorVisible(isVisible: boolean): void
        setSubWindowModal(isModal: boolean): Promise<void>
        setSubWindowModal(isModal: boolean, modalityType: window_ModalityType): Promise<void>
        setWindowDecorHeight(height: number): void
        getWindowDecorHeight(): number
        setTouchableAreas(rects: Array<window.Rect>): void
        getTitleButtonRect(): window.TitleButtonRect
        setTitleButtonVisible(isMaximizeVisible: boolean, isMinimizeVisible: boolean, isSplitVisible: boolean): void
        setWindowTitleButtonVisible(isMaximizeVisible: boolean, isMinimizeVisible: boolean): void
        enableLandscapeMultiWindow(): Promise<void>
        startMoving(): Promise<void>
        enableDrag(enable: boolean): Promise<void>
        disableLandscapeMultiWindow(): Promise<void>
        onWindowTitleButtonRectChange(callback_: ((parameter: window.TitleButtonRect) => void)): void
        offWindowTitleButtonRectChange(callback_?: ((parameter: window.TitleButtonRect) => void)): void
        setWindowMask(windowMask: Array<Array<number>>): Promise<void>
        onWindowRectChange(callback_: ((parameter: window.RectChangeOptions) => void)): void
        offWindowRectChange(callback_?: ((parameter: window.RectChangeOptions) => void)): void
        setWindowGrayScale(grayScale: number): Promise<void>
        setImmersiveModeEnabledState(enabled: boolean): void
        getImmersiveModeEnabledState(): boolean
        getWindowStatus(): window_WindowStatusType
        isFocused(): boolean
        createSubWindowWithOptions(name: string, options: window.SubWindowOptions): Promise<window.Window>
        setTitleAndDockHoverShown(isTitleHoverShown?: boolean, isDockHoverShown?: boolean): Promise<void>
    }
}
export enum window_WindowStageEventType {
    SHOWN = 1,
    ACTIVE = 2,
    INACTIVE = 3,
    HIDDEN = 4,
    RESUMED = 5,
    PAUSED = 6
}
export enum window_ModalityType {
    WINDOW_MODALITY = 0,
    APPLICATION_MODALITY = 1
}
export namespace window {
    export interface SubWindowOptions {
        title: string
        decorEnabled: boolean
        isModal?: boolean
        isTopmost?: boolean
        modalityType?: window_ModalityType
    }
}
export namespace window {
    export interface WindowStage {
        getMainWindow(): Promise<window.Window>
        getMainWindow(callback_: ((result: window.Window) => void)): void
        getMainWindowSync(): window.Window
        createSubWindow(name: string): Promise<window.Window>
        createSubWindow(name: string, callback_: ((result: window.Window) => void)): void
        createSubWindowWithOptions(name: string, options: window.SubWindowOptions): Promise<window.Window>
        getSubWindow(): Promise<Array<window.Window>>
        getSubWindow(callback_: ((result: Array<window.Window>) => void)): void
        loadContent(path: string, storage: LocalStorage, callback_: (() => void)): void
        loadContent(path: string, storage?: LocalStorage): Promise<void>
        loadContent(path: string, callback_: (() => void)): void
        loadContentByName(name: string, storage: LocalStorage, callback_: (() => void)): void
        loadContentByName(name: string, callback_: (() => void)): void
        loadContentByName(name: string, storage?: LocalStorage): Promise<void>
        onWindowStageEvent(callback_: ((parameter: window_WindowStageEventType) => void)): void
        offWindowStageEvent(callback_?: ((parameter: window_WindowStageEventType) => void)): void
        onWindowStageClose(callback_: (() => void)): void
        offWindowStageClose(callback_?: (() => void)): void
        disableWindowDecor(): void
        setShowOnLockScreen(showOnLockScreen: boolean): void
        setDefaultDensityEnabled(enabled: boolean): void
    }
}
export enum window_ExtensionWindowAttribute {
    SYSTEM_WINDOW = 0,
    SUB_WINDOW = 1
}
export namespace window {
    export interface SystemWindowOptions {
        windowType: window_WindowType
    }
}
export namespace window {
    export interface ExtensionWindowConfig {
        windowName: string
        windowAttribute: window_ExtensionWindowAttribute
        windowRect: window.Rect
        subWindowOptions?: window.SubWindowOptions
        systemWindowOptions?: window.SystemWindowOptions
    }
}
