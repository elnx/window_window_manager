import { KBoolean, KStringPtr, NativeBuffer } from "@koalaui/interop"
import { MaterializedBase } from "./../MaterializedBase"
import { Callback } from "./../OH@ohos.windowInterfaces"
import { window_AvoidAreaType, window, window_WindowEventType } from "./../window"
export class TypeChecker {
    static typeInstanceOf<T>(value: Object, prop: string): boolean {
        return value instanceof T
    }
    static typeCast<T>(value: Object): T {
        return value as T
    }
    static isCallback(value: object|string|number|undefined|null): boolean {
        return value instanceof Callback<void, void>
    }
    static iswindow_AvoidAreaType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_AvoidAreaType
    }
    static iswindow_WindowEventType(value: object|string|number|undefined|null): boolean {
        return value instanceof window_WindowEventType
    }
    static iswindowAvoidArea(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean, arg4: boolean): boolean {
        return value instanceof window.AvoidArea
    }
    static iswindowRect(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean): boolean {
        return value instanceof window.Rect
    }
    static iswindowSize(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof window.Size
    }
    static iswindowWindow(value: object|string|number|undefined|null): boolean {
        return value instanceof window.Window
    }
}