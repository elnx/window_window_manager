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

#include "rs_adapter.h"

namespace OHOS {
namespace Rosen {
/**
 * @brief Animatable property implementation with configurable property id.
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
 * @brief Provider for RS client mode, which can be mocked in unit tests.
 */
class RSClientModeProvider {
public:
    virtual ~RSClientModeProvider() = default;

    /**
     * @brief Check whether the RS client is running in multi-instance mode.
     *
     * Returns true if the current RS client operates in multi-instance mode;
     * otherwise, returns false (single-instance mode).
     *
     * @return true if multi-instance mode is enabled, false otherwise.
     */
    virtual bool IsMultiInstanceMode() const { return RSAdapterUtil::IsClientMultiInstanceEnabled(); }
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
     * @param surfaceNode Original surface node.
     */
    explicit RSShadowSurfaceNodeWrapper(
        std::shared_ptr<RSSurfaceNode> surfaceNode,
        std::unique_ptr<RSClientModeProvider> modeProvider = std::make_unique<RSClientModeProvider>());

    /**
     * @brief Construct wrapper with surface node and shadow surface node.
     * @param surfaceNode       Original surface node.
     * @param shadowSurfaceNode Shadow surface node.
     */
    RSShadowSurfaceNodeWrapper(
        std::shared_ptr<RSSurfaceNode> surfaceNode,
        std::shared_ptr<RSSurfaceNode> shadowSurfaceNode,
        std::unique_ptr<RSClientModeProvider> modeProvider = std::make_unique<RSClientModeProvider>()) :
        surfaceNode_(surfaceNode), shadowSurfaceNode_(shadowSurfaceNode), modeProvider_(std::move(modeProvider)) {}

    virtual ~RSShadowSurfaceNodeWrapper() = default;

    /**
     * @brief Check whether the RS client is running in multi-instance mode.
     *
     * Returns true if the current RS client operates in multi-instance mode;
     * otherwise, returns false (single-instance mode).
     *
     * @return true if multi-instance mode is enabled, false otherwise.
     */
    bool IsMultiInstanceMode() const;

    /**
     * @brief Get RSUIContext from shadow surface node.
     * @return RSUIContext pointer, or nullptr if unavailable.
     */
    std::shared_ptr<RSUIContext> GetRSUIContext() const;

    /**
     * @brief Enable or disable global position.
     * @param isEnabled Whether global position is enabled.
     */
    virtual void SetGlobalPositionEnabled(bool isEnabled);

    /**
     * @brief Sets the bounds of the node.
     * @param positionX The X coordinate of the new bounds.
     * @param positionY The Y coordinate of the new bounds.
     * @param width     The width of the new bounds.
     * @param height    The height of the new bounds.
     */
    virtual void SetBounds(float positionX, float positionY, float width, float height);

    /**
     * @brief Sets the frame of the node.
     * @param positionX The X coordinate of the frame.
     * @param positionY The Y coordinate of the frame.
     * @param width     The width of the frame.
     * @param height    The height of the frame.
     */
    virtual void SetFrame(float positionX, float positionY, float width, float height);

private:
    /**
     * @brief Get target surface node according to multi-instance mode.
     * @return Shadow surface node if enabled; otherwise original surface node.
     */
    std::shared_ptr<RSSurfaceNode> GetTargetSurfaceNode() const;

    /**
     * @brief Attach animatable property from original modifier to shadow modifier.
     * @tparam ModifierImplType  Modifier implementation type.
     * @tparam propertyType      Property type.
     * @tparam PropertyValueType Property value type.
     * @param  modifierImpl      Shadow modifier implementation.
     */
    template <typename ModifierImplType, ModifierNG::RSPropertyType propertyType, typename PropertyValueType>
    void AttachProperty(const std::shared_ptr<ModifierImplType>& modifierImpl);

    /**
     * @brief Initialize shadow modifier based on original surface node modifier.
     * @tparam modifierType     Modifier type.
     * @tparam ModifierImplType Modifier implementation type.
     * @param  modifierImpl     Shadow modifier implementation.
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

    // Provider for RS client mode, which can be mocked in unit tests.
    std::unique_ptr<RSClientModeProvider> modeProvider_;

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
