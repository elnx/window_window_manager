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

#include <gtest/gtest.h>
#include <pointer_event.h>

#include "display_manager.h"
#include "input_event.h"
#include "key_event.h"

#include "screen_manager.h"
#include "iremote_object_mocker.h"
#include "session/host/include/sub_session.h"
#include "session/host/include/main_session.h"
#include "session/host/include/scene_session.h"
#include "session/host/include/system_session.h"
#include "screen_session_manager_client/include/screen_session_manager_client.h"
#include <ui/rs_surface_node.h>
#include "wm_common.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace Rosen {

class SceneSessionTest7 : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void SceneSessionTest7::SetUpTestCase()
{
}

void SceneSessionTest7::TearDownTestCase()
{
}

void SceneSessionTest7::SetUp()
{
}

void SceneSessionTest7::TearDown()
{
}

namespace {

/**
 * @tc.name: CheckExtensionOnLockScreenToClose
 * @tc.desc: CheckExtensionOnLockScreenToClose
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, CheckExtensionOnLockScreenToClose, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "CheckExtensionOnLockScreenToClose";
    info.bundleName_ = "CheckExtensionOnLockScreenToClose";

    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    sptr<SceneSession> subSession = nullptr;
    bool result = session->AddSubSession(subSession);
    session->CheckExtensionOnLockScreenToClose();
    ASSERT_EQ(result, false);

    subSession = sptr<SceneSession>::MakeSptr(info, nullptr);
    result = session->AddSubSession(subSession);
    session->CheckExtensionOnLockScreenToClose();
    ASSERT_EQ(result, true);
}

/**
 * @tc.name: CloseExtensionSync
 * @tc.desc: CloseExtensionSync
 * @tc.type: FUNC
  */
HWTEST_F(SceneSessionTest7, CloseExtensionSync, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "CloseExtensionSync";
    info.bundleName_ = "CloseExtensionSync";

    UIExtensionTokenInfo tokenInfo;
    tokenInfo.abilityToken = nullptr;

    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    sptr<SceneSession> subSession = nullptr;
    bool result = session->AddSubSession(subSession);
    session->CloseExtensionSync(tokenInfo);
    ASSERT_EQ(result, false);

    subSession = sptr<SceneSession>::MakeSptr(info, nullptr);
    sptr<IRemoteObject> token = sptr<IRemoteObjectMocker>::MakeSptr();
    ASSERT_NE(nullptr, token);

    subSession->SetAbilityToken(token);
    tokenInfo.abilityToken = token;
    result = session->AddSubSession(subSession);
    session->CloseExtensionSync(tokenInfo);
    ASSERT_EQ(result, true);
}

/**
 * @tc.name: Foreground
 * @tc.desc: Foreground
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, Foreground, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "Foreground";
    info.bundleName_ = "Foreground";

    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    property->type_ = WindowType::APP_MAIN_WINDOW_BASE;
    session->SetCallingUid(-1);
    std::string token = "testToken";
    std::string token2 = "testToken2";
    session->SetClientIdentityToken(token2);
    auto result = session->Foreground(property, true);
    ASSERT_EQ(result, WSError::WS_OK);

    result = session->Foreground(property, true, token);
    ASSERT_EQ(result, WSError::WS_OK);

    session->SetCallingUid(1);
    result = session->Foreground(property, true);
    ASSERT_EQ(result, WSError::WS_OK);

    result = session->Foreground(property, true, token);
    ASSERT_EQ(result, WSError::WS_OK);
}

/**
 * @tc.name: CalcRectForStatusBar
 * @tc.desc: CalcRectForStatusBar
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, CalcRectForStatusBar, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "CalcRectForStatusBar";
    info.bundleName_ = "CalcRectForStatusBar";

    sptr<SceneSession::SpecificSessionCallback> callback =
        sptr<SceneSession::SpecificSessionCallback>::MakeSptr();
    EXPECT_NE(nullptr, callback);
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);

    GetSceneSessionVectorByTypeAndDisplayIdCallback func = [session](WindowType type, uint64_t displayId)->
        std::vector<sptr<SceneSession>>
    {
        std::vector<sptr<SceneSession>> vSession;
        vSession.push_back(session);
        return vSession;
    };
    callback->onGetSceneSessionVectorByTypeAndDisplayId_ = func;

    session = sptr<SceneSession>::MakeSptr(info, callback);
    uint32_t width = session->CalcRectForStatusBar().width_;
    uint32_t height = session->CalcRectForStatusBar().height_;
    EXPECT_EQ(width, 0);
    EXPECT_EQ(height, 0);
}

/**
 * @tc.name: SetMoveAvailableArea
 * @tc.desc: SetMoveAvailableArea
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, SetMoveAvailableArea, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "SetMoveAvailableArea";
    info.bundleName_ = "SetMoveAvailableArea";
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);

    auto result = session->SetMoveAvailableArea(100);
    ASSERT_EQ(result, WSError::WS_ERROR_INVALID_DISPLAY);
}

/**
 * @tc.name: GetScreenWidthAndHeightFromServer
 * @tc.desc: GetScreenWidthAndHeightFromServer
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, GetScreenWidthAndHeightFromServer, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "GetScreenWidthAndHeightFromServer";
    info.bundleName_ = "GetScreenWidthAndHeightFromServer";
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    session->SetScreenId(233);

    sptr<WindowSessionProperty> property = sptr<WindowSessionProperty>::MakeSptr();
    EXPECT_NE(property, nullptr);
    property->SetDisplayId(233);
    property->SetIsSystemKeyboard(true);

    sptr<ScreenSession> screenSession = sptr<ScreenSession>::MakeSptr();
    ASSERT_NE(screenSession, nullptr);
    screenSession->name_ = "testScreenSession";
    screenSession->screenId_ = 233;
    uint32_t screenWidth = 0;
    uint32_t screenHeight = 0;
    ScreenSessionManagerClient::GetInstance().screenSessionMap_.emplace(233, screenSession);
    auto result = session->GetScreenWidthAndHeightFromServer(property, screenWidth, screenHeight);
    ASSERT_EQ(result, true);

    PcFoldScreenManager::GetInstance().SetDisplayInfo(233, SuperFoldStatus::HALF_FOLDED);
    result = session->GetScreenWidthAndHeightFromServer(property, screenWidth, screenHeight);
    ASSERT_EQ(result, true);
}

/**
 * @tc.name: UpdateSessionRectPosYFromClient
 * @tc.desc: UpdateSessionRectPosYFromClient
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, UpdateSessionRectPosYFromClient, TestSize.Level2)
{
    SessionInfo info;
    DisplayId displayId = 233;
    info.abilityName_ = "UpdateSessionRectPosYFromClient";
    info.bundleName_ = "UpdateSessionRectPosYFromClient";
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    
    PcFoldScreenManager::GetInstance().UpdateFoldScreenStatus(0, SuperFoldStatus::HALF_FOLDED,
        { 0, 0, 2472, 1648 }, { 0, 1648, 2472, 1648 }, { 0, 1649, 2472, 40 });
    session->clientDisplayId_ = 233;
    WSRect rect = {0, 100, 100, 100};
    session->UpdateSessionRectPosYFromClient(SizeChangeReason::UNDEFINED, displayId, rect);
    EXPECT_EQ(rect.posY_, 100);
}

/**
 * @tc.name: GetAINavigationBarArea
 * @tc.desc: GetAINavigationBarArea
 * @tc.type: FUNC
 */
HWTEST_F(SceneSessionTest7, GetAINavigationBarArea, TestSize.Level2)
{
    SessionInfo info;
    info.abilityName_ = "GetAINavigationBarArea";
    info.bundleName_ = "GetAINavigationBarArea";
    sptr<SceneSession> session = sptr<SceneSession>::MakeSptr(info, nullptr);
    
    session->property_->SetWindowMode(WindowMode::WINDOW_MODE_PIP);
    WSRect rect;
    AvoidArea avoidArea;
    session->GetAINavigationBarArea(rect, avoidArea);
    ASSERT_EQ(session->GetWindowMode(), WindowMode::WINDOW_MODE_PIP);

    session->property_->SetWindowMode(WindowMode::WINDOW_MODE_UNDEFINED);
    session->property_->SetCompatibleModeInPc(true);
    session->GetAINavigationBarArea(rect, avoidArea);
    ASSERT_EQ(session->property_->GetCompatibleModeInPc(), true);

    session->property_->SetCompatibleModeInPc(false);
    session->specificCallback_ = sptr<SceneSession::SpecificSessionCallback>::MakeSptr();
    session->specificCallback_->onGetAINavigationBarArea_ = [](uint64_t displayId) {
        WSRect rect = {1, 1, 1, 1};
        return rect;
    };
    session->GetAINavigationBarArea(rect, avoidArea);
    ASSERT_EQ(session->property_->GetCompatibleModeInPc(), false);
}
} // namespace
} // namespace Rosen
} // namespace OHOS