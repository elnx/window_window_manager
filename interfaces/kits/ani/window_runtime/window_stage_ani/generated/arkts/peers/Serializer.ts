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

import { SerializerBase, Tags, RuntimeType, runtimeType, isResource, isInstanceOf, nullptr, KPointer } from "@koalaui/interop"
import { int32, float32, int64 } from "@koalaui/common"
import { unsafeCast } from "./../shared/generated-utils"
import { MaterializedBase } from "./../MaterializedBase"
import { TypeChecker } from "#components"
import { KUint8ArrayPtr, NativeBuffer, InteropNativeModule } from "@koalaui/interop"
import { window_WindowType, window, window_WindowStatusType, window_WindowEventType, window_AvoidAreaType } from "./../window"
export class Serializer extends SerializerBase {
    private static pool?: Array<Serializer> | undefined = undefined
    private static poolTop: int32 = -1
    static hold(): Serializer {
        if (!(Serializer.pool != undefined))
        {
            Serializer.pool = new Array<Serializer>(8)
            const pool : Array<Serializer> = (Serializer.pool)!
            for (let idx = 0; idx < 8; idx++) {
                pool[idx] = new Serializer()
            }
        }
        const pool : Array<Serializer> = (Serializer.pool)!
        if (Serializer.poolTop >= pool.length - 1)
        {
            throw new Error("Serializer pool is full. Check if you had released serializers before")
        }
        Serializer.poolTop = Serializer.poolTop + 1
        let serializer  = pool[Serializer.poolTop]
        return serializer
    }
    public release(): void {
        if (Serializer.poolTop == -1)
        {
            throw new Error("Serializer pool is empty. Check if you had hold serializers before")
        }
        const pool : Array<Serializer> = (Serializer.pool)!
        if ((this) == (pool[Serializer.poolTop]))
        {
            Serializer.poolTop = Serializer.poolTop - 1
            super.release()
            return
        }
        throw new Error("Only last serializer should be released")
    }
     constructor() {
        super()
    }
    writeRect(value: window.Rect): void {
        let valueSerializer : Serializer = this
        const value_left  = value.left
        valueSerializer.writeNumber(value_left)
        const value_top  = value.top
        valueSerializer.writeNumber(value_top)
        const value_width  = value.width
        valueSerializer.writeNumber(value_width)
        const value_height  = value.height
        valueSerializer.writeNumber(value_height)
    }
    writeWindowProperties(value: window.WindowProperties): void {
        let valueSerializer : Serializer = this
        const value_windowRect  = value.windowRect
        valueSerializer.writeRect(value_windowRect)
        const value_drawableRect  = value.drawableRect
        valueSerializer.writeRect(value_drawableRect)
        const value_type  = value.type
        valueSerializer.writeInt32((value_type.valueOf() as int32))
        const value_isFullScreen  = value.isFullScreen
        valueSerializer.writeBoolean(value_isFullScreen)
        const value_isLayoutFullScreen  = value.isLayoutFullScreen
        valueSerializer.writeBoolean(value_isLayoutFullScreen)
        const value_focusable  = value.focusable
        valueSerializer.writeBoolean(value_focusable)
        const value_touchable  = value.touchable
        valueSerializer.writeBoolean(value_touchable)
        const value_brightness  = value.brightness
        valueSerializer.writeNumber(value_brightness)
        const value_dimBehindValue  = value.dimBehindValue
        valueSerializer.writeNumber(value_dimBehindValue)
        const value_isKeepScreenOn  = value.isKeepScreenOn
        valueSerializer.writeBoolean(value_isKeepScreenOn)
        const value_isPrivacyMode  = value.isPrivacyMode
        valueSerializer.writeBoolean(value_isPrivacyMode)
        const value_isRoundCorner  = value.isRoundCorner
        valueSerializer.writeBoolean(value_isRoundCorner)
        const value_isTransparent  = value.isTransparent
        valueSerializer.writeBoolean(value_isTransparent)
        const value_id  = value.id
        valueSerializer.writeNumber(value_id)
        const value_displayId  = value.displayId
        let value_displayId_type : int32 = RuntimeType.UNDEFINED
        value_displayId_type = runtimeType(value_displayId)
        valueSerializer.writeInt8(value_displayId_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_displayId_type)) {
            const value_displayId_value  = value_displayId!
            valueSerializer.writeNumber(value_displayId_value)
        }
    }
    writeAvoidArea(value: window.AvoidArea): void {
        let valueSerializer : Serializer = this
        const value_visible  = value.visible
        valueSerializer.writeBoolean(value_visible)
        const value_leftRect  = value.leftRect
        valueSerializer.writeRect(value_leftRect)
        const value_topRect  = value.topRect
        valueSerializer.writeRect(value_topRect)
        const value_rightRect  = value.rightRect
        valueSerializer.writeRect(value_rightRect)
        const value_bottomRect  = value.bottomRect
        valueSerializer.writeRect(value_bottomRect)
    }
    writeWindow(value: window.Window): void {
        let valueSerializer : Serializer = this
        if (TypeChecker.typeInstanceOf<MaterializedBase>(value, "peer"))
        {
            const base : MaterializedBase = TypeChecker.typeCast<MaterializedBase>(value)
            const peer  = base.getPeer()
            let ptr : KPointer = nullptr
            if (peer != undefined)
                ptr = peer.ptr
            valueSerializer.writePointer(ptr)
            return
        }
        else
        {
            throw new Error("Value is not a MaterializedBase instance!")
        }
    }
    writeSize(value: window.Size): void {
        let valueSerializer : Serializer = this
        const value_width  = value.width
        valueSerializer.writeNumber(value_width)
        const value_height  = value.height
        valueSerializer.writeNumber(value_height)
    }
}