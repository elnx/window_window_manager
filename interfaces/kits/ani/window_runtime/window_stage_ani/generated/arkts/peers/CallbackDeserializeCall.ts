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

import { CallbackKind } from "./CallbackKind"
import { Deserializer } from "./Deserializer"
import { int32, float32, int64 } from "@koalaui/common"
import { ResourceHolder, KInt, KStringPtr, wrapSystemCallback, KPointer, RuntimeType } from "@koalaui/interop"
import { window, window_WindowEventType, window_WindowStatusType } from "./../window"

export function deserializeAndCallCallback_Size_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.Size) => void))
    let parameter : window.Size = thisDeserializer.readSize()
    _call(parameter)
}
export function deserializeAndCallCallback_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as (() => void))
    _call()
}
export function deserializeAndCallCallback_WindowEventType_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window_WindowEventType) => void))
    let parameter : window_WindowEventType = (thisDeserializer.readInt32() as window_WindowEventType)
    _call(parameter)
}
export function deserializeAndCallCallback_WindowStatusType_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window_WindowStatusType) => void))
    let parameter : window_WindowStatusType = (thisDeserializer.readInt32() as window_WindowStatusType)
    _call(parameter)
}
export function deserializeAndCallCallback(thisDeserializer: Deserializer): void {
    const kind : int32 = thisDeserializer.readInt32()
    switch (kind) {
        case -646869686/*CallbackKind.Kind_Callback_Size_Void*/: return deserializeAndCallCallback_Size_Void(thisDeserializer);
        case -1867723152/*CallbackKind.Kind_Callback_Void*/: return deserializeAndCallCallback_Void(thisDeserializer);
        case -87838217/*CallbackKind.Kind_Callback_WindowEventType_Void*/: return deserializeAndCallCallback_WindowEventType_Void(thisDeserializer);
        case -1741561873/*CallbackKind.Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallCallback_WindowStatusType_Void(thisDeserializer);
    }
    console.log("Unknown callback kind")
}