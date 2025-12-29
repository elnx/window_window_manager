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

#include "native_pip_window_listener.h"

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

class NativePiPWindowListenerTest : public Test {
public:
    void SetUp() override
    {
        ResetCaptures();
    }
};

/**
 * @tc.name: LifeCycleCallback_Null_NoCall
 * @tc.desc: NativePiPWindowListener lifeCycle callback null should not be called.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, LifeCycleCallback_Null_NoCall, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(static_cast<NativePipLifeCycleCallback>(nullptr));
    ASSERT_NE(listener, nullptr);
    listener->OnPreparePictureInPictureStart(1);
    listener->OnPictureInPictureStart(1);
    listener->OnPreparePictureInPictureStop(1);
    listener->OnPictureInPictureStop(1);
    listener->OnRestoreUserInterface(1);
    listener->OnPictureInPictureOperationError(1, 123);
    EXPECT_EQ(g_lc.called, 0);
}

/**
 * @tc.name: LifeCycleCallback_StateMappingCorrect
 * @tc.desc: NativePiPWindowListener lifeCycle state mapping.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, LifeCycleCallback_StateMappingCorrect, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(LifeCycleCb);
    ASSERT_NE(listener, nullptr);
    EXPECT_EQ(listener->GetLifeCycleCallbackRef(), LifeCycleCb);

    const uint32_t cid = 100;
    listener->OnPreparePictureInPictureStart(cid);
    EXPECT_EQ(g_lc.called, 1);
    EXPECT_EQ(g_lc.controllerId, cid);
    EXPECT_EQ(g_lc.state, PiPState::ABOUT_TO_START);
    EXPECT_EQ(g_lc.errCode, 0);

    listener->OnPictureInPictureStart(cid);
    EXPECT_EQ(g_lc.called, 2);
    EXPECT_EQ(g_lc.state, PiPState::STARTED);

    listener->OnPreparePictureInPictureStop(cid);
    EXPECT_EQ(g_lc.called, 3);
    EXPECT_EQ(g_lc.state, PiPState::ABOUT_TO_STOP);

    listener->OnPictureInPictureStop(cid);
    EXPECT_EQ(g_lc.called, 4);
    EXPECT_EQ(g_lc.state, PiPState::STOPPED);

    listener->OnRestoreUserInterface(cid);
    EXPECT_EQ(g_lc.called, 5);
    EXPECT_EQ(g_lc.state, PiPState::ABOUT_TO_RESTORE);

    const int32_t err = 456;
    listener->OnPictureInPictureOperationError(cid, err);
    EXPECT_EQ(g_lc.called, 6);
    EXPECT_EQ(g_lc.state, PiPState::ERROR);
    EXPECT_EQ(g_lc.errCode, err);
}

/**
 * @tc.name: ControlEventCallback_Null_NoCall
 * @tc.desc: NativePiPWindowListener control callback null should not be called.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, ControlEventCallback_Null_NoCall, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(static_cast<NativePipControlEventCallback>(nullptr));
    ASSERT_NE(listener, nullptr);
    listener->OnControlEvent(1, PiPControlType::VIDEO_NEXT, PiPControlStatus::PLAY);
    EXPECT_EQ(g_ctrl.called, 0);
}

/**
 * @tc.name: ControlEventCallback_ParamsForwarded
 * @tc.desc: NativePiPWindowListener control callback param forwarding.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, ControlEventCallback_ParamsForwarded, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(ControlCb);
    ASSERT_NE(listener, nullptr);
    EXPECT_EQ(listener->GetControlEventCallbackRef(), ControlCb);

    const uint32_t cid = 7;
    listener->OnControlEvent(cid, PiPControlType::FAST_FORWARD, PiPControlStatus::ENABLED);
    EXPECT_EQ(g_ctrl.called, 1);
    EXPECT_EQ(g_ctrl.controllerId, cid);
    EXPECT_EQ(g_ctrl.type, PiPControlType::FAST_FORWARD);
    EXPECT_EQ(g_ctrl.status, PiPControlStatus::ENABLED);
}

/**
 * @tc.name: ResizeCallback_Null_NoCall
 * @tc.desc: NativePiPWindowListener resize callback null should not be called.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, ResizeCallback_Null_NoCall, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(static_cast<NativePipResizeCallback>(nullptr));
    ASSERT_NE(listener, nullptr);
    PiPWindowSize size { .width = 10, .height = 20, .scale = 1.0 };
    listener->OnPipSizeChange(1, size);
    EXPECT_EQ(g_resize.called, 0);
}

/**
 * @tc.name: ResizeCallback_ParamsForwarded
 * @tc.desc: NativePiPWindowListener resize callback param forwarding.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, ResizeCallback_ParamsForwarded, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(ResizeCb);
    ASSERT_NE(listener, nullptr);
    EXPECT_EQ(listener->GetResizeCallbackRef(), ResizeCb);

    const uint32_t cid = 9;
    PiPWindowSize size { .width = 11, .height = 22, .scale = 1.25 };
    listener->OnPipSizeChange(cid, size);
    EXPECT_EQ(g_resize.called, 1);
    EXPECT_EQ(g_resize.controllerId, cid);
    EXPECT_EQ(g_resize.width, size.width);
    EXPECT_EQ(g_resize.height, size.height);
    EXPECT_DOUBLE_EQ(g_resize.scale, size.scale);
}

/**
 * @tc.name: StartCallback_Null_NoCall
 * @tc.desc: NativePiPWindowListener start callback null should not be called.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, StartCallback_Null_NoCall, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(static_cast<NativePipStartPipCallback>(nullptr));
    ASSERT_NE(listener, nullptr);
    listener->OnPipStart(1, 2, 3);
    EXPECT_EQ(g_start.called, 0);
}

/**
 * @tc.name: StartCallback_ParamsForwarded
 * @tc.desc: NativePiPWindowListener start callback param forwarding.
 * @tc.type: FUNC
 */
HWTEST_F(NativePiPWindowListenerTest, StartCallback_ParamsForwarded, TestSize.Level1)
{
    auto listener = sptr<NativePiPWindowListener>::MakeSptr(StartCb);
    ASSERT_NE(listener, nullptr);
    EXPECT_EQ(listener->GetStartPipCallbackRef(), StartCb);

    const uint32_t cid = 10;
    const uint8_t req = 12;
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


