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

#ifndef OHOS_ROSEN_RS_SHADOW_SURFACE_NODE_WRAPPER_H
#define OHOS_ROSEN_RS_SHADOW_SURFACE_NODE_WRAPPER_H

#include "modifier/rs_property.h"
#include "modifier_ng/geometry/rs_bounds_modifier.h"
#include "modifier_ng/geometry/rs_frame_modifier.h"
#include "modifier_ng/geometry/rs_transform_modifier.h"
#include "ui/rs_surface_node.h"

namespace OHOS {
namespace Rosen {
template <typename T>
class RSAnimatablePropertyImpl : public RSAnimatableProperty<T> {
public:
    void SetPropertyId(PropertyId id) { this->id_ = id; }
    void SetStagingValue(const T& value) { RSProperty<T>::stagingValue_ = value; }
};

class RSBoundsModifierImpl : public ModifierNG::RSBoundsModifier {
public:
    void SetModifierId(ModifierId id) { id_ = id; }
    void SetProperty(std::shared_ptr<RSAnimatablePropertyImpl<Vector4f>> property) { boundsProperty_ = property; }
    void SetBoundsPropertyValue(const Vector4f& value)
    {
        if (boundsProperty_) {
            boundsProperty_->SetStagingValue(value);
        }
    }

private:
    std::shared_ptr<RSAnimatablePropertyImpl<Vector4f>> boundsProperty_;
};

class RSFrameModifierImpl : public ModifierNG::RSFrameModifier {
public:
    void SetModifierId(ModifierId id) { id_ = id; }
    void SetProperty(std::shared_ptr<RSAnimatablePropertyImpl<Vector4f>> property) { frameProperty_ = property; }
    void SetFramePropertyValue(const Vector4f& value)
    {
        if (frameProperty_) {
            frameProperty_->SetStagingValue(value);
        }
    }

private:
    std::shared_ptr<RSAnimatablePropertyImpl<Vector4f>> frameProperty_;
};

class RSPositionZModifierImpl : public ModifierNG::RSTransformModifier {
public:
    void SetModifierId(ModifierId id) { id_ = id; }
    void SetProperty(std::shared_ptr<RSAnimatablePropertyImpl<float>> property) { positionZProperty_ = property; }
    void SetPositionZPropertyValue(float value)
    {
        if (positionZProperty_) {
            positionZProperty_->SetStagingValue(value);
        }
    }

private:
    std::shared_ptr<RSAnimatablePropertyImpl<float>> positionZProperty_;
};

class RSShadowSurfaceNodeWrapper {
public:
    explicit RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode);
    RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode,
                               std::shared_ptr<RSSurfaceNode> shadowSurfaceNode) :
                               surfaceNode_(surfaceNode), shadowSurfaceNode_(shadowSurfaceNode) {}
    std::shared_ptr<RSSurfaceNode> GetShadowSurfaceNode() const { return shadowSurfaceNode_; }
    std::shared_ptr<RSUIContext> GetRSUIContext() const;
    void SetColorSpace(GraphicColorGamut colorSpace);
    void SetSecurityLayer(bool isSecurityLayer);
    void SetSkipDraw(bool skip);
    bool GetSkipDraw() const;
    void SetSkipLayer(bool isSkipLayer);
    void SetForceUIFirst(bool forceUIFirst);
    void SetWatermarkEnabled(const std::string& name, bool isEnabled);
    void SetGlobalPositionEnabled(bool isEnabled);
    void SetBounds(float posX, float posY, float width, float height);
    void SetFrame(float posX, float posY, float width, float height);
    void SetPositionZ(float positionZ);
    void SetIsCrossNode(bool isCrossNode);
    void SyncGlobalPositionEnabled(bool needCommit = false);
    void SyncBounds(bool needCommit = false);
    void SyncFrame(bool needCommit = false);
    void SyncPositionZ(bool needCommit = false);

    void SetNeedSyncGlobalPositionEnabled(bool needSync) { needSyncGlobalPositionEnabled_ = needSync; }
    void SetNeedSyncBounds(bool needSync) { needSyncBounds_ = needSync; }
    void SetNeedSyncFrame(bool needSync) { needSyncFrame_ = needSync; }
    void SetNeedSyncPositionZ(bool needSync) { needSyncPositionZ_ = needSync; }

private:
    std::shared_ptr<RSSurfaceNode> GetTargetSurfaceNode() const;

    template <typename Getter, typename Setter>
    void SyncProperty(bool needCommit, Getter getter, Setter setter);

    template <ModifierNG::RSModifierType modifierType, typename ModifierImplType>
    void InitModifier(std::shared_ptr<ModifierImplType>& modifierImpl);

    template <typename ModifierImplType, ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
    void AttachProperty(const std::shared_ptr<ModifierImplType>& modifierImpl);

    void InitBoundsModifier();
    void InitFrameModifier();
    void InitPositionZModifier();

    bool inRSClientMultiInstance_ = false;
    bool needSyncGlobalPositionEnabled_ = true;
    bool needSyncBounds_ = true;
    bool needSyncFrame_ = true;
    bool needSyncPositionZ_ = true;

    std::shared_ptr<RSSurfaceNode> surfaceNode_;
    std::shared_ptr<RSSurfaceNode> shadowSurfaceNode_;

    std::shared_ptr<RSBoundsModifierImpl> boundsModifier_;
    std::shared_ptr<RSFrameModifierImpl> frameModifier_;
    std::shared_ptr<RSPositionZModifierImpl> positionZModifier_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_RS_SHADOW_SURFACE_NODE_WRAPPER_H
