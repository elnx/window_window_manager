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
#include "mock/mock_input_manager.h"
#include "session_manager/include/scene_session_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class SceneSessionManagerEventTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    static sptr<SceneSessionManager> ssm_;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;
};

sptr<SceneSessionManager> SceneSessionManagerEventTest::ssm_ = nullptr;

void SceneSessionManagerEventTest::SetUpTestCase()
{
    ssm_ = &SceneSessionManager::GetInstance();
}

void SceneSessionManagerEventTest::TearDownTestCase()
{
    ssm_ = nullptr;
}

void SceneSessionManagerEventTest::SetUp()
{
    ssm_->sceneSessionMap_.clear();
}

void SceneSessionManagerEventTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    ssm_->sceneSessionMap_.clear();
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_NullPointerEvent, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_NullPointerEvent
     * @tc.desc: 测试空指针场景
     * @tc.type: FUNC
     */
    auto result = ssm_->SendTouchEvent(nullptr, 0);
    EXPECT_EQ(result, WSError::WS_ERROR_NULLPTR);
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_NormalCase, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_NormalCase
     * @tc.desc: 测试正常场景
     * @tc.type: FUNC
     */
    auto pointerEvent = MMI::PointerEvent::Create();
    ASSERT_NE(pointerEvent, nullptr);

    pointerEvent->SetPointerId(0);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
    pointerEvent->SetDeviceId(0);

    MMI::PointerEvent::PointerItem pointerItem;
    pointerItem.SetDisplayX(100);
    pointerItem.SetDisplayY(200);
    pointerItem.SetPointerId(0);
    pointerEvent->AddPointerItem(pointerItem);

    auto result = ssm_->SendTouchEvent(pointerEvent, 1);
    EXPECT_EQ(result, WSError::WS_OK);
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_ZeroZIndex, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_ZeroZIndex
     * @tc.desc: 测试zIndex为0的边界场景
     * @tc.type: FUNC
     */
    auto pointerEvent = MMI::PointerEvent::Create();
    ASSERT_NE(pointerEvent, nullptr);

    pointerEvent->SetPointerId(0);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
    pointerEvent->SetDeviceId(0);

    MMI::PointerEvent::PointerItem pointerItem;
    pointerItem.SetDisplayX(100);
    pointerItem.SetDisplayY(200);
    pointerItem.SetPointerId(0);
    pointerEvent->AddPointerItem(pointerItem);

    auto result = ssm_->SendTouchEvent(pointerEvent, 0);
    EXPECT_EQ(result, WSError::WS_OK);
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_MaxZIndex, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_MaxZIndex
     * @tc.desc: 测试zIndex为最大值的边界场景
     * @tc.type: FUNC
     */
    auto pointerEvent = MMI::PointerEvent::Create();
    ASSERT_NE(pointerEvent, nullptr);

    pointerEvent->SetPointerId(0);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
    pointerEvent->SetDeviceId(0);

    MMI::PointerEvent::PointerItem pointerItem;
    pointerItem.SetDisplayX(100);
    pointerItem.SetDisplayY(200);
    pointerItem.SetPointerId(0);
    pointerEvent->AddPointerItem(pointerItem);

    auto result = ssm_->SendTouchEvent(pointerEvent, UINT32_MAX);
    EXPECT_EQ(result, WSError::WS_OK);
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_DifferentPointerActions, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_DifferentPointerActions
     * @tc.desc: 测试不同的触摸事件类型
     * @tc.type: FUNC
     */
    std::vector<int32_t> actions = {
        MMI::PointerEvent::POINTER_ACTION_DOWN,
        MMI::PointerEvent::POINTER_ACTION_UP,
        MMI::PointerEvent::POINTER_ACTION_MOVE,
        MMI::PointerEvent::POINTER_ACTION_CANCEL,
        MMI::PointerEvent::POINTER_ACTION_BUTTON_DOWN,
        MMI::PointerEvent::POINTER_ACTION_BUTTON_UP
    };

    for (auto action : actions) {
        auto pointerEvent = MMI::PointerEvent::Create();
        ASSERT_NE(pointerEvent, nullptr);

        pointerEvent->SetPointerId(0);
        pointerEvent->SetPointerAction(action);
        pointerEvent->SetDeviceId(0);

        MMI::PointerEvent::PointerItem pointerItem;
        pointerItem.SetDisplayX(100);
        pointerItem.SetDisplayY(200);
        pointerItem.SetPointerId(0);
        pointerEvent->AddPointerItem(pointerItem);

        auto result = ssm_->SendTouchEvent(pointerEvent, 1);
        EXPECT_EQ(result, WSError::WS_OK);
    }
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_MultiplePointerIds, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_MultiplePointerIds
     * @tc.desc: 测试多指触控场景
     * @tc.type: FUNC
     */
    for (int32_t pointerId = 0; pointerId < 10; pointerId++) {
        auto pointerEvent = MMI::PointerEvent::Create();
        ASSERT_NE(pointerEvent, nullptr);

        pointerEvent->SetPointerId(pointerId);
        pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
        pointerEvent->SetDeviceId(0);

        MMI::PointerEvent::PointerItem pointerItem;
        pointerItem.SetDisplayX(100);
        pointerItem.SetDisplayY(200);
        pointerItem.SetPointerId(pointerId);
        pointerEvent->AddPointerItem(pointerItem);

        auto result = ssm_->SendTouchEvent(pointerEvent, 1);
        EXPECT_EQ(result, WSError::WS_OK);
    }
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_BoundaryCoordinates, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_BoundaryCoordinates
     * @tc.desc: 测试边界坐标场景
     * @tc.type: FUNC
     */
    struct TestCase {
        int32_t x;
        int32_t y;
    };

    std::vector<TestCase> testCases = {
        {0, 0},
        {1920, 1080},
        {100, 100},
        {1920 - 1, 1080 - 1}
    };

    for (auto testCase : testCases) {
        auto pointerEvent = MMI::PointerEvent::Create();
        ASSERT_NE(pointerEvent, nullptr);

        pointerEvent->SetPointerId(0);
        pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
        pointerEvent->SetDeviceId(0);

        MMI::PointerEvent::PointerItem pointerItem;
        pointerItem.SetDisplayX(testCase.x);
        pointerItem.SetDisplayY(testCase.y);
        pointerItem.SetPointerId(0);
        pointerEvent->AddPointerItem(pointerItem);

        auto result = ssm_->SendTouchEvent(pointerEvent, 1);
        EXPECT_EQ(result, WSError::WS_OK);
    }
}

HWTEST_F(SceneSessionManagerEventTest, SendTouchEvent_DifferentDeviceIds, TestSize.Level1)
{
    /**
     * @tc.name: SendTouchEvent_DifferentDeviceIds
     * @tc.desc: 测试不同设备ID场景
     * @tc.type: FUNC
     */
    std::vector<int32_t> deviceIds = {0, 1, 2, 100};

    for (auto deviceId : deviceIds) {
        auto pointerEvent = MMI::PointerEvent::Create();
        ASSERT_NE(pointerEvent, nullptr);

        pointerEvent->SetPointerId(0);
        pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
        pointerEvent->SetDeviceId(deviceId);

        MMI::PointerEvent::PointerItem pointerItem;
        pointerItem.SetDisplayX(100);
        pointerItem.SetDisplayY(200);
        pointerItem.SetPointerId(0);
        pointerEvent->AddPointerItem(pointerItem);

        auto result = ssm_->SendTouchEvent(pointerEvent, 1);
        EXPECT_EQ(result, WSError::WS_OK);
    }
}
} 
} 
