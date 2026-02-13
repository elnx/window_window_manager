/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "rs_shadow_surface_node_wrapper.h"

#include "modifier_ng/rs_modifier_ng.h"
#include "rs_adapter.h"
#include "window_manager_hilog.h"

#define RETURN_IF_NULL(param, ...)                                   \
    do {                                                             \
        if (!(param)) {                                              \
            TLOGE(WmsLogTag::DEFAULT, "%{public}s is null", #param); \
            return __VA_ARGS__;                                      \
        }                                                            \
    } while (0)

namespace OHOS {
namespace Rosen {
RSShadowSurfaceNodeWrapper::RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode,
                                                       std::unique_ptr<RSClientModeProvider> modeProvider) :
                                                       surfaceNode_(surfaceNode), modeProvider_(std::move(modeProvider))
{
    if (IsMultiInstanceMode()) {
        shadowSurfaceNode_ = surfaceNode_ && surfaceNode_->CreateShadowSurfaceNode();
        TLOGD(WmsLogTag::WMS_LAYOUT,
              "RS client multi-instance mode enabled, "
              "create shadow surface node: %{public}s for surface node: %{public}s",
              RSAdapterUtil::RSSurfaceNodeToStr(shadowSurfaceNode_).c_str(),
              RSAdapterUtil::RSSurfaceNodeToStr(surfaceNode_).c_str());
    } else {
        TLOGD(WmsLogTag::WMS_LAYOUT,
              "RS client multi-instance mode disabled, use original surface node: %{public}s",
              RSAdapterUtil::RSSurfaceNodeToStr(surfaceNode_).c_str());
    }
}

RSShadowSurfaceNodeWrapper::RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode,
                                                       std::shared_ptr<RSSurfaceNode> shadowSurfaceNode,
                                                       std::unique_ptr<RSClientModeProvider> modeProvider) :
                                                       surfaceNode_(surfaceNode), modeProvider_(std::move(modeProvider))
{
    if (IsMultiInstanceMode()) {
        shadowSurfaceNode_ = shadowSurfaceNode;
        TLOGD(WmsLogTag::WMS_LAYOUT,
              "RS client multi-instance mode is enabled, "
              "use provided shadow surface node: %{public}s for surface node: %{public}s",
              RSAdapterUtil::RSSurfaceNodeToStr(shadowSurfaceNode_).c_str(),
              RSAdapterUtil::RSSurfaceNodeToStr(surfaceNode_).c_str());
    } else {
        TLOGD(WmsLogTag::WMS_LAYOUT,
              "RS client multi-instance mode is disabled, use original surface node: %{public}s",
              RSAdapterUtil::RSSurfaceNodeToStr(surfaceNode_).c_str());
    }
}

bool RSShadowSurfaceNodeWrapper::IsMultiInstanceMode() const
{
    return modeProvider_ ? modeProvider_->IsMultiInstanceMode() : false;
}

std::shared_ptr<RSUIContext> RSShadowSurfaceNodeWrapper::GetRSUIContext() const
{
    if (!IsMultiInstanceMode()) {
        return nullptr;
    }
    return shadowSurfaceNode_ ? shadowSurfaceNode_->GetRSUIContext() : nullptr;
}

std::shared_ptr<RSSurfaceNode> RSShadowSurfaceNodeWrapper::GetTargetSurfaceNode() const
{
    return IsMultiInstanceMode() ? shadowSurfaceNode_ : surfaceNode_;
}

void RSShadowSurfaceNodeWrapper::SetGlobalPositionEnabled(bool isEnabled)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetGlobalPositionEnabled(isEnabled);
}

void RSShadowSurfaceNodeWrapper::SetBounds(float positionX, float positionY, float width, float height)
{
    if (IsMultiInstanceMode()) {
        InitBoundsModifier();
        RETURN_IF_NULL(boundsModifier_);
        boundsModifier_->SetBounds({ positionX, positionY, width, height });
    } else {
        RETURN_IF_NULL(surfaceNode_);
        surfaceNode_->SetBounds(positionX, positionY, width, height);
    }
}

void RSShadowSurfaceNodeWrapper::SetFrame(float positionX, float positionY, float width, float height)
{
    if (IsMultiInstanceMode()) {
        InitFrameModifier();
        RETURN_IF_NULL(frameModifier_);
        frameModifier_->SetFrame({ positionX, positionY, width, height });
    } else {
        RETURN_IF_NULL(surfaceNode_);
        surfaceNode_->SetFrame(positionX, positionY, width, height);
    }
}

template <typename ModifierImplType, ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
void RSShadowSurfaceNodeWrapper::AttachProperty(const std::shared_ptr<ModifierImplType>& modifierImpl)
{
    RETURN_IF_NULL(modifierImpl);

    if (modifierImpl->GetProperty(propertyType) != nullptr) {
        return;
    }

    auto modifier = surfaceNode_->GetModifierByType(modifierImpl->GetType());
    RETURN_IF_NULL(modifier);

    auto property = modifier->GetProperty(propertyType);
    RETURN_IF_NULL(property);

    auto propertyImpl = std::make_shared<RSAnimatablePropertyImpl<PropertyValueType>>();
    propertyImpl->SetPropertyId(property->GetId());

    AutoRSTransaction trans(shadowSurfaceNode_);
    modifierImpl->AttachProperty(propertyType, propertyImpl);
}

template <ModifierNG::RSModifierType modifierType, typename ModifierImplType>
void RSShadowSurfaceNodeWrapper::InitModifier(std::shared_ptr<ModifierImplType>& modifierImpl)
{
    if (modifierImpl) {
        return;
    }

    RETURN_IF_NULL(surfaceNode_);
    RETURN_IF_NULL(shadowSurfaceNode_);

    auto modifier = surfaceNode_->GetModifierByType(modifierType);
    RETURN_IF_NULL(modifier);
    modifier->SetDeduplicationEnabled(true);

    modifierImpl = std::make_shared<ModifierImplType>();
    modifierImpl->SetDeduplicationEnabled(true);
    modifierImpl->SetModifierId(modifier->GetId());

    AutoRSTransaction trans(shadowSurfaceNode_);
    shadowSurfaceNode_->AddModifier(modifierImpl);
}

void RSShadowSurfaceNodeWrapper::InitBoundsModifier()
{
    InitModifier<ModifierNG::RSModifierType::BOUNDS>(boundsModifier_);
    AttachProperty<RSBoundsModifierImpl, ModifierNG::RSPropertyType::BOUNDS, Vector4f>(boundsModifier_);
}

void RSShadowSurfaceNodeWrapper::InitFrameModifier()
{
    InitModifier<ModifierNG::RSModifierType::FRAME>(frameModifier_);
    AttachProperty<RSFrameModifierImpl, ModifierNG::RSPropertyType::FRAME, Vector4f>(frameModifier_);
}
} // namespace Rosen
} // namespace OHOS
