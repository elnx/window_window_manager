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
#include <hisysevent.h>
#include <parameters.h>

#include "fold_screen_controller/fold_screen_sensor_manager.h"
#include "fold_screen_state_internel.h"
#include "window_manager_hilog.h"
#include "screen_session_manager.h"
#include "scene_board_judgement.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t SLEEP_TIME_US = 100000;
constexpr int32_t HALL_FOLDED_THRESHOLD = 0;
constexpr float ANGLE_MIN_VAL = 0.0F;
}

class FoldScreenSensorManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void FoldScreenSensorManagerTest::SetUpTestCase()
{
}

void FoldScreenSensorManagerTest::TearDownTestCase()
{
}

void FoldScreenSensorManagerTest::SetUp()
{
}

void FoldScreenSensorManagerTest::TearDown()
{
    usleep(SLEEP_TIME_US);
}

namespace {
/**
 * @tc.name: RegisterPostureCallback
 * @tc.desc: test function : RegisterPostureCallback
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, RegisterPostureCallback, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.RegisterPostureCallback();
    ASSERT_NE(mgr.postureUser.callback, nullptr);
}

/**
 * @tc.name: UnRegisterPostureCallback
 * @tc.desc: test function : UnRegisterPostureCallback
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, UnRegisterPostureCallback, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.UnRegisterPostureCallback();
    ASSERT_EQ(mgr.postureUser.callback, nullptr);
}

/**
 * @tc.name: RegisterHallCallback
 * @tc.desc: test function : RegisterHallCallback
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, RegisterHallCallback, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.RegisterHallCallback();
    ASSERT_NE(mgr.hallUser.callback, nullptr);
}

/**
 * @tc.name: UnRegisterHallCallback
 * @tc.desc: test function : UnRegisterHallCallback
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, UnRegisterHallCallback, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.UnRegisterHallCallback();
    ASSERT_EQ(mgr.hallUser.callback, nullptr);
}

/**
 * @tc.name: HandlePostureData
 * @tc.desc: test function : HandlePostureData
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, HandlePostureData, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.HandlePostureData(nullptr);
    EXPECT_EQ(mgr.globalAngle, -1.0F);

    SensorEvent event;
    PostureData postureData;
    postureData.angle = 45.0F;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, -1.0F);

    event.data = reinterpret_cast<uint8_t*>(&postureData);
    event.dataLen = 0;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, -1.0F);

    event.dataLen = sizeof(PostureData);
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, 45.0F);
}

/**
 * @tc.name: HandlePostureData02
 * @tc.desc: test function : HandlePostureData
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, HandlePostureData02, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();

    SensorEvent event;
    PostureData postureData;
    postureData.angle = 45.0F;
    event.data = reinterpret_cast<uint8_t*>(&postureData);
    event.dataLen = sizeof(PostureData);
    mgr.SetSensorFoldStateManager(new SensorFoldStateManager());

    mgr.globalHall = 180;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, 45);

    mgr.globalHall = 181;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, 45);

    mgr.globalHall = USHRT_MAX;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, 45);

    mgr.globalHall = -1;
    mgr.HandlePostureData(&event);
    EXPECT_EQ(mgr.globalAngle, 45);
}

/**
 * @tc.name: notifyFoldAngleChanged
 * @tc.desc: test function : notifyFoldAngleChanged
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, notifyFoldAngleChanged, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    float foldAngle = 0.0F;
    mgr.notifyFoldAngleChanged(foldAngle);
    EXPECT_EQ(foldAngle, 0.0F);

    foldAngle = 30.0F;
    mgr.notifyFoldAngleChanged(foldAngle);
    EXPECT_EQ(foldAngle, 30.0F);
}

/**
 * @tc.name: HandleHallData
 * @tc.desc: test function : HandleHallData
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, HandleHallData, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.HandleHallData(nullptr);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);

    SensorEvent event;
    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);

    FoldScreenSensorManager::ExtHallData hallData;
    event.data = reinterpret_cast<uint8_t*>(&hallData);
    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);
    
    event.dataLen = 0;
    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);

    event.dataLen = sizeof(FoldScreenSensorManager::ExtHallData);
    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);

    hallData.hall = 10;
    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, 65535);
}

/**
 * @tc.name: TriggerDisplaySwitch
 * @tc.desc: test function : TriggerDisplaySwitch
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, TriggerDisplaySwitch, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.SetSensorFoldStateManager(new SensorFoldStateManager());
    mgr.globalHall = HALL_FOLDED_THRESHOLD;
    mgr.TriggerDisplaySwitch();
    EXPECT_EQ(mgr.globalAngle, ANGLE_MIN_VAL);

    mgr.globalHall = 10;
    mgr.TriggerDisplaySwitch();
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        EXPECT_EQ(mgr.globalAngle, 25);
    } else {
        EXPECT_NE(mgr.globalAngle, 25);
    }
}

/**
 * @tc.name: HandleHallData02
 * @tc.desc: test function : HandleHallData
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, HandleHallData02, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    SensorEvent event;
    FoldScreenSensorManager::ExtHallData hallData;
    hallData = {1 << 1, 100};
    mgr.globalHall = 100;
    event.dataLen = sizeof(FoldScreenSensorManager::ExtHallData);
    event.data = reinterpret_cast<uint8_t*>(&hallData);
    mgr.SetSensorFoldStateManager(new SensorFoldStateManager());

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, 100);

    hallData = {1 << 1, 200};
    event.data = reinterpret_cast<uint8_t*>(&hallData);

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, 200);

    hallData = {1 << 1, -1};
    event.data = reinterpret_cast<uint8_t*>(&hallData);

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, 0);

    hallData = {1 << 1, USHRT_MAX};
    event.data = reinterpret_cast<uint8_t*>(&hallData);

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX);

    hallData = {1 << 1, USHRT_MAX - 1};
    event.data = reinterpret_cast<uint8_t*>(&hallData);

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, USHRT_MAX - 1);

    hallData = {1 << 1, 0};
    event.data = reinterpret_cast<uint8_t*>(&hallData);

    mgr.HandleHallData(&event);
    EXPECT_EQ(mgr.globalHall, ANGLE_MIN_VAL);
}

/**
 * @tc.name: RegisterApplicationStateObserver
 * @tc.desc: test function : RegisterApplicationStateObserver
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, RegisterApplicationStateObserver, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    mgr.SetSensorFoldStateManager(new SensorFoldStateManager());
    mgr.RegisterApplicationStateObserver();
}

/**
 * @tc.name: SetFoldScreenPolicy
 * @tc.desc: test function : SetFoldScreenPolicy
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, SetFoldScreenPolicy, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    sptr<FoldScreenPolicy> foldScreenPolicy = new FoldScreenPolicy();

    mgr.SetFoldScreenPolicy(foldScreenPolicy);
    EXPECT_EQ(mgr.foldScreenPolicy_, foldScreenPolicy);
}

/**
 * @tc.name: SetSensorFoldStateManager
 * @tc.desc: test function : SetSensorFoldStateManager
 * @tc.type: FUNC
 */
HWTEST_F(FoldScreenSensorManagerTest, SetSensorFoldStateManager, Function | SmallTest | Level3)
{
    FoldScreenSensorManager mgr = FoldScreenSensorManager();
    sptr<SensorFoldStateManager> sensorFoldStateManager = new SensorFoldStateManager();

    mgr.SetSensorFoldStateManager(sensorFoldStateManager);
    EXPECT_EQ(mgr.sensorFoldStateManager_, sensorFoldStateManager);
}

}
} // namespace Rosen
} // namespace OHOS