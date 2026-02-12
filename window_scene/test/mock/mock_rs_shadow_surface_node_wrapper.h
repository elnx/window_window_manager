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

#ifndef OHOS_ROSEN_MOCK_RS_SHADOW_SURFACE_NODE_WRAPPER_H
#define OHOS_ROSEN_MOCK_RS_SHADOW_SURFACE_NODE_WRAPPER_H

#include "rs_shadow_surface_node_wrapper.h"

#include <gmock/gmock.h>

namespace OHOS {
namespace Rosen {
class MockRSClientModeProvider : public RSClientModeProvider {
public:
    MOCK_METHOD(bool, IsMultiInstanceMode, (), (const, override));
};

class MockRSShadowSurfaceNodeWrapper : public RSShadowSurfaceNodeWrapper {
public:
    MockRSShadowSurfaceNodeWrapper(
        const std::shared_ptr<RSSurfaceNode>& surfaceNode,
        std::shared_ptr<RSClientModeProvider> modeProvider = std::make_shared<MockRSClientModeProvider>()) :
        RSShadowSurfaceNodeWrapper(surfaceNode, std::move(modeProvider)) {}
    MockRSShadowSurfaceNodeWrapper(
        const std::shared_ptr<RSSurfaceNode>& surfaceNode,
        const std::shared_ptr<RSSurfaceNode>& shadowSurfaceNode,
        std::shared_ptr<RSClientModeProvider> modeProvider = std::make_shared<MockRSClientModeProvider>()) :
        RSShadowSurfaceNodeWrapper(surfaceNode, shadowSurfaceNode, std::move(modeProvider)) {}
    MOCK_METHOD(void, SetGlobalPositionEnabled, (bool isEnabled), (override));
    MOCK_METHOD(void, SetBounds, (float positionX, float positionY, float width, float height), (override));
    MOCK_METHOD(void, SetFrame, (float positionX, float positionY, float width, float height), (override));
};
} // namespace Rosen
} // namespace OHOS
#endif // OHOS_ROSEN_MOCK_RS_SHADOW_SURFACE_NODE_WRAPPER_H
