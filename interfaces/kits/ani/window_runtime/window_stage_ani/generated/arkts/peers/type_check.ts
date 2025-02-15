import { KBoolean, KStringPtr, NativeBuffer } from "@koalaui/interop"
import { MaterializedBase } from "./../MaterializedBase"
import { window } from "./../window"
export class TypeChecker {
    static typeInstanceOf<T>(value: Object, prop: string): boolean {
        return value instanceof T
    }
    static typeCast<T>(value: Object): T {
        return value as T
    }
    static iswindowWindow(value: object|string|number|undefined|null): boolean {
        return value instanceof window.Window
    }
}