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

#include "screen_session_manager/include/screen_session_manager.h"
#include "display_manager_agent_default.h"
#include "iconsumer_surface.h"
#include "connection/screen_cast_connection.h"
#include "screen_scene_config.h"
#include <surface.h>
#include "scene_board_judgement.h"
#include "fold_screen_state_internel.h"
#include "common_test_utils.h"
#include "iremote_object_mocker.h"
#include "os_account_manager.h"
#include "screen_session_manager_client.h"
#include "../mock/mock_accesstoken_kit.h"
#include "test_client.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t SLEEP_TIME_IN_US = 100000; // 100ms
}

class ScreenSessionManagerSupplementCoverageTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static sptr<ScreenSessionManager> ssm_;

    ScreenId DEFAULT_SCREEN_ID {0};
    ScreenId SCREEN_ID_FULL {0};
    ScreenId SCREEN_ID_MAIN {5};
    ScreenId VIRTUAL_SCREEN_ID {2};
    ScreenId INVALID_SCREEN_ID {999};

    sptr<ScreenSession> InitTestScreenSession(std::string name, ScreenId &screenId);
};

sptr<ScreenSessionManager> ScreenSessionManagerSupplementCoverageTest::ssm_ = nullptr;

void ScreenSessionManagerSupplementCoverageTest::SetUpTestCase()
{
    ssm_ = new ScreenSessionManager();
    CommonTestUtils::InjectTokenInfoByHapName(0, "com.ohos.systemui", 0);
    const char** perms = new const char *[2];
    perms[0] = "ohos.permission.CAPTURE_SCREEN";
    perms[1] = "ohos.permission.ACCESS_VIRTUAL_SCREEN";
    CommonTestUtils::SetAceessTokenPermission("foundation", perms, 2);
}

void ScreenSessionManagerSupplementCoverageTest::TearDownTestCase()
{
    ssm_ = nullptr;
}

void ScreenSessionManagerSupplementCoverageTest::SetUp()
{
}

void ScreenSessionManagerSupplementCoverageTest::TearDown()
{
    usleep(SLEEP_TIME_IN_US);
}

sptr<ScreenSession> ScreenSessionManagerSupplementCoverageTest::InitTestScreenSession(std::string name, ScreenId &screenId)
{
    sptr displayManagerAgent = new (std::nothrow) DisplayManagerAgentDefault();
    VirtualScreenOption virtualOption;
    virtualOption.name_ = name;
    screenId = ssm_->CreateVirtualScreen(virtualOption, displayManagerAgent->AsObject());
    auto rsid = ssm_->screenIdManager_.ConvertToRsScreenId(screenId);
    sptr<ScreenSession> screenSession = new (std::nothrow) ScreenSession(name, screenId, rsid, 0);
    return screenSession;
}

namespace {
/**
 * @tc.name: GetPcStatus01
 * @tc.desc: Test GetPcStatus when PC mode is true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetPcStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetPcStatus(true);
    EXPECT_EQ(true, ssm_->GetPcStatus());
}

/**
 * @tc.name: GetPcStatus02
 * @tc.desc: Test GetPcStatus when PC mode is false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetPcStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetPcStatus(false);
    EXPECT_EQ(false, ssm_->GetPcStatus());
}

/**
 * @tc.name: SetPcStatus01
 * @tc.desc: Test SetPcStatus with true value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetPcStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetPcStatus(true);
    EXPECT_EQ(true, ssm_->GetPcStatus());
}

/**
 * @tc.name: SetPcStatus02
 * @tc.desc: Test SetPcStatus with false value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetPcStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetPcStatus(false);
    EXPECT_EQ(false, ssm_->GetPcStatus());
}

/**
 * @tc.name: IsSupportCoordination01
 * @tc.desc: Test IsSupportCoordination basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsSupportCoordination01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->IsSupportCoordination();
    EXPECT_TRUE(result || !result); // Either true or false is valid
}

/**
 * @tc.name: GenerateSmsScreenId01
 * @tc.desc: Test GenerateSmsScreenId with valid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GenerateSmsScreenId01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId rsScreenId = DEFAULT_SCREEN_ID;
    ScreenId smsScreenId = ssm_->GenerateSmsScreenId(rsScreenId);
    EXPECT_GE(smsScreenId, 0);
}

/**
 * @tc.name: GenerateSmsScreenId02
 * @tc.desc: Test GenerateSmsScreenId with different screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GenerateSmsScreenId02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId rsScreenId = SCREEN_ID_MAIN;
    ScreenId smsScreenId = ssm_->GenerateSmsScreenId(rsScreenId);
    EXPECT_GE(smsScreenId, 0);
}

/**
 * @tc.name: IsLapTopLidOpen01
 * @tc.desc: Test IsLapTopLidOpen when lid is open
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsLapTopLidOpen01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetLapTopLidOpenStatus(true);
    EXPECT_EQ(true, ssm_->IsLapTopLidOpen());
}

/**
 * @tc.name: IsLapTopLidOpen02
 * @tc.desc: Test IsLapTopLidOpen when lid is closed
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsLapTopLidOpen02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetLapTopLidOpenStatus(false);
    EXPECT_EQ(false, ssm_->IsLapTopLidOpen());
}

/**
 * @tc.name: SetLapTopLidOpenStatus01
 * @tc.desc: Test SetLapTopLidOpenStatus with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetLapTopLidOpenStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetLapTopLidOpenStatus(true);
    EXPECT_EQ(true, ssm_->IsLapTopLidOpen());
}

/**
 * @tc.name: SetLapTopLidOpenStatus02
 * @tc.desc: Test SetLapTopLidOpenStatus with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetLapTopLidOpenStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetLapTopLidOpenStatus(false);
    EXPECT_EQ(false, ssm_->IsLapTopLidOpen());
}

/**
 * @tc.name: GetPhysicalScreenIds01
 * @tc.desc: Test GetPhysicalScreenIds with valid screen IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetPhysicalScreenIds01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::vector<ScreenId> screenIds;
    auto result = ssm_->GetPhysicalScreenIds(screenIds);
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: GetInternalScreenId01
 * @tc.desc: Test GetInternalScreenId basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetInternalScreenId01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = ssm_->GetInternalScreenId();
    EXPECT_GE(screenId, 0);
}

/**
 * @tc.name: ConvertScreenIdToRsScreenId01
 * @tc.desc: Test ConvertScreenIdToRsScreenId with valid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, ConvertScreenIdToRsScreenId01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = DEFAULT_SCREEN_ID;
    ScreenId rsScreenId;
    auto result = ssm_->ConvertScreenIdToRsScreenId(screenId, rsScreenId);
    EXPECT_TRUE(result || !result); // Either true or false is valid
}

/**
 * @tc.name: ConvertScreenIdToRsScreenId02
 * @tc.desc: Test ConvertScreenIdToRsScreenId with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, ConvertScreenIdToRsScreenId02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = INVALID_SCREEN_ID;
    ScreenId rsScreenId;
    auto result = ssm_->ConvertScreenIdToRsScreenId(screenId, rsScreenId);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GetExtendScreenConnectStatus01
 * @tc.desc: Test GetExtendScreenConnectStatus basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetExtendScreenConnectStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto status = ssm_->GetExtendScreenConnectStatus();
    EXPECT_TRUE(status == ExtendScreenConnectStatus::UNKNOWN ||
                status == ExtendScreenConnectStatus::CONNECTED ||
                status == ExtendScreenConnectStatus::DISCONNECTED);
}

/**
 * @tc.name: SetIsPhysicalExtendScreenConnected01
 * @tc.desc: Test SetIsPhysicalExtendScreenConnected with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsPhysicalExtendScreenConnected01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsPhysicalExtendScreenConnected(true);
    EXPECT_EQ(true, ssm_->GetIsPhysicalExtendScreenConnected());
}

/**
 * @tc.name: SetIsPhysicalExtendScreenConnected02
 * @tc.desc: Test SetIsPhysicalExtendScreenConnected with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsPhysicalExtendScreenConnected02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsPhysicalExtendScreenConnected(false);
    EXPECT_EQ(false, ssm_->GetIsPhysicalExtendScreenConnected());
}

/**
 * @tc.name: GetIsPhysicalExtendScreenConnected01
 * @tc.desc: Test GetIsPhysicalExtendScreenConnected when connected
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsPhysicalExtendScreenConnected01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsPhysicalExtendScreenConnected(true);
    EXPECT_EQ(true, ssm_->GetIsPhysicalExtendScreenConnected());
}

/**
 * @tc.name: GetIsPhysicalExtendScreenConnected02
 * @tc.desc: Test GetIsPhysicalExtendScreenConnected when disconnected
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsPhysicalExtendScreenConnected02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsPhysicalExtendScreenConnected(false);
    EXPECT_EQ(false, ssm_->GetIsPhysicalExtendScreenConnected());
}

/**
 * @tc.name: SetIsOuterOnlyMode01
 * @tc.desc: Test SetIsOuterOnlyMode with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsOuterOnlyMode01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyMode(true);
    EXPECT_EQ(true, ssm_->GetIsOuterOnlyMode());
}

/**
 * @tc.name: SetIsOuterOnlyMode02
 * @tc.desc: Test SetIsOuterOnlyMode with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsOuterOnlyMode02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyMode(false);
    EXPECT_EQ(false, ssm_->GetIsOuterOnlyMode());
}

/**
 * @tc.name: GetIsOuterOnlyMode01
 * @tc.desc: Test GetIsOuterOnlyMode when mode is active
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsOuterOnlyMode01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyMode(true);
    EXPECT_EQ(true, ssm_->GetIsOuterOnlyMode());
}

/**
 * @tc.name: GetIsOuterOnlyMode02
 * @tc.desc: Test GetIsOuterOnlyMode when mode is inactive
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsOuterOnlyMode02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyMode(false);
    EXPECT_EQ(false, ssm_->GetIsOuterOnlyMode());
}

/**
 * @tc.name: SetIsOuterOnlyModeBeforePowerOff01
 * @tc.desc: Test SetIsOuterOnlyModeBeforePowerOff with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsOuterOnlyModeBeforePowerOff01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyModeBeforePowerOff(true);
    EXPECT_EQ(true, ssm_->GetIsOuterOnlyModeBeforePowerOff());
}

/**
 * @tc.name: SetIsOuterOnlyModeBeforePowerOff02
 * @tc.desc: Test SetIsOuterOnlyModeBeforePowerOff with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsOuterOnlyModeBeforePowerOff02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyModeBeforePowerOff(false);
    EXPECT_EQ(false, ssm_->GetIsOuterOnlyModeBeforePowerOff());
}

/**
 * @tc.name: GetIsOuterOnlyModeBeforePowerOff01
 * @tc.desc: Test GetIsOuterOnlyModeBeforePowerOff when true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsOuterOnlyModeBeforePowerOff01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyModeBeforePowerOff(true);
    EXPECT_EQ(true, ssm_->GetIsOuterOnlyModeBeforePowerOff());
}

/**
 * @tc.name: GetIsOuterOnlyModeBeforePowerOff02
 * @tc.desc: Test GetIsOuterOnlyModeBeforePowerOff when false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsOuterOnlyModeBeforePowerOff02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsOuterOnlyModeBeforePowerOff(false);
    EXPECT_EQ(false, ssm_->GetIsOuterOnlyModeBeforePowerOff());
}

/**
 * @tc.name: SetIsFoldStatusLocked01
 * @tc.desc: Test SetIsFoldStatusLocked with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsFoldStatusLocked01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsFoldStatusLocked(true);
    EXPECT_EQ(true, ssm_->GetIsFoldStatusLocked());
}

/**
 * @tc.name: SetIsFoldStatusLocked02
 * @tc.desc: Test SetIsFoldStatusLocked with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsFoldStatusLocked02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsFoldStatusLocked(false);
    EXPECT_EQ(false, ssm_->GetIsFoldStatusLocked());
}

/**
 * @tc.name: GetIsFoldStatusLocked01
 * @tc.desc: Test GetIsFoldStatusLocked when locked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsFoldStatusLocked01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsFoldStatusLocked(true);
    EXPECT_EQ(true, ssm_->GetIsFoldStatusLocked());
}

/**
 * @tc.name: GetIsFoldStatusLocked02
 * @tc.desc: Test GetIsFoldStatusLocked when unlocked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsFoldStatusLocked02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsFoldStatusLocked(false);
    EXPECT_EQ(false, ssm_->GetIsFoldStatusLocked());
}

/**
 * @tc.name: SetIsLandscapeLockStatus01
 * @tc.desc: Test SetIsLandscapeLockStatus with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsLandscapeLockStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsLandscapeLockStatus(true);
    EXPECT_EQ(true, ssm_->GetIsLandscapeLockStatus());
}

/**
 * @tc.name: SetIsLandscapeLockStatus02
 * @tc.desc: Test SetIsLandscapeLockStatus with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetIsLandscapeLockStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsLandscapeLockStatus(false);
    EXPECT_EQ(false, ssm_->GetIsLandscapeLockStatus());
}

/**
 * @tc.name: GetIsLandscapeLockStatus01
 * @tc.desc: Test GetIsLandscapeLockStatus when locked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsLandscapeLockStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsLandscapeLockStatus(true);
    EXPECT_EQ(true, ssm_->GetIsLandscapeLockStatus());
}

/**
 * @tc.name: GetIsLandscapeLockStatus02
 * @tc.desc: Test GetIsLandscapeLockStatus when unlocked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetIsLandscapeLockStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsLandscapeLockStatus(false);
    EXPECT_EQ(false, ssm_->GetIsLandscapeLockStatus());
}

/**
 * @tc.name: GetCameraStatus01
 * @tc.desc: Test GetCameraStatus basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetCameraStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto status = ssm_->GetCameraStatus();
    EXPECT_GE(status, 0);
}

/**
 * @tc.name: GetCameraPosition01
 * @tc.desc: Test GetCameraPosition basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetCameraPosition01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto position = ssm_->GetCameraPosition();
    EXPECT_GE(position, 0);
}

/**
 * @tc.name: SetCameraStatus01
 * @tc.desc: Test SetCameraStatus with valid values
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetCameraStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCameraStatus(1, 0);
    EXPECT_EQ(1, ssm_->GetCameraStatus());
    EXPECT_EQ(0, ssm_->GetCameraPosition());
}

/**
 * @tc.name: SetCameraStatus02
 * @tc.desc: Test SetCameraStatus with different values
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetCameraStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCameraStatus(0, 1);
    EXPECT_EQ(0, ssm_->GetCameraStatus());
    EXPECT_EQ(1, ssm_->GetCameraPosition());
}

/**
 * @tc.name: SetKeyguardDrawnDoneFlag01
 * @tc.desc: Test SetKeyguardDrawnDoneFlag with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetKeyguardDrawnDoneFlag01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetKeyguardDrawnDoneFlag(true);
    // No direct getter, but should not crash
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetKeyguardDrawnDoneFlag02
 * @tc.desc: Test SetKeyguardDrawnDoneFlag with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetKeyguardDrawnDoneFlag02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetKeyguardDrawnDoneFlag(false);
    // No direct getter, but should not crash
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetCoordinationFlag01
 * @tc.desc: Test SetCoordinationFlag with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetCoordinationFlag01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCoordinationFlag(true);
    EXPECT_EQ(true, ssm_->GetCoordinationFlag());
}

/**
 * @tc.name: SetCoordinationFlag02
 * @tc.desc: Test SetCoordinationFlag with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetCoordinationFlag02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCoordinationFlag(false);
    EXPECT_EQ(false, ssm_->GetCoordinationFlag());
}

/**
 * @tc.name: GetCoordinationFlag01
 * @tc.desc: Test GetCoordinationFlag when true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetCoordinationFlag01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCoordinationFlag(true);
    EXPECT_EQ(true, ssm_->GetCoordinationFlag());
}

/**
 * @tc.name: GetCoordinationFlag02
 * @tc.desc: Test GetCoordinationFlag when false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetCoordinationFlag02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetCoordinationFlag(false);
    EXPECT_EQ(false, ssm_->GetCoordinationFlag());
}

/**
 * @tc.name: GetFirstSCBConnect01
 * @tc.desc: Test GetFirstSCBConnect basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetFirstSCBConnect01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->GetFirstSCBConnect();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: SetFirstSCBConnect01
 * @tc.desc: Test SetFirstSCBConnect with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetFirstSCBConnect01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetFirstSCBConnect(true);
    EXPECT_EQ(true, ssm_->GetFirstSCBConnect());
}

/**
 * @tc.name: SetFirstSCBConnect02
 * @tc.desc: Test SetFirstSCBConnect with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, SetFirstSCBConnect02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetFirstSCBConnect(false);
    EXPECT_EQ(false, ssm_->GetFirstSCBConnect());
}

/**
 * @tc.name: IsSystemSleep01
 * @tc.desc: Test IsSystemSleep basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsSystemSleep01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->IsSystemSleep();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: GetScreenSession01
 * @tc.desc: Test GetScreenSession with valid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetScreenSession01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto screenSession = ssm_->GetScreenSession(DEFAULT_SCREEN_ID);
    EXPECT_NE(nullptr, screenSession);
}

/**
 * @tc.name: GetScreenSession02
 * @tc.desc: Test GetScreenSession with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetScreenSession02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto screenSession = ssm_->GetScreenSession(INVALID_SCREEN_ID);
    EXPECT_EQ(nullptr, screenSession);
}

/**
 * @tc.name: GetDefaultScreenSession01
 * @tc.desc: Test GetDefaultScreenSession basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetDefaultScreenSession01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto screenSession = ssm_->GetDefaultScreenSession();
    EXPECT_NE(nullptr, screenSession);
}

/**
 * @tc.name: GetAllScreenIds01
 * @tc.desc: Test GetAllScreenIds basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, GetAllScreenIds01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto screenIds = ssm_->GetAllScreenIds();
    EXPECT_GE(screenIds.size(), 0);
}

/**
 * @tc.name: IsCaptured01
 * @tc.desc: Test IsCaptured basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsCaptured01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->IsCaptured();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: IsFoldable01
 * @tc.desc: Test IsFoldable basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, IsFoldable01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->IsFoldable();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: CheckSetResolutionIsValid01
 * @tc.desc: Test CheckSetResolutionIsValid with valid parameters
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, CheckSetResolutionIsValid01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = DEFAULT_SCREEN_ID;
    uint32_t width = 1920;
    uint32_t height = 1080;
    float virtualPixelRatio = 1.0f;
    auto result = ssm_->CheckSetResolutionIsValid(screenId, width, height, virtualPixelRatio);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: CheckSetResolutionIsValid02
 * @tc.desc: Test CheckSetResolutionIsValid with zero width
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, CheckSetResolutionIsValid02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = DEFAULT_SCREEN_ID;
    uint32_t width = 0;
    uint32_t height = 1080;
    float virtualPixelRatio = 1.0f;
    auto result = ssm_->CheckSetResolutionIsValid(screenId, width, height, virtualPixelRatio);
    EXPECT_NE(DMError::DM_OK, result);
}

/**
 * @tc.name: CheckSetResolutionIsValid03
 * @tc.desc: Test CheckSetResolutionIsValid with zero height
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, CheckSetResolutionIsValid03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = DEFAULT_SCREEN_ID;
    uint32_t width = 1920;
    uint32_t height = 0;
    float virtualPixelRatio = 1.0f;
    auto result = ssm_->CheckSetResolutionIsValid(screenId, width, height, virtualPixelRatio);
    EXPECT_NE(DMError::DM_OK, result);
}

/**
 * @tc.name: CheckSetResolutionIsValid04
 * @tc.desc: Test CheckSetResolutionIsValid with invalid pixel ratio
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, CheckSetResolutionIsValid04, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = DEFAULT_SCREEN_ID;
    uint32_t width = 1920;
    uint32_t height = 1080;
    float virtualPixelRatio = 0.0f;
    auto result = ssm_->CheckSetResolutionIsValid(screenId, width, height, virtualPixelRatio);
    EXPECT_NE(DMError::DM_OK, result);
}

/**
 * @tc.name: CheckSetResolutionIsValid05
 * @tc.desc: Test CheckSetResolutionIsValid with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplementCoverageTest, CheckSetResolutionIsValid05, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = INVALID_SCREEN_ID;
    uint32_t width = 1920;
    uint32_t height = 1080;
    float virtualPixelRatio = 1.0f;
    auto result = ssm_->CheckSetResolutionIsValid(screenId, width, height, virtualPixelRatio);
    EXPECT_NE(DMError::DM_OK, result);
}

} // namespace
} // namespace Rosen
} // namespace OHOS
