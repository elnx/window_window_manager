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
#include "mock_session_stub.h"
#include "mock_uicontent.h"
#include "mock_window.h"
#include "mock_uiext_session_permission.h"
#include "parameters.h"
#include "scene_board_judgement.h"
#include "window_accessibility_controller.h"
#include "window_helper.h"
#include "window_session_impl.h"
#include "window_scene_session_impl.h"
#include "wm_common.h"
#include "window_manager_hilog.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
    std::string g_errLog;
    void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char *tag,
        const char *msg)
    {
        g_errLog = msg;
    }
class WindowSceneSessionImplPatternTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    std::shared_ptr<AbilityRuntime::AbilityContext> abilityContext_;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 50000;
};

void WindowSceneSessionImplPatternTest::SetUpTestCase() {}

void WindowSceneSessionImplPatternTest::TearDownTestCase() {}

void WindowSceneSessionImplPatternTest::SetUp()
{
    abilityContext_ = std::make_shared<AbilityRuntime::AbilityContextImpl>();
}

void WindowSceneSessionImplPatternTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    abilityContext_ = nullptr;
}

namespace {

/**
 * @tc.name: FlushLayoutSize
 * @tc.desc: FlushLayoutSize
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneSessionImplPatternTest, FlushLayoutSize, TestSize.Level1)
{
#undef private
    GTEST_LOG_(INFO) << "WindowSceneSessionImplPatternTest: FlushLayoutSize start";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("FlushLayoutSize");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    window->property_->SetWindowType(WindowType::APP_SUB_WINDOW_BASE);
    int32_t width = 1320;
    int32_t height = 2710;
    WSRect rect = { 0, 0, width, height };
    window->FlushLayoutSize(width, height);

    window->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    window->windowSizeChanged_ = true;
    window->FlushLayoutSize(width, height);
    ASSERT_EQ(window->windowSizeChanged_, false);

    window->layoutRect_ = { 0, 0, 2710, 1320 };
    window->FlushLayoutSize(width, height);
    ASSERT_EQ(window->layoutRect_, rect);

    window->enableFrameLayoutFinishCb_ = true;
    window->FlushLayoutSize(width, height);
    ASSERT_EQ(window->enableFrameLayoutFinishCb_, false);

    GTEST_LOG_(INFO) << "WindowSceneSessionImplPatternTest: FlushLayoutSize end";
}


} // namespace
} // namespace Rosen
} // namespace OHOS