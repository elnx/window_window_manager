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
export namespace window {
    export class WindowInternal implements MaterializedBase,Window {
        setNativeObj(nativeObj: long) {
            this.nativeObj = nativeObj;
            console.info(nativeObj);
        }
        private nativeObj : long;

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
        public loadContent(path: string): void {
            const path_casted = path as (string)
            this.loadContent_serialize(path_casted)
            return
        }
        public getWindowAvoidArea(type: window_AvoidAreaType): window.AvoidArea {
            const type_casted = type as (window_AvoidAreaType)
            return this.getWindowAvoidArea_serialize(type_casted)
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
        public disableWindowDecor(): void {
            this.disableWindowDecor_serialize()
            return
        }
        public setShowOnLockScreen(showOnLockScreen: boolean): void {
            const showOnLockScreen_casted = showOnLockScreen as (boolean)
            this.setShowOnLockScreen_serialize(showOnLockScreen_casted)
            return
        }
        on(type: string, callback_: ((parameter: window_WindowEventType) => void)): void {
            throw new Error("TBD")
        }
        off(type: string, callback_: ((parameter: window_WindowEventType) => void)): void {
            throw new Error("TBD")
        }
        private loadContent_serialize(path: string): void {
            WINDOWNativeModule._Window_loadContent(this.peer!.ptr, path)
        }
        private getWindowAvoidArea_serialize(type: window_AvoidAreaType): window.AvoidArea {
            const retval  = WINDOWNativeModule._Window_getWindowAvoidArea(this.peer!.ptr, (type.valueOf() as int32))
            throw new Error("Object deserialization is not implemented.")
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
        private disableWindowDecor_serialize(): void {
            WINDOWNativeModule._Window_disableWindowDecor(this.peer!.ptr)
        }
        private setShowOnLockScreen_serialize(showOnLockScreen: boolean): void {
            WINDOWNativeModule._Window_setShowOnLockScreen(this.peer!.ptr, showOnLockScreen ? 1 : 0)
        }
        public static fromPtr(ptr: KPointer): WindowInternal {
            const obj : WindowInternal = new WindowInternal()
            obj.peer = new Finalizable(ptr, WindowInternal.getFinalizer())
            return obj
        }
    }
}
export enum window_AvoidAreaType {
    TYPE_SYSTEM = 0,
    TYPE_CUTOUT = 1,
    TYPE_SYSTEM_GESTURE = 2,
    TYPE_KEYBOARD = 3,
    TYPE_NAVIGATION_INDICATOR = 4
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
export enum window_WindowEventType {
    WINDOW_SHOWN = 1,
    WINDOW_ACTIVE = 2,
    WINDOW_INACTIVE = 3,
    WINDOW_HIDDEN = 4,
    WINDOW_DESTROYED = 7
}
export namespace window {
    export interface Size {
        width: number
        height: number
    }
}
export namespace window {
    export interface Window {
<<<<<<< HEAD
        loadContent(path: string): void
=======
        loadContent(path: string): void 
        getWindowAvoidArea(type: window_AvoidAreaType): window.AvoidArea 
        onWindowEvent(callback_: ((parameter: window_WindowEventType) => void)): void 
        offWindowEvent(callback_?: ((parameter: window_WindowEventType) => void)): void 
        onWindowSizeChange(callback_: ((parameter: window.Size) => void)): void 
        offWindowSizeChange(callback_?: ((parameter: window.Size) => void)): void 
        disableWindowDecor(): void 
        setShowOnLockScreen(showOnLockScreen: boolean): void 
>>>>>>> 993f85ed0 (接口IDL化)
    }
}
