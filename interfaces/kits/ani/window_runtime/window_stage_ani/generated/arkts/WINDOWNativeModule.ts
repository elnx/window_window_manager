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
    native static _Window_ctor(): KPointer 
    native static _Window_getFinalizer(): KPointer 
    native static _Window_loadContent(ptr: KPointer, path: KStringPtr): void 
    native static _Window_getWindowAvoidArea(ptr: KPointer, type: KInt): KPointer 
    native static _Window_onWindowEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowEvent(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_onWindowSizeChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowSizeChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_disableWindowDecor(ptr: KPointer): void 
    native static _Window_setShowOnLockScreen(ptr: KPointer, showOnLockScreen: KInt): void 
    native static _Window_getWindowDecorHeight(ptr: KPointer): number 
    native static _Window_setWindowBackgroundColor(ptr: KPointer, color: KStringPtr): void 
    native static _Window_setImmersiveModeEnabledState(ptr: KPointer, enabled: KInt): void 
    native static _Window_getWindowProperties(ptr: KPointer): KPointer 
    native static _Window_setWindowDecorVisible(ptr: KPointer, isVisible: KInt): void 
    native static _Window_setWindowDecorHeight(ptr: KPointer, height: number): void 
    native static _Window_onWindowStatusChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
    native static _Window_offWindowStatusChange(ptr: KPointer, thisArray: KUint8ArrayPtr, thisLength: int32): void 
}