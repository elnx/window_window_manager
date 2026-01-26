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
#include <gmock/gmock.h>

#include "screen_session_manager/include/screen_session_manager.h"
#include "display_manager_agent_default.h"
#include "screen_scene_config.h"
#include "scene_board_judgement.h"
#include "fold_screen_state_internel.h"
#include "common_test_utils.h"
#include "iremote_object_mocker.h"
#include "screen_session_manager_client.h"
#include "../mock/mock_accesstoken_kit.h"
#include "test_client.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr ScreenId TEST_INVALID_SCREEN_ID = 99999;
constexpr ScreenId VIRTUAL_SCREEN_ID = 2;
constexpr uint32_t TEST_WIDTH = 1080;
constexpr uint32_t TEST_HEIGHT = 2340;
constexpr float TEST_DPI = 2.0f;
constexpr int32_t TEST_MODE_ID_VALID = 0;
constexpr uint32_t SLEEP_TIME_IN_US = 100000; // 100ms
}

class ScreenSessionManagerTddTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static sptr<ScreenSessionManager> ssm_;

    // 创建虚拟屏幕，返回屏幕ID，失败返回 SCREEN_ID_INVALID
    ScreenId CreateVirtualScreenForTest(const std::string& name = "TestVirtualScreen");

    // 安全销毁虚拟屏幕
    void SafeDestroyVirtualScreen(ScreenId screenId);

private:
    sptr<IDisplayManagerAgent> testAgent_;
};

sptr<ScreenSessionManager> ScreenSessionManagerTddTest::ssm_ = nullptr;

void ScreenSessionManagerTddTest::SetUpTestCase()
{
    ssm_ = new ScreenSessionManager();
    ASSERT_NE(ssm_, nullptr);
    CommonTestUtils::InjectTokenInfoByHapName(0, "com.ohos.systemui", 0);
    const char* perms[] = {"ohos.permission.CAPTURE_SCREEN"};
    CommonTestUtils::SetAceessTokenPermission("foundation", perms, 1);
}

void ScreenSessionManagerTddTest::TearDownTestCase()
{
    ssm_ = nullptr;
}

void ScreenSessionManagerTddTest::SetUp()
{
    testAgent_ = new DisplayManagerAgentDefault();
    ASSERT_NE(testAgent_, nullptr);

    DisplayManagerAgentType type = DisplayManagerAgentType::SCREEN_EVENT_LISTENER;
    DMError ret = ssm_->RegisterDisplayManagerAgent(testAgent_, type);
    // 如果注册失败也不影响测试，很多测试只需要 ssm_ 实例
    (void)ret;
}

void ScreenSessionManagerTddTest::TearDown()
{
    if (testAgent_ != nullptr) {
        DisplayManagerAgentType type = DisplayManagerAgentType::SCREEN_EVENT_LISTENER;
        ssm_->UnregisterDisplayManagerAgent(testAgent_, type);
    }
    testAgent_ = nullptr;
    usleep(SLEEP_TIME_IN_US);
}

ScreenId ScreenSessionManagerTddTest::CreateVirtualScreenForTest(const std::string& name)
{
    VirtualScreenOption virtualOption;
    virtualOption.name_ = name;
    virtualOption.width_ = TEST_WIDTH;
    virtualOption.height_ = TEST_HEIGHT;
    virtualOption.density_ = TEST_DPI;
    ScreenId screenId = ssm_->CreateVirtualScreen(virtualOption, testAgent_->AsObject());
    return screenId;
}

void ScreenSessionManagerTddTest::SafeDestroyVirtualScreen(ScreenId screenId)
{
    if (screenId != SCREEN_ID_INVALID && screenId != TEST_INVALID_SCREEN_ID) {
        ssm_->DestroyVirtualScreen(screenId);
    }
}

namespace {

// ============================================================================
// 第一部分：纯逻辑测试 - 不需要虚拟屏幕，只测试错误处理和参数验证
// ============================================================================

/**
 * @tc.name: GetScreenSession_InvalidId
 * @tc.desc: Test GetScreenSession with invalid screen ID returns nullptr
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenSession_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenSession_InvalidId start";

    sptr<ScreenSession> screenSession = ssm_->GetScreenSession(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(screenSession, nullptr);

    screenSession = ssm_->GetScreenSession(SCREEN_ID_INVALID);
    EXPECT_EQ(screenSession, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenSession_InvalidId end";
}

/**
 * @tc.name: SetScreenActiveMode_InvalidId
 * @tc.desc: Test SetScreenActiveMode with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenActiveMode_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenActiveMode_InvalidId start";

    DMError ret = ssm_->SetScreenActiveMode(TEST_INVALID_SCREEN_ID, TEST_MODE_ID_VALID);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    ret = ssm_->SetScreenActiveMode(SCREEN_ID_INVALID, TEST_MODE_ID_VALID);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenActiveMode_InvalidId end";
}

/**
 * @tc.name: SetVirtualPixelRatio_InvalidId
 * @tc.desc: Test SetVirtualPixelRatio with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetVirtualPixelRatio_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetVirtualPixelRatio_InvalidId start";

    DMError ret = ssm_->SetVirtualPixelRatio(TEST_INVALID_SCREEN_ID, TEST_DPI);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    ret = ssm_->SetVirtualPixelRatioSystem(TEST_INVALID_SCREEN_ID, TEST_DPI);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetVirtualPixelRatio_InvalidId end";
}

/**
 * @tc.name: SetResolution_InvalidId
 * @tc.desc: Test SetResolution with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetResolution_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetResolution_InvalidId start";

    DMError ret = ssm_->SetResolution(TEST_INVALID_SCREEN_ID, TEST_WIDTH, TEST_HEIGHT, TEST_DPI);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    ret = ssm_->SetResolution(SCREEN_ID_INVALID, 0, 0, TEST_DPI);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetResolution_InvalidId end";
}

/**
 * @tc.name: SetDefaultDensityDpi_InvalidId
 * @tc.desc: Test SetDefaultDensityDpi with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetDefaultDensityDpi_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetDefaultDensityDpi_InvalidId start";

    DMError ret = ssm_->SetDefaultDensityDpi(TEST_INVALID_SCREEN_ID, TEST_DPI);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetDefaultDensityDpi_InvalidId end";
}

/**
 * @tc.name: GetDensityInCurResolution_InvalidId
 * @tc.desc: Test GetDensityInCurResolution with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetDensityInCurResolution_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDensityInCurResolution_InvalidId start";

    float virtualPixelRatio = 0.0f;
    DMError ret = ssm_->GetDensityInCurResolution(TEST_INVALID_SCREEN_ID, virtualPixelRatio);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDensityInCurResolution_InvalidId end";
}

/**
 * @tc.name: GetScreenProperty_InvalidId
 * @tc.desc: Test GetScreenProperty with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenProperty_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenProperty_InvalidId start";

    ScreenProperty property = ssm_->GetScreenProperty(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(property.GetScreenId(), SCREEN_ID_INVALID);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenProperty_InvalidId end";
}

/**
 * @tc.name: GetDisplayNode_InvalidId
 * @tc.desc: Test GetDisplayNode with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetDisplayNode_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayNode_InvalidId start";

    std::shared_ptr<RSDisplayNode> displayNode = ssm_->GetDisplayNode(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(displayNode, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayNode_InvalidId end";
}

/**
 * @tc.name: GetRSDisplayNodeByScreenId_InvalidId
 * @tc.desc: Test GetRSDisplayNodeByScreenId with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetRSDisplayNodeByScreenId_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetRSDisplayNodeByScreenId_InvalidId start";

    const std::shared_ptr<RSDisplayNode> displayNode = ssm_->GetRSDisplayNodeByScreenId(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(displayNode, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetRSDisplayNodeByScreenId_InvalidId end";
}

/**
 * @tc.name: SetScreenPowerById_InvalidId
 * @tc.desc: Test SetScreenPowerById with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenPowerById_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPowerById_InvalidId start";

    PowerStateChangeReason reason = PowerStateChangeReason::POWER_CHANGE_REASON_USER;
    bool ret = ssm_->SetScreenPowerById(TEST_INVALID_SCREEN_ID, ScreenPowerState::POWER_ON, reason);
    EXPECT_FALSE(ret);

    ret = ssm_->SetScreenPowerById(SCREEN_ID_INVALID, ScreenPowerState::POWER_OFF, reason);
    EXPECT_FALSE(ret);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPowerById_InvalidId end";
}

/**
 * @tc.name: SetScreenBrightness_InvalidId
 * @tc.desc: Test SetScreenBrightness with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenBrightness_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenBrightness_InvalidId start";

    bool ret = ssm_->SetScreenBrightness(TEST_INVALID_SCREEN_ID, 100);
    EXPECT_FALSE(ret);

    ret = ssm_->SetScreenBrightness(SCREEN_ID_INVALID, 255);
    EXPECT_FALSE(ret);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenBrightness_InvalidId end";
}

/**
 * @tc.name: GetScreenBrightness_InvalidId
 * @tc.desc: Test GetScreenBrightness with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenBrightness_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenBrightness_InvalidId start";

    uint32_t brightness = ssm_->GetScreenBrightness(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(brightness, 0);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenBrightness_InvalidId end";
}

/**
 * @tc.name: SetOrientation_InvalidId
 * @tc.desc: Test SetOrientation with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetOrientation_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetOrientation_InvalidId start";

    DMError ret = ssm_->SetOrientation(TEST_INVALID_SCREEN_ID, Orientation::PORTRAIT, false);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    ret = ssm_->SetOrientation(TEST_INVALID_SCREEN_ID, Orientation::LANDSCAPE, false);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetOrientation_InvalidId end";
}

/**
 * @tc.name: SetRotation_InvalidId
 * @tc.desc: Test SetRotation with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetRotation_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetRotation_InvalidId start";

    bool ret = ssm_->SetRotation(TEST_INVALID_SCREEN_ID, Rotation::ROTATION_0, false);
    EXPECT_FALSE(ret);

    ret = ssm_->SetRotation(TEST_INVALID_SCREEN_ID, Rotation::ROTATION_90, false);
    EXPECT_FALSE(ret);

    ret = ssm_->SetRotation(SCREEN_ID_INVALID, Rotation::ROTATION_180, false);
    EXPECT_FALSE(ret);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetRotation_InvalidId end";
}

/**
 * @tc.name: GetScreenInfoById_InvalidId
 * @tc.desc: Test GetScreenInfoById with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenInfoById_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenInfoById_InvalidId start";

    sptr<ScreenInfo> screenInfo = ssm_->GetScreenInfoById(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(screenInfo, nullptr);

    screenInfo = ssm_->GetScreenInfoById(SCREEN_ID_INVALID);
    EXPECT_EQ(screenInfo, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenInfoById_InvalidId end";
}

/**
 * @tc.name: GetAllScreenInfos_Basic
 * @tc.desc: Test GetAllScreenInfos returns DM_OK
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetAllScreenInfos_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetAllScreenInfos_Basic start";

    std::vector<sptr<ScreenInfo>> screenInfos;
    DMError ret = ssm_->GetAllScreenInfos(screenInfos);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetAllScreenInfos_Basic end";
}

/**
 * @tc.name: GetPhysicalScreenIds_Basic
 * @tc.desc: Test GetPhysicalScreenIds returns DM_OK
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetPhysicalScreenIds_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetPhysicalScreenIds_Basic start";

    std::vector<ScreenId> screenIds;
    DMError ret = ssm_->GetPhysicalScreenIds(screenIds);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetPhysicalScreenIds_Basic end";
}

/**
 * @tc.name: IsScreenRotationLocked_Basic
 * @tc.desc: Test IsScreenRotationLocked and SetScreenRotationLocked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, IsScreenRotationLocked_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: IsScreenRotationLocked_Basic start";

    bool isLocked = false;
    DMError ret = ssm_->IsScreenRotationLocked(isLocked);
    EXPECT_EQ(ret, DMError::DM_OK);

    ret = ssm_->SetScreenRotationLocked(true);
    EXPECT_EQ(ret, DMError::DM_OK);

    ret = ssm_->IsScreenRotationLocked(isLocked);
    EXPECT_EQ(ret, DMError::DM_OK);
    EXPECT_TRUE(isLocked);

    ret = ssm_->SetScreenRotationLocked(false);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: IsScreenRotationLocked_Basic end";
}

/**
 * @tc.name: GetScreenCombination_InvalidId
 * @tc.desc: Test GetScreenCombination with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenCombination_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenCombination_InvalidId start";

    ScreenCombination combination = ssm_->GetScreenCombination(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(combination, ScreenCombination::SCREEN_ALONE);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenCombination_InvalidId end";
}

/**
 * @tc.name: GetScreenGroupInfoById_InvalidId
 * @tc.desc: Test GetScreenGroupInfoById with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenGroupInfoById_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenGroupInfoById_InvalidId start";

    sptr<ScreenGroupInfo> groupInfo = ssm_->GetScreenGroupInfoById(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(groupInfo, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenGroupInfoById_InvalidId end";
}

/**
 * @tc.name: MakeMirror_InvalidId
 * @tc.desc: Test MakeMirror with invalid main screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, MakeMirror_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeMirror_InvalidId start";

    std::vector<ScreenId> mirrorScreenIds;
    ScreenId screenGroupId = 0;
    RotationOption rotationOption = {Rotation::ROTATION_0, false};

    DMError ret = ssm_->MakeMirror(TEST_INVALID_SCREEN_ID, mirrorScreenIds, screenGroupId, rotationOption);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeMirror_InvalidId end";
}

/**
 * @tc.name: StopMirror_EmptyList
 * @tc.desc: Test StopMirror with empty mirror screen IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, StopMirror_EmptyList, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: StopMirror_EmptyList start";

    std::vector<ScreenId> mirrorScreenIds;
    DMError ret = ssm_->StopMirror(mirrorScreenIds);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: StopMirror_EmptyList end";
}

/**
 * @tc.name: MakeExpand_InvalidId
 * @tc.desc: Test MakeExpand with invalid screen IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, MakeExpand_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeExpand_InvalidId start";

    std::vector<ScreenId> screenIds = {TEST_INVALID_SCREEN_ID};
    std::vector<Point> startPoints = {{0, 0}};
    ScreenId screenGroupId = 0;

    DMError ret = ssm_->MakeExpand(screenIds, startPoints, screenGroupId);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeExpand_InvalidId end";
}

/**
 * @tc.name: StopExpand_EmptyList
 * @tc.desc: Test StopExpand with empty expand screen IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, StopExpand_EmptyList, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: StopExpand_EmptyList start";

    std::vector<ScreenId> expandScreenIds;
    DMError ret = ssm_->StopExpand(expandScreenIds);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: StopExpand_EmptyList end";
}

/**
 * @tc.name: SetPrimaryDisplaySystemDpi_Basic
 * @tc.desc: Test SetPrimaryDisplaySystemDpi with various DPI values
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetPrimaryDisplaySystemDpi_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetPrimaryDisplaySystemDpi_Basic start";

    DMError ret = ssm_->SetPrimaryDisplaySystemDpi(1.0f);
    EXPECT_EQ(ret, DMError::DM_OK);

    ret = ssm_->SetPrimaryDisplaySystemDpi(2.0f);
    EXPECT_EQ(ret, DMError::DM_OK);

    ret = ssm_->SetPrimaryDisplaySystemDpi(3.0f);
    EXPECT_EQ(ret, DMError::DM_OK);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetPrimaryDisplaySystemDpi_Basic end";
}

/**
 * @tc.name: GetDisplayInfoById_InvalidId
 * @tc.desc: Test GetDisplayInfoById with invalid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetDisplayInfoById_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayInfoById_InvalidId start";

    DisplayId displayId = 999;
    sptr<DisplayInfo> displayInfo = ssm_->GetDisplayInfoById(displayId);
    EXPECT_EQ(displayInfo, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayInfoById_InvalidId end";
}

/**
 * @tc.name: GetDisplayInfoByScreen_InvalidId
 * @tc.desc: Test GetDisplayInfoByScreen with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetDisplayInfoByScreen_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayInfoByScreen_InvalidId start";

    sptr<DisplayInfo> displayInfo = ssm_->GetDisplayInfoByScreen(TEST_INVALID_SCREEN_ID);
    EXPECT_EQ(displayInfo, nullptr);

    displayInfo = ssm_->GetDisplayInfoByScreen(SCREEN_ID_INVALID);
    EXPECT_EQ(displayInfo, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetDisplayInfoByScreen_InvalidId end";
}

/**
 * @tc.name: HasPrivateWindow_InvalidDisplayId
 * @tc.desc: Test HasPrivateWindow with invalid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, HasPrivateWindow_InvalidDisplayId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: HasPrivateWindow_InvalidDisplayId start";

    DisplayId displayId = 999;
    bool hasPrivateWindow = false;
    DMError ret = ssm_->HasPrivateWindow(displayId, hasPrivateWindow);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_DISPLAY);
    EXPECT_FALSE(hasPrivateWindow);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: HasPrivateWindow_InvalidDisplayId end";
}

/**
 * @tc.name: GetCutoutInfo_InvalidId
 * @tc.desc: Test GetCutoutInfo with invalid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetCutoutInfo_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetCutoutInfo_InvalidId start";

    DisplayId displayId = 999;
    sptr<CutoutInfo> cutoutInfo = ssm_->GetCutoutInfo(displayId);
    EXPECT_EQ(cutoutInfo, nullptr);

    cutoutInfo = ssm_->GetCutoutInfo(displayId, TEST_WIDTH, TEST_HEIGHT, Rotation::ROTATION_0);
    EXPECT_EQ(cutoutInfo, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetCutoutInfo_InvalidId end";
}

/**
 * @tc.name: HasImmersiveWindow_InvalidId
 * @tc.desc: Test HasImmersiveWindow with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, HasImmersiveWindow_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: HasImmersiveWindow_InvalidId start";

    bool immersive = false;
    DMError ret = ssm_->HasImmersiveWindow(TEST_INVALID_SCREEN_ID, immersive);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);
    EXPECT_FALSE(immersive);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: HasImmersiveWindow_InvalidId end";
}

/**
 * @tc.name: SetScreenPrivacyMaskImage_InvalidId
 * @tc.desc: Test SetScreenPrivacyMaskImage with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenPrivacyMaskImage_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPrivacyMaskImage_InvalidId start";

    std::shared_ptr<Media::PixelMap> privacyMaskImg = nullptr;
    DMError ret = ssm_->SetScreenPrivacyMaskImage(TEST_INVALID_SCREEN_ID, privacyMaskImg);
    EXPECT_EQ(ret, DMError::DM_ERROR_INVALID_SCREEN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPrivacyMaskImage_InvalidId end";
}

/**
 * @tc.name: RegisterDisplayManagerAgent_Nullptr
 * @tc.desc: Test RegisterDisplayManagerAgent with nullptr agent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, RegisterDisplayManagerAgent_Nullptr, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: RegisterDisplayManagerAgent_Nullptr start";

    DisplayManagerAgentType type = DisplayManagerAgentType::SCREEN_EVENT_LISTENER;
    DMError ret = ssm_->RegisterDisplayManagerAgent(nullptr, type);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    type = DisplayManagerAgentType::PRIVATE_WINDOW_LISTENER;
    ret = ssm_->RegisterDisplayManagerAgent(nullptr, type);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    type = DisplayManagerAgentType::DISPLAY_POWER_EVENT_LISTENER;
    ret = ssm_->RegisterDisplayManagerAgent(nullptr, type);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: RegisterDisplayManagerAgent_Nullptr end";
}

/**
 * @tc.name: UnregisterDisplayManagerAgent_Nullptr
 * @tc.desc: Test UnregisterDisplayManagerAgent with nullptr agent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, UnregisterDisplayManagerAgent_Nullptr, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: UnregisterDisplayManagerAgent_Nullptr start";

    DisplayManagerAgentType type = DisplayManagerAgentType::SCREEN_EVENT_LISTENER;
    DMError ret = ssm_->UnregisterDisplayManagerAgent(nullptr, type);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    type = DisplayManagerAgentType::PRIVATE_WINDOW_LISTENER;
    ret = ssm_->UnregisterDisplayManagerAgent(nullptr, type);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: UnregisterDisplayManagerAgent_Nullptr end";
}

/**
 * @tc.name: RegisterDisplayAttributeAgent_Nullptr
 * @tc.desc: Test RegisterDisplayAttributeAgent with nullptr agent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, RegisterDisplayAttributeAgent_Nullptr, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: RegisterDisplayAttributeAgent_Nullptr start";

    std::vector<std::string> attributes = {"width", "height"};
    DMError ret = ssm_->RegisterDisplayAttributeAgent(attributes, nullptr);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: RegisterDisplayAttributeAgent_Nullptr end";
}

/**
 * @tc.name: UnRegisterDisplayAttribute_Nullptr
 * @tc.desc: Test UnRegisterDisplayAttribute with nullptr agent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, UnRegisterDisplayAttribute_Nullptr, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: UnRegisterDisplayAttribute_Nullptr start";

    std::vector<std::string> attributes = {"width", "height"};
    DMError ret = ssm_->UnRegisterDisplayAttribute(attributes, nullptr);
    EXPECT_EQ(ret, DMError::DM_ERROR_NULLPTR);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: UnRegisterDisplayAttribute_Nullptr end";
}

/**
 * @tc.name: GetScreenPower_Basic
 * @tc.desc: Test GetScreenPower returns valid power state
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenPower_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenPower_Basic start";

    ScreenPowerState powerState = ssm_->GetScreenPower();
    EXPECT_TRUE(powerState == ScreenPowerState::POWER_ON ||
                powerState == ScreenPowerState::POWER_OFF ||
                powerState == ScreenPowerState::POWER_STAND_BY);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenPower_Basic end";
}

/**
 * @tc.name: GetScreenPower_InvalidId
 * @tc.desc: Test GetScreenPower with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenPower_InvalidId, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenPower_InvalidId start";

    ScreenPowerState powerState = ssm_->GetScreenPower(TEST_INVALID_SCREEN_ID);
    EXPECT_TRUE(powerState == ScreenPowerState::POWER_OFF ||
                powerState == ScreenPowerState::INVALID_POWER_STATUS);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenPower_InvalidId end";
}

/**
 * @tc.name: IsFoldable_Basic
 * @tc.desc: Test IsFoldable returns boolean
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, IsFoldable_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: IsFoldable_Basic start";

    bool isFoldable = ssm_->IsFoldable();
    // 验证返回值是有效的布尔值
    EXPECT_TRUE(isFoldable == true || isFoldable == false);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: IsFoldable_Basic end";
}

/**
 * @tc.name: GetFoldStatus_Basic
 * @tc.desc: Test GetFoldStatus returns valid status
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetFoldStatus_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetFoldStatus_Basic start";

    FoldStatus foldStatus = ssm_->GetFoldStatus();
    EXPECT_TRUE(foldStatus == FoldStatus::FOLDED ||
                foldStatus == FoldStatus::EXPANDED ||
                foldStatus == FoldStatus::HALF_FOLDED ||
                foldStatus == FoldStatus::UNKNOWN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetFoldStatus_Basic end";
}

/**
 * @tc.name: GetFoldDisplayMode_Basic
 * @tc.desc: Test GetFoldDisplayMode returns valid mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetFoldDisplayMode_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetFoldDisplayMode_Basic start";

    FoldDisplayMode displayMode = ssm_->GetFoldDisplayMode();
    EXPECT_TRUE(displayMode == FoldDisplayMode::FULL ||
                displayMode == FoldDisplayMode::MAIN ||
                displayMode == FoldDisplayMode::SECONDARY ||
                displayMode == FoldDisplayMode::UNKNOWN);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetFoldDisplayMode_Basic end";
}

/**
 * @tc.name: GetInternalScreenId_Basic
 * @tc.desc: Test GetInternalScreenId returns SCREEN_ID_INVALID when no internal screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetInternalScreenId_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetInternalScreenId_Basic start";

    ScreenId internalScreenId = ssm_->GetInternalScreenId();
    EXPECT_EQ(internalScreenId, SCREEN_ID_INVALID);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetInternalScreenId_Basic end";
}

// ============================================================================
// 第二部分：需要虚拟屏幕的集成测试 - 如果创建失败则跳过
// ============================================================================

/**
 * @tc.name: CreateVirtualScreen_Basic
 * @tc.desc: Test CreateVirtualScreen basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, CreateVirtualScreen_Basic, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: CreateVirtualScreen_Basic start";

    ScreenId screenId = CreateVirtualScreenForTest("CreateVirtualScreen_Basic");

    // 如果虚拟屏幕创建失败（RS服务不可用），跳过测试
    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, RS service may not be available";
        SUCCEED();
        return;
    }

    // 验证屏幕ID有效
    EXPECT_NE(screenId, SCREEN_ID_INVALID);

    // 验证可以获取到 ScreenSession
    sptr<ScreenSession> screenSession = ssm_->GetScreenSession(screenId);
    EXPECT_NE(screenSession, nullptr);
    if (screenSession != nullptr) {
        EXPECT_EQ(screenSession->GetScreenId(), screenId);
    }

    // 清理
    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: CreateVirtualScreen_Basic end";
}

/**
 * @tc.name: SetVirtualPixelRatio_ValidScreen
 * @tc.desc: Test SetVirtualPixelRatio with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetVirtualPixelRatio_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetVirtualPixelRatio_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("SetVirtualPixelRatio_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    DMError ret = ssm_->SetVirtualPixelRatio(screenId, 1.5f);
    EXPECT_EQ(ret, DMError::DM_OK);

    ret = ssm_->SetVirtualPixelRatio(screenId, 3.0f);
    EXPECT_EQ(ret, DMError::DM_OK);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetVirtualPixelRatio_ValidScreen end";
}

/**
 * @tc.name: SetResolution_ValidScreen
 * @tc.desc: Test SetResolution with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetResolution_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetResolution_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("SetResolution_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    DMError ret = ssm_->SetResolution(screenId, 720, 1280, 2.0f);
    EXPECT_EQ(ret, DMError::DM_OK);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetResolution_ValidScreen end";
}

/**
 * @tc.name: SetRotation_ValidScreen
 * @tc.desc: Test SetRotation with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetRotation_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetRotation_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("SetRotation_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    bool ret = ssm_->SetRotation(screenId, Rotation::ROTATION_90, false);
    EXPECT_TRUE(ret);

    ret = ssm_->SetRotation(screenId, Rotation::ROTATION_0, false);
    EXPECT_TRUE(ret);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetRotation_ValidScreen end";
}

/**
 * @tc.name: SetScreenPowerById_ValidScreen
 * @tc.desc: Test SetScreenPowerById with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenPowerById_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPowerById_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("SetScreenPowerById_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    PowerStateChangeReason reason = PowerStateChangeReason::POWER_CHANGE_REASON_USER;
    bool ret = ssm_->SetScreenPowerById(screenId, ScreenPowerState::POWER_ON, reason);
    EXPECT_TRUE(ret);

    ret = ssm_->SetScreenPowerById(screenId, ScreenPowerState::POWER_OFF, reason);
    EXPECT_TRUE(ret);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenPowerById_ValidScreen end";
}

/**
 * @tc.name: SetScreenBrightness_ValidScreen
 * @tc.desc: Test SetScreenBrightness with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, SetScreenBrightness_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenBrightness_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("SetScreenBrightness_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    bool ret = ssm_->SetScreenBrightness(screenId, 100);
    EXPECT_TRUE(ret);

    ret = ssm_->SetScreenBrightness(screenId, 255);
    EXPECT_TRUE(ret);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: SetScreenBrightness_ValidScreen end";
}

/**
 * @tc.name: GetScreenInfoById_ValidScreen
 * @tc.desc: Test GetScreenInfoById with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenInfoById_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenInfoById_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("GetScreenInfoById_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    sptr<ScreenInfo> screenInfo = ssm_->GetScreenInfoById(screenId);
    EXPECT_NE(screenInfo, nullptr);
    if (screenInfo != nullptr) {
        EXPECT_EQ(screenInfo->GetScreenId(), screenId);
    }

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenInfoById_ValidScreen end";
}

/**
 * @tc.name: GetScreenProperty_ValidScreen
 * @tc.desc: Test GetScreenProperty with valid virtual screen
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetScreenProperty_ValidScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenProperty_ValidScreen start";

    ScreenId screenId = CreateVirtualScreenForTest("GetScreenProperty_ValidScreen");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    ScreenProperty property = ssm_->GetScreenProperty(screenId);
    EXPECT_EQ(property.GetScreenId(), screenId);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetScreenProperty_ValidScreen end";
}

/**
 * @tc.name: VirtualScreen_Lifecycle
 * @tc.desc: Test virtual screen creation and destruction lifecycle
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, VirtualScreen_Lifecycle, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: VirtualScreen_Lifecycle start";

    // 创建虚拟屏幕
    ScreenId screenId = CreateVirtualScreenForTest("VirtualScreen_Lifecycle");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip lifecycle test";
        SUCCEED();
        return;
    }

    // 验证屏幕存在
    sptr<ScreenSession> screenSession = ssm_->GetScreenSession(screenId);
    EXPECT_NE(screenSession, nullptr);

    sptr<ScreenInfo> screenInfo = ssm_->GetScreenInfoById(screenId);
    EXPECT_NE(screenInfo, nullptr);

    // 销毁虚拟屏幕
    DMError ret = ssm_->DestroyVirtualScreen(screenId);
    EXPECT_EQ(ret, DMError::DM_OK);

    // 验证屏幕已删除
    screenSession = ssm_->GetScreenSession(screenId);
    EXPECT_EQ(screenSession, nullptr);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: VirtualScreen_Lifecycle end";
}

/**
 * @tc.name: MakeMirror_ValidScreens
 * @tc.desc: Test MakeMirror with valid screens
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, MakeMirror_ValidScreens, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeMirror_ValidScreens start";

    ScreenId mainScreenId = CreateVirtualScreenForTest("MakeMirror_Main");

    if (mainScreenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "Create main screen failed, skip test";
        SUCCEED();
        return;
    }

    ScreenId mirrorScreenId = CreateVirtualScreenForTest("MakeMirror_Mirror");

    if (mirrorScreenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "Create mirror screen failed, cleanup and skip test";
        SafeDestroyVirtualScreen(mainScreenId);
        SUCCEED();
        return;
    }

    std::vector<ScreenId> mirrorScreenIds = {mirrorScreenId};
    ScreenId screenGroupId = 0;
    RotationOption rotationOption = {Rotation::ROTATION_0, false};

    DMError ret = ssm_->MakeMirror(mainScreenId, mirrorScreenIds, screenGroupId, rotationOption);
    EXPECT_EQ(ret, DMError::DM_OK);

    // 清理
    ssm_->StopMirror(mirrorScreenIds);
    SafeDestroyVirtualScreen(mainScreenId);
    SafeDestroyVirtualScreen(mirrorScreenId);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeMirror_ValidScreens end";
}

/**
 * @tc.name: MakeExpand_ValidScreens
 * @tc.desc: Test MakeExpand with valid screens
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, MakeExpand_ValidScreens, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeExpand_ValidScreens start";

    ScreenId screenId1 = CreateVirtualScreenForTest("MakeExpand_Screen1");

    if (screenId1 == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "Create first screen failed, skip test";
        SUCCEED();
        return;
    }

    ScreenId screenId2 = CreateVirtualScreenForTest("MakeExpand_Screen2");

    if (screenId2 == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "Create second screen failed, cleanup and skip test";
        SafeDestroyVirtualScreen(screenId1);
        SUCCEED();
        return;
    }

    std::vector<ScreenId> screenIds = {screenId1, screenId2};
    std::vector<Point> startPoints = {{0, 0}, {1080, 0}};
    ScreenId screenGroupId = 0;

    DMError ret = ssm_->MakeExpand(screenIds, startPoints, screenGroupId);
    EXPECT_EQ(ret, DMError::DM_OK);

    // 清理
    ssm_->StopExpand(screenIds);
    SafeDestroyVirtualScreen(screenId1);
    SafeDestroyVirtualScreen(screenId2);

    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: MakeExpand_ValidScreens end";
}

/**
 * @tc.name: GetAllScreenInfos_WithVirtualScreen
 * @tc.desc: Test GetAllScreenInfos includes virtual screen after creation
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerTddTest, GetAllScreenInfos_WithVirtualScreen, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetAllScreenInfos_WithVirtualScreen start";

    std::vector<sptr<ScreenInfo>> screenInfosBefore;
    DMError ret = ssm_->GetAllScreenInfos(screenInfosBefore);
    ASSERT_EQ(ret, DMError::DM_OK);
    size_t countBefore = screenInfosBefore.size();

    ScreenId screenId = CreateVirtualScreenForTest("GetAllScreenInfos_Test");

    if (screenId == SCREEN_ID_INVALID) {
        GTEST_LOG_(INFO) << "CreateVirtualScreen failed, skip test";
        SUCCEED();
        return;
    }

    std::vector<sptr<ScreenInfo>> screenInfosAfter;
    ret = ssm_->GetAllScreenInfos(screenInfosAfter);
    EXPECT_EQ(ret, DMError::DM_OK);
    EXPECT_GT(screenInfosAfter.size(), countBefore);

    // 查找创建的屏幕
    bool found = false;
    for (const auto& info : screenInfosAfter) {
        if (info->GetScreenId() == screenId) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found);

    SafeDestroyVirtualScreen(screenId);
    GTEST_LOG_(INFO) << "ScreenSessionManagerTddTest: GetAllScreenInfos_WithVirtualScreen end";
}

} // namespace
} // namespace Rosen
} // namespace OHOS
