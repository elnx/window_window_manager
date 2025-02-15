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
import { int32, float32 } from "@koalaui/common"
import { WINDOWNativeModule } from "./WINDOWNativeModule"
export class BaseContextInternal {
    public static fromPtr(ptr: KPointer): BaseContext {
        const obj : BaseContext = new BaseContext()
        obj.peer = new Finalizable(ptr, BaseContext.getFinalizer())
        return obj
    }
}
export class BaseContext implements MaterializedBase {
    peer?: Finalizable | undefined
    public getPeer(): Finalizable | undefined {
        return this.peer
    }
    get stageMode(): boolean {
        return this.getStageMode()
    }
    set stageMode(stageMode: boolean) {
        this.setStageMode(stageMode)
    }
    static ctor(): KPointer {
        const retval  = WINDOWNativeModule._BaseContext_ctor()
        return retval
    }
     constructor() {
        const ctorPtr : KPointer = BaseContext.ctor()
        this.peer = new Finalizable(ctorPtr, BaseContext.getFinalizer())
    }
    static getFinalizer(): KPointer {
        return WINDOWNativeModule._BaseContext_getFinalizer()
    }
    private getStageMode(): boolean {
        return this.getStageMode_serialize()
    }
    private setStageMode(stageMode: boolean): void {
        const stageMode_casted = stageMode as (boolean)
        this.setStageMode_serialize(stageMode_casted)
        return
    }
    private getStageMode_serialize(): boolean {
        const retval  = WINDOWNativeModule._BaseContext_getStageMode(this.peer!.ptr)
        return retval
    }
    private setStageMode_serialize(stageMode: boolean): void {
        WINDOWNativeModule._BaseContext_setStageMode(this.peer!.ptr, stageMode ? 1 : 0)
    }
}
