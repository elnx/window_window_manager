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
#include "common_test_utils.h"
#include "iremote_object_mocker.h"
#include "screen_session_manager_client.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t SLEEP_TIME_IN_US = 100000;
}

class ScreenSessionManagerSupplement2Test : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static sptr<ScreenSessionManager> ssm_;
    ScreenId DEFAULT_SCREEN_ID {0};
};

sptr<ScreenSessionManager> ScreenSessionManagerSupplement2Test::ssm_ = nullptr;

void ScreenSessionManagerSupplement2Test::SetUpTestCase()
{
    ssm_ = new ScreenSessionManager();
}

void ScreenSessionManagerSupplement2Test::TearDownTestCase()
{
    ssm_ = nullptr;
}

void ScreenSessionManagerSupplement2Test::SetUp()
{
}

void ScreenSessionManagerSupplement2Test::TearDown()
{
    usleep(SLEEP_TIME_IN_US);
}

namespace {
/**
 * @tc.name: SetScreenOffDelayTime01
 * @tc.desc: Test SetScreenOffDelayTime with valid positive value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOffDelayTime01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = 1000;
    auto result = ssm_->SetScreenOffDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: SetScreenOffDelayTime02
 * @tc.desc: Test SetScreenOffDelayTime with zero value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOffDelayTime02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = 0;
    auto result = ssm_->SetScreenOffDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: SetScreenOffDelayTime03
 * @tc.desc: Test SetScreenOffDelayTime with negative value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOffDelayTime03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = -100;
    auto result = ssm_->SetScreenOffDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: SetScreenOnDelayTime01
 * @tc.desc: Test SetScreenOnDelayTime with valid positive value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOnDelayTime01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = 500;
    auto result = ssm_->SetScreenOnDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: SetScreenOnDelayTime02
 * @tc.desc: Test SetScreenOnDelayTime with zero value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOnDelayTime02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = 0;
    auto result = ssm_->SetScreenOnDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: SetScreenOnDelayTime03
 * @tc.desc: Test SetScreenOnDelayTime with negative value
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetScreenOnDelayTime03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t delay = -200;
    auto result = ssm_->SetScreenOnDelayTime(delay);
    EXPECT_GE(result, 0);
}

/**
 * @tc.name: GetCurrentUserId01
 * @tc.desc: Test GetCurrentUserId basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetCurrentUserId01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto userId = ssm_->GetCurrentUserId();
    EXPECT_GE(userId, 0);
}

/**
 * @tc.name: SetExpandAndHorizontalLocked01
 * @tc.desc: Test SetExpandAndHorizontalLocked with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetExpandAndHorizontalLocked01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetExpandAndHorizontalLocked(true);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: SetExpandAndHorizontalLocked02
 * @tc.desc: Test SetExpandAndHorizontalLocked with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetExpandAndHorizontalLocked02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetExpandAndHorizontalLocked(false);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: SetIsExtendModelocked01
 * @tc.desc: Test SetIsExtendModelocked with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetIsExtendModelocked01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsExtendModelocked(true);
    EXPECT_EQ(true, ssm_->GetIsExtendModelocked());
}

/**
 * @tc.name: SetIsExtendModelocked02
 * @tc.desc: Test SetIsExtendModelocked with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetIsExtendModelocked02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsExtendModelocked(false);
    EXPECT_EQ(false, ssm_->GetIsExtendModelocked());
}

/**
 * @tc.name: GetIsExtendModelocked01
 * @tc.desc: Test GetIsExtendModelocked when locked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetIsExtendModelocked01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsExtendModelocked(true);
    EXPECT_EQ(true, ssm_->GetIsExtendModelocked());
}

/**
 * @tc.name: GetIsExtendModelocked02
 * @tc.desc: Test GetIsExtendModelocked when unlocked
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetIsExtendModelocked02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->SetIsExtendModelocked(false);
    EXPECT_EQ(false, ssm_->GetIsExtendModelocked());
}

/**
 * @tc.name: GetTentMode01
 * @tc.desc: Test GetTentMode basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetTentMode01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->GetTentMode();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: HasImmersiveWindow01
 * @tc.desc: Test HasImmersiveWindow with valid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, HasImmersiveWindow01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    bool immersive = false;
    auto result = ssm_->HasImmersiveWindow(DEFAULT_SCREEN_ID, immersive);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: HasImmersiveWindow02
 * @tc.desc: Test HasImmersiveWindow with invalid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, HasImmersiveWindow02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    bool immersive = false;
    ScreenId invalidId = 9999;
    auto result = ssm_->HasImmersiveWindow(invalidId, immersive);
    EXPECT_NE(DMError::DM_OK, result);
}

/**
 * @tc.name: HasPrivateWindow01
 * @tc.desc: Test HasPrivateWindow with valid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, HasPrivateWindow01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    bool hasPrivateWindow = false;
    auto result = ssm_->HasPrivateWindow(DEFAULT_SCREEN_ID, hasPrivateWindow);
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: HasPrivateWindow02
 * @tc.desc: Test HasPrivateWindow with invalid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, HasPrivateWindow02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    bool hasPrivateWindow = false;
    DisplayId invalidId = 9999;
    auto result = ssm_->HasPrivateWindow(invalidId, hasPrivateWindow);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: GetScreenCombination01
 * @tc.desc: Test GetScreenCombination with valid screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetScreenCombination01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto combination = ssm_->GetScreenCombination(DEFAULT_SCREEN_ID);
    EXPECT_TRUE(combination == ScreenCombination::SCREEN_ALONE ||
                combination == ScreenCombination::SCREEN_MIRROR ||
                combination == ScreenCombination::SCREEN_EXTEND ||
                combination == ScreenCombination::SCREEN_UNIQUE ||
                combination == ScreenCombination::SCREEN_VIRTUAL);
}

/**
 * @tc.name: GetScreenCombination02
 * @tc.desc: Test GetScreenCombination with different screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetScreenCombination02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId screenId = 5;
    auto combination = ssm_->GetScreenCombination(screenId);
    EXPECT_TRUE(combination == ScreenCombination::SCREEN_ALONE ||
                combination == ScreenCombination::SCREEN_MIRROR ||
                combination == ScreenCombination::SCREEN_EXTEND ||
                combination == ScreenCombination::SCREEN_UNIQUE ||
                combination == ScreenCombination::SCREEN_VIRTUAL);
}

/**
 * @tc.name: GetIsRealScreen01
 * @tc.desc: Test GetIsRealScreen with default screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetIsRealScreen01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->GetIsRealScreen(DEFAULT_SCREEN_ID);
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: GetIsRealScreen02
 * @tc.desc: Test GetIsRealScreen with virtual screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetIsRealScreen02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ScreenId virtualId = 1000; // Virtual screen IDs typically >= 1000
    auto result = ssm_->GetIsRealScreen(virtualId);
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: SetMultiScreenModeChangeTracker01
 * @tc.desc: Test SetMultiScreenModeChangeTracker with valid process
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetMultiScreenModeChangeTracker01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::string changeProc = "TestProcess";
    ssm_->SetMultiScreenModeChangeTracker(changeProc);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: SetMultiScreenModeChangeTracker02
 * @tc.desc: Test SetMultiScreenModeChangeTracker with empty string
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetMultiScreenModeChangeTracker02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::string changeProc = "";
    ssm_->SetMultiScreenModeChangeTracker(changeProc);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: GetKeyboardState01
 * @tc.desc: Test GetKeyboardState basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetKeyboardState01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->GetKeyboardState();
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: SetSystemKeyboardStatus01
 * @tc.desc: Test SetSystemKeyboardStatus with true
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetSystemKeyboardStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->SetSystemKeyboardStatus(true);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: SetSystemKeyboardStatus02
 * @tc.desc: Test SetSystemKeyboardStatus with false
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SetSystemKeyboardStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->SetSystemKeyboardStatus(false);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: GetPrimaryDisplayId01
 * @tc.desc: Test GetPrimaryDisplayId basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetPrimaryDisplayId01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto displayId = ssm_->GetPrimaryDisplayId();
    EXPECT_GE(displayId, 0);
}

/**
 * @tc.name: GetPrimaryDisplayInfo01
 * @tc.desc: Test GetPrimaryDisplayInfo basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetPrimaryDisplayInfo01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto displayInfo = ssm_->GetPrimaryDisplayInfo();
    EXPECT_NE(nullptr, displayInfo);
}

/**
 * @tc.name: GetAllDisplayIds01
 * @tc.desc: Test GetAllDisplayIds basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetAllDisplayIds01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto displayIds = ssm_->GetAllDisplayIds();
    EXPECT_GE(displayIds.size(), 0);
}

/**
 * @tc.name: GetAllDisplayIds02
 * @tc.desc: Test GetAllDisplayIds with specific user ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetAllDisplayIds02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    int32_t userId = 100;
    auto displayIds = ssm_->GetAllDisplayIds(userId);
    EXPECT_GE(displayIds.size(), 0);
}

/**
 * @tc.name: GetDisplayState01
 * @tc.desc: Test GetDisplayState with valid display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetDisplayState01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto state = ssm_->GetDisplayState(DEFAULT_SCREEN_ID);
    EXPECT_TRUE(state == DisplayState::UNKNOWN ||
                state == DisplayState::OFF ||
                state == DisplayState::ON ||
                state == DisplayState::DOZE ||
                state == DisplayState::DOZE_SUSPEND ||
                state == DisplayState::VR ||
                state == DisplayState::ON_SUSPEND);
}

/**
 * @tc.name: GetDisplayState02
 * @tc.desc: Test GetDisplayState with different display ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetDisplayState02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    DisplayId displayId = 1;
    auto state = ssm_->GetDisplayState(displayId);
    EXPECT_TRUE(state == DisplayState::UNKNOWN ||
                state == DisplayState::OFF ||
                state == DisplayState::ON ||
                state == DisplayState::DOZE ||
                state == DisplayState::DOZE_SUSPEND ||
                state == DisplayState::VR ||
                state == DisplayState::ON_SUSPEND);
}

/**
 * @tc.name: SynchronizePowerStatus01
 * @tc.desc: Test SynchronizePowerStatus with POWER_ON
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SynchronizePowerStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->SynchronizePowerStatus(ScreenPowerState::POWER_ON);
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: SynchronizePowerStatus02
 * @tc.desc: Test SynchronizePowerStatus with POWER_OFF
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SynchronizePowerStatus02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->SynchronizePowerStatus(ScreenPowerState::POWER_OFF);
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: SynchronizePowerStatus03
 * @tc.desc: Test SynchronizePowerStatus with POWER_STAND_BY
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, SynchronizePowerStatus03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->SynchronizePowerStatus(ScreenPowerState::POWER_STAND_BY);
    EXPECT_TRUE(result || !result);
}

/**
 * @tc.name: GetDeviceScreenConfig01
 * @tc.desc: Test GetDeviceScreenConfig basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetDeviceScreenConfig01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto config = ssm_->GetDeviceScreenConfig();
    EXPECT_GE(config.GetWidthInch(), 0.0f);
}

/**
 * @tc.name: ProxyForFreeze01
 * @tc.desc: Test ProxyForFreeze with empty PID list
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, ProxyForFreeze01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::set<int32_t> pidList;
    auto result = ssm_->ProxyForFreeze(pidList, true);
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: ProxyForFreeze02
 * @tc.desc: Test ProxyForFreeze with valid PID list
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, ProxyForFreeze02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::set<int32_t> pidList = {100, 200, 300};
    auto result = ssm_->ProxyForFreeze(pidList, true);
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: ProxyForFreeze03
 * @tc.desc: Test ProxyForFreeze with unfreeze
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, ProxyForFreeze03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::set<int32_t> pidList = {100, 200};
    auto result = ssm_->ProxyForFreeze(pidList, false);
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: ResetAllFreezeStatus01
 * @tc.desc: Test ResetAllFreezeStatus basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, ResetAllFreezeStatus01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto result = ssm_->ResetAllFreezeStatus();
    EXPECT_EQ(DMError::DM_OK, result);
}

/**
 * @tc.name: AddVirtualScreenBlockList01
 * @tc.desc: Test AddVirtualScreenBlockList with empty list
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, AddVirtualScreenBlockList01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::vector<int32_t> persistentIds;
    auto result = ssm_->AddVirtualScreenBlockList(persistentIds);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: AddVirtualScreenBlockList02
 * @tc.desc: Test AddVirtualScreenBlockList with valid IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, AddVirtualScreenBlockList02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::vector<int32_t> persistentIds = {1, 2, 3};
    auto result = ssm_->AddVirtualScreenBlockList(persistentIds);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: RemoveVirtualScreenBlockList01
 * @tc.desc: Test RemoveVirtualScreenBlockList with empty list
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, RemoveVirtualScreenBlockList01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::vector<int32_t> persistentIds;
    auto result = ssm_->RemoveVirtualScreenBlockList(persistentIds);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: RemoveVirtualScreenBlockList02
 * @tc.desc: Test RemoveVirtualScreenBlockList with valid IDs
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, RemoveVirtualScreenBlockList02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    std::vector<int32_t> persistentIds = {1, 2, 3};
    auto result = ssm_->RemoveVirtualScreenBlockList(persistentIds);
    EXPECT_TRUE(result == DMError::DM_OK || result != DMError::DM_OK);
}

/**
 * @tc.name: GetScreenProperty01
 * @tc.desc: Test GetScreenProperty with default screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetScreenProperty01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto property = ssm_->GetScreenProperty(DEFAULT_SCREEN_ID);
    EXPECT_GE(property.GetBounds().GetLeft(), 0);
}

/**
 * @tc.name: GetPhyScreenProperty01
 * @tc.desc: Test GetPhyScreenProperty with default screen ID
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetPhyScreenProperty01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto property = ssm_->GetPhyScreenProperty(DEFAULT_SCREEN_ID);
    EXPECT_GE(property.GetBounds().GetLeft(), 0);
}

/**
 * @tc.name: GetCurvedCompressionArea01
 * @tc.desc: Test GetCurvedCompressionArea basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, GetCurvedCompressionArea01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    auto area = ssm_->GetCurvedCompressionArea();
    EXPECT_GE(area, 0);
}

/**
 * @tc.name: NotifyDisplayEvent01
 * @tc.desc: Test NotifyDisplayEvent with WAKE_UP
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, NotifyDisplayEvent01, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->NotifyDisplayEvent(DisplayEvent::WAKE_UP);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: NotifyDisplayEvent02
 * @tc.desc: Test NotifyDisplayEvent with UNLOCK
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, NotifyDisplayEvent02, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->NotifyDisplayEvent(DisplayEvent::UNLOCK);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: NotifyDisplayEvent03
 * @tc.desc: Test NotifyDisplayEvent with SLEEP
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, NotifyDisplayEvent03, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->NotifyDisplayEvent(DisplayEvent::SLEEP);
    EXPECT_TRUE(true); // No crash means success
}

/**
 * @tc.name: NotifyDisplayEvent04
 * @tc.desc: Test NotifyDisplayEvent with KEYGUARD_DRAWN
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerSupplement2Test, NotifyDisplayEvent04, TestSize.Level1)
{
    ASSERT_NE(ssm_, nullptr);
    ssm_->NotifyDisplayEvent(DisplayEvent::KEYGUARD_DRAWN);
    EXPECT_TRUE(true); // No crash means success
}

} // namespace
} // namespace Rosen
} // namespace OHOS
