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
import { Finalizable, isResource, isInstanceOf, runtimeType, RuntimeType, SerializerBase, registerCallback, wrapCallback, KPointer, MaterializedBase, NativeBuffer } from "@koalaui/interop"
import { unsafeCast, int32, float32 } from "@koalaui/common"
import { Serializer } from "./peers/Serializer"
import { CallbackKind } from "./peers/CallbackKind"
import { Deserializer } from "./peers/Deserializer"
import { OHOSNativeModule } from "./OHOSNativeModule"
export class EmbeddableWindowStageInternal implements MaterializedBase,EmbeddableWindowStage {
    peer?: Finalizable | undefined
    public getPeer(): Finalizable | undefined {
        return this.peer
    }
    static ctor_embeddablewindowstage(): KPointer {
        const retval  = OHOSNativeModule._EmbeddableWindowStage_ctor()
        return retval
    }
     constructor() {
        const ctorPtr : KPointer = EmbeddableWindowStageInternal.ctor_embeddablewindowstage()
        this.peer = new Finalizable(ctorPtr, EmbeddableWindowStageInternal.getFinalizer())
    }
    static getFinalizer(): KPointer {
        return OHOSNativeModule._EmbeddableWindowStage_getFinalizer()
    }
    public on(type: string, callback_: ((parameter: string) => void)): number {
        const type_casted = type as (string)
        const callback__casted = callback_ as (((parameter: string) => void))
        return this.on_serialize(type_casted, callback__casted)
    }
    public off(type: string, callback_: ((parameter: string) => void)): number {
        const type_casted = type as (string)
        const callback__casted = callback_ as (((parameter: string) => void))
        return this.off_serialize(type_casted, callback__casted)
    }
    public loadContent(url: string): void {
        const url_casted = url as (string)
        this.loadContent_serialize(url_casted)
        return
    }
    public getMainWindow(asyncCallback: (() => void)): number {
        const asyncCallback_casted = asyncCallback as ((() => void))
        return this.getMainWindow_serialize(asyncCallback_casted)
    }
    public getMainWindowSync(): number {
        return this.getMainWindowSync_serialize()
    }
    public createSubWindow(windowName: string, asyncCallback: (() => void)): number {
        const windowName_casted = windowName as (string)
        const asyncCallback_casted = asyncCallback as ((() => void))
        return this.createSubWindow_serialize(windowName_casted, asyncCallback_casted)
    }
    public getSubWindow(asyncCallback: (() => void)): number {
        const asyncCallback_casted = asyncCallback as ((() => void))
        return this.getSubWindow_serialize(asyncCallback_casted)
    }
    private on_serialize(type: string, callback_: ((parameter: string) => void)): number {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        const retval  = OHOSNativeModule._EmbeddableWindowStage_on(this.peer!.ptr, type, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private off_serialize(type: string, callback_: ((parameter: string) => void)): number {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(callback_)
        const retval  = OHOSNativeModule._EmbeddableWindowStage_off(this.peer!.ptr, type, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private loadContent_serialize(url: string): void {
        OHOSNativeModule._EmbeddableWindowStage_loadContent(this.peer!.ptr, url)
    }
    private getMainWindow_serialize(asyncCallback: (() => void)): number {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(asyncCallback)
        const retval  = OHOSNativeModule._EmbeddableWindowStage_getMainWindow(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private getMainWindowSync_serialize(): number {
        const retval  = OHOSNativeModule._EmbeddableWindowStage_getMainWindowSync(this.peer!.ptr)
        return retval
    }
    private createSubWindow_serialize(windowName: string, asyncCallback: (() => void)): number {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(asyncCallback)
        const retval  = OHOSNativeModule._EmbeddableWindowStage_createSubWindow(this.peer!.ptr, windowName, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    private getSubWindow_serialize(asyncCallback: (() => void)): number {
        const thisSerializer : Serializer = Serializer.hold()
        thisSerializer.holdAndWriteCallback(asyncCallback)
        const retval  = OHOSNativeModule._EmbeddableWindowStage_getSubWindow(this.peer!.ptr, thisSerializer.asArray(), thisSerializer.length())
        thisSerializer.release()
        return retval
    }
    public static fromPtr(ptr: KPointer): EmbeddableWindowStageInternal {
        const obj : EmbeddableWindowStageInternal = new EmbeddableWindowStageInternal()
        obj.peer = new Finalizable(ptr, EmbeddableWindowStageInternal.getFinalizer())
        return obj
    }
}
export interface EmbeddableWindowStage {
    on(type: string, callback_: ((parameter: string) => void)): number 
    off(type: string, callback_: ((parameter: string) => void)): number 
    loadContent(url: string): void 
    getMainWindow(asyncCallback: (() => void)): number 
    getMainWindowSync(): number 
    createSubWindow(windowName: string, asyncCallback: (() => void)): number 
    getSubWindow(asyncCallback: (() => void)): number 
}
