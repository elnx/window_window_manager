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
import { window_WindowType, window, window_ModalityType, window_WindowMode, window_AvoidAreaType, window_Orientation, window_WindowEventType, window_WindowStatusType, window_ColorSpace, window_BlurStyle, window_MaximizePresentation, window_WindowLayoutMode, window_ExtensionWindowAttribute, window_WindowStageEventType, window_RectChangeReason } from "./../window"
import { BaseContext, BaseContextInternal } from "./../OHBaseContextMaterialized"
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
    writeBaseContext(value: BaseContext): void {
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
    writeWindowLimits(value: window.WindowLimits): void {
        let valueSerializer : Serializer = this
        const value_maxWidth  = value.maxWidth
        let value_maxWidth_type : int32 = RuntimeType.UNDEFINED
        value_maxWidth_type = runtimeType(value_maxWidth)
        valueSerializer.writeInt8(value_maxWidth_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_maxWidth_type)) {
            const value_maxWidth_value  = value_maxWidth!
            valueSerializer.writeNumber(value_maxWidth_value)
        }
        const value_maxHeight  = value.maxHeight
        let value_maxHeight_type : int32 = RuntimeType.UNDEFINED
        value_maxHeight_type = runtimeType(value_maxHeight)
        valueSerializer.writeInt8(value_maxHeight_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_maxHeight_type)) {
            const value_maxHeight_value  = value_maxHeight!
            valueSerializer.writeNumber(value_maxHeight_value)
        }
        const value_minWidth  = value.minWidth
        let value_minWidth_type : int32 = RuntimeType.UNDEFINED
        value_minWidth_type = runtimeType(value_minWidth)
        valueSerializer.writeInt8(value_minWidth_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_minWidth_type)) {
            const value_minWidth_value  = value_minWidth!
            valueSerializer.writeNumber(value_minWidth_value)
        }
        const value_minHeight  = value.minHeight
        let value_minHeight_type : int32 = RuntimeType.UNDEFINED
        value_minHeight_type = runtimeType(value_minHeight)
        valueSerializer.writeInt8(value_minHeight_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_minHeight_type)) {
            const value_minHeight_value  = value_minHeight!
            valueSerializer.writeNumber(value_minHeight_value)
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
    writeConfiguration(value: window.Configuration): void {
        let valueSerializer : Serializer = this
        const value_name  = value.name
        valueSerializer.writeString(value_name)
        const value_windowType  = value.windowType
        valueSerializer.writeInt32((value_windowType.valueOf() as int32))
        const value_ctx  = value.ctx
        let value_ctx_type : int32 = RuntimeType.UNDEFINED
        value_ctx_type = runtimeType(value_ctx)
        valueSerializer.writeInt8(value_ctx_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_ctx_type)) {
            const value_ctx_value  = value_ctx!
            valueSerializer.writeBaseContext(value_ctx_value)
        }
        const value_displayId  = value.displayId
        let value_displayId_type : int32 = RuntimeType.UNDEFINED
        value_displayId_type = runtimeType(value_displayId)
        valueSerializer.writeInt8(value_displayId_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_displayId_type)) {
            const value_displayId_value  = value_displayId!
            valueSerializer.writeNumber(value_displayId_value)
        }
        const value_parentId  = value.parentId
        let value_parentId_type : int32 = RuntimeType.UNDEFINED
        value_parentId_type = runtimeType(value_parentId)
        valueSerializer.writeInt8(value_parentId_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_parentId_type)) {
            const value_parentId_value  = value_parentId!
            valueSerializer.writeNumber(value_parentId_value)
        }
        const value_decorEnabled  = value.decorEnabled
        let value_decorEnabled_type : int32 = RuntimeType.UNDEFINED
        value_decorEnabled_type = runtimeType(value_decorEnabled)
        valueSerializer.writeInt8(value_decorEnabled_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_decorEnabled_type)) {
            const value_decorEnabled_value  = value_decorEnabled!
            valueSerializer.writeBoolean(value_decorEnabled_value)
        }
        const value_title  = value.title
        let value_title_type : int32 = RuntimeType.UNDEFINED
        value_title_type = runtimeType(value_title)
        valueSerializer.writeInt8(value_title_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_title_type)) {
            const value_title_value  = value_title!
            valueSerializer.writeString(value_title_value)
        }
    }
    writeSystemWindowOptions(value: window.SystemWindowOptions): void {
        let valueSerializer : Serializer = this
        const value_windowType  = value.windowType
        valueSerializer.writeInt32((value_windowType.valueOf() as int32))
    }
    writeSubWindowOptions(value: window.SubWindowOptions): void {
        let valueSerializer : Serializer = this
        const value_title  = value.title
        valueSerializer.writeString(value_title)
        const value_decorEnabled  = value.decorEnabled
        valueSerializer.writeBoolean(value_decorEnabled)
        const value_isModal  = value.isModal
        let value_isModal_type : int32 = RuntimeType.UNDEFINED
        value_isModal_type = runtimeType(value_isModal)
        valueSerializer.writeInt8(value_isModal_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_isModal_type)) {
            const value_isModal_value  = value_isModal!
            valueSerializer.writeBoolean(value_isModal_value)
        }
        const value_isTopmost  = value.isTopmost
        let value_isTopmost_type : int32 = RuntimeType.UNDEFINED
        value_isTopmost_type = runtimeType(value_isTopmost)
        valueSerializer.writeInt8(value_isTopmost_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_isTopmost_type)) {
            const value_isTopmost_value  = value_isTopmost!
            valueSerializer.writeBoolean(value_isTopmost_value)
        }
        const value_modalityType  = value.modalityType
        let value_modalityType_type : int32 = RuntimeType.UNDEFINED
        value_modalityType_type = runtimeType(value_modalityType)
        valueSerializer.writeInt8(value_modalityType_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_modalityType_type)) {
            const value_modalityType_value  = (value_modalityType as window_ModalityType)
            valueSerializer.writeInt32((value_modalityType_value.valueOf() as int32))
        }
    }
    writeTitleButtonRect(value: window.TitleButtonRect): void {
        let valueSerializer : Serializer = this
        const value_right  = value.right
        valueSerializer.writeNumber(value_right)
        const value_top  = value.top
        valueSerializer.writeNumber(value_top)
        const value_width  = value.width
        valueSerializer.writeNumber(value_width)
        const value_height  = value.height
        valueSerializer.writeNumber(value_height)
    }
    writeTransitionController(value: window.TransitionController): void {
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
    writeTranslateOptions(value: window.TranslateOptions): void {
        let valueSerializer : Serializer = this
        const value_x  = value.x
        let value_x_type : int32 = RuntimeType.UNDEFINED
        value_x_type = runtimeType(value_x)
        valueSerializer.writeInt8(value_x_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_x_type)) {
            const value_x_value  = value_x!
            valueSerializer.writeNumber(value_x_value)
        }
        const value_y  = value.y
        let value_y_type : int32 = RuntimeType.UNDEFINED
        value_y_type = runtimeType(value_y)
        valueSerializer.writeInt8(value_y_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_y_type)) {
            const value_y_value  = value_y!
            valueSerializer.writeNumber(value_y_value)
        }
        const value_z  = value.z
        let value_z_type : int32 = RuntimeType.UNDEFINED
        value_z_type = runtimeType(value_z)
        valueSerializer.writeInt8(value_z_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_z_type)) {
            const value_z_value  = value_z!
            valueSerializer.writeNumber(value_z_value)
        }
    }
    writeRotateOptions(value: window.RotateOptions): void {
        let valueSerializer : Serializer = this
        const value_x  = value.x
        let value_x_type : int32 = RuntimeType.UNDEFINED
        value_x_type = runtimeType(value_x)
        valueSerializer.writeInt8(value_x_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_x_type)) {
            const value_x_value  = value_x!
            valueSerializer.writeNumber(value_x_value)
        }
        const value_y  = value.y
        let value_y_type : int32 = RuntimeType.UNDEFINED
        value_y_type = runtimeType(value_y)
        valueSerializer.writeInt8(value_y_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_y_type)) {
            const value_y_value  = value_y!
            valueSerializer.writeNumber(value_y_value)
        }
        const value_z  = value.z
        let value_z_type : int32 = RuntimeType.UNDEFINED
        value_z_type = runtimeType(value_z)
        valueSerializer.writeInt8(value_z_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_z_type)) {
            const value_z_value  = value_z!
            valueSerializer.writeNumber(value_z_value)
        }
        const value_pivotX  = value.pivotX
        let value_pivotX_type : int32 = RuntimeType.UNDEFINED
        value_pivotX_type = runtimeType(value_pivotX)
        valueSerializer.writeInt8(value_pivotX_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_pivotX_type)) {
            const value_pivotX_value  = value_pivotX!
            valueSerializer.writeNumber(value_pivotX_value)
        }
        const value_pivotY  = value.pivotY
        let value_pivotY_type : int32 = RuntimeType.UNDEFINED
        value_pivotY_type = runtimeType(value_pivotY)
        valueSerializer.writeInt8(value_pivotY_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_pivotY_type)) {
            const value_pivotY_value  = value_pivotY!
            valueSerializer.writeNumber(value_pivotY_value)
        }
    }
    writeScaleOptions(value: window.ScaleOptions): void {
        let valueSerializer : Serializer = this
        const value_x  = value.x
        let value_x_type : int32 = RuntimeType.UNDEFINED
        value_x_type = runtimeType(value_x)
        valueSerializer.writeInt8(value_x_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_x_type)) {
            const value_x_value  = value_x!
            valueSerializer.writeNumber(value_x_value)
        }
        const value_y  = value.y
        let value_y_type : int32 = RuntimeType.UNDEFINED
        value_y_type = runtimeType(value_y)
        valueSerializer.writeInt8(value_y_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_y_type)) {
            const value_y_value  = value_y!
            valueSerializer.writeNumber(value_y_value)
        }
        const value_pivotX  = value.pivotX
        let value_pivotX_type : int32 = RuntimeType.UNDEFINED
        value_pivotX_type = runtimeType(value_pivotX)
        valueSerializer.writeInt8(value_pivotX_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_pivotX_type)) {
            const value_pivotX_value  = value_pivotX!
            valueSerializer.writeNumber(value_pivotX_value)
        }
        const value_pivotY  = value.pivotY
        let value_pivotY_type : int32 = RuntimeType.UNDEFINED
        value_pivotY_type = runtimeType(value_pivotY)
        valueSerializer.writeInt8(value_pivotY_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_pivotY_type)) {
            const value_pivotY_value  = value_pivotY!
            valueSerializer.writeNumber(value_pivotY_value)
        }
    }
    writeSystemBarProperties(value: window.SystemBarProperties): void {
        let valueSerializer : Serializer = this
        const value_statusBarColor  = value.statusBarColor
        let value_statusBarColor_type : int32 = RuntimeType.UNDEFINED
        value_statusBarColor_type = runtimeType(value_statusBarColor)
        valueSerializer.writeInt8(value_statusBarColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_statusBarColor_type)) {
            const value_statusBarColor_value  = value_statusBarColor!
            valueSerializer.writeString(value_statusBarColor_value)
        }
        const value_isStatusBarLightIcon  = value.isStatusBarLightIcon
        let value_isStatusBarLightIcon_type : int32 = RuntimeType.UNDEFINED
        value_isStatusBarLightIcon_type = runtimeType(value_isStatusBarLightIcon)
        valueSerializer.writeInt8(value_isStatusBarLightIcon_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_isStatusBarLightIcon_type)) {
            const value_isStatusBarLightIcon_value  = value_isStatusBarLightIcon!
            valueSerializer.writeBoolean(value_isStatusBarLightIcon_value)
        }
        const value_statusBarContentColor  = value.statusBarContentColor
        let value_statusBarContentColor_type : int32 = RuntimeType.UNDEFINED
        value_statusBarContentColor_type = runtimeType(value_statusBarContentColor)
        valueSerializer.writeInt8(value_statusBarContentColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_statusBarContentColor_type)) {
            const value_statusBarContentColor_value  = value_statusBarContentColor!
            valueSerializer.writeString(value_statusBarContentColor_value)
        }
        const value_navigationBarColor  = value.navigationBarColor
        let value_navigationBarColor_type : int32 = RuntimeType.UNDEFINED
        value_navigationBarColor_type = runtimeType(value_navigationBarColor)
        valueSerializer.writeInt8(value_navigationBarColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_navigationBarColor_type)) {
            const value_navigationBarColor_value  = value_navigationBarColor!
            valueSerializer.writeString(value_navigationBarColor_value)
        }
        const value_isNavigationBarLightIcon  = value.isNavigationBarLightIcon
        let value_isNavigationBarLightIcon_type : int32 = RuntimeType.UNDEFINED
        value_isNavigationBarLightIcon_type = runtimeType(value_isNavigationBarLightIcon)
        valueSerializer.writeInt8(value_isNavigationBarLightIcon_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_isNavigationBarLightIcon_type)) {
            const value_isNavigationBarLightIcon_value  = value_isNavigationBarLightIcon!
            valueSerializer.writeBoolean(value_isNavigationBarLightIcon_value)
        }
        const value_navigationBarContentColor  = value.navigationBarContentColor
        let value_navigationBarContentColor_type : int32 = RuntimeType.UNDEFINED
        value_navigationBarContentColor_type = runtimeType(value_navigationBarContentColor)
        valueSerializer.writeInt8(value_navigationBarContentColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_navigationBarContentColor_type)) {
            const value_navigationBarContentColor_value  = value_navigationBarContentColor!
            valueSerializer.writeString(value_navigationBarContentColor_value)
        }
        const value_enableStatusBarAnimation  = value.enableStatusBarAnimation
        let value_enableStatusBarAnimation_type : int32 = RuntimeType.UNDEFINED
        value_enableStatusBarAnimation_type = runtimeType(value_enableStatusBarAnimation)
        valueSerializer.writeInt8(value_enableStatusBarAnimation_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_enableStatusBarAnimation_type)) {
            const value_enableStatusBarAnimation_value  = value_enableStatusBarAnimation!
            valueSerializer.writeBoolean(value_enableStatusBarAnimation_value)
        }
        const value_enableNavigationBarAnimation  = value.enableNavigationBarAnimation
        let value_enableNavigationBarAnimation_type : int32 = RuntimeType.UNDEFINED
        value_enableNavigationBarAnimation_type = runtimeType(value_enableNavigationBarAnimation)
        valueSerializer.writeInt8(value_enableNavigationBarAnimation_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_enableNavigationBarAnimation_type)) {
            const value_enableNavigationBarAnimation_value  = value_enableNavigationBarAnimation!
            valueSerializer.writeBoolean(value_enableNavigationBarAnimation_value)
        }
    }
    writeTransitionContext(value: window.TransitionContext): void {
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
    writeExtensionWindowConfig(value: window.ExtensionWindowConfig): void {
        let valueSerializer : Serializer = this
        const value_windowName  = value.windowName
        valueSerializer.writeString(value_windowName)
        const value_windowAttribute  = value.windowAttribute
        valueSerializer.writeInt32((value_windowAttribute.valueOf() as int32))
        const value_windowRect  = value.windowRect
        valueSerializer.writeRect(value_windowRect)
        const value_subWindowOptions  = value.subWindowOptions
        let value_subWindowOptions_type : int32 = RuntimeType.UNDEFINED
        value_subWindowOptions_type = runtimeType(value_subWindowOptions)
        valueSerializer.writeInt8(value_subWindowOptions_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_subWindowOptions_type)) {
            const value_subWindowOptions_value  = value_subWindowOptions!
            valueSerializer.writeSubWindowOptions(value_subWindowOptions_value)
        }
        const value_systemWindowOptions  = value.systemWindowOptions
        let value_systemWindowOptions_type : int32 = RuntimeType.UNDEFINED
        value_systemWindowOptions_type = runtimeType(value_systemWindowOptions)
        valueSerializer.writeInt8(value_systemWindowOptions_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_systemWindowOptions_type)) {
            const value_systemWindowOptions_value  = value_systemWindowOptions!
            valueSerializer.writeSystemWindowOptions(value_systemWindowOptions_value)
        }
    }
    writeWindowStage(value: window.WindowStage): void {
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
    writeAvoidAreaOptions(value: window.AvoidAreaOptions): void {
        let valueSerializer : Serializer = this
        const value_type  = value.type
        valueSerializer.writeInt32((value_type.valueOf() as int32))
        const value_area  = value.area
        valueSerializer.writeAvoidArea(value_area)
    }
    writeRectChangeOptions(value: window.RectChangeOptions): void {
        let valueSerializer : Serializer = this
        const value_rect  = value.rect
        valueSerializer.writeRect(value_rect)
        const value_reason  = value.reason
        valueSerializer.writeInt32((value_reason.valueOf() as int32))
    }
    writeWindowInfo(value: window.WindowInfo): void {
        let valueSerializer : Serializer = this
        const value_rect  = value.rect
        valueSerializer.writeRect(value_rect)
        const value_bundleName  = value.bundleName
        valueSerializer.writeString(value_bundleName)
        const value_abilityName  = value.abilityName
        valueSerializer.writeString(value_abilityName)
        const value_windowId  = value.windowId
        valueSerializer.writeNumber(value_windowId)
        const value_windowStatusType  = value.windowStatusType
        valueSerializer.writeInt32((value_windowStatusType.valueOf() as int32))
    }
    writeSize(value: window.Size): void {
        let valueSerializer : Serializer = this
        const value_width  = value.width
        valueSerializer.writeNumber(value_width)
        const value_height  = value.height
        valueSerializer.writeNumber(value_height)
    }
    writeSystemBarTintState(value: window.SystemBarTintState): void {
        let valueSerializer : Serializer = this
        const value_displayId  = value.displayId
        valueSerializer.writeNumber(value_displayId)
        const value_regionTint  = value.regionTint
        valueSerializer.writeInt32(value_regionTint.length as int32)
        for (let i = 0; i < value_regionTint.length; i++) {
            const value_regionTint_element : window.SystemBarRegionTint = value_regionTint[i]
            valueSerializer.writeSystemBarRegionTint(value_regionTint_element)
        }
    }
    writeSystemBarRegionTint(value: window.SystemBarRegionTint): void {
        let valueSerializer : Serializer = this
        const value_type  = value.type
        valueSerializer.writeInt32((value_type.valueOf() as int32))
        const value_isEnable  = value.isEnable
        let value_isEnable_type : int32 = RuntimeType.UNDEFINED
        value_isEnable_type = runtimeType(value_isEnable)
        valueSerializer.writeInt8(value_isEnable_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_isEnable_type)) {
            const value_isEnable_value  = value_isEnable!
            valueSerializer.writeBoolean(value_isEnable_value)
        }
        const value_region  = value.region
        let value_region_type : int32 = RuntimeType.UNDEFINED
        value_region_type = runtimeType(value_region)
        valueSerializer.writeInt8(value_region_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_region_type)) {
            const value_region_value  = value_region!
            valueSerializer.writeRect(value_region_value)
        }
        const value_backgroundColor  = value.backgroundColor
        let value_backgroundColor_type : int32 = RuntimeType.UNDEFINED
        value_backgroundColor_type = runtimeType(value_backgroundColor)
        valueSerializer.writeInt8(value_backgroundColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_backgroundColor_type)) {
            const value_backgroundColor_value  = value_backgroundColor!
            valueSerializer.writeString(value_backgroundColor_value)
        }
        const value_contentColor  = value.contentColor
        let value_contentColor_type : int32 = RuntimeType.UNDEFINED
        value_contentColor_type = runtimeType(value_contentColor)
        valueSerializer.writeInt8(value_contentColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_contentColor_type)) {
            const value_contentColor_value  = value_contentColor!
            valueSerializer.writeString(value_contentColor_value)
        }
    }
    writeSystemBarStyle(value: window.SystemBarStyle): void {
        let valueSerializer : Serializer = this
        const value_statusBarContentColor  = value.statusBarContentColor
        let value_statusBarContentColor_type : int32 = RuntimeType.UNDEFINED
        value_statusBarContentColor_type = runtimeType(value_statusBarContentColor)
        valueSerializer.writeInt8(value_statusBarContentColor_type as int32)
        if ((RuntimeType.UNDEFINED) != (value_statusBarContentColor_type)) {
            const value_statusBarContentColor_value  = value_statusBarContentColor!
            valueSerializer.writeString(value_statusBarContentColor_value)
        }
    }
}