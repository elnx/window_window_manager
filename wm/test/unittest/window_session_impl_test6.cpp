/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include "color_parser.h"
#include "mock_ability_context_impl.h"
#include "mock_session.h"
#include "mock_session_stub.h"
#include "mock_uicontent.h"
#include "mock_window.h"
#include "parameters.h"
#include "scene_board_judgement.h"
#include "window_helper.h"
#include "wm_common.h"
#include "window_session_impl.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
    std::string g_errLog;
    void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char* tag,
        const char* msg)
    {
        g_errLog += msg;
    }
}
static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;
class WindowSessionImplTest6 : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    void SetWindowSession();

    sptr<WindowSessionImpl> window_ = nullptr;
    static constexpr int32_t PERSISTENT_ID_ONE = 1;
    static constexpr int32_t PERSISTENT_ID_TWO = 2;
};

void WindowSessionImplTest6::SetUpTestCase() {}

void WindowSessionImplTest6::TearDownTestCase() {}

void WindowSessionImplTest6::SetUp()
{
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    window_ = sptr<WindowSessionImpl>::MakeSptr(option);
}

void WindowSessionImplTest6::TearDown()
{
    window_ = nullptr;
}

void WindowSessionImplTest6::SetWindowSession()
{
    ASSERT_NE(window_, nullptr);
    auto session = sptr<SessionStubMocker>::MakeSptr();
    window_->hostSession_ = session;
    window_->property_->persistentId_ = 1234;
}

namespace {
/**
 * @tc.name: IsDeviceTypeCapableFor
 * @tc.desc: IsDeviceTypeCapableFor
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest6, IsDeviceTypeCapableFor, Function | SmallTest | Level2)
{
    const std::string deviceType = "2in1";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("IsDeviceTypeCapableFor");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    auto context = std::make_shared<MockAbilityContextImpl>();
    window->context_ = context;
    context->hapModuleInfo_ = std::make_shared<AppExecFwk::HapModuleInfo>();
    context->hapModuleInfo_->deviceTypes = {"tablet"};
    EXPECT_EQ(window->IsDeviceTypeCapableFor(), false);
    context->hapModuleInfo_->deviceTypes = {"2in1"};
    EXPECT_EQ(window->IsDeviceTypeCapableFor(), true);
}

/**
 * @tc.name: GetDeviceFeatureCapableForCustomDensity
 * @tc.desc: GetDeviceFeatureCapableForCustomDensity
 * @tc.type: FUNC
 */
HWTEST_F(WindowSessionImplTest6, GetDeviceFeatureCapableForCustomDensity, Function | SmallTest | Level2)
{
    const std::string feature = "large";
    sptr<WindowOption> option = sptr<WindowOption>::MakeSptr();
    option->SetWindowName("GetDeviceFeatureCapableForCustomDensity");
    sptr<WindowSessionImpl> window = sptr<WindowSessionImpl>::MakeSptr(option);
    auto context = std::make_shared<MockAbilityContextImpl>();
    window->context_ = context;
    context->hapModuleInfo_ = std::make_shared<AppExecFwk::HapModuleInfo>();
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    std::string deviceType = system::GetParameter("const.product.devicetype", "");
    context->hapModuleInfo_->requiredDeviceFeatures = {{deviceType, {feature}}};

    window->property_->SetDisplayId(-1);
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    window->property_->SetDisplayId(0);
    auto display = SingletonContainer::Get<DisplayManager>().GetDisplayById(window->property_->GetDisplayId());
    auto displayInfo =  display->GetDisplayInfo();
    displayInfo->SetVirtualPixelRatio(2.75f);
    displayInfo->SetDefaultVirtualPixelRatio(2.5f);
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    displayInfo->SetDefaultVirtualPixelRatio(2.75f);

    std::string customDensity = system::GetParameter("const.window.appDensityScale", "");
    system::SetParameter("const.window.appDensityScale", "0.1");
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    system::SetParameter("const.window.appDensityScale", "5.0");
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    system::SetParameter("const.window.appDensityScale", "");
    EXPECT_FLOAT_EQ(window->GetDeviceFeatureCapableForCustomDensity(), 0);
    system::SetParameter("const.window.appDensityScale", customDensity);
}
} // namespace
} // namespace Rosen
} // namespace OHOS
