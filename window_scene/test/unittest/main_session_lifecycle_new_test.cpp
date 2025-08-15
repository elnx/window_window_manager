/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include "session/host/include/main_session.h"
#include "mock/mock_session_stage.h"
#include "window_event_channel_base.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class MainSessionLifecycleNewTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    SessionInfo info;
    sptr<MainSession::SpecificSessionCallback> specificCallback = nullptr;
    sptr<MainSession> mainSession_;

private:
    RSSurfaceNode::SharedPtr CreateRSSurfaceNode();
};

void MainSessionLifecycleNewTest::SetUpTestCase() {}

void MainSessionLifecycleNewTest::TearDownTestCase() {}

void MainSessionLifecycleNewTest::SetUp()
{
    SessionInfo info;
    info.abilityName_ = "testMainSession1";
    info.moduleName_ = "testMainSession2";
    info.bundleName_ = "testMainSession3";
    mainSession_ = sptr<MainSession>::MakeSptr(info, specificCallback);
    EXPECT_NE(nullptr, mainSession_);
}

void MainSessionLifecycleNewTest::TearDown()
{
    mainSession_ = nullptr;
}

RSSurfaceNode::SharedPtr MainSessionLifecycleNewTest::CreateRSSurfaceNode()
{
    struct RSSurfaceNodeConfig rsSurfaceNodeConfig;
    rsSurfaceNodeConfig.SurfaceNodeName = "WindowSessionTestSurfaceNode";
    auto surfaceNode = RSSurfaceNode::Create(rsSurfaceNodeConfig);
    return surfaceNode;
}

namespace {

/**
 * @tc.name: Reconnect01
 * @tc.desc: check func Reconnect01
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect01, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);

    auto result = mainSession_->Reconnect(nullptr, nullptr, nullptr, property);
    EXPECT_EQ(result, WSError::WS_ERROR_NULLPTR);
}

/**
 * @tc.name: Reconnect02
 * @tc.desc: check func Reconnect02
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect02, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    auto result = mainSession_->Reconnect(nullptr, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_ERROR_NULLPTR);
}

/**
 * @tc.name: Reconnect03
 * @tc.desc: check func Reconnect03
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect03, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);

    auto result = mainSession_->Reconnect(mockSessionStage, nullptr, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_ERROR_NULLPTR);
}

/**
 * @tc.name: Reconnect04
 * @tc.desc: check func Reconnect04
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect04, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    auto result = mainSession_->Reconnect(mockSessionStage, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_OK);
}

/**
 * @tc.name: Reconnect05
 * @tc.desc: check func Reconnect05
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect05, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    property->SetWindowState(WindowState::STATE_HIDDEN);
    auto result = mainSession_->Reconnect(mockSessionStage, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_OK);
}

/**
 * @tc.name: Reconnect06
 * @tc.desc: check func Reconnect06
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect06, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    property->SetWindowState(WindowState::STATE_SHOWN);
    auto result = mainSession_->Reconnect(mockSessionStage, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_OK);
}

/**
 * @tc.name: Reconnect07
 * @tc.desc: check func Reconnect07
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, Reconnect07, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    mainSession_->pcFoldScreenController_ = nullptr;
    auto result = mainSession_->Reconnect(mockSessionStage, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(result, WSError::WS_OK);
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus01
 * @tc.desc: check func NotifyForegroundInteractiveStatus01
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus01, TestSize.Level1)
{
    mainSession_->isVisible_ = true;
    mainSession_->SetSessionState(SessionState::STATE_DISCONNECT);
    mainSession_->NotifyForegroundInteractiveStatus(true);
    mainSession_->NotifyForegroundInteractiveStatus(false);
    ASSERT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus02
 * @tc.desc: check func NotifyForegroundInteractiveStatus02
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus02, TestSize.Level1)
{
    mainSession_->isVisible_ = false;
    mainSession_->SetSessionState(SessionState::STATE_ACTIVE);
    mainSession_->NotifyForegroundInteractiveStatus(true);
    mainSession_->NotifyForegroundInteractiveStatus(false);
    ASSERT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus03
 * @tc.desc: check func NotifyForegroundInteractiveStatus03
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus03, TestSize.Level1)
{
    mainSession_->isVisible_ = false;
    mainSession_->SetSessionState(SessionState::STATE_FOREGROUND);
    mainSession_->NotifyForegroundInteractiveStatus(true);
    mainSession_->NotifyForegroundInteractiveStatus(false);
    ASSERT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus04
 * @tc.desc: check func NotifyForegroundInteractiveStatus04
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus04, TestSize.Level1)
{
    auto surfaceNode = CreateRSSurfaceNode();
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    ASSERT_NE(nullptr, property);
    sptr<SessionStageMocker> mockSessionStage = sptr<SessionStageMocker>::MakeSptr();
    ASSERT_NE(nullptr, mockSessionStage);
    sptr<TestWindowEventChannel> testWindowEventChannel = sptr<TestWindowEventChannel>::MakeSptr();
    ASSERT_NE(nullptr, testWindowEventChannel);

    mainSession_->SetSessionState(SessionState::STATE_CONNECT);
    WSError reconnect = mainSession_->Reconnect(mockSessionStage, testWindowEventChannel, surfaceNode, property);
    EXPECT_EQ(reconnect, WSError::WS_OK);
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus05
 * @tc.desc: check func NotifyForegroundInteractiveStatus05
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus05, TestSize.Level1)
{
    mainSession_->isVisible_ = false;
    mainSession_->NotifyForegroundInteractiveStatus(true);
    EXPECT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus06
 * @tc.desc: check func NotifyForegroundInteractiveStatus06
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus06, TestSize.Level1)
{
    mainSession_->isVisible_ = true;
    mainSession_->NotifyForegroundInteractiveStatus(true);
    EXPECT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus07
 * @tc.desc: check func NotifyForegroundInteractiveStatus07
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus07, TestSize.Level1)
{
    mainSession_->SetSessionState(SessionState::STATE_ACTIVE);
    mainSession_->NotifyForegroundInteractiveStatus(true);
    EXPECT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}

/**
 * @tc.name: NotifyForegroundInteractiveStatus08
 * @tc.desc: check func NotifyForegroundInteractiveStatus08
 * @tc.type: FUNC
 */
HWTEST_F(MainSessionLifecycleNewTest, NotifyForegroundInteractiveStatus08, TestSize.Level1)
{
    mainSession_->SetSessionState(SessionState::STATE_FOREGROUND);
    mainSession_->NotifyForegroundInteractiveStatus(true);
    EXPECT_EQ(WSError::WS_OK, mainSession_->SetFocusable(false));
}
} // namespace
} // namespace Rosen
} // namespace OHOS