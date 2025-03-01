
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

import { KPointer, runtimeType, RuntimeType, CallbackResource, DeserializerBase } from "@koalaui/interop"
import { int32, float32, int64 } from "@koalaui/common"
import { Serializer } from "./Serializer"
import { WINDOWNativeModule } from "#components"
import { CallbackKind } from "./CallbackKind"
import { TypeChecker } from "#components"
import { KUint8ArrayPtr, NativeBuffer, InteropNativeModule } from "@koalaui/interop"
import { window_WindowType, window, window_WindowStatusType, window_WindowEventType, window_AvoidAreaType } from "./../window"

export class Deserializer extends DeserializerBase {
     constructor(data: KUint8ArrayPtr, length: int32) {
        super(data, length)
    }
    readRect(): window.Rect {
        let valueDeserializer : Deserializer = this
        const left_result : number = (valueDeserializer.readNumber() as number)
        const top_result : number = (valueDeserializer.readNumber() as number)
        const width_result : number = (valueDeserializer.readNumber() as number)
        const height_result : number = (valueDeserializer.readNumber() as number)
        let value : window.Rect = ({left: left_result,top: top_result,width: width_result,height: height_result} as window.Rect)
        return value
    }
    readWINDOW_Callback_WindowStatusType_Void(isSync: boolean = false): ((parameter: window_WindowStatusType) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window_WindowStatusType):void => { 
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeInt32((parameter.valueOf() as int32));
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1741561873, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1741561873, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWindowProperties(): window.WindowProperties {
        let valueDeserializer : Deserializer = this
        const windowRect_result : window.Rect = valueDeserializer.readRect()
        const drawableRect_result : window.Rect = valueDeserializer.readRect()
        const type_result : window_WindowType = (valueDeserializer.readInt32() as window_WindowType)
        const isFullScreen_result : boolean = valueDeserializer.readBoolean()
        const isLayoutFullScreen_result : boolean = valueDeserializer.readBoolean()
        const focusable_result : boolean = valueDeserializer.readBoolean()
        const touchable_result : boolean = valueDeserializer.readBoolean()
        const brightness_result : number = (valueDeserializer.readNumber() as number)
        const dimBehindValue_result : number = (valueDeserializer.readNumber() as number)
        const isKeepScreenOn_result : boolean = valueDeserializer.readBoolean()
        const isPrivacyMode_result : boolean = valueDeserializer.readBoolean()
        const isRoundCorner_result : boolean = valueDeserializer.readBoolean()
        const isTransparent_result : boolean = valueDeserializer.readBoolean()
        const id_result : number = (valueDeserializer.readNumber() as number)
        const displayId_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let displayId_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (displayId_buf_runtimeType))
        {
            displayId_buf = (valueDeserializer.readNumber() as number)
        }
        const displayId_result : number | undefined = displayId_buf
        let value : window.WindowProperties = ({windowRect: windowRect_result,drawableRect: drawableRect_result,type: type_result,isFullScreen: isFullScreen_result,isLayoutFullScreen: isLayoutFullScreen_result,focusable: focusable_result,touchable: touchable_result,brightness: brightness_result,dimBehindValue: dimBehindValue_result,isKeepScreenOn: isKeepScreenOn_result,isPrivacyMode: isPrivacyMode_result,isRoundCorner: isRoundCorner_result,isTransparent: isTransparent_result,id: id_result,displayId: displayId_result} as window.WindowProperties)
        return value
    }
    readWINDOW_Callback_Size_Void(isSync: boolean = false): ((parameter: window.Size) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.Size):void => { 
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeSize(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-646869686, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-646869686, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_WindowEventType_Void(isSync: boolean = false): ((parameter: window_WindowEventType) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window_WindowEventType):void => { 
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeInt32((parameter.valueOf() as int32));
    (isSync) ? (InteropNativeModule._CallCallbackSync(-87838217, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-87838217, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readAvoidArea(): window.AvoidArea {
        let valueDeserializer : Deserializer = this
        const visible_result : boolean = valueDeserializer.readBoolean()
        const leftRect_result : window.Rect = valueDeserializer.readRect()
        const topRect_result : window.Rect = valueDeserializer.readRect()
        const rightRect_result : window.Rect = valueDeserializer.readRect()
        const bottomRect_result : window.Rect = valueDeserializer.readRect()
        let value : window.AvoidArea = ({visible: visible_result,leftRect: leftRect_result,topRect: topRect_result,rightRect: rightRect_result,bottomRect: bottomRect_result} as window.AvoidArea)
        return value
    }
    readWINDOW_Callback_Void(isSync: boolean = false): (() => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return ():void => { 
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1867723152, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1867723152, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWindow(): window.Window {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return window.WindowInternal.fromPtr(ptr)
    }
    readSize(): window.Size {
        let valueDeserializer : Deserializer = this
        const width_result : number = (valueDeserializer.readNumber() as number)
        const height_result : number = (valueDeserializer.readNumber() as number)
        let value : window.Size = ({width: width_result,height: height_result} as window.Size)
        return value
    }
}
