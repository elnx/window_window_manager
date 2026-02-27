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

/**
 * @tc.name: SetAspectRatio01
 * @tc.desc: Test SetAspectRatio returns WM_ERROR_INVALID_WINDOW when window has no persistentId.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio01");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);

    // Test: window without persistentId should return WM_ERROR_INVALID_WINDOW
    ASSERT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->SetAspectRatio(0.1));
}

/**
 * @tc.name: SetAspectRatio02
 * @tc.desc: Test SetAspectRatio successfully sets ratio for valid window with SceneSession.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio02, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio02");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);

    // Setup: configure window with valid properties
    window->property_->SetPersistentId(1);
    window->property_->SetDisplayId(0);
    WindowLimits windowLimits = { 3000, 3000, 2000, 2000, 2.0, 2.0 };
    window->property_->SetWindowLimits(windowLimits);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(sessionInfo, nullptr);
    window->hostSession_ = session;
    session->GetSessionProperty()->SetWindowLimits(windowLimits);

    // Test: valid window with session should successfully set aspect ratio
    const float ratio = 1.2;
    ASSERT_EQ(WMError::WM_OK, window->SetAspectRatio(ratio));
    ASSERT_EQ(ratio, session->GetAspectRatio());
}

/**
 * @tc.name: SetAspectRatio03
 * @tc.desc: Test SetAspectRatio returns WM_ERROR_INVALID_PARAM for invalid ratio values (INF, NaN, zero).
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

    // Test: window without persistentId should return WM_ERROR_INVALID_WINDOW
    auto ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);

    // Test: valid window should reject invalid ratio values
    windowSceneSessionImpl->property_->SetPersistentId(1);
    ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(MathHelper::NAG_INF);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(std::sqrt(-1.0));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = windowSceneSessionImpl->SetAspectRatio(0.0f);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);

    // Test: valid ratio value should succeed
    ret = windowSceneSessionImpl->SetAspectRatio(1.0f);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetAspectRatio04
 * @tc.desc: Test SetAspectRatio succeeds when window is in compatibility mode with proportional scale.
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

    // Test: compatibility mode with adapt to proportional scale should succeed
    sptr<CompatibleModeProperty> compatibleModeProperty = sptr<CompatibleModeProperty>::MakeSptr();
    compatibleModeProperty->SetIsAdaptToProportionalScale(true);
    property->SetCompatibleModeProperty(compatibleModeProperty);
    const float ratio = 1.5f;
    auto ret = windowSceneSessionImpl->SetAspectRatio(ratio);
    EXPECT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: ResetAspectRatio01
 * @tc.desc: Test ResetAspectRatio returns WM_ERROR_NULLPTR when hostSession is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResetAspectRatio01, TestSize.Level1)
{
    auto option = sptr<WindowOption>::MakeSptr();
    auto window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetAspectRatio(1.5f);

    // Test: hostSession_ is nullptr should return WM_ERROR_NULLPTR
    window->hostSession_ = nullptr;
    auto ret = window->ResetAspectRatio();
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    EXPECT_FLOAT_EQ(1.5f, window->property_->GetAspectRatio());
}

/**
 * @tc.name: ResetAspectRatio02
 * @tc.desc: Test ResetAspectRatio returns WM_ERROR_INVALID_OPERATION when SetAspectRatio fails.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResetAspectRatio02, TestSize.Level1)
{
    auto option = sptr<WindowOption>::MakeSptr();
    auto window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetAspectRatio(1.5f);
    SessionInfo sessionInfo;
    auto mockHostSession = sptr<SessionMocker>::MakeSptr(sessionInfo);

    // Test: hostSession_->SetAspectRatio fails should return WM_ERROR_INVALID_OPERATION
    EXPECT_CALL(*mockHostSession, SetAspectRatio(_))
        .Times(1).WillOnce(Return(WSError::WS_ERROR_IPC_FAILED));
    window->hostSession_ = mockHostSession;
    auto ret = window->ResetAspectRatio();
    EXPECT_EQ(WMError::WM_ERROR_INVALID_OPERATION, ret);
    EXPECT_FLOAT_EQ(1.5f, window->property_->GetAspectRatio());
}

/**
 * @tc.name: ResetAspectRatio03
 * @tc.desc: Test ResetAspectRatio succeeds and resets aspect ratio to 0.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, ResetAspectRatio03, TestSize.Level1)
{
    auto option = sptr<WindowOption>::MakeSptr();
    auto window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetAspectRatio(1.5f);
    SessionInfo sessionInfo;
    auto mockHostSession = sptr<SessionMocker>::MakeSptr(sessionInfo);

    // Test: successful reset should return WM_OK and set ratio to 0
    EXPECT_CALL(*mockHostSession, SetAspectRatio(_))
        .Times(1).WillOnce(Return(WSError::WS_OK));
    window->hostSession_ = mockHostSession;
    auto ret = window->ResetAspectRatio();
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_FLOAT_EQ(0.0f, window->property_->GetAspectRatio());
}

/**
 * @tc.name: SetWindowLimits01
 * @tc.desc: Test SetWindowLimits correctly sets and clamps window limits for app main window.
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
 * @tc.desc: Test SetWindowLimits with forceDecoupled flag for PC window UI type.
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
 * @tc.desc: Test SetWindowLimits returns WM_ERROR_INVALID_WINDOW for invalid window type.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits02");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    WindowLimits windowLimits = { 1000, 1000, 1000, 1000, 0.0f, 0.0f };

    // Test: invalid window type should return WM_ERROR_INVALID_WINDOW
    windowSceneSessionImpl->property_->SetWindowType(WindowType::APP_SUB_WINDOW_END);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
}

/**
 * @tc.name: SetWindowLimits03
 * @tc.desc: Test SetWindowLimits succeeds for dialog window type with valid session.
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

    // Test: dialog window type should succeed
    windowSceneSessionImpl->property_->SetWindowType(WindowType::WINDOW_TYPE_DIALOG);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_OK, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetWindowLimits04
 * @tc.desc: Test SetWindowLimits succeeds for APP_LAUNCHING window type with valid session.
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

    // Test: APP_LAUNCHING window type should succeed
    windowSceneSessionImpl->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_LAUNCHING);
    auto ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, false);
    EXPECT_EQ(WMError::WM_OK, ret);
    ret = windowSceneSessionImpl->SetWindowLimits(windowLimits, true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetWindowLimits05
 * @tc.desc: Test SetWindowLimits returns WM_ERROR_INVALID_CALLING when drag is disabled.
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

    // Test: APP_SUB_WINDOW_END type should return WM_ERROR_INVALID_CALLING
    windowSceneSessionImpl->property_->SetWindowType(WindowType::APP_SUB_WINDOW_END);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));

    // Test: BELOW_APP_SYSTEM_WINDOW_BASE type should succeed
    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_BASE);
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_OK, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));

    // Test: drag disabled should return WM_ERROR_INVALID_CALLING
    windowSceneSessionImpl->property_->SetDragEnabled(false);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, false));
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, windowSceneSessionImpl->SetWindowLimits(windowLimits, true));
}

/**
 * @tc.name: SetWindowLimits_Test_Diff_Unit
 * @tc.desc: Test SetWindowLimits correctly handles different pixel units (PX and VP).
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

    // Test: set window limits measured in px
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

    // Test: set window limits measured in vp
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
 * @tc.desc: Test CalculateNewLimitsByRatio with various ratio values and window types.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, CalculateNewLimitsByRatio01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("CalculateNewLimitsByRatio01");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    // Test: calculate limits with zero values
    WindowLimits newLimits = { 0, 0, 0, 0, 0.0, 0.0 };
    WindowLimits newLimitsVP = WindowLimits::DEFAULT_VP_LIMITS();
    WindowLimits customizedLimits = { 3, 3, 3, 3, 0.0, 0.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 0);
    EXPECT_EQ(newLimits.maxHeight_, 0);
    EXPECT_EQ(newLimits.minWidth_, 0);
    EXPECT_EQ(newLimits.minHeight_, 0);

    // Test: calculate limits with ratio 2.0
    newLimits = { 500, 500, 500, 500, 0.0, 0.0 };
    customizedLimits = { 3, 3, 3, 3, 2.0, 2.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 1000);
    EXPECT_EQ(newLimits.maxHeight_, 1000);
    EXPECT_EQ(newLimits.minWidth_, 6);
    EXPECT_EQ(newLimits.minHeight_, 6);

    // Test: calculate limits with ratio 1.0
    customizedLimits = { 3, 3, 3, 3, 1.0, 1.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 500);
    EXPECT_EQ(newLimits.maxHeight_, 500);
    EXPECT_EQ(newLimits.minWidth_, 3);
    EXPECT_EQ(newLimits.minHeight_, 3);

    // Test: UpdateAnimationFlagProperty for BELOW_APP_SYSTEM_WINDOW_END type
    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_END);
    auto ret = windowSceneSessionImpl->UpdateAnimationFlagProperty(true);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: CalculateNewLimitsByRatio02
 * @tc.desc: Test CalculateNewLimitsByRatio and UpdateAnimationFlagProperty for BELOW_APP_SYSTEM_WINDOW_BASE type.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, CalculateNewLimitsByRatio02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("CalculateNewLimitsByRatio02");
    sptr<WindowSceneSessionImpl> windowSceneSessionImpl = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    // Test: calculate limits with zero values
    WindowLimits newLimits = { 0, 0, 0, 0, 0.0, 0.0 };
    WindowLimits newLimitsVP = WindowLimits::DEFAULT_VP_LIMITS();
    WindowLimits customizedLimits = { 3, 3, 3, 3, 0.0, 0.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 0);
    EXPECT_EQ(newLimits.maxHeight_, 0);
    EXPECT_EQ(newLimits.minWidth_, 0);
    EXPECT_EQ(newLimits.minHeight_, 0);

    // Test: calculate limits with ratio 2.0
    newLimits = { 500, 500, 500, 500, 0.0, 0.0 };
    customizedLimits = { 3, 3, 3, 3, 2.0, 2.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 1000);
    EXPECT_EQ(newLimits.maxHeight_, 1000);
    EXPECT_EQ(newLimits.minWidth_, 6);
    EXPECT_EQ(newLimits.minHeight_, 6);

    // Test: calculate limits with ratio 1.0
    customizedLimits = { 3, 3, 3, 3, 1.0, 1.0 };
    windowSceneSessionImpl->CalculateNewLimitsByRatio(newLimits, newLimitsVP, customizedLimits);
    EXPECT_EQ(newLimits.maxWidth_, 500);
    EXPECT_EQ(newLimits.maxHeight_, 500);
    EXPECT_EQ(newLimits.minWidth_, 3);
    EXPECT_EQ(newLimits.minHeight_, 3);

    // Test: UpdateAnimationFlagProperty for BELOW_APP_SYSTEM_WINDOW_BASE type returns error
    windowSceneSessionImpl->property_->SetWindowType(WindowType::BELOW_APP_SYSTEM_WINDOW_BASE);
    auto ret = windowSceneSessionImpl->UpdateAnimationFlagProperty(true);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, ret);
}

/**
 * @tc.name: MoveToAsync01
 * @tc.desc: Test MoveToAsync returns error for PIP window and invalid window state.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, MoveToAsync01, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveToAsync01");
    option->SetWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    option->SetWindowType(WindowType::WINDOW_TYPE_PIP);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);

    // Test: PIP window type should return WM_ERROR_INVALID_WINDOW
    ASSERT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->MoveToAsync(10, 10));

    // Test: valid window with fullsreen mode should return WM_ERROR_INVALID_OP_IN_CUR_STATUS
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_OP_IN_CUR_STATUS, window->MoveToAsync(10, 10));
}

/**
 * @tc.name: MoveToAsync02
 * @tc.desc: Test MoveToAsync successfully moves floating toast window to specified position.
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

        // Test: move to position (500, 500)
        window->state_ = WindowState::STATE_SHOWN;
        ret = window->MoveToAsync(500, 500);
        EXPECT_EQ(WMError::WM_OK, ret);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(500, rect.posX_);
        EXPECT_EQ(500, rect.posY_);

        // Test: move to large position values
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
 * @tc.desc: Test ResizeAsync returns error for fullscreen PIP window.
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

    // Test: fullscreen PIP window should return WM_ERROR_INVALID_OP_IN_CUR_STATUS
    ASSERT_EQ(WMError::WM_ERROR_INVALID_OP_IN_CUR_STATUS, window->ResizeAsync(500, 500));
}

/**
 * @tc.name: ResizeAsync02
 * @tc.desc: Test ResizeAsync successfully resizes floating toast window within limits.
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

        // Test: resize within limits
        window->state_ = WindowState::STATE_SHOWN;
        ret = window->ResizeAsync(windowLimits.maxWidth_ - 100, windowLimits.maxHeight_ - 100);
        EXPECT_EQ(WMError::WM_OK, ret);
        rect = window->property_->GetWindowRect();
        EXPECT_EQ(windowLimits.maxWidth_ - 100, rect.width_);
        EXPECT_EQ(windowLimits.maxHeight_ - 100, rect.height_);

        // Test: resize exceeding limits should be clamped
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
 * @tc.desc: Test MoveTo succeeds for window in hidden state.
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

    // Test: MoveTo should succeed for window in hidden state
    ASSERT_EQ(WMError::WM_OK, windowSceneSession->MoveTo(2, 2));
}

/**
 * @tc.name: MoveTo02
 * @tc.desc: Test MoveTo for sub window with different parent window modes.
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

    // Test: sub window move should succeed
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

    // Test: sub window move with parent in SPLIT_SECONDARY mode
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_SECONDARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));

    // Test: sub window move with parent in SPLIT_PRIMARY mode
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_PRIMARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 5));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 5));
    ASSERT_EQ(WMError::WM_OK, window->Destroy(true));
}

/**
 * @tc.name: MoveTo03
 * @tc.desc: Test MoveTo for sub window when parent is in window session map.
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

    // Test: sub window move should succeed
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(2, 2));

    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("MoveTo02");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    // Add parent window to session map
    WindowSceneSessionImpl::windowSessionMap_.insert(std::make_pair(
        window->GetWindowName(), std::pair<uint64_t, sptr<WindowSessionImpl>>(window->GetWindowId(), window)));

    // Test: sub window move with parent in SPLIT_SECONDARY mode
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(3, 3));
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_SECONDARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 3));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(4, 4));

    // Test: sub window move with parent in SPLIT_PRIMARY mode
    window->property_->SetWindowMode(WindowMode::WINDOW_MODE_SPLIT_PRIMARY);
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 4));
    ASSERT_EQ(WMError::WM_OK, subWindow->MoveTo(5, 4));
    WindowSceneSessionImpl::windowSessionMap_.erase(window->GetWindowName());
}

/**
 * @tc.name: UpdateWindowModeForUITest01
 * @tc.desc: Test UpdateWindowModeForUITest for various window mode values.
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

    // Test: WINDOW_MODE_UNDEFINED should return WM_DO_NOTHING
    WMError res = window->UpdateWindowModeForUITest(static_cast<int32_t>(WindowMode::WINDOW_MODE_UNDEFINED));
    EXPECT_EQ(WMError::WM_DO_NOTHING, res);

    // Test: valid window modes should return WM_OK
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
 * @tc.desc: Test GetWindowLimits returns correct limits for PX and VP units.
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

    // Test: getWindowLimits measured in px
    WindowLimits windowSizeLimitsPx;
    EXPECT_EQ(window->GetWindowLimits(windowSizeLimitsPx, false), WMError::WM_OK);
    EXPECT_EQ(windowSizeLimitsPx.maxWidth_, windowLimitsPx.maxWidth_);
    EXPECT_EQ(windowSizeLimitsPx.maxHeight_, windowLimitsPx.maxHeight_);
    EXPECT_EQ(windowSizeLimitsPx.minWidth_, windowLimitsPx.minWidth_);
    EXPECT_EQ(windowSizeLimitsPx.minHeight_, windowLimitsPx.minHeight_);
    EXPECT_EQ(windowSizeLimitsPx.pixelUnit_, windowLimitsPx.pixelUnit_);

    // Test: getWindowLimits measured in vp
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
 * @tc.desc: Test FillWindowLimits fills correct limits for PX and VP units.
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

    // Test: fill limits with PX unit
    WindowLimits windowSizeLimitsPx;
    window->FillWindowLimits(windowSizeLimitsPx, PixelUnit::PX);
    EXPECT_EQ(windowSizeLimitsPx.maxWidth_, windowLimitsPx.maxWidth_);
    EXPECT_EQ(windowSizeLimitsPx.maxHeight_, windowLimitsPx.maxHeight_);
    EXPECT_EQ(windowSizeLimitsPx.minWidth_, windowLimitsPx.minWidth_);
    EXPECT_EQ(windowSizeLimitsPx.minHeight_, windowLimitsPx.minHeight_);
    EXPECT_EQ(windowSizeLimitsPx.pixelUnit_, windowLimitsPx.pixelUnit_);

    // Test: fill limits with VP unit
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
 * @tc.desc: Test GetAppHookWindowInfoFromServer with valid session.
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

    // Test: successful call should return WM_OK
    EXPECT_CALL(*session, GetAppHookWindowInfoFromServer(_))
        .Times(1).WillOnce(Return(WMError::WM_OK));
    WMError res = window->GetAppHookWindowInfoFromServer(hookWindowInfo);
    EXPECT_EQ(res, WMError::WM_OK);
}

/**
 * @tc.name: NotifyAppHookWindowInfoUpdated01
 * @tc.desc: Test NotifyAppHookWindowInfoUpdated returns WS_DO_NOTHING when hostSession is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, NotifyAppHookWindowInfoUpdated01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAppHookWindowInfoUpdated01");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    // Test: hostSession is nullptr should return WS_DO_NOTHING
    window->hostSession_ = nullptr;
    WSError res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_DO_NOTHING);
}

/**
 * @tc.name: NotifyAppHookWindowInfoUpdated02
 * @tc.desc: Test NotifyAppHookWindowInfoUpdated succeeds for main window with valid session.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, NotifyAppHookWindowInfoUpdated02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAppHookWindowInfoUpdated02");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    // Test: main window with valid session should return WS_OK
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    WSError res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_OK);
}

/**
 * @tc.name: NotifyAppHookWindowInfoUpdated03
 * @tc.desc: Test NotifyAppHookWindowInfoUpdated returns WS_DO_NOTHING for non-main window.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, NotifyAppHookWindowInfoUpdated03, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAppHookWindowInfoUpdated03");
    option->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    // Test: non-main window should return WS_DO_NOTHING
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    WSError res = window->NotifyAppHookWindowInfoUpdated();
    EXPECT_EQ(res, WSError::WS_DO_NOTHING);
}

/**
 * @tc.name: GetGlobalScaledRect
 * @tc.desc: Test GetGlobalScaledRect with hook window info configured.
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

    // Setup hook window info
    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);

    // Test: GetGlobalScaledRect should succeed and modify rect
    Rect globalScaledRect = { 0, 0, 800, 800 };
    EXPECT_CALL(*session, GetGlobalScaledRect(_)).Times(1).WillOnce(Return(WMError::WM_OK));
    WMError res = window->GetGlobalScaledRect(globalScaledRect);
    EXPECT_EQ(res, WMError::WM_OK);
    EXPECT_NE(globalScaledRect.width_, 800);
}

/**
 * @tc.name: UpdateWindowSizeLimits_AppMainWindow
 * @tc.desc: Test UpdateWindowSizeLimits for app main window sets non-minimum limits.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, UpdateWindowSizeLimits_AppMainWindow, TestSize.Level1)
{
    sptr<WindowOption> windowOption = sptr<WindowOption>::MakeSptr();
    windowOption->SetWindowName("UpdateWindowSizeLimits_AppMainWindow");
    sptr<MockWindowSceneSessionImpl> window = sptr<MockWindowSceneSessionImpl>::MakeSptr(windowOption);
    window->GetProperty()->SetPersistentId(1005);
    window->GetProperty()->SetDisplayId(0);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> sessionMocker = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = sessionMocker;
    EXPECT_CALL(*window, GetVirtualPixelRatio(_))
        .Times(1)
        .WillOnce(Return(3.25f));

    // Test: app main window should set non-minimum limits
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->UpdateWindowSizeLimits();
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minWidth_, 1);
    EXPECT_NE(window->GetProperty()->GetWindowLimits().minHeight_, 1);
}

/**
 * @tc.name: SetMinimumDimensions_UIExtension
 * @tc.desc: Test SetMinimumDimensions for UI_EXTENSION window type.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetMinimumDimensions_UIExtension, TestSize.Level1)
{
    sptr<WindowOption> windowOption = sptr<WindowOption>::MakeSptr();
    windowOption->SetWindowName("SetMinimumDimensions_UIExtension");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(windowOption);
    window->GetProperty()->SetPersistentId(1005);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> sessionMocker = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = sessionMocker;
    window->GetProperty()->SetWindowType(WindowType::WINDOW_TYPE_UI_EXTENSION);

    // Test: UI_EXTENSION window type should use floating minimum dimensions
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
 * @tc.name: SetAspectRatio_Boundary01
 * @tc.desc: Test SetAspectRatio with negative ratio value.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio_Boundary01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio_Boundary01");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);

    // Test: negative ratio value should be treated as invalid
    auto ret = window->SetAspectRatio(-1.0f);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);

    ret = window->SetAspectRatio(-0.1f);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
}

/**
 * @tc.name: SetAspectRatio_Boundary02
 * @tc.desc: Test SetAspectRatio with very large ratio value.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio_Boundary02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio_Boundary02");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);

    // Test: very large ratio value should be accepted (no upper limit defined)
    auto ret = window->SetAspectRatio(10000.0f);
    EXPECT_EQ(WMError::WM_OK, ret);

    ret = window->SetAspectRatio(100000.0f);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetAspectRatio_Boundary03
 * @tc.desc: Test SetAspectRatio with very small positive ratio values.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetAspectRatio_Boundary03, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetAspectRatio_Boundary03");
    sptr<WindowSceneSessionImpl> window = sptr<WindowSceneSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->property_->SetPersistentId(1);

    // Test: very small positive ratio should be accepted (not zero)
    auto ret = window->SetAspectRatio(0.001f);
    EXPECT_EQ(WMError::WM_OK, ret);

    ret = window->SetAspectRatio(0.0001f);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetWindowLimits_Boundary01
 * @tc.desc: Test SetWindowLimits with empty/min limits (all zeros).
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits_Boundary01, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits_Boundary01");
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

    // Test: zero limits should be clamped to system minimum values
    WindowLimits windowLimits = { 0, 0, 0, 0, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    WindowLimits resultLimits = window->property_->GetWindowLimits();
    EXPECT_NE(resultLimits.maxWidth_, 0);
    EXPECT_NE(resultLimits.maxHeight_, 0);
    EXPECT_NE(resultLimits.minWidth_, 0);
    EXPECT_NE(resultLimits.minHeight_, 0);
}

/**
 * @tc.name: SetWindowLimits_Boundary02
 * @tc.desc: Test SetWindowLimits with min greater than max (invalid configuration).
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits_Boundary02, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits_Boundary02");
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

    // Test: min > max should be handled (either clamped or swapped)
    WindowLimits windowLimits = { 100, 100, 1000, 1000, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    WindowLimits resultLimits = window->property_->GetWindowLimits();
    // min should not exceed max after processing
    EXPECT_LE(resultLimits.minWidth_, resultLimits.maxWidth_);
    EXPECT_LE(resultLimits.minHeight_, resultLimits.maxHeight_);
}

/**
 * @tc.name: SetWindowLimits_Boundary03
 * @tc.desc: Test SetWindowLimits with very large limit values.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplLayoutTest, SetWindowLimits_Boundary03, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetWindowLimits_Boundary03");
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

    // Test: very large values should be clamped to system maximum
    WindowLimits windowLimits = { UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, 0.0f, 0.0f };
    EXPECT_EQ(WMError::WM_OK, window->SetWindowLimits(windowLimits, false));
    WindowLimits resultLimits = window->property_->GetWindowLimits();
    EXPECT_NE(resultLimits.maxWidth_, UINT32_MAX);
    EXPECT_NE(resultLimits.maxHeight_, UINT32_MAX);
}
} // namespace
} // namespace Rosen
} // namespace OHOS
