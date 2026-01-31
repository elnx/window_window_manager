/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <parameters.h>

#include "ability_context_impl.h"
#include "display_info.h"
#include "mock_session.h"
#include "mock_uicontent.h"
#include "mock_window_adapter.h"
#include "mock_window_scene_session_impl.h"
#include "scene_board_judgement.h"
#include "session/host/include/scene_session.h"
#include "singleton_mocker.h"
#include "window_scene_session_impl.h"
#include "window_session_impl.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
using Mocker = SingletonMocker<WindowAdapter, MockWindowAdapter>;

class MockWindowChangeListener : public IWindowChangeListener {
public:
    MOCK_METHOD3(OnSizeChange,
                 void(Rect rect, WindowSizeChangeReason reason, const std::shared_ptr<RSTransaction>& rsTransaction));
};

class MockWindowLifeCycleListener : public IWindowLifeCycle {
public:
    MOCK_METHOD0(AfterForeground, void(void));
    MOCK_METHOD0(AfterBackground, void(void));
    MOCK_METHOD0(AfterFocused, void(void));
    MOCK_METHOD0(AfterUnfocused, void(void));
    MOCK_METHOD1(ForegroundFailed, void(int32_t));
    MOCK_METHOD0(AfterActive, void(void));
    MOCK_METHOD0(AfterInactive, void(void));
    MOCK_METHOD0(AfterResumed, void(void));
    MOCK_METHOD0(AfterPaused, void(void));
};

class WindowSceneSessionImplLayoutTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    std::shared_ptr<AbilityRuntime::AbilityContext> abilityContext_;
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();

private:
    RSSurfaceNode::SharedPtr CreateRSSurfaceNode();
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;
    static constexpr uint32_t WAIT_SERVERAL_FRAMES = 36000;
};

void WindowSceneSessionImplLayoutTest::SetUpTestCase() {}

void WindowSceneSessionImplLayoutTest::TearDownTestCase() {}

void WindowSceneSessionImplLayoutTest::SetUp()
{
    abilityContext_ = std::make_shared<AbilityRuntime::AbilityContextImpl>();
}

void WindowSceneSessionImplLayoutTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    abilityContext_ = nullptr;
}

RSSurfaceNode::SharedPtr WindowSceneSessionImplLayoutTest::CreateRSSurfaceNode()
{
    struct RSSurfaceNodeConfig rsSurfaceNodeConfig;
    rsSurfaceNodeConfig.SurfaceNodeName = "startingWindowTestSurfaceNode";
    auto surfaceNode = RSSurfaceNode::Create(rsSurfaceNodeConfig, RSSurfaceNodeType::DEFAULT);
    return surfaceNode;
}

namespace {

// Helper: 创建带 host session 的窗口
sptr<WindowSceneSessionImpl> CreateWindowWithHostSession(
    const std::string& name,
    WindowType type = WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
    WindowMode mode = WindowMode::WINDOW_MODE_FLOATING)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName(name);
    option->SetWindowType(type);
    option->SetWindowMode(mode);

    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);
    window->state_ = WindowState::STATE_SHOWN;

    SessionInfo sessionInfo = { "TestBundle", "TestModule", "TestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    return window;
}

// Helper: 设置窗口的请求矩形
void SetupWindowRequestRect(sptr<WindowSceneSessionImpl> window, uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    Rect requestRect = { x, y, width, height };
    window->property_->SetRequestRect(requestRect);
}

// Helper: 创建动画配置
RectAnimationConfig CreateAnimationConfig(uint32_t duration = 100, float x1 = 0.0f, float y1 = 0.0f,
                                          float x2 = 1.0f, float y2 = 1.0f)
{
    RectAnimationConfig config;
    config.duration = duration;
    config.x1 = x1;
    config.y1 = y1;
    config.x2 = x2;
    config.y2 = y2;
    return config;
}

/**
 * @tc.name: SetAspectRatio01
 * @tc.desc: SetAspectRatio test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio01");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->SetAspectRatio(0.1));
}

/**
 * @tc.name: SetAspectRatio02
 * @tc.desc: SetAspectRatio test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio02, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio02");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->SetAspectRatio(0.1));

    window->property_->SetPersistentId(1);
    window->property_->SetDisplayId(0);
    WindowLimits windowLimits = { 3000, 3000, 2000, 2000, 2.0, 2.0 };
    window->property_->SetWindowLimits(windowLimits);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(sessionInfo, nullptr);
    window->hostSession_ = session;
    session->GetSessionProperty()->SetWindowLimits(windowLimits);
    const float ratio = 1.2;
    ASSERT_EQ(WMError::WM_OK, window->SetAspectRatio(ratio));
    ASSERT_EQ(ratio, session->GetAspectRatio());
}

/**
 * @tc.name: SetAspectRatio03
 * @tc.desc: SetAspectRatio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio03, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio03");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSessionImpl->hostSession_ = session;
    auto ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
    windowSceneSessionImpl->property_->SetPersistentId(1);
    ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::NAG_INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(std::sqrt(-1.0));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(0.0f);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(1.0f);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetAspectRatio04
 * @tc.desc: SetAspectRatio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio04, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio04");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    auto property = windowSceneSessionImpl->GetProperty();
    property->SetPersistentId(123);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    ASSERT_NE(nullptr, session);
    windowSceneSessionImpl->hostSession_ = session;

    //case 1: is compatibility mode => WM_OK
    sptr<CompatibleModeProperty> compatibleModeProperty = sptr<CompatibleModeProperty>::MakeSptr();
    compatibleModeProperty->SetIsAdaptToProportionalScale(true);
    property->SetCompatibleModeProperty(compatibleModeProperty);
    const float ratio = 1.5f;
    auto ret = windowSceneSessionImpl->SetAspectRatio(ratio);
    EXPECT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: ResetAspectRatioTest
 * @tc.desc: Verify ResetAspectRatio behavior in different scenarios.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResetAspectRatioTest, TestSize.Level1)
{
    auto option = sptr<WindowOption>::MakeSptr();
    auto window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetAspectRatio(1.5f);
    SessionInfo sessionInfo;
    auto mockHostSession = sptr<SessionMocker>::MakeSptr(sessionInfo);

    // Case 1: hostSession_ is nullptr
    {
        window->hostSession_ = nullptr;
        auto ret = window->ResetAspectRatio();
        EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
        EXPECT_FLOAT_EQ(1.5f, window->property_->GetAspectRatio());
    }

    // Case 2: hostSession_->SetAspectRatio fails
    {
        EXPECT_CALL(*mockHostSession, SetAspectRatio(_))
            .Times(1).WillOnce(Return(WSError::WS_ERROR_IPC_FAILED));
        window->hostSession_ = mockHostSession;
        auto ret = window->ResetAspectRatio();
        EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
        EXPECT_FLOAT_EQ(1.5f, window->property_->GetAspectRatio());
    }

    // Case 3: hostSession_->SetAspectRatio succeeds
    {
        EXPECT_CALL(*mockHostSession, SetAspectRatio(_))
            .Times(1).WillOnce(Return(WSError::WS_OK));
        auto ret = window->ResetAspectRatio();
        EXPECT_EQ(WMError::WM_OK, ret);
        EXPECT_FLOAT_EQ(0.0f, window->property_->GetAspectRatio());
    }
}

/**
 * @tc.name: SetWindowLimits01
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits01, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits01");
    option->SetDisplayId(0);

    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->state_ = WindowState::STATE_FROZEN;
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->useUniqueDensity_ = true;
    window->virtualPixelRatio_ = 1.9;

    WindowLimits windowLimits = { 2000, 2000, 2000, 2000, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    WindowLimits windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_EQ(windowSizeLimits.maxWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.maxHeight_, 2000);
    EXPECT_EQ(windowSizeLimits.minWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.minHeight_, 2000);

    windowLimits = { 2000, 2000, 100, 100, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_EQ(windowSizeLimits.maxWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.maxHeight_, 2000);
    EXPECT_NE(windowSizeLimits.minWidth_, 100);
    EXPECT_NE(windowSizeLimits.minHeight_, 100);

    windowLimits = { 10000, 10000, 30, 30, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_NE(windowSizeLimits.maxWidth_, 10000);
    EXPECT_NE(windowSizeLimits.maxHeight_, 10000);
    EXPECT_NE(windowSizeLimits.minWidth_, 30);
    EXPECT_NE(windowSizeLimits.minHeight_, 30);
}

/**
 * @tc.name: SetWindowLimits06
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits06, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits06");
    option->SetDisplayId(0);

    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->state_ = WindowState::STATE_FROZEN;
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->useUniqueDensity_ = true;
    window->virtualPixelRatio_ = 1.9;

    WindowLimits windowLimits = { 2000, 2000, 2000, 2000, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, true));
    WindowLimits windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_EQ(windowSizeLimits.maxWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.maxHeight_, 2000);
    EXPECT_EQ(windowSizeLimits.minWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.minHeight_, 2000);

    windowLimits = { 2000, 2000, 100, 100, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, true));
    windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_EQ(windowSizeLimits.maxWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.maxHeight_, 2000);
    EXPECT_NE(windowSizeLimits.minWidth_, 100);
    EXPECT_NE(windowSizeLimits.minHeight_, 100);

    windowLimits = { 2000, 2000, 100, 100, 0.0f, 0.0f };
    window->windowSystemConfig_.windowUIType_ = WindowUIType::PC_WINDOW;
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, true));
    windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_EQ(windowSizeLimits.maxWidth_, 2000);
    EXPECT_EQ(windowSizeLimits.maxHeight_, 2000);
    EXPECT_EQ(windowSizeLimits.minWidth_, 100);
    EXPECT_EQ(windowSizeLimits.minHeight_, 100);

    windowLimits = { 10000, 10000, 30, 30, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, true));
    windowSizeLimits = window->property_->GetWindowLimits();
    EXPECT_NE(windowSizeLimits.maxWidth_, 10000);
    EXPECT_NE(windowSizeLimits.maxHeight_, 10000);
    EXPECT_NE(windowSizeLimits.minWidth_, 30);
    EXPECT_NE(windowSizeLimits.minHeight_, 30);
}

/**
 * @tc.name: SetWindowLimits02
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits02");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    WindowLimits windowLimits = { 1000, 1000, 1000, 1000, 0.0f, 0.0f };

    windowSceneSessionImpl->property_->SetWindowType(WindowType::APP_SUB_WINDOW_END);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
}

/**
 * @tc.name: SetWindowLimits03
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits03, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits03");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    WindowLimits windowLimits = { 1000, 1000, 1000, 1000, 0.0f, 0.0f };
    windowSceneSessionImpl->property_->SetPersistentId(1);
    windowSceneSessionImpl->property_->SetDisplayId(0);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSessionImpl->hostSession_ = session;
    windowSceneSessionImpl->state_ = WindowState::STATE_CREATED;
    windowSceneSessionImpl->property_->SetWindowType(WindowType::WINDOW_TYPE_DIALOG);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_OK, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetWindowLimits04
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits04, TestSize.Level1)
{
    sptr<WindowOption> subWindow = sptr<WindowOption>::MakeSptr();
    subWindow->SetWindowName("SetWindowLimits04");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(subWindow);
    WindowLimits windowLimits = { 1000, 1000, 1000, 1000, 0.0f, 0.0f };
    windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    windowSceneSessionImpl->property_->SetPersistentId(1004);
    windowSceneSessionImpl->property_->SetDisplayId(0);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSessionImpl->hostSession_ = session;
    windowSceneSessionImpl->state_ = WindowState::STATE_CREATED;
    windowSceneSessionImpl->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_LAUNCHING);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_OK, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetWindowLimits05
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits05, TestSize.Level1)
{
    sptr<WindowOption> subWindow = sptr<WindowOption>::MakeSptr();
    subWindow->SetWindowName("SetWindowLimits05");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(subWindow);
    WindowLimits windowLimits = { 1000, 1000, 1000, 1000, 0.0f, 0.0f };
    windowSceneSessionImpl->property_->SetPersistentId(1005);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> subSession = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSessionImpl->hostSession_ = subSession;
    windowSceneSessionImpl->property_->SetWindowType(WindowType::APP_SUB_WINDOW_END);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));

    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_BASE);
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));

    windowSceneSessionImpl->property_->SetDragEnabled(false);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));
}

/**
 * @tc.name: SetWindowLimits_Test_Diff_Unit
 * @tc.desc: SetWindowLimits
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits_Test_Diff_Unit, TestSize.Level1)
{
    sptr<WindowOption> windowOption = sptr<WindowOption>::MakeSptr();
    windowOption->SetWindowName("SetWindowLimits_Test_Diff_Unit");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(windowOption);
    windowSceneSessionImpl->GetProperty()->SetPersistentId(1005);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> sessionMocker = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSessionImpl->hostSession_ = sessionMocker;
    windowSceneSessionImpl->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);

    // Case1: set window limits measured in px
    windowSceneSessionImpl->forceLimits_ = false;
    windowSceneSessionImpl->userLimitsSet_ = false;
    WindowLimits windowLimitsPx = { 2000, 2000, 2000, 2000, 0.0f, 0.0f, 0.0f, PixelUnit::PX };
    WindowLimits limitsPxCopy = windowLimitsPx;
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(limitsPxCopy, true));
    EXPECT_EQ(windowSceneSessionImpl->forceLimits_, true);
    EXPECT_EQ(windowSceneSessionImpl->userLimitsSet_, true);
    WindowLimits userWindowLimits = windowSceneSessionImpl->GetProperty()->GetUserWindowLimits();
    EXPECT_EQ(userWindowLimits.maxWidth_, windowLimitsPx.maxWidth_);
    EXPECT_EQ(userWindowLimits.maxHeight_, windowLimitsPx.maxHeight_);
    EXPECT_EQ(userWindowLimits.minWidth_, windowLimitsPx.minWidth_);
    EXPECT_EQ(userWindowLimits.minHeight_, windowLimitsPx.minHeight_);
    EXPECT_EQ(userWindowLimits.pixelUnit_, windowLimitsPx.pixelUnit_);

    // Case1: set window limits measured in vp
    windowSceneSessionImpl->forceLimits_ = true;
    windowSceneSessionImpl->userLimitsSet_ = false;
    WindowLimits windowLimitsVp = { 1000, 1000, 1000, 1000, 0.0f, 0.0f, 0.0f, PixelUnit::VP };
    WindowLimits limitsVpCopy = windowLimitsVp;
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(limitsVpCopy, true));
    EXPECT_EQ(windowSceneSessionImpl->forceLimits_, false);
    EXPECT_EQ(windowSceneSessionImpl->userLimitsSet_, true);
    userWindowLimits = windowSceneSessionImpl->GetProperty()->GetUserWindowLimits();
    EXPECT_EQ(userWindowLimits.maxWidth_, windowLimitsVp.maxWidth_);
    EXPECT_EQ(userWindowLimits.maxHeight_, windowLimitsVp.maxHeight_);
    EXPECT_EQ(userWindowLimits.minWidth_, windowLimitsVp.minWidth_);
    EXPECT_EQ(userWindowLimits.minHeight_, windowLimitsVp.minHeight_);
    EXPECT_EQ(userWindowLimits.pixelUnit_, windowLimitsVp.pixelUnit_);
}

/**
 * @tc.name: SetMinimumDimensions_Test_Other_Window_Type
 * @tc.desc: SetMinimumDimensions test other window types besides the main window, sub window,
 *           dialog window and system window
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetMinimumDimensions_Test_Other_Window_Type, TestSize.Level1)
{
    sptr<WindowOption> windowOption = sptr<WindowOption>::MakeSptr();
    windowOption->SetWindowName("SetMinimumDimensions_Test_Other_Window_Type");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(windowOption);
    window->GetProperty()->SetPersistentId(1005);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> sessionMocker = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = sessionMocker;
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_UI_EXTENSION);

    WindowLimits systemLimits;
    WindowLimits systemLimitsVP = WindowLimits::DEFAULT_VP_LIMITS();
    const uint32_t displayWidth = 3120;
    const uint32_t displayHeight = 2080;
    const float virtualPixelRatio = 1.9f;
    window->SetMinimumDimensions(systemLimits, systemLimitsVP, displayWidth, displayHeight, virtualPixelRatio);
    EXPECT_EQ(systemLimits.minWidth_, static_cast<uint32_t>(MIN_FLOATING_WIDTH * virtualPixelRatio));
    EXPECT_EQ(systemLimits.minHeight_, static_cast<uint32_t>(MIN_FLOATING_HEIGHT * virtualPixelRatio));
    EXPECT_EQ(systemLimitsVP.minWidth_, MIN_FLOATING_WIDTH);
    EXPECT_EQ(systemLimitsVP.minHeight_, MIN_FLOATING_HEIGHT);
}

/**
 * @tc.name: UpdateWindowSizeLimits_Test_By_WinType
 * @tc.desc: UpdateWindowSizeLimits test result by window types
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, UpdateWindowSizeLimits_Test_By_WinType, TestSize.Level1)
{
    sptr<WindowOption> windowOption = sptr<WindowOption>::MakeSptr();
    windowOption->SetWindowName("UpdateWindowSizeLimits_Test_By_WinType");
    sptr<MockWindowSceneSessionImpl> window = sptr<MockWindowSceneSessionImpl>::MakeSptr(windowOption);
    window->GetProperty()->SetPersistentId(1005);
    window->GetProperty()->SetDisplayId(0);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> sessionMocker = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = sessionMocker;
    EXPECT_CALL(*window, GetVirtualPixelRatio(_))
        .Times(3)
        .WillRepeatedly(Return(3.25f));

    // Case1: Not system window
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->UpdateWindowSizeLimits();
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minWidth_, 1);
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minHeight_, 1);

    // Case2: System window and user limits has been set
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_FLOAT);
    window->userLimitsSet_ = true;
    window->UpdateWindowSizeLimits();
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minWidth_, 1);
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minHeight_, 1);

    // Case3: System window and user limits has not been set
    window->userLimitsSet_ = false;
    window->UpdateWindowSizeLimits();
    EXPECT_EQ(window->GetProperty()->GetWindowLimits().minWidth_, 1);
    EXPECT_EQ(window->GetProperty()->GetWindowLimits().minHeight_, 1);
}

/**
 * @tc.name: CalculateNewLimitsByRatio01
 * @tc.desc: CalculateNewLimitsByRatio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, CalculateNewLimitsByRatio01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("CalculateNewLimitsByRatio01");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    WindowLimits newLimits = { 0, 0, 0, 0, 0.0, 0.0 };
    WindowLimits newLimitsVP = WindowLimits::DEFAULT_VP_LIMITS();
    WindowLimits customizedLimits = { 3, 3, 3, 3, 0.0, 0.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    newLimits = { 500, 500, 500, 500, 0.0, 0.0 };
    customizedLimits = { 3, 3, 3, 3, 2.0, 2.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    customizedLimits = { 3, 3, 3, 3, 1.0, 1.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_END);
    auto ret = windowSceneSessionImpl->UpdateAnimationFlagProperty(true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: CalculateNewLimitsByRatio02
 * @tc.desc: CalculateNewLimitsByRatio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, CalculateNewLimitsByRatio02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("CalculateNewLimitsByRatio02");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    WindowLimits newLimits = { 0, 0, 0, 0, 0.0, 0.0 };
    WindowLimits newLimitsVP = WindowLimits::DEFAULT_VP_LIMITS();
    WindowLimits customizedLimits = { 3, 3, 3, 3, 0.0, 0.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    newLimits = { 500, 500, 500, 500, 0.0, 0.0 };
    customizedLimits = { 3, 3, 3, 3, 2.0, 2.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    customizedLimits = { 3, 3, 3, 3, 1.0, 1.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_BASE);
    auto ret = windowSceneSessionImpl->UpdateAnimationFlagProperty(true);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
}

/**
 * @tc.name: MoveToAsync01
 * @tc.desc: MoveToAsync
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveToAsync01, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveToAsync01");
    option->SetWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    option->SetWindowType(WindowType::WINDOW_TYPE_PIP);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->MoveToAsync(10, 10));

    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_OP_IN_CUR_STATUS, window->MoveToAsync(10, 10));
}

/**
 * @tc.name: MoveToAsync02
 * @tc.desc: MoveToAsync
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveToAsync02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveToAsync02");
    option->SetWindowType(WindowType::WINDOW_TYPE_TOAST);
    option->SetWindowMode(WindowMode::WINDOW_MODE_FLOATING);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(10001);
    Rect rect;
    WMError ret;
    ret = window->Create(abilityContext_, nullptr);
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        EXPECT_EQ(WMError::WM_OK, ret);
        ret = window->Show();
        EXPECT_EQ(WMError::WM_OK, ret);
        window->state_ = WindowState::STATE_SHOWN;
        ret = window->MoveToAsync(500, 500);
        EXPECT_EQ(WMError::WM_OK, ret);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(500, rect.posX_);
        EXPECT_EQ(500, rect.posY_);
        window->state_ = WindowState::STATE_HIDDEN;
        ret = window->MoveToAsync(20000, 20000);
        usleep(WAIT_SERVERAL_FRAMES);
        EXPECT_EQ(WMError::WM_OK, ret);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(20000, rect.posX_);
        EXPECT_EQ(20000, rect.posY_);
        ASSERT_EQ(WMError::WM_OK, window->Destroy(true));
    } else {
        EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    }
}

/**
 * @tc.name: ResizeAsync01
 * @tc.desc: ResizeAsync
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResizeAsync01, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("ResizeAsync01");
    option->SetWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    option->SetWindowType(WindowType::WINDOW_TYPE_PIP);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_OP_IN_CUR_STATUS, window->ResizeAsync(500, 500));
}

/**
 * @tc.name: ResizeAsync02
 * @tc.desc: ResizeAsync
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResizeAsync02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("ResizeAsync02");
    option->SetWindowType(WindowType::WINDOW_TYPE_TOAST);
    option->SetWindowMode(WindowMode::WINDOW_MODE_FLOATING);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(10012);
    Rect rect;
    WMError ret;
    ret = window->Create(abilityContext_, nullptr);
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        EXPECT_EQ(WMError::WM_OK, ret);
        ret = window->Show();
        EXPECT_EQ(WMError::WM_OK, ret);
        WindowLimits windowLimits;
        ret = window->GetWindowLimits(windowLimits);
        EXPECT_EQ(WMError::WM_OK, ret);
        window->state_ = WindowState::STATE_SHOWN;
        ret = window->ResizeAsync(windowLimits.maxWidth_ - 100, windowLimits.maxHeight_ - 100);
        EXPECT_EQ(WMError::WM_OK, ret);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(windowLimits.maxWidth_ - 100, rect.width_);
        EXPECT_EQ(windowLimits.maxHeight_ - 100, rect.height_);
        window->state_ = WindowState::STATE_HIDDEN;
        ret = window->ResizeAsync(windowLimits.maxWidth_ + 100, windowLimits.maxHeight_ + 100);
        EXPECT_EQ(WMError::WM_OK, ret);
        usleep(WAIT_SERVERAL_FRAMES);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(windowLimits.maxWidth_, rect.width_);
        EXPECT_EQ(windowLimits.maxHeight_, rect.height_);
        ASSERT_EQ(WMError::WM_OK, window->Destroy(true));
    } else {
        EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    }
}

/**
 * @tc.name: MoveTo01
 * @tc.desc: MoveTo
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveTo01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveTo01");
    sptr<WindowSceneSessionImpl> windowSceneSession = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    windowSceneSession->property_->SetPersistentId(1);
    windowSceneSession->state_ = WindowState::STATE_HIDDEN;
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    windowSceneSession->hostSession_ = session;
    ASSERT_EQ(WMError::WM_OK, windowSceneSession->MoveTo(2, 2));
}

/**
 * @tc.name: MoveTo02
 * @tc.desc: MoveTo
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveTo02, TestSize.Level1)
{
    sptr<WindowOption> subOption = sptr<WindowOption>::MakeSptr();
    subOption->SetWindowName("MoveTo02SubWindow");
    subOption->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    sptr<WindowSceneSessionImpl> subWindow = sptr<WindowSceneSessionImpl>::MakeSptr(subOption);
    subWindow->property_->SetPersistentId(1001);
    SessionInfo subSessionInfo = { "CreateSubTestBundle", "CreateSubTestModule", "CreateSubTestAbility" };
    sptr<SessionMocker> subSession = sptr<SessionMocker>::MakeSptr(subSessionInfo);
    subWindow->hostSession_ = subSession;
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(2, 2));

    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveTo02");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle2", "CreateTestModule2", "CreateTestAbility2" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->state_ = WindowState::STATE_SHOWN;
    ASSERT_EQ(WMError::WM_OK, window->Create(abilityContext_, session));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_SECONDARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_PRIMARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 5));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 5));
    ASSERT_EQ(WMError::WM_OK, window->Destroy(true));
}

/**
 * @tc.name: MoveTo03
 * @tc.desc: MoveTo
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveTo03, TestSize.Level1)
{
    sptr<WindowOption> subOption = sptr<WindowOption>::MakeSptr();
    subOption->SetWindowName("MoveTo01SubWindow");
    subOption->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    sptr<WindowSceneSessionImpl> subWindow = sptr<WindowSceneSessionImpl>::MakeSptr(subOption);
    subWindow->property_->SetPersistentId(1001);
    SessionInfo subSessionInfo = { "CreateSubTestBundle", "CreateSubTestModule", "CreateSubTestAbility" };
    sptr<SessionMocker> subSession = sptr<SessionMocker>::MakeSptr(subSessionInfo);
    subWindow->hostSession_ = subSession;
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(2, 2));

    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveTo02");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    WindowSceneSessionImpl::windowSessionMap_.insert(std::make_pair(
        window->GetWindowName(), std::pair<uint64_t, sptr<WindowSessionImpl>>(window->GetWindowId(), window)));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_SECONDARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 3));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_PRIMARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 4));
    WindowSceneSessionImpl::windowSessionMap_.erase(window->GetWindowName());
}

/**
 * @tc.name: UpdateWindowModeForUITest01
 * @tc.desc: UpdateWindowModeForUITest
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, UpdateWindowModeForUITest01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateWindowModeForUITest01");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    const int32_t windowId = 1;
    window->property_->SetPersistentId(windowId);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    WMError res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_UNDEFINED));
    EXPECT_EQ(WMError::WM_DO_NOTHING, res);
    res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_FULLSCREEN));
    EXPECT_EQ(WMError::WM_OK, res);
    res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_SPLIT_PRIMARY));
    EXPECT_EQ(WMError::WM_OK, res);
    res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_SPLIT_SECONDARY));
    EXPECT_EQ(WMError::WM_OK, res);
    res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_FLOATING));
    EXPECT_EQ(WMError::WM_OK, res);
}

/**
 * @tc.name: GetWindowLimits_Test_Unit
 * @tc.desc: Test the return value of getWindowLimits under different unit input parameters.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, GetWindowLimits_Test_Unit, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetWindowLimits_Test_Unit");
    option->SetDisplayId(0);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    window->GetProperty()->SetPersistentId(2025);
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->state_ = WindowState::STATE_SHOWN;
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    WindowLimits windowLimitsPx = { 2000, 2000, 2000, 2000, 0.0f, 0.0f, 0.0f, PixelUnit::PX };
    WindowLimits windowLimitsVp = { 1000, 1000, 1000, 1000, 0.0f, 0.0f, 0.0f, PixelUnit::VP };
    window->GetProperty()->SetWindowLimits(windowLimitsPx);
    window->GetProperty()->SetWindowLimitsVP(windowLimitsVp);

    // Case1: getWindowLimits measured in px
    WindowLimits windowSizeLimitsPx;
    EXPECT_EQ(window->GetWindowLimits(windowSizeLimitsPx, false), WMError::WM_OK);
    EXPECT_EQ(windowSizeLimitsPx.maxWidth_, windowLimitsPx.maxWidth_);
    EXPECT_EQ(windowSizeLimitsPx.maxHeight_, windowLimitsPx.maxHeight_);
    EXPECT_EQ(windowSizeLimitsPx.minWidth_, windowLimitsPx.minWidth_);
    EXPECT_EQ(windowSizeLimitsPx.minHeight_, windowLimitsPx.minHeight_);
    EXPECT_EQ(windowSizeLimitsPx.pixelUnit_, windowLimitsPx.pixelUnit_);

    // Case2: getWindowLimits measured in vp
    WindowLimits windowSizeLimitsVp;
    EXPECT_EQ(window->GetWindowLimits(windowSizeLimitsVp, true), WMError::WM_OK);
    EXPECT_EQ(windowSizeLimitsVp.maxWidth_, windowLimitsVp.maxWidth_);
    EXPECT_EQ(windowSizeLimitsVp.maxHeight_, windowLimitsVp.maxHeight_);
    EXPECT_EQ(windowSizeLimitsVp.minWidth_, windowLimitsVp.minWidth_);
    EXPECT_EQ(windowSizeLimitsVp.minHeight_, windowLimitsVp.minHeight_);
    EXPECT_EQ(windowSizeLimitsVp.pixelUnit_, windowLimitsVp.pixelUnit_);
}

/**
 * @tc.name: FillWindowLimits_By_PixelUnit
 * @tc.desc: Test the return value of FillWindowLimits under different unit input parameters.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, FillWindowLimits_By_PixelUnit, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("FillWindowLimits_By_PixelUnit");
    option->SetDisplayId(0);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    window->GetProperty()->SetPersistentId(2025);
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);

    WindowLimits windowLimitsPx = { 2000, 2000, 2000, 2000, 0.0f, 0.0f, 0.0f, PixelUnit::PX };
    WindowLimits windowLimitsVp = { 1000, 1000, 1000, 1000, 0.0f, 0.0f, 0.0f, PixelUnit::VP };
    window->GetProperty()->SetWindowLimits(windowLimitsPx);
    window->GetProperty()->SetWindowLimitsVP(windowLimitsVp);

    // Case1: px
    WindowLimits windowSizeLimitsPx;
    window->FillWindowLimits(windowSizeLimitsPx, PixelUnit::PX);
    EXPECT_EQ(windowSizeLimitsPx.maxWidth_, windowLimitsPx.maxWidth_);
    EXPECT_EQ(windowSizeLimitsPx.maxHeight_, windowLimitsPx.maxHeight_);
    EXPECT_EQ(windowSizeLimitsPx.minWidth_, windowLimitsPx.minWidth_);
    EXPECT_EQ(windowSizeLimitsPx.minHeight_, windowLimitsPx.minHeight_);
    EXPECT_EQ(windowSizeLimitsPx.pixelUnit_, windowLimitsPx.pixelUnit_);

    // Case2: vp
    WindowLimits windowSizeLimitsVp;
    window->FillWindowLimits(windowSizeLimitsVp, PixelUnit::VP);
    EXPECT_EQ(windowSizeLimitsVp.maxWidth_, windowLimitsVp.maxWidth_);
    EXPECT_EQ(windowSizeLimitsVp.maxHeight_, windowLimitsVp.maxHeight_);
    EXPECT_EQ(windowSizeLimitsVp.minWidth_, windowLimitsVp.minWidth_);
    EXPECT_EQ(windowSizeLimitsVp.minHeight_, windowLimitsVp.minHeight_);
    EXPECT_EQ(windowSizeLimitsVp.pixelUnit_, windowLimitsVp.pixelUnit_);
}

/**
 * @tc.name: GetAppHookWindowInfoFromServer
 * @tc.desc: GetAppHookWindowInfoFromServer
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, GetAppHookWindowInfoFromServer, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetAppHookWindowInfoFromServer");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    const int32_t windowId = 2025;
    window->property_->SetPersistentId(windowId);

    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    HookWindowInfo hookWindowInfo;
    WMError res = window->GetAppHookWindowInfoFromServer(hookWindowInfo);
    EXPECT_NE(res, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: NotifyAppHookWindowInfoUpdated
 * @tc.desc: NotifyAppHookWindowInfoUpdated
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, NotifyAppHookWindowInfoUpdated, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAppHookWindowInfoUpdated");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    const int32_t windowId = 2025;
    window->property_->SetPersistentId(windowId);

    // Case 1: GetAppHookWindowInfoFromServer failed
    window->hostSession_ = nullptr;
    WSError res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_DO_NOTHING);

    // Case 2: success
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_OK);

    // Case 3: not mainWindow
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_DO_NOTHING);
}

/**
 * @tc.name: GetGlobalScaledRect
 * @tc.desc: GetGlobalScaledRect
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, GetGlobalScaledRect, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetGlobalScaledRect");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    const int32_t windowId = 2025;
    window->property_->SetPersistentId(windowId);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    Rect globalScaledRect = { 0, 0, 800, 800 };
    EXPECT_CALL(*session, GetGlobalScaledRect(_)).Times(1).WillOnce(Return(WMError::WM_OK));
    WMError res = window->GetGlobalScaledRect(globalScaledRect);
    EXPECT_EQ(res, WMError::WM_OK);
    EXPECT_NE(globalScaledRect.width_, 800);
}
// ==================== Resize Function Tests ====================

/**
 * @tc.name: Resize_ValidDimensions
 * @tc.desc: Verify resize succeeds with valid width and height
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_ValidDimensions, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_ValidDimensions");
    SetupWindowRequestRect(window, 0, 0, 100, 100);

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_OK, ret);

    Rect newRect = window->property_->GetRequestRect();
    EXPECT_EQ(800, newRect.width_);
    EXPECT_EQ(600, newRect.height_);
    EXPECT_EQ(0, newRect.posX_);  // Position preserved
    EXPECT_EQ(0, newRect.posY_);
}

/**
 * @tc.name: Resize_DifferentSizes
 * @tc.desc: Verify multiple resize operations with different sizes
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_DifferentSizes, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_DifferentSizes");
    SetupWindowRequestRect(window, 100, 100, 500, 400);

    std::vector<std::pair<uint32_t, uint32_t>> sizes = {
        {1920, 1080}, {800, 600}, {640, 480}, {1024, 768}
    };

    for (const auto& size : sizes) {
        EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
            .Times(1)
            .WillOnce(Return(WSError::WS_OK));

        WMError ret = window->Resize(size.first, size.second);
        EXPECT_EQ(WMError::WM_OK, ret);

        Rect newRect = window->property_->GetRequestRect();
        EXPECT_EQ(size.first, newRect.width_);
        EXPECT_EQ(size.second, newRect.height_);
    }
}

/**
 * @tc.name: Resize_SequentialCalls
 * @tc.desc: Verify multiple sequential resize calls work correctly
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SequentialCalls, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_SequentialCalls");
    SetupWindowRequestRect(window, 0, 0, 200, 200);

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(3)
        .WillRepeatedly(Return(WSError::WS_OK));

    EXPECT_EQ(WMError::WM_OK, window->Resize(400, 300));
    EXPECT_EQ(WMError::WM_OK, window->Resize(800, 600));
    EXPECT_EQ(WMError::WM_OK, window->Resize(1024, 768));

    Rect finalRect = window->property_->GetRequestRect();
    EXPECT_EQ(1024, finalRect.width_);
    EXPECT_EQ(768, finalRect.height_);
}

/**
 * @tc.name: Resize_DefaultReason
 * @tc.desc: Verify default size change reason is RESIZE
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_DefaultReason, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_DefaultReason");
    window->isResizedByLimit_ = false;

    SizeChangeReason capturedReason;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&capturedReason), Return(WSError::WS_OK)));

    window->Resize(800, 600);
    EXPECT_EQ(SizeChangeReason::RESIZE, capturedReason);
}

/**
 * @tc.name: Resize_ByLimitReason
 * @tc.desc: Verify RESIZE_BY_LIMIT reason when isResizedByLimit_ is true
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_ByLimitReason, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_ByLimitReason");
    window->isResizedByLimit_ = true;

    SizeChangeReason capturedReason;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&capturedReason), Return(WSError::WS_OK)));

    window->Resize(800, 600);
    EXPECT_EQ(SizeChangeReason::RESIZE_BY_LIMIT, capturedReason);
    EXPECT_EQ(false, window->isResizedByLimit_);  // Flag should be reset
}

/**
 * @tc.name: Resize_FlagResetAfterUse
 * @tc.desc: Verify isResizedByLimit_ flag is reset after resize
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_FlagResetAfterUse, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_FlagResetAfterUse");

    // Set flag to true
    window->isResizedByLimit_ = true;

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(WSError::WS_OK));

    // First resize should use RESIZE_BY_LIMIT and reset flag
    SizeChangeReason firstReason;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&firstReason), Return(WSError::WS_OK)));
    window->Resize(800, 600);
    EXPECT_EQ(SizeChangeReason::RESIZE_BY_LIMIT, firstReason);
    EXPECT_EQ(false, window->isResizedByLimit_);

    // Second resize should use default RESIZE reason
    SizeChangeReason secondReason;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&secondReason), Return(WSError::WS_OK)));
    window->Resize(1024, 768);
    EXPECT_EQ(SizeChangeReason::RESIZE, secondReason);
}

/**
 * @tc.name: Resize_NoAnimation
 * @tc.desc: Verify resize without animation (duration = 0)
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_NoAnimation, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_NoAnimation");
    window->isResizedByLimit_ = false;

    RectAnimationConfig config = CreateAnimationConfig(0);  // duration = 0

    SizeChangeReason capturedReason;
    RectAnimationConfig capturedConfig;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&capturedReason), SaveArg<5>(&capturedConfig),
                       Return(WSError::WS_OK)));

    window->Resize(800, 600, config);
    EXPECT_EQ(SizeChangeReason::RESIZE, capturedReason);
    EXPECT_EQ(0, capturedConfig.duration);
}

/**
 * @tc.name: Resize_WithAnimation
 * @tc.desc: Verify resize with animation (duration > 0) changes reason to RESIZE_WITH_ANIMATION
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_WithAnimation, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_WithAnimation");
    window->isResizedByLimit_ = false;

    RectAnimationConfig config = CreateAnimationConfig(300);  // duration = 300ms

    SizeChangeReason capturedReason;
    RectAnimationConfig capturedConfig;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&capturedReason), SaveArg<5>(&capturedConfig),
                       Return(WSError::WS_OK)));

    window->Resize(800, 600, config);
    EXPECT_EQ(SizeChangeReason::RESIZE_WITH_ANIMATION, capturedReason);
    EXPECT_EQ(300, capturedConfig.duration);
}

/**
 * @tc.name: Resize_AnimationConfigParams
 * @tc.desc: Verify animation config parameters are passed correctly
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_AnimationConfigParams, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_AnimationConfigParams");

    RectAnimationConfig config = CreateAnimationConfig(500, 0.25f, 0.1f, 0.75f, 0.9f);

    RectAnimationConfig capturedConfig;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<5>(&capturedConfig), Return(WSError::WS_OK)));

    window->Resize(800, 600, config);
    EXPECT_EQ(500, capturedConfig.duration);
    EXPECT_FLOAT_EQ(0.25f, capturedConfig.x1);
    EXPECT_FLOAT_EQ(0.1f, capturedConfig.y1);
    EXPECT_FLOAT_EQ(0.75f, capturedConfig.x2);
    EXPECT_FLOAT_EQ(0.9f, capturedConfig.y2);
}

/**
 * @tc.name: Resize_AnimationWithByLimitReason
 * @tc.desc: Verify animation with RESIZE_BY_LIMIT doesn't change to RESIZE_WITH_ANIMATION
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_AnimationWithByLimitReason, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_AnimationWithByLimitReason");
    window->isResizedByLimit_ = true;

    RectAnimationConfig config = CreateAnimationConfig(300);

    SizeChangeReason capturedReason;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<1>(&capturedReason), Return(WSError::WS_OK)));

    window->Resize(800, 600, config);
    // Should remain RESIZE_BY_LIMIT even with animation
    EXPECT_EQ(SizeChangeReason::RESIZE_BY_LIMIT, capturedReason);
}

/**
 * @tc.name: Resize_InvalidWidthZero
 * @tc.desc: Verify resize fails with zero width
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_InvalidWidthZero, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_InvalidWidthZero");

    WMError ret = window->Resize(0, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_InvalidHeightZero
 * @tc.desc: Verify resize fails with zero height
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_InvalidHeightZero, TestSize.Level0)
{
    auto window = CreateWindowWithHostSession("Resize_InvalidHeightZero");

    WMError ret = window->Resize(800, 0);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_NoHostSession
 * @tc.desc: Verify resize fails when hostSession_ is null
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_NoHostSession, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_NoHostSession");
    window->property_->SetPersistentId(0);  // Make session invalid

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_PIPWindowInvalid
 * @tc.desc: Verify resize fails for PIP window type
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_PIPWindowInvalid, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("Resize_PIPWindowInvalid");
    option->SetWindowType(WindowType::WINDOW_TYPE_PIP);
    option->SetWindowMode(WindowMode::WINDOW_MODE_FLOATING);

    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);

    SessionInfo sessionInfo = { "TestBundle", "TestModule", "TestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_NonFloatingWindowInvalid
 * @tc.desc: Verify resize fails for non-floating window mode
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_NonFloatingWindowInvalid, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_NonFloatingWindowInvalid",
        WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
        WindowMode::WINDOW_MODE_FULLSCREEN);

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_FullscreenPCAppInvalid
 * @tc.desc: Verify resize fails for fullscreen PC app when fullscreen is enabled
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_FullscreenPCAppInvalid, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_FullscreenPCAppInvalid");
    window->property_->SetIsPcAppInPad(true);
    window->property_->SetFullScreen(true);

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
}

/**
 * @tc.name: Resize_SubwindowNoMainWindow
 * @tc.desc: Verify subwindow proceeds when no main window found
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SubwindowNoMainWindow, TestSize.Level1)
{
    auto subWindow = CreateWindowWithHostSession("SubWindow",
        WindowType::WINDOW_TYPE_APP_SUB_WINDOW,
        WindowMode::WINDOW_MODE_FLOATING);
    SetupWindowRequestRect(subWindow, 100, 100, 400, 300);

    // No main window in map - should proceed normally
    EXPECT_CALL(*subWindow->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = subWindow->Resize(400, 300);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: Resize_SubwindowSplitModeSameSize
 * @tc.desc: Verify subwindow with same size in split mode returns early
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SubwindowSplitModeSameSize, TestSize.Level1)
{
    // Create main window in split mode
    auto mainWindow = CreateWindowWithHostSession("MainWindow",
        WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
        WindowMode::WINDOW_MODE_SPLIT_PRIMARY);

    // Create subwindow
    auto subWindow = CreateWindowWithHostSession("SubWindow",
        WindowType::WINDOW_TYPE_APP_SUB_WINDOW,
        WindowMode::WINDOW_MODE_FLOATING);
    SetupWindowRequestRect(subWindow, 100, 100, 400, 300);

    // Add to window session map
    WindowSceneSessionImpl::windowSessionMap_.insert(std::make_pair(
        mainWindow->GetWindowName(),
        std::pair<uint64_t, sptr<WindowSessionImpl>>(mainWindow->GetWindowId(), mainWindow)));

    // Request same size - should return early without calling UpdateSessionRect
    EXPECT_CALL(*subWindow->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(0);

    WMError ret = subWindow->Resize(400, 300);
    EXPECT_EQ(WMError::WM_OK, ret);

    WindowSceneSessionImpl::windowSessionMap_.erase(mainWindow->GetWindowName());
}

/**
 * @tc.name: Resize_SubwindowSplitModeDifferentSize
 * @tc.desc: Verify subwindow with different size in split mode proceeds with resize
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SubwindowSplitModeDifferentSize, TestSize.Level1)
{
    auto mainWindow = CreateWindowWithHostSession("MainWindow",
        WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
        WindowMode::WINDOW_MODE_SPLIT_SECONDARY);

    auto subWindow = CreateWindowWithHostSession("SubWindow",
        WindowType::WINDOW_TYPE_APP_SUB_WINDOW,
        WindowMode::WINDOW_MODE_FLOATING);
    SetupWindowRequestRect(subWindow, 100, 100, 400, 300);

    WindowSceneSessionImpl::windowSessionMap_.insert(std::make_pair(
        mainWindow->GetWindowName(),
        std::pair<uint64_t, sptr<WindowSessionImpl>>(mainWindow->GetWindowId(), mainWindow)));

    // Request different size - should call UpdateSessionRect
    EXPECT_CALL(*subWindow->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = subWindow->Resize(800, 600);
    EXPECT_EQ(WMError::WM_OK, ret);

    WindowSceneSessionImpl::windowSessionMap_.erase(mainWindow->GetWindowName());
}

/**
 * @tc.name: Resize_SubwindowNotInSplitMode
 * @tc.desc: Verify subwindow when main window not in split mode proceeds normally
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SubwindowNotInSplitMode, TestSize.Level1)
{
    auto mainWindow = CreateWindowWithHostSession("MainWindow",
        WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
        WindowMode::WINDOW_MODE_FLOATING);  // Not split mode

    auto subWindow = CreateWindowWithHostSession("SubWindow",
        WindowType::WINDOW_TYPE_APP_SUB_WINDOW,
        WindowMode::WINDOW_MODE_FLOATING);
    SetupWindowRequestRect(subWindow, 100, 100, 400, 300);

    WindowSceneSessionImpl::windowSessionMap_.insert(std::make_pair(
        mainWindow->GetWindowName(),
        std::pair<uint64_t, sptr<WindowSessionImpl>>(mainWindow->GetWindowId(), mainWindow)));

    // Should call UpdateSessionRect even with same size
    EXPECT_CALL(*subWindow->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = subWindow->Resize(400, 300);
    EXPECT_EQ(WMError::WM_OK, ret);

    WindowSceneSessionImpl::windowSessionMap_.erase(mainWindow->GetWindowName());
}

/**
 * @tc.name: Resize_SetRequestRect
 * @tc.desc: Verify SetRequestRect is called with correct Rect values
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SetRequestRect, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_SetRequestRect");
    SetupWindowRequestRect(window, 150, 200, 500, 400);

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    window->Resize(1024, 768);

    Rect newRect = window->property_->GetRequestRect();
    EXPECT_EQ(1024, newRect.width_);
    EXPECT_EQ(768, newRect.height_);
    EXPECT_EQ(150, newRect.posX_);   // Position from requestRect preserved
    EXPECT_EQ(200, newRect.posY_);
}

/**
 * @tc.name: Resize_SetRectAnimationConfig
 * @tc.desc: Verify SetRectAnimationConfig is called with correct config
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_SetRectAnimationConfig, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_SetRectAnimationConfig");

    RectAnimationConfig config = CreateAnimationConfig(250, 0.3f, 0.2f, 0.8f, 0.7f);

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    window->Resize(800, 600, config);

    RectAnimationConfig storedConfig = window->property_->GetRectAnimationConfig();
    EXPECT_EQ(250, storedConfig.duration);
    EXPECT_FLOAT_EQ(0.3f, storedConfig.x1);
    EXPECT_FLOAT_EQ(0.2f, storedConfig.y1);
    EXPECT_FLOAT_EQ(0.8f, storedConfig.x2);
    EXPECT_FLOAT_EQ(0.7f, storedConfig.y2);
}

/**
 * @tc.name: Resize_PositionPreserved
 * @tc.desc: Verify position from requestRect is preserved during resize
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_PositionPreserved, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_PositionPreserved");

    struct TestCase {
        uint32_t posX, posY, width, height;
        uint32_t newWidth, newHeight;
    };

    std::vector<TestCase> testCases = {
        {0, 0, 100, 100, 800, 600},
        {100, 200, 300, 400, 1024, 768},
        {500, 1000, 640, 480, 1920, 1080}
    };

    for (const auto& tc : testCases) {
        SetupWindowRequestRect(window, tc.posX, tc.posY, tc.width, tc.height);

        EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
            .Times(1)
            .WillOnce(Return(WSError::WS_OK));

        window->Resize(tc.newWidth, tc.newHeight);

        Rect newRect = window->property_->GetRequestRect();
        EXPECT_EQ(tc.posX, newRect.posX_);
        EXPECT_EQ(tc.posY, newRect.posY_);
        EXPECT_EQ(tc.newWidth, newRect.width_);
        EXPECT_EQ(tc.newHeight, newRect.height_);
    }
}

/**
 * @tc.name: Resize_UpdateSessionRectParams
 * @tc.desc: Verify UpdateSessionRect is called with correct WSRect and parameters
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_UpdateSessionRectParams, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_UpdateSessionRectParams");
    SetupWindowRequestRect(window, 100, 200, 300, 400);

    WSRect capturedRect;
    SizeChangeReason capturedReason;
    bool capturedIsGlobal = false;
    bool capturedIsFromMoveToGlobal = false;
    RectAnimationConfig capturedConfig;

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(
            SaveArg<0>(&capturedRect),
            SaveArg<1>(&capturedReason),
            SaveArg<2>(&capturedIsGlobal),
            SaveArg<3>(&capturedIsFromMoveToGlobal),
            SaveArg<5>(&capturedConfig),
            Return(WSError::WS_OK)));

    RectAnimationConfig config = CreateAnimationConfig(0);
    window->Resize(800, 600, config);

    EXPECT_EQ(100, capturedRect.posX_);
    EXPECT_EQ(200, capturedRect.posY_);
    EXPECT_EQ(800, capturedRect.width_);
    EXPECT_EQ(600, capturedRect.height_);
    EXPECT_EQ(SizeChangeReason::RESIZE, capturedReason);
    EXPECT_EQ(false, capturedIsGlobal);
    EXPECT_EQ(false, capturedIsFromMoveToGlobal);
}

/**
 * @tc.name: Resize_WSRectConstruction
 * @tc.desc: Verify WSRect is constructed correctly from requestRect and new dimensions
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_WSRectConstruction, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_WSRectConstruction");
    SetupWindowRequestRect(window, 250, 350, 500, 400);

    WSRect capturedRect;
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(DoAll(SaveArg<0>(&capturedRect), Return(WSError::WS_OK)));

    window->Resize(1280, 720);

    EXPECT_EQ(250, capturedRect.posX_);
    EXPECT_EQ(350, capturedRect.posY_);
    EXPECT_EQ(1280, capturedRect.width_);
    EXPECT_EQ(720, capturedRect.height_);
}

/**
 * @tc.name: Resize_NullHostSession
 * @tc.desc: Verify resize handles null hostSession correctly
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_NullHostSession, TestSize.Level1)
{
    auto window = CreateWindowWithHostSession("Resize_NullHostSession");
    window->hostSession_ = nullptr;
    window->property_->SetPersistentId(1);  // Make valid session otherwise

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
}

/**
 * @tc.name: Resize_MaximumSize
 * @tc.desc: Verify resize handles maximum size limits correctly
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_MaximumSize, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_MaximumSize");

    // Set very large size
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(UINT32_MAX, UINT32_MAX);
    EXPECT_EQ(WMError::WM_OK, ret);

    // Verify size was limited by LimitWindowSize
    Rect newRect = window->property_->GetRequestRect();
    EXPECT_NE(UINT32_MAX, newRect.width_);
    EXPECT_NE(UINT32_MAX, newRect.height_);
}

/**
 * @tc.name: Resize_MinimumSize
 * @tc.desc: Verify resize handles minimum size limits correctly
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_MinimumSize, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_MinimumSize");

    // Set very small but non-zero size
    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(1, 1);
    EXPECT_EQ(WMError::WM_OK, ret);

    Rect newRect = window->property_->GetRequestRect();
    // Should be adjusted to minimum by LimitWindowSize
    EXPECT_GE(newRect.width_, 1);
    EXPECT_GE(newRect.height_, 1);
}

/**
 * @tc.name: Resize_WindowStateCreated
 * @tc.desc: Verify resize when window is in CREATED state
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_WindowStateCreated, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_WindowStateCreated");
    window->state_ = WindowState::STATE_CREATED;

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: Resize_WindowStateShown
 * @tc.desc: Verify resize when window is in SHOWN state
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_WindowStateShown, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_WindowStateShown");
    window->state_ = WindowState::STATE_SHOWN;

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: Resize_WindowStateHidden
 * @tc.desc: Verify resize when window is in HIDDEN state
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_WindowStateHidden, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_WindowStateHidden");
    window->state_ = WindowState::STATE_HIDDEN;

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(1)
        .WillOnce(Return(WSError::WS_OK));

    WMError ret = window->Resize(800, 600);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: Resize_RapidSequentialCalls
 * @tc.desc: Verify rapid sequential resize calls don't cause issues
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, Resize_RapidSequentialCalls, TestSize.Level2)
{
    auto window = CreateWindowWithHostSession("Resize_RapidSequentialCalls");

    EXPECT_CALL(*window->hostSession_, UpdateSessionRect(_, _, _, _, _, _))
        .Times(10)
        .WillRepeatedly(Return(WSError::WS_OK));

    for (int i = 0; i < 10; i++) {
        WMError ret = window->Resize(800 + i * 10, 600 + i * 10);
        EXPECT_EQ(WMError::WM_OK, ret);
    }
}

} // namespace
} // namespace Rosen
} // namespace OHOS
