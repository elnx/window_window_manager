/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

//gtest
#include <gtest/gtest.h>
#include "window_test_utils.h"

using namespace testing;
using namespace testing::est;

namespace OHOS {
namespace Rosen {
using Utils = WindowTestUtils;

class WindowStatusChangeTest : public testing::Test
{
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    std::vector<sptr<Window>> activeWindows_;
    Utils::TestWindowInfo windowInfo_;

private:
    static constexpr uint32_t TEST_SLEEP_S = 1; // test sleep time
};

void WindowStatusChangeTest::SetUpTestCase() {
    // Setup code here
}

void WindowStatusChangeTest::TearDownTestCase() {
    // Teardown code here
}

void WindowStatusChangeTest::SetUp()
{
    windowInfo_ = {
        .name = "",
        .rect = Utils::customAppRect_,
        .type = WindowType::WINDOW_TYPE_APP_MAIN_WINDOW,
        .mode = WindowMode::WINDOW_MODE_FLOATING,
        .needAvoid = true,
        .parentLimit = false,
        .parentId = INVALID_WINDOW_ID,
    };

    activeWindows_.clear();
}

void WindowStatusChangeTest::TearDown()
{
    while(!activeWindows_.empty())
    {
        ASSERT_EQ( WMError::WE_OK, activeWindows_.back()->Destroy() );
        activeWindows_.pop_back();
    }
}

namespace {
    /**
     * @tc.name: ChangeWindowStatus01
     * @tc.desc: one FLOATING MainWindow, maximize recover minimize
     * @tc.type: FUNC
     */
HWTEST_F(WindowStatusChangeTest, ChangeWindowStatus01, Function | MediumTest | Level3)
{
    windowInfo_.name = "Window1";
    windowInfo_.type = WindowType::WINDOW_TYPE_APP_MAIN_WINDOW;
    WindowInfo_.mode = WindowMode::WINDOW_MODE_FLOATING;
    const sptr<Window>& testWindow = Utils::CreateTestWindow(windowInfo_);
    if (testWindow == nullptr){
        return;
    }
    activeWindows_.push_back(testWindow);

    ASSERT_EQ( WMError::WM_OK, testWindow->Show() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, testWindow->GetWindowState() );

    ASSERT_EQ( WMError::WM_OK, testWindow->Maximize() );
    sleep(TEST_SLEEP_S);
    //maximize_method1:
    ASSERT_EQ( WindowMode::WINDOW_MODE_FULLSCREEN, testWindow->GetMode() );
    //maximize_method2:
    ASSERT_EQ( true, testWindow->GetImmersiveModeEnabledState() );
    //maximize_method3:
    WindowStatus windowStatus;
    ASSERT_EQ( WMError::WM_OK, testWindow->GetWindowStatus(windowStatus) );
    ASSERT_EQ( WindowStatus::WINDOW_STATUS_MAXIMIZE, windowStatus);

    ASSERT_EQ( WMError::WM_OK, testWindow->Recover() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, testWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, testWindow->Minimize() );
    sleep(TEST_SLEEP_S);
    ASSERT_NE( WindowState::STATE_SHOWN, testWindow->GetWindowState() );
}

    /**
     * @tc.name: ChangeWindowStatus02
     * @tc.desc: one FLOATING SubWindow, maximize recover minimize
     * @tc.type: FUNC
     */
HWTEST_F(WindowStatusChangeTest, ChangeWindowStatus02, Function | MediumTest | Level3)
{
    windowInfo_.name = "Window2";
    windowInfo_.type = WindowType::WINDOW_TYPE_APP_SUB_WINDOW;
    WindowInfo_.mode = WindowMode::WINDOW_MODE_FLOATING;
    const sptr<Window>& testWindow = Utils::CreateTestWindow(windowInfo_);
    if (testWindow == nullptr){
        return;
    }
    activeWindow_.push_back(testWindow);

    ASSERT_EQ( WMError::WM_OK, testWindow->Show() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, testWindow->GetWindowState() );

    ASSERT_EQ( WMError::WM_ERROR_INVALID_PARAM, testWindow->Maximize() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, testWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, testWindow->Recover() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, testWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, testWindow->Minimize());
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, testWindow->GetWindowState() );
}

    /**
     * @tc.name: ChangeWindowStatus03
     * @tc.desc: two Window, maximize recover minimize
     * @tc.type: FUNC
     */
HWTEST_F(WindowStatusChangeTest, ChangeWindowStatus03, Function | MediumTest | Level3)
{
    windowInfo_.name = "Window3.Main";
    windowInfo_.type = WindowType::WINDOW_TYPE_APP_MAIN_WINDOW;
    WindowInfo_.mode = WindowMode::WINDOW_MODE_FLOATING;
    const sptr<Window>& mainWindow = Utils::CreateTestWindow(windowInfo_);
    if (mainWindow == nullptr){
        return;
    }
    activeWindow_.push_back(mainWindow);
    ASSERT_EQ( WMError::WM_OK, mainWindow->Show() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, mainWindow->GetWindowState() );

    windowInfo_.name = "Window3.sub";
    windowInfo_.type = WindowType::WINDOW_TYPE_APP_SUB_WINDOW;
    WindowInfo_.mode = WindowMode::WINDOW_MODE_FLOATING;
    const sptr<Window>& subWindow = Utils::CreateTestWindow(windowInfo_);
    if (subWindow == nullptr){
        return;
    }
    activeWindow_.push_back(subWindow);
    ASSERT_EQ( WMError::WM_OK, subWindow->Show() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, subWindow->GetWindowState() );

    ASSERT_EQ( WMError::WM_OK, mainWindow->Maximize() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FULLSCREEN, mainWindow->GetMode() );

    ASSERT_EQ( WMError::WM_ERROR_INVALID_PARAM, subWindow->Maximize() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, subWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, mainWindow->Recover() );
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, mainWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, subWindow->Recover());
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowMode::WINDOW_MODE_FLOATING, subWindow->GetMode() );

    ASSERT_EQ( WMError::WM_OK, mainWindow->Minimize());
    sleep(TEST_SLEEP_S);
    ASSERT_NE( WindowState::STATE_SHOWN, mainWindow->GetWindowState() );

    ASSERT_EQ( WMError::WM_OK, subWindow->Minimize());
    sleep(TEST_SLEEP_S);
    ASSERT_EQ( WindowState::STATE_SHOWN, subWindow->GetWindowState() );
}

}

}//namespace Rosen
}//namespace OHOSs