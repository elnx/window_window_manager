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

#include "window_session_impl.h"

#include <gtest/gtest.h>

#include "ability_context_impl.h"
#include "display_info.h"
#include "mock_session.h"
#include "mock_uicontent.h"
#include "mock_window.h"
#include "parameters.h"
#include "scene_board_judgement.h"
#include "wm_common.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowSessionImplTest3 : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    sptr<WindowSessionImpl> window_;
};

void WindowSessionImplTest3::SetUpTestCase()
{
}

void WindowSessionImplTest3::TearDownTestCase()
{
}

void WindowSessionImplTest3::SetUp()
{
}

void WindowSessionImplTest3::TearDown()
{
    if (window_ != nullptr) {
        window_->Destroy();
    }
}

namespace {
/**
 * @brief Helper function to create a WindowSessionImpl for testing.
 */
sptr<WindowSessionImpl> CreateTestWindowSessionImpl(const std::string& name)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName(name);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    SessionInfo sessionInfo = {name, name, name};
    window->hostSession_ = sptr<SessionMocker>::MakeSptr(sessionInfo);
    return window;
}

/**
 * @tc.name: SetInputEventConsumer
 * @tc.desc: Verify that SetInputEventConsumer correctly assigns the input event consumer.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetInputEventConsumer, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetInputEventConsumer");
    ASSERT_NE(window_, nullptr);

    auto mockInputEventConsumer = std::make_shared<MockInputEventConsumer>();
    window_->SetInputEventConsumer(mockInputEventConsumer);
    ASSERT_EQ(window_->inputEventConsumer_, mockInputEventConsumer);
}

/**
 * @tc.name: SetContinueState
 * @tc.desc: Verify that SetContinueState handles valid and invalid parameters correctly.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetContinueState, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetContinueState");
    ASSERT_NE(window_, nullptr);

    int32_t validState = static_cast<int32_t>(ContinueState::CONTINUESTATE_INACTIVE);
    WMError ret = window_->SetContinueState(validState);
    ASSERT_EQ(ret, WMError::WM_OK);

    int32_t invalidState = -100;
    ret = window_->SetContinueState(invalidState);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);
}

/**
 * @tc.name: RegisterDisplayMoveListener
 * @tc.desc: Verify that RegisterDisplayMoveListener successfully registers the listener.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, RegisterDisplayMoveListener, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("RegisterDisplayMoveListener");
    ASSERT_NE(window_, nullptr);
 
    window_->displayMoveListeners_.clear();
    sptr<IDisplayMoveListener> displayMoveListener = sptr<MockIDisplayMoveListener>::MakeSptr();
    auto ret = window_->RegisterDisplayMoveListener(displayMoveListener);
    ASSERT_EQ(ret, WMError::WM_OK);

    auto& listeners = window_->displayMoveListeners_[window_->GetPersistentId()];
    ASSERT_EQ(listeners.size(), 1);
    ASSERT_EQ(listeners[0], displayMoveListener);
}

/**
 * @tc.name: RegisterWindowNoInteractionListener
 * @tc.desc: Verify RegisterWindowNoInteractionListener and UnregisterWindowNoInteractionListener behavior.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, RegisterWindowNoInteractionListener, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("RegisterWindowNoInteractionListener");
    ASSERT_NE(window_, nullptr);

    ASSERT_EQ(window_->RegisterWindowNoInteractionListener(nullptr), WMError::WM_ERROR_NULLPTR);
    ASSERT_EQ(window_->UnregisterWindowNoInteractionListener(nullptr), WMError::WM_ERROR_NULLPTR);

    sptr<IWindowNoInteractionListener> listener = sptr<MockIWindowNoInteractionListener>::MakeSptr();
    ASSERT_EQ(window_->RegisterWindowNoInteractionListener(listener), WMError::WM_OK);
    ASSERT_EQ(window_->UnregisterWindowNoInteractionListener(listener), WMError::WM_OK);
}

/**
 * @tc.name: GetAppForceLandscapeConfig
 * @tc.desc: Verify that GetAppForceLandscapeConfig returns the correct error and empty config
 *           when SceneBoard is enabled and hostSession is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, GetAppForceLandscapeConfig, Function | SmallTest | Level2)
{
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        GTEST_SKIP() << "SceneBoard is not enabled, skipping test.";
    }

    window_ = CreateTestWindowSessionImpl("GetAppForceLandscapeConfig");
    ASSERT_NE(window_, nullptr);

    AppForceLandscapeConfig config;
    window_->hostSession_ = nullptr;
    auto res = window_->GetAppForceLandscapeConfig(config);
    ASSERT_EQ(res, WMError::WM_ERROR_INVALID_WINDOW);
    ASSERT_EQ(config.mode_, 0);
    ASSERT_EQ(config.homePage_, "");
}

/**
 * @tc.name: VerifyWindowFocusState
 * @tc.desc: Verify that IsFocused behavior under different focus states.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, VerifyWindowFocusState, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("VerifyWindowFocusState");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    ASSERT_FALSE(window_->IsFocused());

    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    window_->UpdateFocus(true);
    ASSERT_TRUE(window_->IsFocused());
}

/**
 * @tc.name: IsNotifyInteractiveDuplicative
 * @tc.desc: Verify that IsNotifyInteractiveDuplicative correctly identifies duplicate notifications.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, IsNotifyInteractiveDuplicative, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("IsNotifyInteractiveDuplicative");
    ASSERT_NE(window_, nullptr);

    window_->hasFirstNotifyInteractive_ = true;
    window_->interactive_ = true;
    window_->NotifyForegroundInteractiveStatus(true);
    bool isDuplicative = window_->IsNotifyInteractiveDuplicative(true);
    ASSERT_TRUE(isDuplicative);
}

/**
 * @tc.name: SetMainWindowTopmost
 * @tc.desc: Verify that SetMainWindowTopmost returns WM_ERROR_INVALID_WINDOW when the session ID is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetMainWindowTopmost, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetMainWindowTopmost");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    auto ret = window_->SetMainWindowTopmost(true);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: GetRequestedOrientation
 * @tc.desc: Verify that GetRequestedOrientation returns UNSPECIFIED orientation when the session ID is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, GetRequestedOrientation, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("GetRequestedOrientation");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    auto orientation = window_->GetRequestedOrientation();
    ASSERT_EQ(orientation, Orientation::UNSPECIFIED);
}

/**
 * @tc.name: SetDecorVisible
 * @tc.desc: Verify that SetDecorVisible returns WM_ERROR_INVALID_WINDOW when the session ID is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetDecorVisible, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetDecorVisible");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    auto ret = window_->SetDecorVisible(true);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: SetWindowModal
 * @tc.desc: Verify that SetWindowModal returns appropriate error codes for different
 *           window states and configurations.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetWindowModal, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetWindowModal");
    ASSERT_NE(window_, nullptr);

    // Test with invalid session ID
    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    auto ret = window_->SetWindowModal(true);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);

    // Test with a non-main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    window_->windowSystemConfig_.windowUIType_ = WindowUIType::PC_WINDOW;
    ret = window_->SetWindowModal(true);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_CALLING);
}

/**
 * @tc.name: SetDecorButtonStyle
 * @tc.desc: Verify that SetDecorButtonStyle returns WM_ERROR_INVALID_WINDOW when the session ID is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetDecorButtonStyle, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetDecorButtonStyle");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    DecorButtonStyle decorButtonStyle;
    auto ret = window_->SetDecorButtonStyle(decorButtonStyle);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: GetDecorButtonStyle
 * @tc.desc: Verify that GetDecorButtonStyle returns WM_ERROR_INVALID_WINDOW when session ID is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, GetDecorButtonStyle, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("GetDecorButtonStyle");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    DecorButtonStyle decorButtonStyle;
    auto ret = window_->GetDecorButtonStyle(decorButtonStyle);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: RegisterMainWindowCloseListeners
 * @tc.desc: Verify that RegisterMainWindowCloseListeners returns correct error codes based on
 *           window type, state, and configuration.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, RegisterMainWindowCloseListeners, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("RegisterMainWindowCloseListeners");
    ASSERT_NE(window_, nullptr);
    sptr<IMainWindowCloseListener> listener = sptr<IMainWindowCloseListener>::MakeSptr();

    // Test with invalid session ID
    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    auto ret = window_->RegisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);

    // Test with a non-main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    ret = window_->RegisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_CALLING);

    // Test with a main window type and valid configuration
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    window_->windowSystemConfig_.windowUIType_ = WindowUIType::PC_WINDOW;
    ret = window_->RegisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: UnregisterMainWindowCloseListeners
 * @tc.desc: Verify UnregisterMainWindowCloseListeners behavior under various conditions.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, UnregisterMainWindowCloseListeners, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("UnregisterMainWindowCloseListeners");
    ASSERT_NE(window_, nullptr);

    // Test with invalid session ID
    window_->property_->SetPersistentId(INVALID_SESSION_ID);
    sptr<IMainWindowCloseListener> listener = sptr<IMainWindowCloseListener>::MakeSptr();
    ASSERT_NE(listener, nullptr);
    auto ret = window_->UnregisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_WINDOW);

    // Test with a non-main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    window_->property_->SetPersistentId(1);
    window_->windowSystemConfig_.windowUIType_ = WindowUIType::PC_WINDOW;
    window_->state_ = WindowState::STATE_CREATED;
    ret = window_->UnregisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_CALLING);

    // Test with a main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    ret = window_->UnregisterMainWindowCloseListeners(listener);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: RegisterSwitchFreeMultiWindowListener
 * @tc.desc: Verify the behavior of RegisterSwitchFreeMultiWindowListener with a non-main window type.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, RegisterSwitchFreeMultiWindowListener, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("RegisterSwitchFreeMultiWindowListener");
    ASSERT_NE(window_, nullptr);

    // Test with a non-main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    auto listener = sptr<ISwitchFreeMultiWindowListener>::MakeSptr();
    auto ret = window_->RegisterSwitchFreeMultiWindowListener(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_CALLING);
}

/**
 * @tc.name: UnregisterSwitchFreeMultiWindowListener
 * @tc.desc: Verify the behavior of UnregisterSwitchFreeMultiWindowListener with different window types.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, UnregisterSwitchFreeMultiWindowListener, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("UnregisterSwitchFreeMultiWindowListener");
    ASSERT_NE(window_, nullptr);

    auto listener = sptr<ISwitchFreeMultiWindowListener>::MakeSptr();

    // Test with a non-main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    auto ret = window_->UnregisterSwitchFreeMultiWindowListener(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_CALLING);

    // Test with a main window type
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    ret = window_->UnregisterSwitchFreeMultiWindowListener(listener);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: SetSplitButtonVisible
 * @tc.desc: Verify that SetSplitButtonVisible can be successfully called.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetSplitButtonVisible, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetSplitButtonVisible");
    ASSERT_NE(window_, nullptr);

    auto ret = window_->SetSplitButtonVisible(true);
    ASSERT_EQ(ret, WSError::WS_OK);
}

/**
 * @tc.name: NotifyNoInteractionTimeout
 * @tc.desc: Verify the behavior of NotifyNoInteractionTimeout when a null listener is provided.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, NotifyNoInteractionTimeout, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("NotifyNoInteractionTimeout");
    ASSERT_NE(window_, nullptr);

    IWindowNoInteractionListenerSptr listener = nullptr;
    auto ret = window_->NotifyNoInteractionTimeout(listener);
    ASSERT_EQ(ret, WSError::WS_ERROR_NULLPTR);
}

/**
 * @tc.name: IsVerticalOrientation
 * @tc.desc: Verify that IsVerticalOrientation correctly handles various orientation types.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, IsVerticalOrientation, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("IsVerticalOrientation");
    ASSERT_NE(window_, nullptr);

    std::vector<std::pair<Orientation, bool>> testCases = {
        {Orientation::VERTICAL, true},
        {Orientation::REVERSE_VERTICAL, true},
        {Orientation::SENSOR_VERTICAL, true},
        {Orientation::AUTO_ROTATION_PORTRAIT_RESTRICTED, true},
        {Orientation::USER_ROTATION_PORTRAIT, true},
        {Orientation::USER_ROTATION_PORTRAIT_INVERTED, true},
        {Orientation::UNSPECIFIED, false}
    };
    for (const auto& testCase : testCases) {
        auto ret = window_->IsVerticalOrientation(testCase.first);
        ASSERT_EQ(ret, testCase.second)
            << "Orientation: " << static_cast<uint32_t>(testCase.first) << ", Expected: " << testCase.second;
    }
}

/**
 * @tc.name: MarkProcessed
 * @tc.desc: Verify that MarkProcessed works correctly with a valid persistent ID.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, MarkProcessed, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("MarkProcessed");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    auto ret = window_->MarkProcessed(1);
    ASSERT_EQ(ret, WSError::WS_OK);
}

/**
 * @tc.name: UpdateRectForOtherReasonTask
 * @tc.desc: Verify that UpdateRectForOtherReasonTask behaves correctly under different scenarios.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, UpdateRectForOtherReasonTask, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("UpdateRectForOtherReasonTask");
    ASSERT_NE(window_, nullptr);

    Rect wmRect = { 0, 0, 0, 0 };
    Rect preRect = { 0, 0, 0, 0 };
    WindowSizeChangeReason wmReason = WindowSizeChangeReason::UNDEFINED;
    std::shared_ptr<RSTransaction> rsTransaction = nullptr;
    window_->lastSizeChangeReason_ = WindowSizeChangeReason::UNDEFINED;
    window_->postTaskDone_ = false;
    window_->UpdateRectForOtherReasonTask(wmRect, preRect, wmReason, rsTransaction);
    ASSERT_TRUE(window_->postTaskDone_);

    window_->UpdateRectForOtherReasonTask(wmRect, preRect, wmReason, rsTransaction);
    window_->postTaskDone_ = false;
    wmRect.posX_ = 1;
    window_->UpdateRectForOtherReasonTask(wmRect, preRect, wmReason, rsTransaction);
    ASSERT_TRUE(window_->postTaskDone_);

    window_->handler_ = nullptr;
    window_->postTaskDone_ = false;
    window_->UpdateRectForOtherReason(wmRect, preRect, wmReason, rsTransaction);
    ASSERT_TRUE(window_->postTaskDone_);
}

/**
 * @tc.name: CopyUniqueDensityParameter
 * @tc.desc: Verify that CopyUniqueDensityParameter correctly copies parameters from the parent window.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, CopyUniqueDensityParameter, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("CopyUniqueDensityParameter");
    ASSERT_NE(window_, nullptr);

    window_->useUniqueDensity_ = false;
    window_->virtualPixelRatio_ = 1.0f;
    window_->CopyUniqueDensityParameter(nullptr);
    ASSERT_FALSE(window_->useUniqueDensity_);

    auto parentWindow = CreateTestWindowSessionImpl("Parent");
    ASSERT_NE(parentWindow, nullptr);

    parentWindow->useUniqueDensity_ = true;
    parentWindow->virtualPixelRatio_ = 1.0f;
    window_->CopyUniqueDensityParameter(parentWindow);
    ASSERT_EQ(window_->useUniqueDensity_, parentWindow->useUniqueDensity_);
}

/**
 * @tc.name: SetRaiseByClickEnabled
 * @tc.desc: Verify that SetRaiseByClickEnabled behaves correctly when enabled.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetRaiseByClickEnabled, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetRaiseByClickEnabled");
    ASSERT_NE(window_, nullptr);

    window_->property_->parentPersistentId_ = 2;
    window_->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    window_->state_ = WindowState::STATE_SHOWN;
    window_->property_->SetPersistentId(1);
    auto ret = window_->SetRaiseByClickEnabled(true);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: SetSubWindowModal
 * @tc.desc: Verify the behavior of SetSubWindowModal when the device not support.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetSubWindowModal, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetSubWindowModal");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    window_->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    window_->windowSystemConfig_.windowUIType_ = WindowUIType::PHONE_WINDOW;
    window_->windowSystemConfig_.freeMultiWindowEnable_ = false;
    window_->windowSystemConfig_.freeMultiWindowSupport_ = false;

    // Test when device does not support
    auto ret = window_->SetSubWindowModal(true, ModalityType::APPLICATION_MODALITY);
    ASSERT_EQ(ret, WMError::WM_ERROR_DEVICE_NOT_SUPPORT);
}

/**
 * @tc.name: UpdateFrameLayoutCallbackIfNeeded
 * @tc.desc: Verify the behavior of UpdateFrameLayoutCallbackIfNeeded for different reasons.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, UpdateFrameLayoutCallbackIfNeeded, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("UpdateFrameLayoutCallbackIfNeeded");
    ASSERT_NE(window_, nullptr);

    // Test cases for different window size change reasons
    std::vector<std::pair<WindowSizeChangeReason, bool>> testCases = {
        {WindowSizeChangeReason::FULL_TO_SPLIT, true},
        {WindowSizeChangeReason::SPLIT_TO_FULL, true},
        {WindowSizeChangeReason::FULL_TO_FLOATING, true},
        {WindowSizeChangeReason::FLOATING_TO_FULL, true},
        {WindowSizeChangeReason::DRAG_END, false}
    };
    for (const auto& testCase : testCases) {
        window_->enableFrameLayoutFinishCb_ = false;
        window_->UpdateFrameLayoutCallbackIfNeeded(testCase.first);
        ASSERT_EQ(window_->enableFrameLayoutFinishCb_, testCase.second)
            << "Reason: " << static_cast<uint32_t>(testCase.first) << ", Expected: " << testCase.second;
    }

    // Specific test for freeMultiWindow support
    window_->windowSystemConfig_.freeMultiWindowEnable_ = true;
    window_->windowSystemConfig_.freeMultiWindowSupport_ = true;
    window_->enableFrameLayoutFinishCb_ = false;
    window_->UpdateFrameLayoutCallbackIfNeeded(WindowSizeChangeReason::DRAG_END);
    ASSERT_EQ(window_->enableFrameLayoutFinishCb_, true);
}

/**
 * @tc.name: SetRequestedOrientation
 * @tc.desc: Verify the behavior of SetRequestedOrientation for different orientations.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetRequestedOrientation, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetRequestedOrientation");
    ASSERT_NE(window_, nullptr);

    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    std::vector<Orientation> testCases = {
        Orientation::VERTICAL,
        Orientation::USER_ROTATION_PORTRAIT
    };
    for (const auto& orientation : testCases) {
        window_->SetRequestedOrientation(orientation);
        ASSERT_EQ(window_->GetRequestedOrientation(), orientation)
            << "Orientation: " << static_cast<uint32_t>(orientation);
    }
}

/**
 * @tc.name: SetTargetAPIVersion
 * @tc.desc: SetTargetAPIVersion
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetTargetAPIVersion, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetTargetAPIVersion start";
    window_ = GetTestWindowImpl("SetAPPWindowIcon");
    ASSERT_NE(window_, nullptr);
    uint32_t version = 14;
    window_->SetTargetAPIVersion(version);
    EXPECT_EQ(version, window_->GetTargetAPIVersion());
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetTargetAPIVersion end";
}

/**
 * @tc.name: SetAPPWindowIcon
 * @tc.desc: SetAPPWindowIcon
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, GetTargetAPIVersion, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: GetTargetAPIVersion start";
    window_ = GetTestWindowImpl("GetTargetAPIVersion");
    ASSERT_NE(window_, nullptr);
    EXPECT_EQ(0, window_->GetTargetAPIVersion());
    GTEST_LOG_(INFO) << "WindowSessionImplTest: GetTargetAPIVersion end";
}

/**
 * @tc.name: SetAPPWindowIcon
 * @tc.desc: Verify the behavior of SetAPPWindowIcon when the uiContent is null.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetAPPWindowIcon, Function | SmallTest | Level2)
{
    window_ = CreateTestWindowSessionImpl("SetAPPWindowIcon");
    ASSERT_NE(window_, nullptr);

    window_->uiContent_ = nullptr;
    auto icon = std::make_shared<Media::PixelMap>();
    auto ret = window_->SetAPPWindowIcon(icon);
    ASSERT_EQ(ret, WMError::WM_ERROR_NULLPTR);
}

/**
 * @tc.name: SetBackgroundColor
 * @tc.desc: SetBackgroundColor
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetBackgroundColor, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetBackgroundColor start";
    window_ = GetTestWindowImpl("SetBackgroundColor");
    ASSERT_NE(window_, nullptr);
    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_CREATED;
    std::string color = "";
    auto ret = window_->SetBackgroundColor(color);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    color = "#FF0000";
    ret = window_->SetBackgroundColor(color);
    ASSERT_EQ(ret, WMError::WM_ERROR_INVALID_OPERATION);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetBackgroundColor end";
}

/**
 * @tc.name: Find
 * @tc.desc: Find
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, Find, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: Find start";
    window_ = GetTestWindowImpl("Find");
    ASSERT_NE(window_, nullptr);
    window_->windowSessionMap_.clear();
    std::string name = "Find";
    sptr<WindowSessionImpl> window1 = GetTestWindowImpl("Find1");
    ASSERT_NE(window1, nullptr);
    window_->windowSessionMap_.insert(std::make_pair(name, std::make_pair(1, window1)));
    auto ret = window_->Find(name);
    ASSERT_NE(ret, nullptr);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: Find end";
}

/**
 * @tc.name: RegisterWindowTitleButtonRectChangeListener
 * @tc.desc: RegisterWindowTitleButtonRectChangeListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, RegisterWindowTitleButtonRectChangeListener, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: RegisterWindowTitleButtonRectChangeListener start";
    window_ = GetTestWindowImpl("RegisterWindowTitleButtonRectChangeListener");
    ASSERT_NE(window_, nullptr);
    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_SHOWN;
    window_->interactive_ = true;
    window_->hasFirstNotifyInteractive_ = true;
    window_->NotifyForegroundInteractiveStatus(true);

    sptr<IWindowTitleButtonRectChangedListener> listener = nullptr;
    auto ret = window_->RegisterWindowTitleButtonRectChangeListener(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_NULLPTR);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: RegisterWindowTitleButtonRectChangeListener end";
}

/**
 * @tc.name: GetUIContentWithId
 * @tc.desc: GetUIContentWithId
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, GetUIContentWithId, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: GetUIContentWithId start";
    window_ = GetTestWindowImpl("GetUIContentWithId");
    ASSERT_NE(window_, nullptr);
    window_->windowSessionMap_.clear();
    std::string name = "GetUIContentWithId";
    sptr<WindowSessionImpl> window1 = GetTestWindowImpl("GetUIContentWithId1");
    ASSERT_NE(window1, nullptr);
    window_->windowSessionMap_.insert(std::make_pair(name, std::make_pair(1, window1)));
    auto ret = window_->GetUIContentWithId(1);
    ASSERT_EQ(ret, nullptr);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: GetUIContentWithId end";
}

/**
 * @tc.name: UnregisterWindowRectChangeListener
 * @tc.desc: UnregisterWindowRectChangeListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, UnregisterWindowRectChangeListener, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: UnregisterWindowRectChangeListener start";
    window_ = GetTestWindowImpl("UnregisterWindowRectChangeListener");
    ASSERT_NE(window_, nullptr);
    window_->property_->SetPersistentId(1);
    window_->state_ = WindowState::STATE_SHOWN;
    window_->windowRectChangeListeners_.clear();
    sptr<IWindowRectChangeListener> listener = nullptr;
    auto ret = window_->UnregisterWindowRectChangeListener(listener);
    ASSERT_EQ(ret, WMError::WM_ERROR_NULLPTR);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: UnregisterWindowRectChangeListener end";
}

/**
 * @tc.name: IsFloatingWindowAppType
 * @tc.desc: IsFloatingWindowAppType
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, IsFloatingWindowAppType, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: IsFloatingWindowAppType start";
    window_ = GetTestWindowImpl("IsFloatingWindowAppType");
    ASSERT_NE(window_, nullptr);
    window_->property_->SetPersistentId(1);
    window_->property_->isFloatingWindowAppType_ = true;
    window_->state_ = WindowState::STATE_CREATED;
    auto ret = window_->IsFloatingWindowAppType();
    ASSERT_EQ(ret, true);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: IsFloatingWindowAppType end";
}

/**
 * @tc.name: SetWindowContainerColor
 * @tc.desc: SetWindowContainerColor
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest3, SetWindowContainerColor, Function | SmallTest | Level2)
{
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetWindowContainerColor start";
    window_ = GetTestWindowImpl("SetWindowContainerColor");
    ASSERT_NE(window_, nullptr);
    window_->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    window_->windowSystemConfig_.freeMultiWindowSupport_ = true;
    window_->windowSystemConfig_.isSystemDecorEnable_ = true;
    window_->windowSystemConfig_.windowUIType_ = WindowUIType::PHONE_WINDOW;
    std::string activeColor = "";
    std::string inactiveColor = "";
    auto ret = window_->SetWindowContainerColor(activeColor, inactiveColor);
    ASSERT_NE(ret, WMError::WM_ERROR_DEVICE_NOT_SUPPORT);
    GTEST_LOG_(INFO) << "WindowSessionImplTest: SetWindowContainerColor end";
}
}
} // namespace Rosen
} // namespace OHOS