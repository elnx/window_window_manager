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
        private loadContent_serialize(path: string): void {
            WINDOWNativeModule._Window_loadContent(this.peer!.ptr, path)
        }
        public static fromPtr(ptr: KPointer): WindowInternal {
            const obj : WindowInternal = new WindowInternal()
            obj.peer = new Finalizable(ptr, WindowInternal.getFinalizer())
            return obj
        }
    }
}
export namespace window {
    export interface Window {
        loadContent(path: string): void
    }
}
