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

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

#include "ability_context_impl.h"
#include "accessibility_event_info.h"
#include "color_parser.h"
#include "mock_session.h"
#include "mock_uicontent.h"
#include "mock_window.h"
#include "parameters.h"
#include "window_helper.h"
#include "window_session_impl.h"
#include "wm_common.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowSessionImplLayoutTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    std::shared_ptr<AbilityRuntime::AbilityContext> abilityContext_;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 50000;
};

void WindowSessionImplLayoutTest::SetUpTestCase() {}

void WindowSessionImplLayoutTest::TearDownTestCase() {}

void WindowSessionImplLayoutTest::SetUp()
{
    abilityContext_ = std::make_shared<AbilityRuntime::AbilityContextImpl>();
}

void WindowSessionImplLayoutTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    abilityContext_ = nullptr;
}

namespace {
sptr<WindowSessionImpl> GetTestWindowImpl(const std::string& name)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName(name);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    SessionInfo sessionInfo = { name, name, name };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);

    window->hostSession_ = session;
    return window;
}

template <typename TListener, typename MockListener> std::vector<sptr<TListener>> GetListenerList()
{
    std::vector<sptr<TListener>> listeners;
    sptr<TListener> listener = sptr<TListener>::MakeSptr();
    listeners.insert(listeners.begin(), listener);
    return listeners;
}

/**
 * @tc.name: UpdateRect_LargeRectDifference
 * @tc.desc: Test UpdateRect when current rect has large difference from new rect
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_LargeRectDifference, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_LargeRectDifference start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_LargeRectDifference");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 0;
    rect.posY_ = 0;
    rect.height_ = 50;
    rect.width_ = 50;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 200;
    rectW.width_ = 200;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::UNDEFINED;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_LargeRectDifference end";
}

/**
 * @tc.name: UpdateRect_SameHeight
 * @tc.desc: Test UpdateRect when current rect has same height as new rect
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_SameHeight, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_SameHeight start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_SameHeight");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 0;
    rect.posY_ = 0;
    rect.height_ = 50;
    rect.width_ = 50;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 50;
    rectW.width_ = 200;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::UNDEFINED;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_SameHeight end";
}

/**
 * @tc.name: UpdateRect_SameWidth
 * @tc.desc: Test UpdateRect when current rect has same width as new rect
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_SameWidth, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_SameWidth start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_SameWidth");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 0;
    rect.posY_ = 0;
    rect.height_ = 50;
    rect.width_ = 50;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 200;
    rectW.width_ = 50;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::UNDEFINED;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_SameWidth end";
}

/**
 * @tc.name: UpdateRect_UninitializedRect
 * @tc.desc: Test UpdateRect when current rect is uninitialized
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_UninitializedRect, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_UninitializedRect start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_UninitializedRect");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 0;
    rect.posY_ = 0;
    rect.height_ = 0;
    rect.width_ = 0;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 0;
    rectW.width_ = 0;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::ROTATION;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_UninitializedRect end";
}

/**
 * @tc.name: UpdateRect_WithRotationReason
 * @tc.desc: Test UpdateRect with rotation reason
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_WithRotationReason, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_WithRotationReason start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_WithRotationReason");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 0;
    rect.posY_ = 0;
    rect.height_ = 50;
    rect.width_ = 50;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 50;
    rectW.width_ = 50;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::ROTATION;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_WithRotationReason end";
}

/**
 * @tc.name: SetResizeByDragEnabled_InvalidWindow
 * @tc.desc: Test SetResizeByDragEnabled with invalid window
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled_InvalidWindow, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled_InvalidWindow");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_ERROR_INVALID_WINDOW);
}

/**
 * @tc.name: SetResizeByDragEnabled_ValidWindow
 * @tc.desc: Test SetResizeByDragEnabled with valid window
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled_ValidWindow, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled_ValidWindow");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;
    window->state_ = WindowState::STATE_CREATED;
    ASSERT_FALSE(window->IsWindowSessionInvalid());
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_OK);
    ASSERT_EQ(true, window->property_->GetDragEnabled());
}

/**
 * @tc.name: SetResizeByDragEnabled_AppSubWindow
 * @tc.desc: Test SetResizeByDragEnabled with APP_SUB_WINDOW_BASE type
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled_AppSubWindow, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled_AppSubWindow");
    option->SetSubWindowDecorEnable(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_OK);
}

/**
 * @tc.name: SetResizeByDragEnabled_AppMainWindow
 * @tc.desc: Test SetResizeByDragEnabled with APP_MAIN_WINDOW_BASE type
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled_AppMainWindow, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled_AppMainWindow");
    option->SetSubWindowDecorEnable(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_OK);
}

/**
 * @tc.name: SetResizeByDragEnabled_SystemSubWindow
 * @tc.desc: Test SetResizeByDragEnabled with SYSTEM_SUB_WINDOW_BASE type
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled_SystemSubWindow, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled_SystemSubWindow");
    option->SetSubWindowDecorEnable(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->property_->SetWindowType(WindowType::SYSTEM_SUB_WINDOW_BASE);
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_ERROR_INVALID_TYPE);
}

/**
 * @tc.name: SetResizeByDragEnabled03
 * @tc.desc: SetResizeByDragEnabled and check the retCode
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetResizeByDragEnabled03, TestSize.Level0)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetResizeByDragEnabled03");
    option->SetSubWindowDecorEnable(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->property_->SetPersistentId(1);
    SessionInfo sessionInfo = { "CreateTestBundle", "CreateTestModule", "CreateTestAbility" };
    sptr<SessionMocker> session = sptr<SessionMocker>::MakeSptr(sessionInfo);
    window->hostSession_ = session;

    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    WMError retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_OK);

    window->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_OK);

    window->property_->SetWindowType(WindowType::SYSTEM_SUB_WINDOW_BASE);
    retCode = window->SetResizeByDragEnabled(true);
    ASSERT_EQ(retCode, WMError::WM_ERROR_INVALID_TYPE);
}

/**
 * @tc.name: UpdateViewportConfig_WithUniqueDensity
 * @tc.desc: Test UpdateViewportConfig with unique density enabled
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithUniqueDensity, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithUniqueDensity start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithUniqueDensity");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 0;
    rectW.width_ = 0;

    window->virtualPixelRatio_ = -1.0;
    window->useUniqueDensity_ = true;
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    window->UpdateViewportConfig(rectW, reason);
    ASSERT_EQ(window->virtualPixelRatio_, -1.0);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithUniqueDensity end";
}

/**
 * @tc.name: UpdateViewportConfig_WithDisplayId
 * @tc.desc: Test UpdateViewportConfig with display ID set
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithDisplayId, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithDisplayId start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithDisplayId");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 0;
    rectW.width_ = 0;

    window->virtualPixelRatio_ = -2.0;
    DisplayId displayId = 1;
    window->property_->SetDisplayId(displayId);
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    window->UpdateViewportConfig(rectW, reason);
    ASSERT_EQ(window->virtualPixelRatio_, -2.0);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithDisplayId end";
}

/**
 * @tc.name: UpdateViewportConfig_WithoutUniqueDensity
 * @tc.desc: Test UpdateViewportConfig without unique density
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithoutUniqueDensity, TestSize.Level0)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithoutUniqueDensity start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithoutUniqueDensity");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 500;
    rectW.width_ = 500;

    window->useUniqueDensity_ = false;
    DisplayId displayId = 0;
    window->property_->SetDisplayId(displayId);
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    window->UpdateViewportConfig(rectW, reason);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateViewportConfig_WithoutUniqueDensity end";
}

/**
 * @tc.name: UpdateViewportConfig_WithDisplayInfo
 * @tc.desc: Test UpdateViewportConfig with display info parameter
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithDisplayInfo, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithDisplayInfo");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 0;
    rectW.width_ = 0;
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    sptr<DisplayInfo> displayInfo = sptr<DisplayInfo>::MakeSptr();
    window->UpdateViewportConfig(rectW, reason, nullptr, displayInfo);
    Rect resultRect = window->property_->GetWindowRect();
    EXPECT_EQ(resultRect.posX_, rectW.posX_);
    EXPECT_EQ(resultRect.posY_, rectW.posY_);
}

/**
 * @tc.name: UpdateViewportConfig_WithWidthOnly
 * @tc.desc: Test UpdateViewportConfig with only width set
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithWidthOnly, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithWidthOnly");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 0;
    rectW.width_ = 10;
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    sptr<DisplayInfo> displayInfo = sptr<DisplayInfo>::MakeSptr();
    window->UpdateViewportConfig(rectW, reason, nullptr, displayInfo);
    Rect resultRect = window->property_->GetWindowRect();
    EXPECT_EQ(resultRect.width_, rectW.width_);
}

/**
 * @tc.name: UpdateViewportConfig_WithValidRect
 * @tc.desc: Test UpdateViewportConfig with valid rect dimensions
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateViewportConfig_WithValidRect, TestSize.Level1)
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateViewportConfig_WithValidRect");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 10;
    rectW.width_ = 10;
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    sptr<DisplayInfo> displayInfo = sptr<DisplayInfo>::MakeSptr();
    window->UpdateViewportConfig(rectW, reason, nullptr, displayInfo);
    Rect resultRect = window->property_->GetWindowRect();
    EXPECT_EQ(resultRect.width_, rectW.width_);
    EXPECT_EQ(resultRect.height_, rectW.height_);
}

/**
 * @tc.name: NotifySingleHandTransformChange_TestUIContent
 * @tc.desc: NotifySingleHandTransformChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifySingleHandTransformChange_TestUIContent, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifySingleHandTransformChange_TestUIContent start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifySingleHandTransformChange_TestUIContent");
    option->SetIsUIExtFirstSubWindow(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);
    std::string url = "";
    window->SetUIContentInner(
        url, nullptr, nullptr, WindowSetUIContentType::DEFAULT, BackupAndRestoreType::NONE, nullptr);
    SingleHandTransform testTransform;
    testTransform.posX = 100;
    window->NotifySingleHandTransformChange(testTransform);
    ASSERT_EQ(testTransform.posX, window->singleHandTransform_.posX);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifySingleHandTransformChange_TestUIContent end";
}

/**
 * @tc.name: NotifyTransformChange_WithNullUIContent
 * @tc.desc: Test NotifyTransformChange with null UI content
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyTransformChange_WithNullUIContent, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyTransformChange_WithNullUIContent start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyTransformChange_WithNullUIContent");
    option->SetIsUIExtFirstSubWindow(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Transform testTransform;
    window->uiContent_ = nullptr;
    window->SetNeedRenotifyTransform(true);
    window->NotifyTransformChange(testTransform);
    ASSERT_EQ(true, window->IsNeedRenotifyTransform());
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyTransformChange_WithNullUIContent end";
}

/**
 * @tc.name: NotifyTransformChange_WithValidUIContent
 * @tc.desc: Test NotifyTransformChange with valid UI content
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyTransformChange_WithValidUIContent, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyTransformChange_WithValidUIContent start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyTransformChange_WithValidUIContent");
    option->SetIsUIExtFirstSubWindow(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Transform testTransform;
    window->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    window->SetNeedRenotifyTransform(true);
    window->NotifyTransformChange(testTransform);
    ASSERT_EQ(false, window->IsNeedRenotifyTransform());
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyTransformChange_WithValidUIContent end";
}

/**
 * @tc.name: NotifyWindowStatusDidChange
 * @tc.desc: NotifyWindowStatusDidChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyWindowStatusDidChange, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyWindowStatusDidChange start";
    auto window = GetTestWindowImpl("NotifyWindowStatusDidChange");
    auto listeners = GetListenerList<IWindowStatusDidChangeListener, MockWindowStatusDidChangeListener>();
    EXPECT_NE(listeners.size(), 0);
    listeners.insert(listeners.begin(), nullptr);
    window->windowStatusDidChangeListeners_.insert({ window->GetPersistentId(), listeners });
    window->lastStatusWhenNotifyWindowStatusDidChange_.store(WindowStatus::WINDOW_STATUS_UNDEFINED);
    window->NotifyWindowStatusDidChange(WindowMode::WINDOW_MODE_FLOATING);
    EXPECT_EQ(window->lastStatusWhenNotifyWindowStatusDidChange_, WindowStatus::WINDOW_STATUS_FLOATING);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyWindowStatusDidChange end";
}

/**
 * @tc.name: NotifyWindowStatusDidChange_Test_Undefined
 * @tc.desc: NotifyWindowStatusDidChange test UNDEFINED
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyWindowStatusDidChange_Test_Undefined, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyWindowStatusDidChange_Test_Undefined start";
    auto window = GetTestWindowImpl("NotifyWindowStatusDidChange");
    auto listeners = GetListenerList<IWindowStatusDidChangeListener, MockWindowStatusDidChangeListener>();
    EXPECT_NE(listeners.size(), 0);
    window->windowStatusDidChangeListeners_.insert({ window->GetPersistentId(), listeners });
    window->lastStatusWhenNotifyWindowStatusDidChange_.store(WindowStatus::WINDOW_STATUS_FULLSCREEN);
    window->NotifyWindowStatusDidChange(WindowMode::WINDOW_MODE_UNDEFINED);
    EXPECT_EQ(window->lastStatusWhenNotifyWindowStatusDidChange_, WindowStatus::WINDOW_STATUS_UNDEFINED);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_WINDOW, window->Destroy());
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyWindowStatusDidChange_Test_Undefined end";
}

/**
 * @tc.name: NotifyAfterUIContentReady_WithValidUIContent
 * @tc.desc: Test NotifyAfterUIContentReady with valid UI content
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyAfterUIContentReady_WithValidUIContent, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyAfterUIContentReady_WithValidUIContent start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAfterUIContentReady_WithValidUIContent");
    option->SetIsUIExtFirstSubWindow(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);
    window->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    window->SetNeedRenotifyTransform(false);
    window->NotifyAfterUIContentReady();
    ASSERT_EQ(false, window->IsNeedRenotifyTransform());
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyAfterUIContentReady_WithValidUIContent end";
}

/**
 * @tc.name: NotifyAfterUIContentReady_MultipleCalls
 * @tc.desc: Test NotifyAfterUIContentReady with multiple calls
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyAfterUIContentReady_MultipleCalls, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyAfterUIContentReady_MultipleCalls start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyAfterUIContentReady_MultipleCalls");
    option->SetIsUIExtFirstSubWindow(true);
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);
    window->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    window->SetNeedRenotifyTransform(false);
    window->NotifyAfterUIContentReady();
    ASSERT_EQ(false, window->IsNeedRenotifyTransform());
    window->SetNeedRenotifyTransform(false);
    window->NotifyAfterUIContentReady();
    ASSERT_EQ(false, window->IsNeedRenotifyTransform());
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyAfterUIContentReady_MultipleCalls end";
}

/**
 * @tc.name: NotifyFirstValidLayoutUpdate_BothRectsZero
 * @tc.desc: Test NotifyFirstValidLayoutUpdate when both rects are zero
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyFirstValidLayoutUpdate_BothRectsZero, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_BothRectsZero start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyFirstValidLayoutUpdate_BothRectsZero");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Rect preRect = { 0, 0, 0, 0 };
    Rect newRect = { 0, 0, 0, 0 };
    window->isFirstValidLayoutUpdate_ = true;
    window->NotifyFirstValidLayoutUpdate(preRect, newRect);
    EXPECT_EQ(window->isFirstValidLayoutUpdate_, true);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_BothRectsZero end";
}

/**
 * @tc.name: NotifyFirstValidLayoutUpdate_PreRectValidNewRectZero
 * @tc.desc: Test NotifyFirstValidLayoutUpdate when preRect is valid but newRect is zero
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyFirstValidLayoutUpdate_PreRectValidNewRectZero, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_PreRectValidNewRectZero start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyFirstValidLayoutUpdate_PreRectValidNewRectZero");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Rect preRect = { 0, 0, 1000, 1000 };
    Rect newRect = { 0, 0, 0, 0 };
    window->isFirstValidLayoutUpdate_ = true;
    window->NotifyFirstValidLayoutUpdate(preRect, newRect);
    EXPECT_EQ(window->isFirstValidLayoutUpdate_, true);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_PreRectValidNewRectZero end";
}

/**
 * @tc.name: NotifyFirstValidLayoutUpdate_BothRectsValid
 * @tc.desc: Test NotifyFirstValidLayoutUpdate when both rects are valid
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyFirstValidLayoutUpdate_BothRectsValid, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_BothRectsValid start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyFirstValidLayoutUpdate_BothRectsValid");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Rect preRect = { 0, 0, 1000, 1000 };
    Rect newRect = { 0, 0, 1000, 1000 };
    window->isFirstValidLayoutUpdate_ = true;
    window->NotifyFirstValidLayoutUpdate(preRect, newRect);
    EXPECT_EQ(window->isFirstValidLayoutUpdate_, false);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_BothRectsValid end";
}

/**
 * @tc.name: NotifyFirstValidLayoutUpdate_AlreadyNotified
 * @tc.desc: Test NotifyFirstValidLayoutUpdate after first valid layout update
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, NotifyFirstValidLayoutUpdate_AlreadyNotified, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_AlreadyNotified start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("NotifyFirstValidLayoutUpdate_AlreadyNotified");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    Rect preRect = { 0, 0, 1000, 1000 };
    Rect newRect = { 0, 0, 1000, 1000 };
    window->isFirstValidLayoutUpdate_ = false;
    window->NotifyFirstValidLayoutUpdate(preRect, newRect);
    EXPECT_EQ(window->isFirstValidLayoutUpdate_, false);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: NotifyFirstValidLayoutUpdate_AlreadyNotified end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_Disabled
 * @tc.desc: Test HookWindowSizeByHookWindowInfo when hook window is disabled
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_Disabled, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_Disabled start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_Disabled");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = false;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, defaultSize);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_Disabled end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_SubWindow
 * @tc.desc: Test HookWindowSizeByHookWindowInfo with sub window type
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_SubWindow, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_SubWindow start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_SubWindow");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, defaultSize);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_SubWindow end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_DefaultRatio
 * @tc.desc: Test HookWindowSizeByHookWindowInfo with default hook ratio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_DefaultRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_DefaultRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_DefaultRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = HookWindowInfo::DEFAULT_WINDOW_SIZE_HOOK_RATIO;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, defaultSize);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_DefaultRatio end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_FullScreenInForceSplit
 * @tc.desc: Test HookWindowSizeByHookWindowInfo when full screen in force split
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_FullScreenInForceSplit, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_FullScreenInForceSplit start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_FullScreenInForceSplit");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = HookWindowInfo::DEFAULT_WINDOW_SIZE_HOOK_RATIO;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    window->isFullScreenInForceSplit_.store(true);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, defaultSize);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_FullScreenInForceSplit end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_Success
 * @tc.desc: Test HookWindowSizeByHookWindowInfo successfully hooks window size
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_Success, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_Success start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_Success");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_NE(rect.width_, defaultSize);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_Success end";
}

/**
 * @tc.name: SetLayoutTransform
 * @tc.desc: Test SetLayoutTransform function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetLayoutTransform, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetLayoutTransform");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Transform transform;
    transform.scaleX_ = 1.5f;
    transform.scaleY_ = 1.5f;
    window->SetLayoutTransform(transform);
    Transform result = window->GetLayoutTransform();
    EXPECT_EQ(result.scaleX_, transform.scaleX_);
    EXPECT_EQ(result.scaleY_, transform.scaleY_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform end";
}

/**
 * @tc.name: GetLayoutTransform_Default
 * @tc.desc: Test GetLayoutTransform with default transform
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, GetLayoutTransform_Default, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetLayoutTransform_Default start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetLayoutTransform_Default");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Transform result = window->GetLayoutTransform();
    EXPECT_EQ(result.scaleX_, 1.0f);
    EXPECT_EQ(result.scaleY_, 1.0f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetLayoutTransform_Default end";
}

/**
 * @tc.name: SetUniqueVirtualPixelRatio
 * @tc.desc: Test SetUniqueVirtualPixelRatio function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetUniqueVirtualPixelRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetUniqueVirtualPixelRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetUniqueVirtualPixelRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    bool useUniqueDensity = true;
    float virtualPixelRatio = 2.0f;
    window->SetUniqueVirtualPixelRatio(useUniqueDensity, virtualPixelRatio);
    EXPECT_EQ(window->useUniqueDensity_, useUniqueDensity);
    EXPECT_EQ(window->virtualPixelRatio_, virtualPixelRatio);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetUniqueVirtualPixelRatio end";
}

/**
 * @tc.name: GetVirtualPixelRatio
 * @tc.desc: Test GetVirtualPixelRatio function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, GetVirtualPixelRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetVirtualPixelRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetVirtualPixelRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->virtualPixelRatio_ = 1.5f;
    float result = window->GetVirtualPixelRatio();
    EXPECT_EQ(result, 1.5f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetVirtualPixelRatio end";
}

/**
 * @tc.name: UpdateDensity
 * @tc.desc: Test UpdateDensity function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateDensity, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateDensity start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateDensity");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->useUniqueDensity_ = true;
    window->virtualPixelRatio_ = 2.0f;
    window->UpdateDensity();
    EXPECT_EQ(window->useUniqueDensity_, true);
    EXPECT_EQ(window->virtualPixelRatio_, 2.0f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateDensity end";
}

/**
 * @tc.name: EnableDrag
 * @tc.desc: Test EnableDrag function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, EnableDrag, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: EnableDrag start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("EnableDrag");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSError result = window->EnableDrag(true);
    EXPECT_EQ(result, WSError::WS_OK);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: EnableDrag end";
}

/**
 * @tc.name: SetDragActivated
 * @tc.desc: Test SetDragActivated function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetDragActivated, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetDragActivated start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetDragActivated");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSError result = window->SetDragActivated(true);
    EXPECT_EQ(result, WSError::WS_OK);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetDragActivated end";
}

/**
 * @tc.name: SetEnableDragBySystem
 * @tc.desc: Test SetEnableDragBySystem function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetEnableDragBySystem, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetEnableDragBySystem start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetEnableDragBySystem");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSError result = window->SetEnableDragBySystem(true);
    EXPECT_EQ(result, WSError::WS_OK);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetEnableDragBySystem end";
}

/**
 * @tc.name: IsWindowDraggable
 * @tc.desc: Test IsWindowDraggable function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, IsWindowDraggable, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: IsWindowDraggable start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("IsWindowDraggable");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    bool result = window->IsWindowDraggable();
    EXPECT_FALSE(result);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: IsWindowDraggable end";
}

/**
 * @tc.name: GetCrossAxisState
 * @tc.desc: Test GetCrossAxisState function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, GetCrossAxisState, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetCrossAxisState start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetCrossAxisState");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    CrossAxisState result = window->GetCrossAxisState();
    EXPECT_EQ(result, CrossAxisState::STATE_INVALID);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetCrossAxisState end";
}

/**
 * @tc.name: SetNotifySizeChangeFlag
 * @tc.desc: Test SetNotifySizeChangeFlag function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetNotifySizeChangeFlag, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetNotifySizeChangeFlag start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetNotifySizeChangeFlag");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    window->SetNotifySizeChangeFlag(true);
    EXPECT_EQ(window->notifySizeChangeFlag_, true);
    window->SetNotifySizeChangeFlag(false);
    EXPECT_EQ(window->notifySizeChangeFlag_, false);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetNotifySizeChangeFlag end";
}

/**
 * @tc.name: GetGlobalScaledRectLocal
 * @tc.desc: Test GetGlobalScaledRectLocal function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, GetGlobalScaledRectLocal, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetGlobalScaledRectLocal start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetGlobalScaledRectLocal");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Rect result = window->GetGlobalScaledRectLocal();
    EXPECT_EQ(result.width_, 0);
    EXPECT_EQ(result.height_, 0);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetGlobalScaledRectLocal end";
}

/**
 * @tc.name: GetAppHookWindowInfo
 * @tc.desc: Test GetAppHookWindowInfo function
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, GetAppHookWindowInfo, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetAppHookWindowInfo start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetAppHookWindowInfo");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);

    HookWindowInfo result = window->GetAppHookWindowInfo();
    EXPECT_EQ(result.enableHookWindow, hookWindowInfo.enableHookWindow);
    EXPECT_EQ(result.widthHookRatio, hookWindowInfo.widthHookRatio);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: GetAppHookWindowInfo end";
}

/**
 * @tc.name: UpdateRect_NegativeCoordinates
 * @tc.desc: Test UpdateRect with negative coordinates
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_NegativeCoordinates, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_NegativeCoordinates start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_NegativeCoordinates");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = -100;
    rect.posY_ = -50;
    rect.height_ = 200;
    rect.width_ = 300;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 100;
    rectW.width_ = 100;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::UNDEFINED;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_NegativeCoordinates end";
}

/**
 * @tc.name: UpdateRect_LargeValues
 * @tc.desc: Test UpdateRect with large coordinate values
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, UpdateRect_LargeValues, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_LargeValues start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("UpdateRect_LargeValues");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    WSRect rect;
    rect.posX_ = 10000;
    rect.posY_ = 10000;
    rect.height_ = 4000;
    rect.width_ = 4000;

    Rect rectW;
    rectW.posX_ = 0;
    rectW.posY_ = 0;
    rectW.height_ = 100;
    rectW.width_ = 100;

    window->property_->SetWindowRect(rectW);
    SizeChangeReason reason = SizeChangeReason::UNDEFINED;
    WSError res = window->UpdateRect(rect, reason);
    ASSERT_EQ(res, WSError::WS_OK);

    Rect nowRect = window->property_->GetWindowRect();
    EXPECT_EQ(nowRect.posX_, rect.posX_);
    EXPECT_EQ(nowRect.posY_, rect.posY_);
    EXPECT_EQ(nowRect.width_, rect.width_);
    EXPECT_EQ(nowRect.height_, rect.height_);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: UpdateRect_LargeValues end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_ZeroRatio
 * @tc.desc: Test HookWindowSizeByHookWindowInfo with zero ratio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_ZeroRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_ZeroRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_ZeroRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 0.0f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, 0);
    EXPECT_EQ(rect.height_, 0);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_ZeroRatio end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_NegativeRatio
 * @tc.desc: Test HookWindowSizeByHookWindowInfo with negative ratio
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_NegativeRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_NegativeRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_NegativeRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = -0.5f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, 0);
    EXPECT_EQ(rect.height_, 0);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_NegativeRatio end";
}

/**
 * @tc.name: HookWindowSizeByHookWindowInfo_LargeRatio
 * @tc.desc: Test HookWindowSizeByHookWindowInfo with ratio greater than 1
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, HookWindowSizeByHookWindowInfo_LargeRatio, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_LargeRatio start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("HookWindowSizeByHookWindowInfo_LargeRatio");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetPersistentId(2025);

    HookWindowInfo hookWindowInfo;
    hookWindowInfo.enableHookWindow = true;
    hookWindowInfo.widthHookRatio = 2.0f;
    window->SetAppHookWindowInfo(hookWindowInfo);
    window->property_->SetWindowType(WindowType::WINDOW_TYPE_APP_MAIN_WINDOW);
    const uint32_t defaultSize = 800;
    Rect rect = { 0, 0, defaultSize, defaultSize };
    window->HookWindowSizeByHookWindowInfo(rect);
    EXPECT_EQ(rect.width_, 1600);
    EXPECT_EQ(rect.height_, 1600);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: HookWindowSizeByHookWindowInfo_LargeRatio end";
}

/**
 * @tc.name: SetLayoutTransform_ZeroScale
 * @tc.desc: Test SetLayoutTransform with zero scale
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetLayoutTransform_ZeroScale, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_ZeroScale start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetLayoutTransform_ZeroScale");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Transform transform;
    transform.scaleX_ = 0.0f;
    transform.scaleY_ = 0.0f;
    window->SetLayoutTransform(transform);
    Transform result = window->GetLayoutTransform();
    EXPECT_EQ(result.scaleX_, 0.0f);
    EXPECT_EQ(result.scaleY_, 0.0f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_ZeroScale end";
}

/**
 * @tc.name: SetLayoutTransform_NegativeScale
 * @tc.desc: Test SetLayoutTransform with negative scale
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetLayoutTransform_NegativeScale, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_NegativeScale start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetLayoutTransform_NegativeScale");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Transform transform;
    transform.scaleX_ = -1.5f;
    transform.scaleY_ = -2.0f;
    window->SetLayoutTransform(transform);
    Transform result = window->GetLayoutTransform();
    EXPECT_EQ(result.scaleX_, -1.5f);
    EXPECT_EQ(result.scaleY_, -2.0f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_NegativeScale end";
}

/**
 * @tc.name: SetLayoutTransform_LargeScale
 * @tc.desc: Test SetLayoutTransform with large scale values
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplLayoutTest, SetLayoutTransform_LargeScale, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_LargeScale start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("SetLayoutTransform_LargeScale");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);

    Transform transform;
    transform.scaleX_ = 100.0f;
    transform.scaleY_ = 100.0f;
    window->SetLayoutTransform(transform);
    Transform result = window->GetLayoutTransform();
    EXPECT_EQ(result.scaleX_, 100.0f);
    EXPECT_EQ(result.scaleY_, 100.0f);
    GTEST_LOG_(INFO) << "WindowSessionImplLayoutTest: SetLayoutTransform_LargeScale end";
}
}
} // namespace Rosen
} // namespace OHOS
