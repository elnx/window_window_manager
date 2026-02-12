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

#include <gtest/gtest.h>

#include "mock/mock_rs_shadow_surface_node_wrapper.h"
#include "mock/mock_rs_surface_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSShadowSurfaceNodeWrapperTest : public Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

    void SetUp() override
    {
        // Initialize mock surface node with default config
        mockSurfaceNode_ = std::make_shared<MockRSSurfaceNode>(config_, false);
        auto boundsModifier = std::make_shared<ModifierNG::RSBoundsModifier>();
        mockSurfaceNode_->AddModifier(boundsModifier);
        auto frameModifier = std::make_shared<ModifierNG::RSFrameModifier>();
        mockSurfaceNode_->AddModifier(frameModifier);

        mockModeProvider_ = std::make_shared<MockRSClientModeProvider>();
    }

    void TearDown() override {}

private:
    RSSurfaceNodeConfig config_;
    std::shared_ptr<MockRSSurfaceNode> mockSurfaceNode_;
    std::shared_ptr<MockRSClientModeProvider> mockModeProvider_;
};

void RSShadowSurfaceNodeWrapperTest::SetUpTestCase() {}
void RSShadowSurfaceNodeWrapperTest::TearDownTestCase() {}

/**
 * @tc.name: TestCtorInSingleInstance
 * @tc.desc: Verify constructor behavior when multi-instance mode is disabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestCtorInSingleInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(false));

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    EXPECT_EQ(wrapper.shadowSurfaceNode_, nullptr);
    EXPECT_FALSE(wrapper.IsMultiInstanceMode());
}

/**
 * @tc.name: TestCtorInMultiInstance
 * @tc.desc: Verify constructor creates shadow node when multi-instance enabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestCtorInMultiInstance, TestSize.Level1)
{

    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(true));

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    EXPECT_NE(wrapper.shadowSurfaceNode_, nullptr);
    EXPECT_TRUE(wrapper.IsMultiInstanceMode());
}

/**
 * @tc.name: RSShadowSurfaceNodeWrapperCtorWithShadowNode
 * @tc.desc: Verify constructor uses provided shadow node in multi-instance mode
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestCtorWithShadowNode, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(true));

    auto shadowNode = std::make_shared<MockRSSurfaceNode>(config_, false);
    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, shadowNode, mockModeProvider_);

    EXPECT_EQ(wrapper.shadowSurfaceNode_, shadowNode);
    EXPECT_TRUE(wrapper.IsMultiInstanceMode());
}

/**
 * @tc.name: TestGetRSUIContextInSingleInstance
 * @tc.desc: Verify GetRSUIContext returns nullptr when multi-instance mode is disabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestGetRSUIContextInSingleInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(false));

    auto shadowNode = std::make_shared<MockRSSurfaceNode>(config_, false);
    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, shadowNode, mockModeProvider_);

    EXPECT_EQ(wrapper.GetRSUIContext(), nullptr);
}

/**
 * @tc.name: TestGetRSUIContextInMultiInstance
 * @tc.desc: Verify GetRSUIContext returns context from shadow surface node when multi-instance mode is enabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestGetRSUIContextInMultiInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(true));

    auto shadowNode = std::make_shared<MockRSSurfaceNode>(config_, false);
    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, shadowNode, mockModeProvider_);

    EXPECT_EQ(wrapper.GetRSUIContext(), shadowNode->GetRSUIContext());

    wrapper.shadowSurfaceNode_ = nullptr;
    EXPECT_EQ(wrapper.GetRSUIContext(), nullptr);
}

/**
 * @tc.name: TestSetBoundsInSingleInstance
 * @tc.desc: Verify SetBounds forwards call to original surface node when multi-instance mode is disabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestSetBoundsInSingleInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockSurfaceNode_, SetBounds(10.f, 20.f, 30.f, 40.f)).Times(1);

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    wrapper.SetBounds(10.f, 20.f, 30.f, 40.f);
}

/**
 * @tc.name: TestSetBoundsInMultiInstance
 * @tc.desc: Verify SetBounds forwards call to shadow surface node when multi-instance mode is enabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestSetBoundsInMultiInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockSurfaceNode_, SetBounds(_, _, _, _)).Times(0);

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    wrapper.SetBounds(10.f, 20.f, 30.f, 40.f);
}

/**
 * @tc.name: TestSetFrameInSingleInstance
 * @tc.desc: Verify SetFrame forwards call to original surface node when multi-instance mode is disabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestSetFrameInSingleInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockSurfaceNode_, SetFrame(10.f, 20.f, 30.f, 40.f)).Times(1);

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    wrapper.SetFrame(10.f, 20.f, 30.f, 40.f);
}

/**
 * @tc.name: TestSetFrameInMultiInstance
 * @tc.desc: Verify SetFrame forwards call to shadow surface node when multi-instance mode is enabled
 * @tc.type: FUNC
 */
HWTEST_F(RSShadowSurfaceNodeWrapperTest, TestSetFrameInMultiInstance, TestSize.Level1)
{
    EXPECT_CALL(*mockModeProvider_, IsMultiInstanceMode()).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockSurfaceNode_, SetFrame(_, _, _, _)).Times(0);

    RSShadowSurfaceNodeWrapper wrapper(mockSurfaceNode_, mockModeProvider_);

    wrapper.SetFrame(10.f, 20.f, 30.f, 40.f);
}
} // namespace Rosen
} // namespace OHOS