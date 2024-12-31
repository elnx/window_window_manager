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

#include <gtest/gtest.h>

#include "interfaces/include/ws_common.h"
#include "iremote_object_mocker.h"
#include "session/host/include/scene_session.h"
#include "session_info.h"
#include "session_manager.h"
#include "session_manager/include/scene_session_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
const std::string EMPTY_DEVICE_ID = "";
using ConfigItem = WindowSceneConfig::ConfigItem;
} // namespace
class SceneSessionManagerLayoutTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static bool gestureNavigationEnabled_;
    static ProcessGestureNavigationEnabledChangeFunc callbackFunc_;
    static sptr<SceneSessionManager> ssm_;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;
};

sptr<SceneSessionManager> SceneSessionManagerLayoutTest::ssm_ = nullptr;

bool SceneSessionManagerLayoutTest::gestureNavigationEnabled_ = true;
ProcessGestureNavigationEnabledChangeFunc SceneSessionManagerLayoutTest::callbackFunc_ =
    [](bool enable, const std::string& bundleName, GestureBackType type) { gestureNavigationEnabled_ = enable; };

void WindowChangedFuncTest(int32_t persistentId, WindowUpdateType type) {}

void ProcessStatusBarEnabledChangeFuncTest(bool enable) {}

void DumpRootSceneElementInfoFuncTest(const std::vector<std::string>& params, std::vector<std::string>& infos) {}

void SceneSessionManagerLayoutTest::SetUpTestCase()
{
    ssm_ = &SceneSessionManager::GetInstance();
}

void SceneSessionManagerLayoutTest::TearDownTestCase()
{
    ssm_ = nullptr;
}

void SceneSessionManagerLayoutTest::SetUp()
{
    ssm_->sceneSessionMap_.clear();
}

void SceneSessionManagerLayoutTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    ssm_->sceneSessionMap_.clear();
}

namespace {
/**
 * @tc.name: FlushUIParams
 * @tc.desc: FlushUIParams
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionManagerLayoutTest, FlushUIParams, Function | SmallTest | Level3)
{
    SessionInfo sessionInfo;
    sessionInfo.bundleName_ = "SceneSessionManagerLayoutTest";
    sessionInfo.abilityName_ = "FlushUIParams";
    sessionInfo.screenId_ = 1;
    ScreenId screenId = 2;
    std::unordered_map<int32_t, SessionUIParam> uiParams;
    uiParams.clear();
    sptr<SceneSession> sceneSession = sptr<SceneSession>::MakeSptr(sessionInfo, nullptr);
    ASSERT_NE(nullptr, sceneSession);
    ASSERT_NE(nullptr, sceneSession->property_);
    sceneSession->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    ASSERT_NE(nullptr, ssm_);
    ssm_->sceneSessionMap_.insert(std::make_pair(1, sceneSession));
    ssm_->FlushUIParams(screenId, std::move(uiParams));
    sceneSession->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_END);
    ssm_->FlushUIParams(screenId, std::move(uiParams));
}

/**
 * @tc.name: FlushUIParams01
 * @tc.desc: FlushUIParams
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionManagerLayoutTest, FlushUIParams01, Function | SmallTest | Level3)
{
    SessionInfo sessionInfo;
    sessionInfo.bundleName_ = "SceneSessionManagerLayoutTest";
    sessionInfo.abilityName_ = "FlushUIParams01";
    sessionInfo.screenId_ = 2;
    ScreenId screenId = 2;
    std::unordered_map<int32_t, SessionUIParam> uiParams;
    uiParams.clear();
    sptr<SceneSession> sceneSession = sptr<SceneSession>::MakeSptr(sessionInfo, nullptr);
    ASSERT_NE(nullptr, sceneSession);
    ASSERT_NE(nullptr, sceneSession->property_);
    sceneSession->property_->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    sceneSession->persistentId_ = 1;
    ASSERT_NE(nullptr, ssm_);
    ssm_->sceneSessionMap_.insert(std::make_pair(1, sceneSession));
    SessionUIParam sessionUIParam;
    uiParams.insert(std::make_pair(1, sessionUIParam));
    ssm_->FlushUIParams(screenId, std::move(uiParams));
    sessionInfo.screenId_ = -1ULL;
    ssm_->FlushUIParams(screenId, std::move(uiParams));
}
} // namespace
} // namespace Rosen
} // namespace OHOS