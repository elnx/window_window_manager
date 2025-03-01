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

import { KInt, KBoolean, KFloat, KUInt, KStringPtr, KPointer, KNativePointer, KInt32ArrayPtr, KUint8ArrayPtr, KFloat32ArrayPtr, pointer, KInteropReturnBuffer, NativeBuffer, loadNativeModuleLibrary } from "@koalaui/interop"
import { int32, float32 } from "@koalaui/common"

export class OHOSNativeModule {
    static {
        loadNativeModuleLibrary("OHOSNativeModule")
    }
    native static _AllocateNativeBuffer(len: int32, data: KUint8ArrayPtr, init: KUint8ArrayPtr): NativeBuffer 
    native static _EmbeddableWindowStage_ctor(): KPointer 
    native static _EmbeddableWindowStage_getFinalizer(): KPointer 
    native static _EmbeddableWindowStage_on(ptr: KPointer, type: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): number 
    native static _EmbeddableWindowStage_off(ptr: KPointer, type: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): number 
    native static _EmbeddableWindowStage_loadContent(ptr: KPointer, url: KStringPtr): void 
    native static _EmbeddableWindowStage_getMainWindow(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): number 
    native static _EmbeddableWindowStage_getMainWindowSync(ptr: KPointer): number 
    native static _EmbeddableWindowStage_createSubWindow(ptr: KPointer, windowName: KStringPtr, thisArray: KUint8ArrayPtr, thisLength: int32): number 
    native static _EmbeddableWindowStage_getSubWindow(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): number 
}