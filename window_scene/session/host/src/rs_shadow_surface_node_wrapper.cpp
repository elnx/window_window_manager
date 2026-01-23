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
RSShadowSurfaceNodeWrapper::RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode)
    : surfaceNode_(surfaceNode)
{
    // Shadow node dependends on RS client multi-instance solution
    inRSClientMultiInstance_ = RSAdapterUtil::IsClientMultiInstanceEnabled();
    if (inRSClientMultiInstance_ && surfaceNode_) {
        shadowSurfaceNode_ = surfaceNode_->CreateShadowSurfaceNode();
    }
}

std::shared_ptr<RSUIContext> RSShadowSurfaceNodeWrapper::GetRSUIContext() const
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED(nullptr);
    RETURN_IF_NULL(shadowSurfaceNode_, nullptr);
    return shadowSurfaceNode_->GetRSUIContext();
}

std::shared_ptr<RSSurfaceNode> RSShadowSurfaceNodeWrapper::GetTargetSurfaceNode() const
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED(surfaceNode_);
    return shadowSurfaceNode_;
}

void RSShadowSurfaceNodeWrapper::SetColorSpace(GraphicColorGamut colorSpace)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetColorSpace(colorSpace);
}

void RSShadowSurfaceNodeWrapper::SetSecurityLayer(bool isSecurityLayer)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetSecurityLayer(isSecurityLayer);
}

void RSShadowSurfaceNodeWrapper::SetSkipDraw(bool skip)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetSkipDraw(skip);
}

bool RSShadowSurfaceNodeWrapper::GetSkipDraw() const
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node, false);
    return node->GetSkipDraw();
}

void RSShadowSurfaceNodeWrapper::SetSkipLayer(bool isSkipLayer)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetSkipLayer(isSkipLayer);
}

void RSShadowSurfaceNodeWrapper::SetForceUIFirst(bool forceUIFirst)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetForceUIFirst(forceUIFirst);
}

void RSShadowSurfaceNodeWrapper::SetWatermarkEnabled(const std::string& name, bool isEnabled)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetWatermarkEnabled(name, isEnabled);
}

void RSShadowSurfaceNodeWrapper::SetGlobalPositionEnabled(bool isEnabled)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetGlobalPositionEnabled(isEnabled);
}

void RSShadowSurfaceNodeWrapper::SetBounds(float posX, float posY, float width, float height)
{
    if (inRSClientMultiInstance_) {
        InitBoundsModifier();
        RETURN_IF_NULL(boundsModifier_);
        boundsModifier_->SetBounds({ posX, posY, width, height });
    } else {
        RETURN_IF_NULL(surfaceNode_);
        surfaceNode_->SetBounds(posX, posY, width, height);
    }
}

void RSShadowSurfaceNodeWrapper::SetFrame(float posX, float posY, float width, float height)
{
    if (inRSClientMultiInstance_) {
        InitFrameModifier();
        RETURN_IF_NULL(frameModifier_);
        frameModifier_->SetFrame({ posX, posY, width, height });
    } else {
        RETURN_IF_NULL(surfaceNode_);
        surfaceNode_->SetFrame(posX, posY, width, height);
    }
}

void RSShadowSurfaceNodeWrapper::SetPositionZ(float positionZ)
{
    if (inRSClientMultiInstance_) {
        InitTransformModifier<ModifierNG::RSPropertyType::POSITION_Z, float>();
        RETURN_IF_NULL(transformModifier_);
        transformModifier_->SetPositionZ(positionZ);
    } else {
        RETURN_IF_NULL(surfaceNode_);
        surfaceNode_->SetPositionZ(positionZ);
    }
}

void RSShadowSurfaceNodeWrapper::SetIsCrossNode(bool isCrossNode)
{
    auto node = GetTargetSurfaceNode();
    RETURN_IF_NULL(node);
    node->SetIsCrossNode(isCrossNode);
}

void RSShadowSurfaceNodeWrapper::SyncAllProperty(bool needCommit)
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED();
    AutoRSTransaction trans(shadowSurfaceNode_, needCommit);
    SyncGlobalPositionEnabled();
    SyncBounds();
    SyncFrame();
    SyncPositionZ();
    TLOGI(WmsLogTag::DEFAULT, "needCommit: %{public}d", needCommit);
}

void RSShadowSurfaceNodeWrapper::SyncGlobalPositionEnabled(bool needCommit)
{
    SyncProperty(
        needCommit,
        [&] { return surfaceNode_->GetGlobalPositionEnabled(); },
        [&](bool val) {
            RETURN_IF_NULL(shadowSurfaceNode_);
            shadowSurfaceNode_->SetGlobalPositionEnabled(val);
        });
}

void RSShadowSurfaceNodeWrapper::SyncBounds(bool needCommit)
{
    SyncProperty(
        needCommit,
        [&] { return surfaceNode_->GetStagingProperties().GetBounds(); },
        [&](const Vector4f& val) {
            InitBoundsModifier();
            RETURN_IF_NULL(boundsModifier_);
            boundsModifier_->SetBounds(val);
        });
}

void RSShadowSurfaceNodeWrapper::SyncFrame(bool needCommit)
{
    SyncProperty(
        needCommit,
        [&] { return surfaceNode_->GetStagingProperties().GetFrame(); },
        [&](const Vector4f& val) {
            InitFrameModifier();
            RETURN_IF_NULL(frameModifier_);
            frameModifier_->SetFrame(val);
        });
}

void RSShadowSurfaceNodeWrapper::SyncPositionZ(bool needCommit)
{
    SyncProperty(
        needCommit,
        [&] { return surfaceNode_->GetStagingProperties().GetPositionZ(); },
        [&](float val) {
            InitTransformModifier<ModifierNG::RSPropertyType::POSITION_Z, float>();
            RETURN_IF_NULL(transformModifier_);
            transformModifier_->SetPositionZ(val);
        });
}

bool RSShadowSurfaceNodeWrapper::CheckAndSyncAllProperty(bool needCommit)
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED(false);
    if (!needSyncProperty_) {
        return false;
    }
    needSyncProperty_ = false;
    SyncAllProperty(needCommit);
    return true;
}

template <typename Getter, typename Setter>
void RSShadowSurfaceNodeWrapper::SyncProperty(bool needCommit, Getter getter, Setter setter)
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED();
    RETURN_IF_NULL(surfaceNode_);

    auto value = getter();
    AutoRSTransaction trans(shadowSurfaceNode_, needCommit);
    setter(value);
}

template <ModifierNG::RSModifierType modifierType, typename ModifierImplType>
void RSShadowSurfaceNodeWrapper::InitModifier(std::shared_ptr<ModifierImplType>& modifierImpl)
{
    RETURN_IF_RS_CLIENT_MULTI_INSTANCE_DISABLED();
    if (modifierImpl) {
        return;
    }

    RETURN_IF_NULL(surfaceNode_);
    RETURN_IF_NULL(shadowSurfaceNode_);

    auto modifier = surfaceNode_->GetModifierByType(modifierType);
    RETURN_IF_NULL(modifier);

    modifierImpl = std::make_shared<ModifierImplType>();
    modifierImpl->SetModifierId(modifier->GetId());

    AutoRSTransaction trans(shadowSurfaceNode_);
    shadowSurfaceNode_->AddModifier(modifierImpl);
}

template <ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
void RSShadowSurfaceNodeWrapper::AttachProperty(const std::shared_ptr<ModifierNG::RSModifier>& modifierImpl)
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

void RSShadowSurfaceNodeWrapper::InitBoundsModifier()
{
    InitModifier<ModifierNG::RSModifierType::BOUNDS>(boundsModifier_);
    AttachProperty<ModifierNG::RSPropertyType::BOUNDS, Vector4f>(boundsModifier_);
}

void RSShadowSurfaceNodeWrapper::InitFrameModifier()
{
    InitModifier<ModifierNG::RSModifierType::FRAME>(frameModifier_);
    AttachProperty<ModifierNG::RSPropertyType::FRAME, Vector4f>(frameModifier_);
}

template <ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
void RSShadowSurfaceNodeWrapper::InitTransformModifier()
{
    InitModifier<ModifierNG::RSModifierType::TRANSFORM>(transformModifier_);
    AttachProperty<propertyType, PropertyValueType>(transformModifier_);
}
} // namespace Rosen
} // namespace OHOS
