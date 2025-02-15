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
import { window, window_ColorSpace, window_WindowEventType, window_WindowStageEventType, window_WindowStatusType } from "./../window"

export function deserializeAndCallAsyncCallback_Array_Window_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: Array<window.Window>) => void))
    const result_buf_length : int32 = thisDeserializer.readInt32()
    let result_buf : Array<window.Window> = new Array<window.Window>()
    for (let result_buf_i = 0; result_buf_i < result_buf_length; result_buf_i++) {
        result_buf[result_buf_i] = (thisDeserializer.readWindow() as window.Window)
    }
    let result : Array<window.Window> = result_buf
    _call(result)
}
export function deserializeAndCallAsyncCallback_AvoidArea_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: window.AvoidArea) => void))
    let result : window.AvoidArea = thisDeserializer.readAvoidArea()
    _call(result)
}
export function deserializeAndCallAsyncCallback_Boolean_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: boolean) => void))
    let result : boolean = thisDeserializer.readBoolean()
    _call(result)
}
export function deserializeAndCallAsyncCallback_ColorSpace_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: window_ColorSpace) => void))
    let result : window_ColorSpace = (thisDeserializer.readInt32() as window_ColorSpace)
    _call(result)
}
export function deserializeAndCallAsyncCallback_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as (() => void))
    _call()
}
export function deserializeAndCallAsyncCallback_Window_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: window.Window) => void))
    let result : window.Window = (thisDeserializer.readWindow() as window.Window)
    _call(result)
}
export function deserializeAndCallAsyncCallback_WindowProperties_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((result: window.WindowProperties) => void))
    let result : window.WindowProperties = thisDeserializer.readWindowProperties()
    _call(result)
}
export function deserializeAndCallCallback_AvoidArea_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.AvoidArea) => void))
    let parameter : window.AvoidArea = thisDeserializer.readAvoidArea()
    _call(parameter)
}
export function deserializeAndCallCallback_AvoidAreaOptions_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.AvoidAreaOptions) => void))
    let parameter : window.AvoidAreaOptions = thisDeserializer.readAvoidAreaOptions()
    _call(parameter)
}
export function deserializeAndCallCallback_Boolean_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: boolean) => void))
    let parameter : boolean = thisDeserializer.readBoolean()
    _call(parameter)
}
export function deserializeAndCallCallback_Number_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: number) => void))
    let parameter : number = (thisDeserializer.readNumber() as number)
    _call(parameter)
}
export function deserializeAndCallCallback_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((error?: Array<string> | undefined) => void))
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(error)
}
export function deserializeAndCallCallback_Opt_Array_Window_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: Array<window.Window> | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : Array<window.Window> | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        const value_buf__length : int32 = thisDeserializer.readInt32()
        let value_buf_ : Array<window.Window> = new Array<window.Window>()
        for (let value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_[value_buf__i] = (thisDeserializer.readWindow() as window.Window)
        }
        value_buf = value_buf_
    }
    let value : Array<window.Window> | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: Array<window.WindowInfo> | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : Array<window.WindowInfo> | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        const value_buf__length : int32 = thisDeserializer.readInt32()
        let value_buf_ : Array<window.WindowInfo> = new Array<window.WindowInfo>()
        for (let value_buf__i = 0; value_buf__i < value_buf__length; value_buf__i++) {
            value_buf_[value_buf__i] = thisDeserializer.readWindowInfo()
        }
        value_buf = value_buf_
    }
    let value : Array<window.WindowInfo> | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_AvoidArea_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: window.AvoidArea | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : window.AvoidArea | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = thisDeserializer.readAvoidArea()
    }
    let value : window.AvoidArea | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_Boolean_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: boolean | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : boolean | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = thisDeserializer.readBoolean()
    }
    let value : boolean | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_ColorSpace_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: window_ColorSpace | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : window_ColorSpace | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = (thisDeserializer.readInt32() as window_ColorSpace)
    }
    let value : window_ColorSpace | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_Window_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: window.Window | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : window.Window | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = (thisDeserializer.readWindow() as window.Window)
    }
    let value : window.Window | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_WindowLimits_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: window.WindowLimits | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : window.WindowLimits | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = thisDeserializer.readWindowLimits()
    }
    let value : window.WindowLimits | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_Opt_WindowProperties_Opt_Array_String_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((value?: window.WindowProperties | undefined,error?: Array<string> | undefined) => void))
    const value_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let value_buf : window.WindowProperties | undefined
    if ((RuntimeType.UNDEFINED) != (value_buf_runtimeType))
    {
        value_buf = thisDeserializer.readWindowProperties()
    }
    let value : window.WindowProperties | undefined = value_buf
    const error_buf_runtimeType  = (thisDeserializer.readInt8() as int32)
    let error_buf : Array<string> | undefined
    if ((RuntimeType.UNDEFINED) != (error_buf_runtimeType))
    {
        const error_buf__length : int32 = thisDeserializer.readInt32()
        let error_buf_ : Array<string> = new Array<string>()
        for (let error_buf__i = 0; error_buf__i < error_buf__length; error_buf__i++) {
            error_buf_[error_buf__i] = (thisDeserializer.readString() as string)
        }
        error_buf = error_buf_
    }
    let error : Array<string> | undefined = error_buf
    _call(value, error)
}
export function deserializeAndCallCallback_RectChangeOptions_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.RectChangeOptions) => void))
    let parameter : window.RectChangeOptions = thisDeserializer.readRectChangeOptions()
    _call(parameter)
}
export function deserializeAndCallCallback_Size_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.Size) => void))
    let parameter : window.Size = thisDeserializer.readSize()
    _call(parameter)
}
export function deserializeAndCallCallback_SystemBarTintState_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.SystemBarTintState) => void))
    let parameter : window.SystemBarTintState = thisDeserializer.readSystemBarTintState()
    _call(parameter)
}
export function deserializeAndCallCallback_TitleButtonRect_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window.TitleButtonRect) => void))
    let parameter : window.TitleButtonRect = thisDeserializer.readTitleButtonRect()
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
export function deserializeAndCallCallback_WindowStageEventType_Void(thisDeserializer: Deserializer): void {
    const _resourceId : int32 = thisDeserializer.readInt32()
    const _call  = (ResourceHolder.instance().get(_resourceId) as ((parameter: window_WindowStageEventType) => void))
    let parameter : window_WindowStageEventType = (thisDeserializer.readInt32() as window_WindowStageEventType)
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
        case 590184419/*CallbackKind.Kind_AsyncCallback_Array_Window_Void*/: return deserializeAndCallAsyncCallback_Array_Window_Void(thisDeserializer);
        case 1303304267/*CallbackKind.Kind_AsyncCallback_AvoidArea_Void*/: return deserializeAndCallAsyncCallback_AvoidArea_Void(thisDeserializer);
        case 46391693/*CallbackKind.Kind_AsyncCallback_Boolean_Void*/: return deserializeAndCallAsyncCallback_Boolean_Void(thisDeserializer);
        case 1106658608/*CallbackKind.Kind_AsyncCallback_ColorSpace_Void*/: return deserializeAndCallAsyncCallback_ColorSpace_Void(thisDeserializer);
        case 1075219926/*CallbackKind.Kind_AsyncCallback_Void*/: return deserializeAndCallAsyncCallback_Void(thisDeserializer);
        case -356489563/*CallbackKind.Kind_AsyncCallback_Window_Void*/: return deserializeAndCallAsyncCallback_Window_Void(thisDeserializer);
        case -534778940/*CallbackKind.Kind_AsyncCallback_WindowProperties_Void*/: return deserializeAndCallAsyncCallback_WindowProperties_Void(thisDeserializer);
        case 734644141/*CallbackKind.Kind_Callback_AvoidArea_Void*/: return deserializeAndCallCallback_AvoidArea_Void(thisDeserializer);
        case -2028566691/*CallbackKind.Kind_Callback_AvoidAreaOptions_Void*/: return deserializeAndCallCallback_AvoidAreaOptions_Void(thisDeserializer);
        case 313269291/*CallbackKind.Kind_Callback_Boolean_Void*/: return deserializeAndCallCallback_Boolean_Void(thisDeserializer);
        case 36519084/*CallbackKind.Kind_Callback_Number_Void*/: return deserializeAndCallCallback_Number_Void(thisDeserializer);
        case -543655128/*CallbackKind.Kind_Callback_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_String_Void(thisDeserializer);
        case -1043700727/*CallbackKind.Kind_Callback_Opt_Array_Window_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_Window_Opt_Array_String_Void(thisDeserializer);
        case -1927278329/*CallbackKind.Kind_Callback_Opt_Array_WindowInfo_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Array_WindowInfo_Opt_Array_String_Void(thisDeserializer);
        case 416358497/*CallbackKind.Kind_Callback_Opt_AvoidArea_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_AvoidArea_Opt_Array_String_Void(thisDeserializer);
        case -814714393/*CallbackKind.Kind_Callback_Opt_Boolean_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Boolean_Opt_Array_String_Void(thisDeserializer);
        case 792618938/*CallbackKind.Kind_Callback_Opt_ColorSpace_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_ColorSpace_Opt_Array_String_Void(thisDeserializer);
        case 1543863439/*CallbackKind.Kind_Callback_Opt_Window_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_Window_Opt_Array_String_Void(thisDeserializer);
        case -745803767/*CallbackKind.Kind_Callback_Opt_WindowLimits_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_WindowLimits_Opt_Array_String_Void(thisDeserializer);
        case -1971018738/*CallbackKind.Kind_Callback_Opt_WindowProperties_Opt_Array_String_Void*/: return deserializeAndCallCallback_Opt_WindowProperties_Opt_Array_String_Void(thisDeserializer);
        case -1125852455/*CallbackKind.Kind_Callback_RectChangeOptions_Void*/: return deserializeAndCallCallback_RectChangeOptions_Void(thisDeserializer);
        case -646869686/*CallbackKind.Kind_Callback_Size_Void*/: return deserializeAndCallCallback_Size_Void(thisDeserializer);
        case -964700885/*CallbackKind.Kind_Callback_SystemBarTintState_Void*/: return deserializeAndCallCallback_SystemBarTintState_Void(thisDeserializer);
        case -1880926119/*CallbackKind.Kind_Callback_TitleButtonRect_Void*/: return deserializeAndCallCallback_TitleButtonRect_Void(thisDeserializer);
        case -1867723152/*CallbackKind.Kind_Callback_Void*/: return deserializeAndCallCallback_Void(thisDeserializer);
        case -87838217/*CallbackKind.Kind_Callback_WindowEventType_Void*/: return deserializeAndCallCallback_WindowEventType_Void(thisDeserializer);
        case 1893167827/*CallbackKind.Kind_Callback_WindowStageEventType_Void*/: return deserializeAndCallCallback_WindowStageEventType_Void(thisDeserializer);
        case -1741561873/*CallbackKind.Kind_Callback_WindowStatusType_Void*/: return deserializeAndCallCallback_WindowStatusType_Void(thisDeserializer);
    }
    console.log("Unknown callback kind")
}