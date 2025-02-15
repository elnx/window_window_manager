import { KBoolean, KStringPtr, NativeBuffer } from "@koalaui/interop"
import { MaterializedBase } from "./../MaterializedBase"
import { Callback, ErrorCallback, AsyncCallback, BusinessError } from "./../OH@ohos.windowInterfaces"
import { BaseContext } from "./../OHBaseContextMaterialized"
import { window_WindowType, window_AvoidAreaType, window_WindowMode, window_WindowLayoutMode, window_WindowStatusType, window, window_ColorSpace, window_RectChangeReason, window_Orientation, window_BlurStyle, window_WindowEventType, window_MaximizePresentation, window_ModalityType, window_WindowStageEventType, window_ExtensionWindowAttribute } from "./../window"
export class TypeChecker {
    static typeInstanceOf<T>(value: Object, prop: string): boolean {
        return value instanceof T
    }
    static typeCast<T>(value: Object): T {
        return value as T
    }
    static isAsyncCallback(value: object|string|number|undefined|null): boolean {
        return value instanceof AsyncCallback
    }
    static isBaseContext(value: object|string|number|undefined|null, arg0: boolean): boolean {
        return value instanceof BaseContext
    }
    static isBusinessError(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof BusinessError
    }
    static isCallback(value: object|string|number|undefined|null): boolean {
        return value instanceof Callback<void, void>
    }
    static isErrorCallback(value: object|string|number|undefined|null): boolean {
        return value instanceof ErrorCallback
    }
    static iswindow_AvoidAreaType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_AvoidAreaType
    }
    static iswindow_BlurStyle(value: object|string|number|undefined|null): boolean {
        return value instanceof window_BlurStyle
    }
    static iswindow_ColorSpace(value: object|string|number|undefined|null): boolean {
        return value instanceof window_ColorSpace
    }
    static iswindow_ExtensionWindowAttribute(value: object|string|number|undefined|null): boolean {
        return value instanceof window_ExtensionWindowAttribute
    }
    static iswindow_MaximizePresentation(value: object|string|number|undefined|null): boolean {
        return value instanceof window_MaximizePresentation
    }
    static iswindow_ModalityType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_ModalityType
    }
    static iswindow_Orientation(value: object|string|number|undefined|null): boolean {
        return value instanceof window_Orientation
    }
    static iswindow_RectChangeReason(value: object|string|number|undefined|null): boolean {
        return value instanceof window_RectChangeReason
    }
    static iswindow_WindowEventType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowEventType
    }
    static iswindow_WindowLayoutMode(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowLayoutMode
    }
    static iswindow_WindowMode(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowMode
    }
    static iswindow_WindowStageEventType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowStageEventType
    }
    static iswindow_WindowStatusType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowStatusType
    }
    static iswindow_WindowType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowType
    }
    static iswindowAvoidArea(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.AvoidArea
    }
    static iswindowAvoidAreaOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof window.AvoidAreaOptions
    }
    static iswindowConfiguration(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean, arg5: boolean, arg6: boolean): boolean {
        return value instanceof window.Configuration
    }
    static iswindowExtensionWindowConfig(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.ExtensionWindowConfig
    }
    static iswindowRect(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean): boolean {
        return value instanceof window.Rect
    }
    static iswindowRectChangeOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof window.RectChangeOptions
    }
    static iswindowRotateOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.RotateOptions
    }
    static iswindowScaleOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean): boolean {
        return value instanceof window.ScaleOptions
    }
    static iswindowSize(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof window.Size
    }
    static iswindowSubWindowOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.SubWindowOptions
    }
    static iswindowSystemBarProperties(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean, arg5: boolean, arg6: boolean, arg7: boolean): boolean {
        return value instanceof window.SystemBarProperties
    }
    static iswindowSystemBarRegionTint(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.SystemBarRegionTint
    }
    static iswindowSystemBarStyle(value: object|string|number|undefined|null, arg0: boolean): boolean {
        return value instanceof window.SystemBarStyle
    }
    static iswindowSystemBarTintState(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof window.SystemBarTintState
    }
    static iswindowSystemWindowOptions(value: object|string|number|undefined|null, arg0: boolean): boolean {
        return value instanceof window.SystemWindowOptions
    }
    static iswindowTitleButtonRect(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean): boolean {
        return value instanceof window.TitleButtonRect
    }
    static iswindowTransitionContext(value: object|string|number|undefined|null, arg0: boolean): boolean {
        return value instanceof window.TransitionContext
    }
    static iswindowTransitionController(value: object|string|number|undefined|null): boolean {
        return value instanceof window.TransitionController
    }
    static iswindowTranslateOptions(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean): boolean {
        return value instanceof window.TranslateOptions
    }
    static iswindowWindow(value: object|string|number|undefined|null): boolean {
        return value instanceof window.Window
    }
    static iswindowWindowInfo(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.WindowInfo
    }
    static iswindowWindowLimits(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean): boolean {
        return value instanceof window.WindowLimits
    }
    static iswindowWindowProperties(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean, arg5: boolean, arg6: boolean, arg7: boolean, arg8: boolean, arg9: boolean, arg10: boolean, arg11: boolean, arg12: boolean, arg13: boolean, arg14: boolean): boolean {
        return value instanceof window.WindowProperties
    }
    static iswindowWindowStage(value: object|string|number|undefined|null): boolean {
        return value instanceof window.WindowStage
    }
    static isArray_SystemBarRegionTint(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<window.SystemBarRegionTint>
    }
    static isArray_String(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<string>
    }
    static isArray_Rect(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<window.Rect>
    }
    static isArray_Array_Number(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<Array<number>>
    }
    static isArray_Number(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<number>
    }
    static isArray_Window(value: object|string|number|undefined|null): boolean {
        return value instanceof Array<window.Window>
    }
}