/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "modifier_render_thread/rs_modifiers_draw_thread.h"
#include "window_impl.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowImplListenerNewTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
    sptr<WindowImpl> window_;
};

void WindowImplListenerNewTest::SetUpTestCase() {}

void WindowImplListenerNewTest::TearDownTestCase()
{
#ifdef RS_ENABLE_VK
    RSModifiersDrawThread::Destroy();
#endif
}

void WindowImplListenerNewTest::SetUp()
{
    sptr<WindowOption> option = new WindowOption();
    option->SetWindowName("WindowTestListener");
    window_ = new WindowImpl(option);
}

void WindowImplListenerNewTest::TearDown()
{
    window_ = nullptr;
}

namespace {
/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister001, TestSize.Level1)
{
    sptr<IWindowLifeCycle> windowLifeCycle = new IWindowLifeCycle();
    window_->RegisterLifeCycleListener(windowLifeCycle);
    EXPECT_EQ(window_->lifecycleListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterLifeCycleListener(windowLifeCycle);
    EXPECT_EQ(window_->lifecycleListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister002, TestSize.Level1)
{
    sptr<IWindowChangeListener> windowChangeListener = new IWindowChangeListener();
    window_->RegisterWindowChangeListener(windowChangeListener);
    EXPECT_EQ(window_->windowChangeListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterWindowChangeListener(windowChangeListener);
    EXPECT_EQ(window_->windowChangeListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister003, TestSize.Level1)
{
    sptr<IAvoidAreaChangedListener> avoidAreaChangedListener = new IAvoidAreaChangedListener();
    window_->RegisterAvoidAreaChangeListener(avoidAreaChangedListener);
    EXPECT_EQ(window_->avoidAreaChangeListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterAvoidAreaChangeListener(avoidAreaChangedListener);
    EXPECT_EQ(window_->avoidAreaChangeListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister004, TestSize.Level1)
{
    sptr<IWindowDragListener> windowDragListener = new IWindowDragListener();
    window_->RegisterDragListener(windowDragListener);
    EXPECT_EQ(window_->windowDragListeners_.size(), 1);
    window_->UnregisterDragListener(windowDragListener);
    EXPECT_EQ(window_->windowDragListeners_.size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister005, TestSize.Level1)
{
    sptr<IDisplayMoveListener> displayMoveListener = new IDisplayMoveListener();
    window_->RegisterDisplayMoveListener(displayMoveListener);
    EXPECT_EQ(window_->displayMoveListeners_.size(), 1);
    window_->UnregisterDisplayMoveListener(displayMoveListener);
    EXPECT_EQ(window_->displayMoveListeners_.size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister006, TestSize.Level1)
{
    sptr<IOccupiedAreaChangeListener> occupiedAreaChangeListener = new IOccupiedAreaChangeListener();
    window_->RegisterOccupiedAreaChangeListener(occupiedAreaChangeListener);
    EXPECT_EQ(window_->occupiedAreaChangeListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterOccupiedAreaChangeListener(occupiedAreaChangeListener);
    EXPECT_EQ(window_->occupiedAreaChangeListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister007, TestSize.Level1)
{
    sptr<ITouchOutsideListener> touchOutsideListener = new ITouchOutsideListener();
    window_->RegisterTouchOutsideListener(touchOutsideListener);
    EXPECT_EQ(window_->touchOutsideListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterTouchOutsideListener(touchOutsideListener);
    EXPECT_EQ(window_->touchOutsideListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister008, TestSize.Level1)
{
    sptr<IScreenshotListener> screenshotListener = new IScreenshotListener();
    window_->RegisterScreenshotListener(screenshotListener);
    EXPECT_EQ(window_->screenshotListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterScreenshotListener(screenshotListener);
    EXPECT_EQ(window_->screenshotListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister, TestSize.Level1)
{
    sptr<IDialogTargetTouchListener> dialogTargetTouchListener = new IDialogTargetTouchListener();
    window_->RegisterDialogTargetTouchListener(dialogTargetTouchListener);
    EXPECT_EQ(window_->dialogTargetTouchListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterDialogTargetTouchListener(dialogTargetTouchListener);
    EXPECT_EQ(window_->dialogTargetTouchListeners_[window_->GetWindowId()].size(), 0);
}

/**
 * @tc.name: InterfacesRegisterUnregister02
 * @tc.desc: test all interfaces listener
 * @tc.type: FUNC
 */
HWTEST_F(WindowImplListenerNewTest, InterfacesRegisterUnregister02, TestSize.Level1)
{
    sptr<IScreenshotAppEventListener> screenshotAppEventListener = new IScreenshotAppEventListener();
    window_->RegisterScreenshotAppEventListener(screenshotAppEventListener);
    EXPECT_EQ(window_->screenshotAppEventListeners_[window_->GetWindowId()].size(), 1);
    window_->UnregisterScreenshotAppEventListener(screenshotAppEventListener);
    EXPECT_EQ(window_->screenshotAppEventListeners_[window_->GetWindowId()].size(), 0);
}
} // namespace
} // namespace Rosen
} // namespace OHOS
