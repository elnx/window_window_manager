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

// gtest
#include <gtest/gtest.h>
#include "ability_context_impl.h"
#include "ipc_skeleton.h"
#include "scene_board_judgement.h"
#include "window.h"
#include "window_manager.h"
#include "window_option.h"
#include "window_scene.h"
#include "common_test_utils.h"
#include "window_test_utils.h"
#include "wm_common.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "WindowAppFloatingWindowTest"};
}

class TestCameraFloatWindowChangedListener : public ICameraFloatWindowChangedListener {
public:
    uint32_t accessTokenId_ = 0;
    bool isShowing_ = false;
    void OnCameraFloatWindowChange(uint32_t accessTokenId, bool isShowing) override;
};

class WindowAppFloatingWindowTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;

    static inline float virtualPixelRatio_ = 1.0;
    static inline Rect displayRect_ {0, 0, 0, 0};
    static inline std::shared_ptr<AbilityRuntime::AbilityContext> abilityContext_ = nullptr;
    static sptr<TestCameraFloatWindowChangedListener> testCameraFloatWindowChangedListener_;
};

sptr<TestCameraFloatWindowChangedListener> WindowAppFloatingWindowTest::testCameraFloatWindowChangedListener_ =
    new TestCameraFloatWindowChangedListener();

void TestCameraFloatWindowChangedListener::OnCameraFloatWindowChange(uint32_t accessTokenId, bool isShowing)
{
    WLOGI("TestCameraFloatWindowChangedListener [%{public}u, %{public}u]", accessTokenId, isShowing);
    accessTokenId_ = accessTokenId;
    isShowing_ = isShowing;
}

void WindowAppFloatingWindowTest::SetUpTestCase()
{
    auto display = DisplayManager::GetInstance().GetDisplayById(0);
    ASSERT_TRUE((display != nullptr));
    displayRect_.width_ = display->GetWidth();
    displayRect_.height_ = display->GetHeight();
    WindowTestUtils::InitByDisplayRect(displayRect_);
    virtualPixelRatio_ = WindowTestUtils::GetVirtualPixelRatio(0);
}

void WindowAppFloatingWindowTest::TearDownTestCase()
{
}

void WindowAppFloatingWindowTest::SetUp()
{
    CommonTestUtils::GuaranteeFloatWindowPermission("wms_window_app_floating_window_test");
}

void WindowAppFloatingWindowTest::TearDown()
{
}

static sptr<WindowScene> CreateWindowScene()
{
    sptr<IWindowLifeCycle> listener = nullptr;
    WindowAppFloatingWindowTest::abilityContext_ = std::make_shared<AbilityRuntime::AbilityContextImpl>();

    sptr<WindowScene> scene = new WindowScene();
    scene->Init(0, WindowAppFloatingWindowTest::abilityContext_, listener);
    return scene;
}

static sptr<Window> CreateAppFloatingWindow(WindowType type, Rect rect, std::string name = "")
{
    sptr<WindowOption> option = new WindowOption();
    option->SetWindowType(type);
    option->SetWindowRect(rect);

    static int cnt = 0;
    std::string winName = (name == "") ? "FloatingWindowTest" + std::to_string(cnt++) : name;

    return Window::Create(winName, option, WindowAppFloatingWindowTest::abilityContext_);
}

static inline Rect GetRectWithVpr(int32_t x, int32_t y, uint32_t w, uint32_t h)
{
    auto vpr = WindowAppFloatingWindowTest::virtualPixelRatio_;
    return {x, y, static_cast<uint32_t>(w * vpr), static_cast<uint32_t>(h * vpr)};
}

/**
 * @tc.name: AppFloatingWindow01
 * @tc.desc: AppFloatingWindow life cycle
 * @tc.type: FUNC
 */
HWTEST_F(WindowAppFloatingWindowTest, AppFloatingWindow01, Function | MediumTest | Level2)
{
    sptr<WindowScene> scene = CreateWindowScene();
    ASSERT_NE(nullptr, scene);

    Rect fltWindRect = GetRectWithVpr(0, 0, 400, 600);
    sptr<Window> fltWin = CreateAppFloatingWindow(WindowType::WINDOW_TYPE_FLOAT, fltWindRect);
    ASSERT_NE(nullptr, fltWin);
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, scene->GoForeground());
    ASSERT_EQ(WMError::WM_OK, fltWin->Show());
    ASSERT_EQ(WMError::WM_OK, fltWin->Hide());
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, scene->GoForeground());
    ASSERT_EQ(WMError::WM_OK, fltWin->Destroy());
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, scene->GoDestroy());
}
