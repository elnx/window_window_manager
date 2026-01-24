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
    if (surfaceNode_ != nullptr && RSAdapterUtil::IsClientMultiInstanceEnabled()) {
        shadowSurfaceNode_ = surfaceNode_->CreateShadowSurfaceNode();
    }
}

std::shared_ptr<RSUIContext> RSShadowSurfaceNodeWrapper::GetRSUIContext() const
{
    return shadowSurfaceNode_ != nullptr ? shadowSurfaceNode_->GetRSUIContext() : nullptr;
}

void RSShadowSurfaceNodeWrapper::SetBounds(float posX, float posY, float width, float height)
{
    InitBoundsModifierIfNotExists();
    RETURN_IF_NULL(boundsModifier_);
    boundsModifier_->SetBounds({ posX, posY, width, height });
}

void RSShadowSurfaceNodeWrapper::SetFrame(float posX, float posY, float width, float height)
{
    InitFrameModifierIfNotExists();
    RETURN_IF_NULL(frameModifier_);
    frameModifier_->SetFrame({ posX, posY, width, height });
}

void RSShadowSurfaceNodeWrapper::SyncAllProperty(bool needFlush)
{
    AutoRSTransaction trans(shadowSurfaceNode_, needFlush);
    SyncGlobalPositionEnabled();
    SyncBounds();
    SyncFrame();
}

void RSShadowSurfaceNodeWrapper::SyncGlobalPositionEnabled(bool needFlush)
{
    SyncProperty(
        shadowSurfaceNode_,
        needFlush,
        [surfaceNode_]() { return surfaceNode_->GetGlobalPositionEnabled(); },
        [shadowSurfaceNode_](bool val) { shadowSurfaceNode_->SetGlobalPositionEnabled(val); });
}

void RSShadowSurfaceNodeWrapper::SyncBounds(bool needFlush)
{
    SyncProperty(
        boundsModifier_.get(),
        needFlush,
        [surfaceNode_]() { return surfaceNode_->GetStagingProperties().GetBounds(); },
        [boundsModifier_](const Vector4f& val) { boundsModifier_->SetBounds(val); });
}

void RSShadowSurfaceNodeWrapper::SyncFrame(bool needFlush)
{
    SyncProperty(
        frameModifier_.get(),
        needFlush,
        [surfaceNode_]() { return surfaceNode_->GetStagingProperties().GetFrame(); },
        [frameModifier_](const Vector4f& val) { frameModifier_->SetFrame(val); });
}

template <typename T, typename Getter, typename Setter>
void RSShadowSurfaceNodeWrapper::SyncProperty(T* target, bool needFlush, Getter getter, Setter setter)
{
    RETURN_IF_NULL(surfaceNode_);
    RETURN_IF_NULL(target);

    auto value = getter();
    AutoRSTransaction trans(shadowSurfaceNode_, needFlush);
    setter(value);
}

void RSShadowSurfaceNodeWrapper::InitBoundsModifierIfNotExists()
{
    if (boundsModifier_) {
        return;
    }

    RETURN_IF_NULL(surfaceNode_);
    RETURN_IF_NULL(shadowSurfaceNode_);

    auto modifier = surfaceNode_->GetModifierByType(ModifierNG::RSModifierType::BOUNDS);
    auto property = modifier->GetProperty(ModifierNG::RSPropertyType::BOUNDS);
    auto propertyImpl = std::make_shared<RSAnimatablePropertyImpl<Vector4f>>(property->GetId());
    boundsModifier_ = std::make_shared<RSBoundsModifierImpl>(modifier->GetId());
    boundsModifier_->AttachProperty(ModifierNG::RSPropertyType::BOUNDS, propertyImpl);
    {
        AutoRSTransaction trans(shadowSurfaceNode_, true);
        shadowSurfaceNode_->AddModifier(boundsModifier_);
    }
}

void RSShadowSurfaceNodeWrapper::InitFrameModifierIfNotExists()
{
    if (frameModifier_) {
        return;
    }

    RETURN_IF_NULL(surfaceNode_);
    RETURN_IF_NULL(shadowSurfaceNode_);

    auto modifier = surfaceNode_->GetModifierByType(ModifierNG::RSModifierType::FRAME);
    auto property = modifier->GetProperty(ModifierNG::RSPropertyType::FRAME);
    auto propertyImpl = std::make_shared<RSAnimatablePropertyImpl<Vector4f>>(property->GetId());
    frameModifier_ = std::make_shared<RSFrameModifierImpl>(modifier->GetId());
    frameModifier_->AttachProperty(ModifierNG::RSPropertyType::FRAME, propertyImpl);
    {
        AutoRSTransaction trans(shadowSurfaceNode_, true);
        shadowSurfaceNode_->AddModifier(frameModifier_);
    }
}
} // namespace Rosen
} // namespace OHOS