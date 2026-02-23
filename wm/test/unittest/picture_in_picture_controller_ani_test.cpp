/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include <gmock/gmock.h>
#include "ability_context_impl.h"
#include "ani.h"
#include "mock_session.h"
#include "parameters.h"
#include "picture_in_picture_controller_ani.h"
#include "picture_in_picture_option_ani.h"
#include "picture_in_picture_manager.h"
#include "window.h"
#include "window_session_impl.h"
#include "wm_common.h"
#include "xcomponent_controller.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class MockWindow : public Window {
public:
    MockWindow() {};
    ~MockWindow() {};
    MOCK_METHOD3(Show, WMError(uint32_t reason, bool withAnimation, bool withFocus));
    MOCK_METHOD1(Destroy, WMError(uint32_t reason));
    MOCK_METHOD0(NotifyPrepareClosePiPWindow, WMError());
    MOCK_METHOD4(SetAutoStartPiP, void(bool isAutoStart, uint32_t priority, uint32_t width, uint32_t height));
    MOCK_CONST_METHOD0(GetWindowState, WindowState());
};

class MockXComponentController : public XComponentController {
public:
    MockXComponentController() {}
    ~MockXComponentController() {}
    MOCK_METHOD2(GetGlobalPosition, XComponentControllerErrorCode(float& offsetX, float& offsetY));
    MOCK_METHOD2(GetSize, XComponentControllerErrorCode(float& width, float& height));
    MOCK_METHOD1(SetExtController,
        XComponentControllerErrorCode(std::shared_ptr<XComponentController> xComponentController));
    MOCK_METHOD1(ResetExtController,
        XComponentControllerErrorCode(std::shared_ptr<XComponentController> xComponentController));
};

class MockPictureInPictureControllerAni : public PictureInPictureControllerAni {
public:
    MockPictureInPictureControllerAni(sptr<PipOptionAni> pipOptionAni, sptr<Window> mainWindow, uint32_t mainWindowId,
        ani_env* env) : PictureInPictureControllerAni(pipOptionAni, mainWindow, mainWindowId, env) {}
    ~MockPictureInPictureControllerAni() = default;
    MOCK_METHOD1(GetNavigationController, NavigationController*(const std::string& navId));
};

class MockNavigationController : public NavigationController {
public:
    void SetInPIPMode(int32_t handle)
    {
        handle_ = handle;
    }

    void DeletePIPMode(int32_t handle)
    {
        handle_ = 0;
    }

    MOCK_METHOD0(IsNavDestinationInTopStack, bool());
    MOCK_METHOD0(GetTopHandle, int32_t());
public:
    int handle_ {0};
};

class PictureInPictureControllerAniTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;

    sptr<MockPictureInPictureControllerAni> pipControl_ {nullptr};
    std::shared_ptr<MockNavigationController> naviControl_ {nullptr};
};

void PictureInPictureControllerAniTest::SetUpTestCase()
{
}

void PictureInPictureControllerAniTest::TearDownTestCase()
{
}

void PictureInPictureControllerAniTest::SetUp()
{
    sptr<MockWindow> mw = sptr<MockWindow>::MakeSptr();
    sptr<PipOptionAni> option = sptr<PipOptionAni>::MakeSptr();
    uint32_t mainWindowId = 100;
    std::cout << "create sptr<MockPictureInPictureControllerAni>, start" << std::endl;
    pipControl_ = sptr<MockPictureInPictureControllerAni>::MakeSptr(option, mw, mainWindowId, nullptr);
    std::cout << "create sptr<MockPictureInPictureControllerAni>, finish" << std::endl;
    ASSERT_NE(nullptr, pipControl_);
    naviControl_ = std::make_shared<MockNavigationController>();
    ASSERT_NE(nullptr, naviControl_);
}

void PictureInPictureControllerAniTest::TearDown()
{
    pipControl_ = nullptr;
    naviControl_ = nullptr;
}

class MockPiPActiveStatus : public IPiPActiveStatusObserver {
public:
    void OnActiveStatusChange(const bool& status) override
    {
        return;
    }
};

namespace {
/**
 * @tc.name: ShowPictureInPictureWindow01
 * @tc.desc: ShowPictureInPictureWindow
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerAniTest, ShowPictureInPictureWindow01, TestSize.Level1)
{
    std::cout << "[test_case]ShowPictureInPictureWindow01, start" << std::endl;
    StartPipType startType = StartPipType::NULL_START;
    sptr<MockWindow> mw = new (std::nothrow) MockWindow();
    ASSERT_NE(nullptr, mw);
}

} // namespace
} // namespace Rosen
} // namespace OHOS
