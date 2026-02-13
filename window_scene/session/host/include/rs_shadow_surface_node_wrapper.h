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
#include "ui/rs_surface_node.h"

namespace OHOS {
namespace Rosen {
/**
 * @brief Animatable property implementation with configurable property id.
 *
 * @tparam T Property value type.
 */
template <typename T>
class RSAnimatablePropertyImpl : public RSAnimatableProperty<T> {
public:
    /**
     * @brief Set property id.
     * @param id Property identifier.
     */
    void SetPropertyId(PropertyId id) { this->id_ = id; }
};

/**
 * @brief Bounds modifier implementation with configurable modifier id.
 */
class RSBoundsModifierImpl : public ModifierNG::RSBoundsModifier {
public:
    /**
     * @brief Set modifier id.
     * @param id Modifier identifier.
     */
    void SetModifierId(ModifierId id) { id_ = id; }
};

/**
 * @brief Frame modifier implementation with configurable modifier id.
 */
class RSFrameModifierImpl : public ModifierNG::RSFrameModifier {
public:
    /**
     * @brief Set modifier id.
     * @param id Modifier identifier.
     */
    void SetModifierId(ModifierId id) { id_ = id; }
};

/**
 * @brief Wrapper class for surface node and its shadow surface node.
 *
 * Provides unified interfaces for setting bounds and frame, etc. and internally
 * handles RS client multi-instance mode by operating on a shadow surface node.
 */
class RSShadowSurfaceNodeWrapper {
public:
    /**
     * @brief Construct wrapper with a surface node.
     * @param surfaceNode Target surface node.
     */
    explicit RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode);

    /**
     * @brief Construct wrapper with surface node and shadow surface node.
     * @param surfaceNode Target surface node.
     * @param shadowSurfaceNode Shadow surface node.
     */
    RSShadowSurfaceNodeWrapper(std::shared_ptr<RSSurfaceNode> surfaceNode,
                               std::shared_ptr<RSSurfaceNode> shadowSurfaceNode) :
                               surfaceNode_(surfaceNode), shadowSurfaceNode_(shadowSurfaceNode) {}

    /**
     * @brief Get shadow surface node.
     * @return Shadow surface node.
     */
    std::shared_ptr<RSSurfaceNode> GetShadowSurfaceNode() const { return shadowSurfaceNode_; }

    /**
     * @brief Get RSUIContext from shadow surface node.
     * @return RSUIContext pointer, or nullptr if unavailable.
     */
    std::shared_ptr<RSUIContext> GetRSUIContext() const;

    /**
     * @brief Enable or disable global position.
     * @param isEnabled Whether global position is enabled.
     */
    void SetGlobalPositionEnabled(bool isEnabled);

    /**
     * @brief Set bounds of the surface node.
     * @param posX X position.
     * @param posY Y position.
     * @param width Width.
     * @param height Height.
     */
    void SetBounds(float posX, float posY, float width, float height);

    /**
     * @brief Set frame of the surface node.
     * @param posX X position.
     * @param posY Y position.
     * @param width Width.
     * @param height Height.
     */
    void SetFrame(float posX, float posY, float width, float height);

private:
    /**
     * @brief Get target surface node according to multi-instance mode.
     * @return Shadow surface node if enabled; otherwise original surface node.
     */
    std::shared_ptr<RSSurfaceNode> GetTargetSurfaceNode() const;

    /**
     * @brief Attach animatable property from original modifier to shadow modifier.
     *
     * @tparam ModifierImplType Modifier implementation type.
     * @tparam propertyType Property type.
     * @tparam PropertyValueType Property value type.
     * @param modifierImpl Shadow modifier implementation.
     */
    template <typename ModifierImplType, ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
    void AttachProperty(const std::shared_ptr<ModifierImplType>& modifierImpl);

    /**
     * @brief Initialize shadow modifier based on original surface node modifier.
     *
     * @tparam modifierType Modifier type.
     * @tparam ModifierImplType Modifier implementation type.
     * @param modifierImpl Shadow modifier implementation.
     */
    template <ModifierNG::RSModifierType modifierType, typename ModifierImplType>
    void InitModifier(std::shared_ptr<ModifierImplType>& modifierImpl);

    /**
     * @brief Initialize bounds modifier.
     */
    void InitBoundsModifier();

    /**
     * @brief Initialize frame modifier.
     */
    void InitFrameModifier();

    // Whether RS client multi-instance is enabled.
    bool inRSClientMultiInstance_ = false;

    // Original surface node.
    std::shared_ptr<RSSurfaceNode> surfaceNode_;

    // Shadow surface node for RS client multi-instance mode.
    std::shared_ptr<RSSurfaceNode> shadowSurfaceNode_;

    // Property modifiers for shadow surface node.
    std::shared_ptr<RSBoundsModifierImpl> boundsModifier_;
    std::shared_ptr<RSFrameModifierImpl> frameModifier_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_RS_SHADOW_SURFACE_NODE_WRAPPER_H
