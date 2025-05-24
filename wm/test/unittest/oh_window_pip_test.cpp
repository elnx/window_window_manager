/*
 * Copyright (c) 2023-2023 Huawei Device Co., Ltd.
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
#include "parameters.h"
#include "oh_window_pip.h"

#include "oh_window_comm.h"
#include "web_picture_in_picture_controller_interface.h"
#include "window_manager_hilog.h"
using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class OHWindowPipTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    PictureInPicture_PiPConfig config;
    uint32_t mainWindowId;
    uint32_t width;
    uint32_t height;
    uint8_t controlGroupLength;
    PictureInPicture_PiPTemplateType pipTemplateType;
    PictureInPicture_PiPControlGroup controlGroup[1] = {PictureInPicture_PiPControlGroup::VIDEO_PLAY_VIDEO_PREVIOUS_NEXT};
    napi_env env;
};

void OHWindowPipTest::SetUpTestCase()
{
}

void OHWindowPipTest::TearDownTestCase()
{
}

void OHWindowPipTest::SetUp()
{
    mainWindowId = 100;
    pipTemplateType = PictureInPicture_PiPTemplateType::VIDEO_PLAY;
    width = 100;
    height = 150;
    controlGroupLength = 1;
    int num = 0;
    env = reinterpret_cast<napi_env>(&num);
    config = {mainWindowId, pipTemplateType, width, height, controlGroup, controlGroupLength, env};
}

void OHWindowPipTest::TearDown()
{

}

void PipStartPipCallback(uint32_t controllerId, uint8_t requestId, uint64_t surfaceId)
{
}

void PipLifeCycleCallback(uint32_t controllerId, PictureInPicture_PiPState state, int32_t errorCode)
{
}

void PipControlEventCallback(uint32_t controllerId, PictureInPicture_PiPControlType controlType, PictureInPicture_PiPControlStatus status)
{
}

void PipResizeCallback(uint32_t controllerId, uint32_t width, uint32_t height, double scale)
{
}

namespace {
/**
 * @tc.name: OH_PictureInPicture_CreatePip
 * @tc.desc: OH_PictureInPicture_CreatePip
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_CreatePip, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(ret, WindowManager_ErrorCode::OK);
    EXPECT_EQ(pipControllerId_, 0);
}

/**
 * @tc.name: OH_PictureInPicture_DeletePip
 * @tc.desc: OH_PictureInPicture_DeletePip
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_DeletePip, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_DeletePip(pipControllerId_));
    OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_DeletePip(10000));
}

/**
 * @tc.name: OH_PictureInPicture_StartPip
 * @tc.desc: OH_PictureInPicture_StartPip
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_StartPip, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_StartPip(10000));
}

/**
 * @tc.name: OH_PictureInPicture_StopPip
 * @tc.desc: OH_PictureInPicture_StopPip
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_StopPip, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_StartPip(pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_StopPip(10000));

}

/**
 * @tc.name: OH_PictureInPicture_UpdatePipContentSize
 * @tc.desc: OH_PictureInPicture_UpdatePipContentSize
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UpdatePipContentSize, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_UpdatePipContentSize(10000, 50, 100);
    EXPECT_EQ(100, config.width);
    EXPECT_EQ(150, config.height);
}

/**
 * @tc.name: OH_PictureInPicture_RegisterStartPipCallback
 * @tc.desc: OH_PictureInPicture_RegisterStartPipCallback
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_RegisterStartPipCallback, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback));
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_RegisterStartPipCallback(10000, PipStartPipCallback));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterStartPipCallback
 * @tc.desc: OH_PictureInPicture_UnregisterStartPipCallback
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterStartPipCallback, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterStartPipCallback(pipControllerId_, PipStartPipCallback));
    OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterStartPipCallback(10000, PipStartPipCallback));
    OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterStartPipCallback(pipControllerId_, nullptr));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterAllStartPipCallbacks
 * @tc.desc: OH_PictureInPicture_UnregisterAllStartPipCallbacks
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterAllStartPipCallbacks, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterAllStartPipCallbacks(pipControllerId_));
    OH_PictureInPicture_RegisterStartPipCallback(pipControllerId_, PipStartPipCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterAllStartPipCallbacks(10000));
}

/**
 * @tc.name: OH_PictureInPicture_RegisterLifecycleListener
 * @tc.desc: OH_PictureInPicture_RegisterLifecycleListener
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_RegisterLifecycleListener, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback));
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_RegisterLifecycleListener(10000, PipLifeCycleCallback));
}

/**
 * @tc.name: OH_PictureInPicture_UnregisterLifecycleListener
 * @tc.desc: OH_PictureInPicture_UnregisterLifecycleListener
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterLifecycleListener, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterLifecycleListener(pipControllerId_, PipLifeCycleCallback));
    OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterLifecycleListener(10000, PipLifeCycleCallback));
    OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterLifecycleListener(pipControllerId_, nullptr));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterAllLifecycleListeners
 * @tc.desc: OH_PictureInPicture_UnregisterAllLifecycleListeners
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterAllLifecycleListeners, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterAllLifecycleListeners(pipControllerId_));
    OH_PictureInPicture_RegisterLifecycleListener(pipControllerId_, PipLifeCycleCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterAllLifecycleListeners(10000));

}

/**
 * @tc.name: OH_PictureInPicture_RegisterControlEventListener
 * @tc.desc: OH_PictureInPicture_RegisterControlEventListener
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_RegisterControlEventListener, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_RegisterControlEventListener(pipControllerId_, PipControlEventCallback));
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_RegisterControlEventListener(10000, PipControlEventCallback));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterAllControlEventListeners
 * @tc.desc: OH_PictureInPicture_UnregisterAllControlEventListeners
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterAllControlEventListeners, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterControlEventListener(pipControllerId_, PipControlEventCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterAllControlEventListeners(pipControllerId_));
    OH_PictureInPicture_RegisterControlEventListener(pipControllerId_, PipControlEventCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterAllControlEventListeners(10000));

}

/**
 * @tc.name: OH_PictureInPicture_RegisterResizeListener
 * @tc.desc: OH_PictureInPicture_RegisterResizeListener
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_RegisterResizeListener, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback));
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_RegisterResizeListener(10000, PipResizeCallback));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterResizeListener
 * @tc.desc: OH_PictureInPicture_UnregisterResizeListener
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterResizeListener, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterResizeListener(pipControllerId_, PipResizeCallback));
    OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterResizeListener(10000, PipResizeCallback));
    OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterResizeListener(pipControllerId_, nullptr));

}

/**
 * @tc.name: OH_PictureInPicture_UnregisterAllResizeListeners
 * @tc.desc: OH_PictureInPicture_UnregisterAllResizeListeners
 * @tc.type: FUNC
 */
HWTEST_F(OHWindowPipTest, OH_PictureInPicture_UnregisterAllResizeListeners, TestSize.Level1)
{
    uint32_t pipControllerId_ = 0;
    auto ret = OH_PictureInPicture_CreatePip(&config, &pipControllerId_);
    EXPECT_EQ(WindowManager_ErrorCode::OK, ret);
    OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback);
    EXPECT_EQ(WindowManager_ErrorCode::OK, OH_PictureInPicture_UnregisterAllControlEventListeners(pipControllerId_));
    OH_PictureInPicture_RegisterResizeListener(pipControllerId_, PipResizeCallback);
    EXPECT_EQ(WindowManager_ErrorCode::WINDOW_MANAGER_ERRORCODE_INCORRECT_PARAM, OH_PictureInPicture_UnregisterAllResizeListeners(10000));
}
}
}
}
