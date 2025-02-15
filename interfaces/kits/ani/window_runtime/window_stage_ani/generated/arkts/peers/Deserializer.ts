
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
import { window_WindowType, window, window_ModalityType, window_WindowMode, window_AvoidAreaType, window_Orientation, window_WindowEventType, window_WindowStatusType, window_ColorSpace, window_BlurStyle, window_MaximizePresentation, window_WindowLayoutMode, window_ExtensionWindowAttribute, window_WindowStageEventType, window_RectChangeReason } from "./../window"
import { BaseContext, BaseContextInternal } from "./../OHBaseContextMaterialized"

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
    readBaseContext(): BaseContext {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return BaseContextInternal.fromPtr(ptr)
    }
    readWindow(): window.Window {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return window.WindowInternal.fromPtr(ptr)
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
    readWindowLimits(): window.WindowLimits {
        let valueDeserializer : Deserializer = this
        const maxWidth_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let maxWidth_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (maxWidth_buf_runtimeType))
        {
            maxWidth_buf = (valueDeserializer.readNumber() as number)
        }
        const maxWidth_result : number | undefined = maxWidth_buf
        const maxHeight_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let maxHeight_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (maxHeight_buf_runtimeType))
        {
            maxHeight_buf = (valueDeserializer.readNumber() as number)
        }
        const maxHeight_result : number | undefined = maxHeight_buf
        const minWidth_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let minWidth_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (minWidth_buf_runtimeType))
        {
            minWidth_buf = (valueDeserializer.readNumber() as number)
        }
        const minWidth_result : number | undefined = minWidth_buf
        const minHeight_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let minHeight_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (minHeight_buf_runtimeType))
        {
            minHeight_buf = (valueDeserializer.readNumber() as number)
        }
        const minHeight_result : number | undefined = minHeight_buf
        let value : window.WindowLimits = ({maxWidth: maxWidth_result,maxHeight: maxHeight_result,minWidth: minWidth_result,minHeight: minHeight_result} as window.WindowLimits)
        return value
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
    readWINDOW_Callback_Boolean_Void(isSync: boolean = false): ((parameter: boolean) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: boolean):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeBoolean(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(313269291, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(313269291, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_SystemBarTintState_Void(isSync: boolean = false): ((parameter: window.SystemBarTintState) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.SystemBarTintState):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeSystemBarTintState(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-964700885, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-964700885, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_AsyncCallback_Void(isSync: boolean = false): (() => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return ():void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    (isSync) ? (InteropNativeModule._CallCallbackSync(1075219926, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(1075219926, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_AsyncCallback_Window_Void(isSync: boolean = false): ((result: window.Window) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: window.Window):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeWindow(result);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-356489563, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-356489563, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readConfiguration(): window.Configuration {
        let valueDeserializer : Deserializer = this
        const name_result : string = (valueDeserializer.readString() as string)
        const windowType_result : window_WindowType = (valueDeserializer.readInt32() as window_WindowType)
        const ctx_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let ctx_buf : BaseContext | undefined
        if ((RuntimeType.UNDEFINED) != (ctx_buf_runtimeType))
        {
            ctx_buf = (valueDeserializer.readBaseContext() as BaseContext)
        }
        const ctx_result : BaseContext | undefined = ctx_buf
        const displayId_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let displayId_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (displayId_buf_runtimeType))
        {
            displayId_buf = (valueDeserializer.readNumber() as number)
        }
        const displayId_result : number | undefined = displayId_buf
        const parentId_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let parentId_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (parentId_buf_runtimeType))
        {
            parentId_buf = (valueDeserializer.readNumber() as number)
        }
        const parentId_result : number | undefined = parentId_buf
        const decorEnabled_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let decorEnabled_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (decorEnabled_buf_runtimeType))
        {
            decorEnabled_buf = valueDeserializer.readBoolean()
        }
        const decorEnabled_result : boolean | undefined = decorEnabled_buf
        const title_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let title_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (title_buf_runtimeType))
        {
            title_buf = (valueDeserializer.readString() as string)
        }
        const title_result : string | undefined = title_buf
        let value : window.Configuration = ({name: name_result,windowType: windowType_result,ctx: ctx_result,displayId: displayId_result,parentId: parentId_result,decorEnabled: decorEnabled_result,title: title_result} as window.Configuration)
        return value
    }
    readSystemWindowOptions(): window.SystemWindowOptions {
        let valueDeserializer : Deserializer = this
        const windowType_result : window_WindowType = (valueDeserializer.readInt32() as window_WindowType)
        let value : window.SystemWindowOptions = ({windowType: windowType_result} as window.SystemWindowOptions)
        return value
    }
    readSubWindowOptions(): window.SubWindowOptions {
        let valueDeserializer : Deserializer = this
        const title_result : string = (valueDeserializer.readString() as string)
        const decorEnabled_result : boolean = valueDeserializer.readBoolean()
        const isModal_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let isModal_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (isModal_buf_runtimeType))
        {
            isModal_buf = valueDeserializer.readBoolean()
        }
        const isModal_result : boolean | undefined = isModal_buf
        const isTopmost_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let isTopmost_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (isTopmost_buf_runtimeType))
        {
            isTopmost_buf = valueDeserializer.readBoolean()
        }
        const isTopmost_result : boolean | undefined = isTopmost_buf
        const modalityType_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let modalityType_buf : window_ModalityType | undefined
        if ((RuntimeType.UNDEFINED) != (modalityType_buf_runtimeType))
        {
            modalityType_buf = (valueDeserializer.readInt32() as window_ModalityType)
        }
        const modalityType_result : window_ModalityType | undefined = modalityType_buf
        let value : window.SubWindowOptions = ({title: title_result,decorEnabled: decorEnabled_result,isModal: isModal_result,isTopmost: isTopmost_result,modalityType: modalityType_result} as window.SubWindowOptions)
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
    readWINDOW_Callback_WindowStageEventType_Void(isSync: boolean = false): ((parameter: window_WindowStageEventType) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window_WindowStageEventType):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeInt32((parameter.valueOf() as int32));
    (isSync) ? (InteropNativeModule._CallCallbackSync(1893167827, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(1893167827, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_AsyncCallback_Array_Window_Void(isSync: boolean = false): ((result: Array<window.Window>) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: Array<window.Window>):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeInt32(result.length as int32);
    for (let i = 0; i < result.length; i++) {
        const result_element : window.Window = result[i];
        _argsSerializer.writeWindow(result_element);
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(590184419, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(590184419, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_RectChangeOptions_Void(isSync: boolean = false): ((parameter: window.RectChangeOptions) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.RectChangeOptions):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeRectChangeOptions(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1125852455, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1125852455, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_TitleButtonRect_Void(isSync: boolean = false): ((parameter: window.TitleButtonRect) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.TitleButtonRect):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeTitleButtonRect(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1880926119, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1880926119, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readTitleButtonRect(): window.TitleButtonRect {
        let valueDeserializer : Deserializer = this
        const right_result : number = (valueDeserializer.readNumber() as number)
        const top_result : number = (valueDeserializer.readNumber() as number)
        const width_result : number = (valueDeserializer.readNumber() as number)
        const height_result : number = (valueDeserializer.readNumber() as number)
        let value : window.TitleButtonRect = ({right: right_result,top: top_result,width: width_result,height: height_result} as window.TitleButtonRect)
        return value
    }
    readTransitionController(): window.TransitionController {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return window.TransitionControllerInternal.fromPtr(ptr)
    }
    readTranslateOptions(): window.TranslateOptions {
        let valueDeserializer : Deserializer = this
        const x_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let x_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf = (valueDeserializer.readNumber() as number)
        }
        const x_result : number | undefined = x_buf
        const y_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let y_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf = (valueDeserializer.readNumber() as number)
        }
        const y_result : number | undefined = y_buf
        const z_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let z_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (z_buf_runtimeType))
        {
            z_buf = (valueDeserializer.readNumber() as number)
        }
        const z_result : number | undefined = z_buf
        let value : window.TranslateOptions = ({x: x_result,y: y_result,z: z_result} as window.TranslateOptions)
        return value
    }
    readRotateOptions(): window.RotateOptions {
        let valueDeserializer : Deserializer = this
        const x_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let x_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf = (valueDeserializer.readNumber() as number)
        }
        const x_result : number | undefined = x_buf
        const y_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let y_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf = (valueDeserializer.readNumber() as number)
        }
        const y_result : number | undefined = y_buf
        const z_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let z_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (z_buf_runtimeType))
        {
            z_buf = (valueDeserializer.readNumber() as number)
        }
        const z_result : number | undefined = z_buf
        const pivotX_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let pivotX_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (pivotX_buf_runtimeType))
        {
            pivotX_buf = (valueDeserializer.readNumber() as number)
        }
        const pivotX_result : number | undefined = pivotX_buf
        const pivotY_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let pivotY_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (pivotY_buf_runtimeType))
        {
            pivotY_buf = (valueDeserializer.readNumber() as number)
        }
        const pivotY_result : number | undefined = pivotY_buf
        let value : window.RotateOptions = ({x: x_result,y: y_result,z: z_result,pivotX: pivotX_result,pivotY: pivotY_result} as window.RotateOptions)
        return value
    }
    readScaleOptions(): window.ScaleOptions {
        let valueDeserializer : Deserializer = this
        const x_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let x_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (x_buf_runtimeType))
        {
            x_buf = (valueDeserializer.readNumber() as number)
        }
        const x_result : number | undefined = x_buf
        const y_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let y_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (y_buf_runtimeType))
        {
            y_buf = (valueDeserializer.readNumber() as number)
        }
        const y_result : number | undefined = y_buf
        const pivotX_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let pivotX_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (pivotX_buf_runtimeType))
        {
            pivotX_buf = (valueDeserializer.readNumber() as number)
        }
        const pivotX_result : number | undefined = pivotX_buf
        const pivotY_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let pivotY_buf : number | undefined
        if ((RuntimeType.UNDEFINED) != (pivotY_buf_runtimeType))
        {
            pivotY_buf = (valueDeserializer.readNumber() as number)
        }
        const pivotY_result : number | undefined = pivotY_buf
        let value : window.ScaleOptions = ({x: x_result,y: y_result,pivotX: pivotX_result,pivotY: pivotY_result} as window.ScaleOptions)
        return value
    }
    readWINDOW_AsyncCallback_ColorSpace_Void(isSync: boolean = false): ((result: window_ColorSpace) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: window_ColorSpace):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeInt32((result.valueOf() as int32));
    (isSync) ? (InteropNativeModule._CallCallbackSync(1106658608, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(1106658608, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_AsyncCallback_Boolean_Void(isSync: boolean = false): ((result: boolean) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: boolean):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeBoolean(result);
    (isSync) ? (InteropNativeModule._CallCallbackSync(46391693, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(46391693, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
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
    readWINDOW_Callback_Number_Void(isSync: boolean = false): ((parameter: number) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: number):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeNumber(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(36519084, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(36519084, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_AvoidAreaOptions_Void(isSync: boolean = false): ((parameter: window.AvoidAreaOptions) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.AvoidAreaOptions):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeAvoidAreaOptions(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-2028566691, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-2028566691, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_AvoidArea_Void(isSync: boolean = false): ((parameter: window.AvoidArea) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (parameter: window.AvoidArea):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeAvoidArea(parameter);
    (isSync) ? (InteropNativeModule._CallCallbackSync(734644141, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(734644141, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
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
    readSystemBarProperties(): window.SystemBarProperties {
        let valueDeserializer : Deserializer = this
        const statusBarColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let statusBarColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (statusBarColor_buf_runtimeType))
        {
            statusBarColor_buf = (valueDeserializer.readString() as string)
        }
        const statusBarColor_result : string | undefined = statusBarColor_buf
        const isStatusBarLightIcon_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let isStatusBarLightIcon_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (isStatusBarLightIcon_buf_runtimeType))
        {
            isStatusBarLightIcon_buf = valueDeserializer.readBoolean()
        }
        const isStatusBarLightIcon_result : boolean | undefined = isStatusBarLightIcon_buf
        const statusBarContentColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let statusBarContentColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (statusBarContentColor_buf_runtimeType))
        {
            statusBarContentColor_buf = (valueDeserializer.readString() as string)
        }
        const statusBarContentColor_result : string | undefined = statusBarContentColor_buf
        const navigationBarColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let navigationBarColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (navigationBarColor_buf_runtimeType))
        {
            navigationBarColor_buf = (valueDeserializer.readString() as string)
        }
        const navigationBarColor_result : string | undefined = navigationBarColor_buf
        const isNavigationBarLightIcon_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let isNavigationBarLightIcon_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (isNavigationBarLightIcon_buf_runtimeType))
        {
            isNavigationBarLightIcon_buf = valueDeserializer.readBoolean()
        }
        const isNavigationBarLightIcon_result : boolean | undefined = isNavigationBarLightIcon_buf
        const navigationBarContentColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let navigationBarContentColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (navigationBarContentColor_buf_runtimeType))
        {
            navigationBarContentColor_buf = (valueDeserializer.readString() as string)
        }
        const navigationBarContentColor_result : string | undefined = navigationBarContentColor_buf
        const enableStatusBarAnimation_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let enableStatusBarAnimation_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (enableStatusBarAnimation_buf_runtimeType))
        {
            enableStatusBarAnimation_buf = valueDeserializer.readBoolean()
        }
        const enableStatusBarAnimation_result : boolean | undefined = enableStatusBarAnimation_buf
        const enableNavigationBarAnimation_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let enableNavigationBarAnimation_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (enableNavigationBarAnimation_buf_runtimeType))
        {
            enableNavigationBarAnimation_buf = valueDeserializer.readBoolean()
        }
        const enableNavigationBarAnimation_result : boolean | undefined = enableNavigationBarAnimation_buf
        let value : window.SystemBarProperties = ({statusBarColor: statusBarColor_result,isStatusBarLightIcon: isStatusBarLightIcon_result,statusBarContentColor: statusBarContentColor_result,navigationBarColor: navigationBarColor_result,isNavigationBarLightIcon: isNavigationBarLightIcon_result,navigationBarContentColor: navigationBarContentColor_result,enableStatusBarAnimation: enableStatusBarAnimation_result,enableNavigationBarAnimation: enableNavigationBarAnimation_result} as window.SystemBarProperties)
        return value
    }
    readWINDOW_AsyncCallback_AvoidArea_Void(isSync: boolean = false): ((result: window.AvoidArea) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: window.AvoidArea):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeAvoidArea(result);
    (isSync) ? (InteropNativeModule._CallCallbackSync(1303304267, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(1303304267, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_AsyncCallback_WindowProperties_Void(isSync: boolean = false): ((result: window.WindowProperties) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (result: window.WindowProperties):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    _argsSerializer.writeWindowProperties(result);
    (isSync) ? (InteropNativeModule._CallCallbackSync(-534778940, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-534778940, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readTransitionContext(): window.TransitionContext {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return window.TransitionContextInternal.fromPtr(ptr)
    }
    readWINDOW_Callback_Opt_WindowProperties_Opt_Array_String_Void(isSync: boolean = false): ((value?: window.WindowProperties | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: window.WindowProperties | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeWindowProperties(value_value);
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1971018738, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1971018738, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_WindowLimits_Opt_Array_String_Void(isSync: boolean = false): ((value?: window.WindowLimits | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: window.WindowLimits | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeWindowLimits(value_value);
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-745803767, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-745803767, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_Window_Opt_Array_String_Void(isSync: boolean = false): ((value?: window.Window | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: window.Window | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeWindow(value_value);
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(1543863439, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(1543863439, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_ColorSpace_Opt_Array_String_Void(isSync: boolean = false): ((value?: window_ColorSpace | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: window_ColorSpace | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = (value as window_ColorSpace);
        _argsSerializer.writeInt32((value_value.valueOf() as int32));
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(792618938, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(792618938, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_Boolean_Opt_Array_String_Void(isSync: boolean = false): ((value?: boolean | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: boolean | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeBoolean(value_value);
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-814714393, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-814714393, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_AvoidArea_Opt_Array_String_Void(isSync: boolean = false): ((value?: window.AvoidArea | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: window.AvoidArea | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeAvoidArea(value_value);
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(416358497, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(416358497, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void(isSync: boolean = false): ((value?: Array<window.WindowInfo> | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: Array<window.WindowInfo> | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeInt32(value_value.length as int32);
        for (let i = 0; i < value_value.length; i++) {
            const value_value_element : window.WindowInfo = value_value[i];
            _argsSerializer.writeWindowInfo(value_value_element);
        }
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1927278329, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1927278329, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_Array_Window_Opt_Array_String_Void(isSync: boolean = false): ((value?: Array<window.Window> | undefined,error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (value?: Array<window.Window> | undefined, error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let value_type : int32 = RuntimeType.UNDEFINED;
    value_type = runtimeType(value);
    _argsSerializer.writeInt8(value_type as int32);
    if ((RuntimeType.UNDEFINED) != (value_type)) {
        const value_value  = value!;
        _argsSerializer.writeInt32(value_value.length as int32);
        for (let i = 0; i < value_value.length; i++) {
            const value_value_element : window.Window = value_value[i];
            _argsSerializer.writeWindow(value_value_element);
        }
    }
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-1043700727, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-1043700727, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readWINDOW_Callback_Opt_Array_String_Void(isSync: boolean = false): ((error?: Array<string> | undefined) => void) {
        const _resource : CallbackResource = this.readCallbackResource()
        const _call : KPointer = this.readPointer()
        const _callSync : KPointer = this.readPointer()
        return (error?: Array<string> | undefined):void => {
    const _argsSerializer : Serializer = Serializer.hold();
    _argsSerializer.writeInt32(_resource.resourceId);
    _argsSerializer.writePointer(_call);
    _argsSerializer.writePointer(_callSync);
    let error_type : int32 = RuntimeType.UNDEFINED;
    error_type = runtimeType(error);
    _argsSerializer.writeInt8(error_type as int32);
    if ((RuntimeType.UNDEFINED) != (error_type)) {
        const error_value  = error!;
        _argsSerializer.writeInt32(error_value.length as int32);
        for (let i = 0; i < error_value.length; i++) {
            const error_value_element : string = error_value[i];
            _argsSerializer.writeString(error_value_element);
        }
    }
    (isSync) ? (InteropNativeModule._CallCallbackSync(-543655128, _argsSerializer.asArray(), _argsSerializer.length())) : (InteropNativeModule._CallCallback(-543655128, _argsSerializer.asArray(), _argsSerializer.length()));
    _argsSerializer.release();
    return; }
    }
    readExtensionWindowConfig(): window.ExtensionWindowConfig {
        let valueDeserializer : Deserializer = this
        const windowName_result : string = (valueDeserializer.readString() as string)
        const windowAttribute_result : window_ExtensionWindowAttribute = (valueDeserializer.readInt32() as window_ExtensionWindowAttribute)
        const windowRect_result : window.Rect = valueDeserializer.readRect()
        const subWindowOptions_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let subWindowOptions_buf : window.SubWindowOptions | undefined
        if ((RuntimeType.UNDEFINED) != (subWindowOptions_buf_runtimeType))
        {
            subWindowOptions_buf = valueDeserializer.readSubWindowOptions()
        }
        const subWindowOptions_result : window.SubWindowOptions | undefined = subWindowOptions_buf
        const systemWindowOptions_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let systemWindowOptions_buf : window.SystemWindowOptions | undefined
        if ((RuntimeType.UNDEFINED) != (systemWindowOptions_buf_runtimeType))
        {
            systemWindowOptions_buf = valueDeserializer.readSystemWindowOptions()
        }
        const systemWindowOptions_result : window.SystemWindowOptions | undefined = systemWindowOptions_buf
        let value : window.ExtensionWindowConfig = ({windowName: windowName_result,windowAttribute: windowAttribute_result,windowRect: windowRect_result,subWindowOptions: subWindowOptions_result,systemWindowOptions: systemWindowOptions_result} as window.ExtensionWindowConfig)
        return value
    }
    readWindowStage(): window.WindowStage {
        let valueDeserializer : Deserializer = this
        let ptr : KPointer = valueDeserializer.readPointer()
        return window.WindowStageInternal.fromPtr(ptr)
    }
    readAvoidAreaOptions(): window.AvoidAreaOptions {
        let valueDeserializer : Deserializer = this
        const type_result : window_AvoidAreaType = (valueDeserializer.readInt32() as window_AvoidAreaType)
        const area_result : window.AvoidArea = valueDeserializer.readAvoidArea()
        let value : window.AvoidAreaOptions = ({type: type_result,area: area_result} as window.AvoidAreaOptions)
        return value
    }
    readRectChangeOptions(): window.RectChangeOptions {
        let valueDeserializer : Deserializer = this
        const rect_result : window.Rect = valueDeserializer.readRect()
        const reason_result : window_RectChangeReason = (valueDeserializer.readInt32() as window_RectChangeReason)
        let value : window.RectChangeOptions = ({rect: rect_result,reason: reason_result} as window.RectChangeOptions)
        return value
    }
    readWindowInfo(): window.WindowInfo {
        let valueDeserializer : Deserializer = this
        const rect_result : window.Rect = valueDeserializer.readRect()
        const bundleName_result : string = (valueDeserializer.readString() as string)
        const abilityName_result : string = (valueDeserializer.readString() as string)
        const windowId_result : number = (valueDeserializer.readNumber() as number)
        const windowStatusType_result : window_WindowStatusType = (valueDeserializer.readInt32() as window_WindowStatusType)
        let value : window.WindowInfo = ({rect: rect_result,bundleName: bundleName_result,abilityName: abilityName_result,windowId: windowId_result,windowStatusType: windowStatusType_result} as window.WindowInfo)
        return value
    }
    readSize(): window.Size {
        let valueDeserializer : Deserializer = this
        const width_result : number = (valueDeserializer.readNumber() as number)
        const height_result : number = (valueDeserializer.readNumber() as number)
        let value : window.Size = ({width: width_result,height: height_result} as window.Size)
        return value
    }
    readSystemBarTintState(): window.SystemBarTintState {
        let valueDeserializer : Deserializer = this
        const displayId_result : number = (valueDeserializer.readNumber() as number)
        const regionTint_buf_length : int32 = valueDeserializer.readInt32()
        let regionTint_buf : Array<window.SystemBarRegionTint> = new Array<window.SystemBarRegionTint>()
        for (let regionTint_buf_i = 0; regionTint_buf_i < regionTint_buf_length; regionTint_buf_i++) {
            regionTint_buf[regionTint_buf_i] = valueDeserializer.readSystemBarRegionTint()
        }
        const regionTint_result : Array<window.SystemBarRegionTint> = regionTint_buf
        let value : window.SystemBarTintState = ({displayId: displayId_result,regionTint: regionTint_result} as window.SystemBarTintState)
        return value
    }
    readSystemBarRegionTint(): window.SystemBarRegionTint {
        let valueDeserializer : Deserializer = this
        const type_result : window_WindowType = (valueDeserializer.readInt32() as window_WindowType)
        const isEnable_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let isEnable_buf : boolean | undefined
        if ((RuntimeType.UNDEFINED) != (isEnable_buf_runtimeType))
        {
            isEnable_buf = valueDeserializer.readBoolean()
        }
        const isEnable_result : boolean | undefined = isEnable_buf
        const region_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let region_buf : window.Rect | undefined
        if ((RuntimeType.UNDEFINED) != (region_buf_runtimeType))
        {
            region_buf = valueDeserializer.readRect()
        }
        const region_result : window.Rect | undefined = region_buf
        const backgroundColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let backgroundColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (backgroundColor_buf_runtimeType))
        {
            backgroundColor_buf = (valueDeserializer.readString() as string)
        }
        const backgroundColor_result : string | undefined = backgroundColor_buf
        const contentColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let contentColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (contentColor_buf_runtimeType))
        {
            contentColor_buf = (valueDeserializer.readString() as string)
        }
        const contentColor_result : string | undefined = contentColor_buf
        let value : window.SystemBarRegionTint = ({type: type_result,isEnable: isEnable_result,region: region_result,backgroundColor: backgroundColor_result,contentColor: contentColor_result} as window.SystemBarRegionTint)
        return value
    }
    readSystemBarStyle(): window.SystemBarStyle {
        let valueDeserializer : Deserializer = this
        const statusBarContentColor_buf_runtimeType  = (valueDeserializer.readInt8() as int32)
        let statusBarContentColor_buf : string | undefined
        if ((RuntimeType.UNDEFINED) != (statusBarContentColor_buf_runtimeType))
        {
            statusBarContentColor_buf = (valueDeserializer.readString() as string)
        }
        const statusBarContentColor_result : string | undefined = statusBarContentColor_buf
        let value : window.SystemBarStyle = ({statusBarContentColor: statusBarContentColor_result} as window.SystemBarStyle)
        return value
    }
}
