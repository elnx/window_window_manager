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

// test-only access to private members for verifying callback wiring
#define private public
#define protected public
#include "web_picture_in_picture_controller_interface.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {

struct LifeCycleCapture {
    int called = 0;
    uint32_t controllerId = 0;
    PiPState state = PiPState::ERROR;
    int32_t errCode = -1;
};

struct ControlCapture {
    int called = 0;
    uint32_t controllerId = 0;
    PiPControlType type = PiPControlType::VIDEO_PLAY_PAUSE;
    PiPControlStatus status = PiPControlStatus::PAUSE;
};

struct ResizeCapture {
    int called = 0;
    uint32_t controllerId = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    double scale = 0.0;
};

struct StartCapture {
    int called = 0;
    uint32_t controllerId = 0;
    uint8_t requestId = 0;
    uint64_t surfaceId = 0;
};

LifeCycleCapture g_lc;
ControlCapture g_ctrl;
ResizeCapture g_resize;
StartCapture g_start;

void ResetCaptures()
{
    g_lc = {};
    g_ctrl = {};
    g_resize = {};
    g_start = {};
}

void LifeCycleCb(uint32_t controllerId, PiPState state, int32_t errcode)
{
    g_lc.called++;
    g_lc.controllerId = controllerId;
    g_lc.state = state;
    g_lc.errCode = errcode;
}

void ControlCb(uint32_t controllerId, PiPControlType controlType, PiPControlStatus status)
{
    g_ctrl.called++;
    g_ctrl.controllerId = controllerId;
    g_ctrl.type = controlType;
    g_ctrl.status = status;
}

void ResizeCb(uint32_t controllerId, uint32_t width, uint32_t height, double scale)
{
    g_resize.called++;
    g_resize.controllerId = controllerId;
    g_resize.width = width;
    g_resize.height = height;
    g_resize.scale = scale;
}

void StartCb(uint32_t controllerId, uint8_t requestId, uint64_t surfaceId)
{
    g_start.called++;
    g_start.controllerId = controllerId;
    g_start.requestId = requestId;
    g_start.surfaceId = surfaceId;
}

class WebPiPControllerInterfaceCallbackTest : public Test {
public:
    void SetUp() override
    {
        ResetCaptures();
        pipConfig.mainWindowId = 100;
        pipConfig.pipTemplateType = 1;
        pipConfig.width = 100;
        pipConfig.height = 150;
        pipConfig.controlGroup = {101};
        pipConfig.env = reinterpret_cast<napi_env>(&num);
        controller = sptr<WebPictureInPictureControllerInterface>::MakeSptr();
        ASSERT_NE(controller, nullptr);
        ASSERT_EQ(controller->Create(pipConfig), WMError::WM_OK);
    }

    int num = 0;
    PiPConfig pipConfig{};
    sptr<WebPictureInPictureControllerInterface> controller = nullptr;
};

/**
 * @tc.name: CallbackWire_LifeCycle
 * @tc.desc: Verify lifecycle callback wiring by invoking listener directly.
 * @tc.type: FUNC
 */
HWTEST_F(WebPiPControllerInterfaceCallbackTest, CallbackWire_LifeCycle, TestSize.Level1)
{
    ASSERT_EQ(controller->RegisterLifeCycleListener(LifeCycleCb), WMError::WM_OK);
    ASSERT_EQ(controller->lifeCycleCallbackSet_.size(), 1u);

    auto listener = *controller->lifeCycleCallbackSet_.begin();
    ASSERT_NE(listener, nullptr);

    const uint32_t cid = 200;
    listener->OnPreparePictureInPictureStart(cid);
    EXPECT_EQ(g_lc.called, 1);
    EXPECT_EQ(g_lc.controllerId, cid);
    EXPECT_EQ(g_lc.state, PiPState::ABOUT_TO_START);

    listener->OnPictureInPictureStart(cid);
    EXPECT_EQ(g_lc.called, 2);
    EXPECT_EQ(g_lc.state, PiPState::STARTED);

    listener->OnPictureInPictureOperationError(cid, 123);
    EXPECT_EQ(g_lc.called, 3);
    EXPECT_EQ(g_lc.state, PiPState::ERROR);
    EXPECT_EQ(g_lc.errCode, 123);
}

/**
 * @tc.name: CallbackWire_ControlEvent
 * @tc.desc: Verify control event callback wiring by invoking listener directly.
 * @tc.type: FUNC
 */
HWTEST_F(WebPiPControllerInterfaceCallbackTest, CallbackWire_ControlEvent, TestSize.Level1)
{
    ASSERT_EQ(controller->RegisterControlEventListener(ControlCb), WMError::WM_OK);
    ASSERT_EQ(controller->controlEventCallbackSet_.size(), 1u);

    auto listener = *controller->controlEventCallbackSet_.begin();
    ASSERT_NE(listener, nullptr);

    const uint32_t cid = 201;
    listener->OnControlEvent(cid, PiPControlType::VIDEO_NEXT, PiPControlStatus::PLAY);
    EXPECT_EQ(g_ctrl.called, 1);
    EXPECT_EQ(g_ctrl.controllerId, cid);
    EXPECT_EQ(g_ctrl.type, PiPControlType::VIDEO_NEXT);
    EXPECT_EQ(g_ctrl.status, PiPControlStatus::PLAY);
}

/**
 * @tc.name: CallbackWire_Resize
 * @tc.desc: Verify resize callback wiring by invoking listener directly.
 * @tc.type: FUNC
 */
HWTEST_F(WebPiPControllerInterfaceCallbackTest, CallbackWire_Resize, TestSize.Level1)
{
    ASSERT_EQ(controller->RegisterResizeListener(ResizeCb), WMError::WM_OK);
    ASSERT_EQ(controller->resizeCallbackSet_.size(), 1u);

    auto listener = *controller->resizeCallbackSet_.begin();
    ASSERT_NE(listener, nullptr);

    const uint32_t cid = 202;
    PiPWindowSize size { .width = 11, .height = 22, .scale = 1.25 };
    listener->OnPipSizeChange(cid, size);
    EXPECT_EQ(g_resize.called, 1);
    EXPECT_EQ(g_resize.controllerId, cid);
    EXPECT_EQ(g_resize.width, 11u);
    EXPECT_EQ(g_resize.height, 22u);
    EXPECT_DOUBLE_EQ(g_resize.scale, 1.25);
}

/**
 * @tc.name: CallbackWire_StartPip
 * @tc.desc: Verify start callback wiring by invoking listener directly.
 * @tc.type: FUNC
 */
HWTEST_F(WebPiPControllerInterfaceCallbackTest, CallbackWire_StartPip, TestSize.Level1)
{
    ASSERT_EQ(controller->RegisterStartPipListener(StartCb), WMError::WM_OK);
    ASSERT_EQ(controller->startPipCallbackSet_.size(), 1u);

    auto listener = *controller->startPipCallbackSet_.begin();
    ASSERT_NE(listener, nullptr);

    const uint32_t cid = 203;
    const uint8_t req = 7;
    const uint64_t sid = 123456;
    listener->OnPipStart(cid, req, sid);
    EXPECT_EQ(g_start.called, 1);
    EXPECT_EQ(g_start.controllerId, cid);
    EXPECT_EQ(g_start.requestId, req);
    EXPECT_EQ(g_start.surfaceId, sid);
}

} // namespace
} // namespace Rosen
} // namespace OHOS


