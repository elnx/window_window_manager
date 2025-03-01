import { KBoolean, KStringPtr, NativeBuffer, MaterializedBase } from "@koalaui/interop"
import { BusinessError, Callback, AsyncCallback } from "./../OH@ohos.embeddableWindowStageInterfaces"
import { EmbeddableWindowStage } from "./../embeddableWindowStage"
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
    static isBusinessError(value: object|string|number|undefined|null, arg0: boolean, arg1: boolean): boolean {
        return value instanceof BusinessError
    }
    static isCallback(value: object|string|number|undefined|null): boolean {
        return value instanceof Callback<void, void>
    }
    static isEmbeddableWindowStage(value: object|string|number|undefined|null): boolean {
        return value instanceof EmbeddableWindowStage
    }
}