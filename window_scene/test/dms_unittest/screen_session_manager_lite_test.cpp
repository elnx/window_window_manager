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

#include "iremote_object_mocker.h"
#include "zidl/screen_session_manager_proxy.h"
#include "screen_session_manager/include/screen_session_manager_lite.h"
#include "window_manager_hilog.h"
#include "display_manager_agent_default.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t SLEEP_TIME_US = 100000;
}

class ScreenSessionManagerLiteTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ScreenSessionManagerLiteTest::SetUpTestCase()
{
}

void ScreenSessionManagerLiteTest::TearDownTestCase()
{
}

void ScreenSessionManagerLiteTest::SetUp()
{
}

void ScreenSessionManagerLiteTest::TearDown()
{
    usleep(SLEEP_TIME_US);
}

namespace {

/**
 * @tc.name: ConnectToServer01
 * @tc.desc: ConnectToServer
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, ConnectToServer01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    screenSessionManagerLite.ConnectToServer();
    ASSERT_EQ(screenSessionManagerLite.screenSessionManager_, nullptr);
}

/**
 * @tc.name: ConnectToServer02
 * @tc.desc: ConnectToServer
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, ConnectToServer02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    screenSessionManagerLite.ConnectToServer();
    ASSERT_NE(screenSessionManagerLite.screenSessionManager_, nullptr);
}

/**
 * @tc.name: RegisterDisplayManagerAgent01
 * @tc.desc: RegisterDisplayManagerAgent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, RegisterDisplayManagerAgent01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IDisplayManagerAgent> displayManagerAgent= new DisplayManagerAgentDefault();
    DisplayManagerAgentType type = DisplayManagerAgentType::DISPLAY_POWER_EVENT_LISTENER;
    DMError ret = screenSessionManagerLite.RegisterDisplayManagerAgent(displayManagerAgent, type);
    ASSERT_EQ(ret, DMError::DM_ERROR_NULLPTR);
}

/**
 * @tc.name: RegisterDisplayManagerAgent02
 * @tc.desc: RegisterDisplayManagerAgent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, RegisterDisplayManagerAgent02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    sptr<IDisplayManagerAgent> displayManagerAgent= new DisplayManagerAgentDefault();
    DisplayManagerAgentType type = DisplayManagerAgentType::DISPLAY_POWER_EVENT_LISTENER;
    DMError ret = screenSessionManagerLite.RegisterDisplayManagerAgent(displayManagerAgent, type);
    ASSERT_EQ(ret, DMError::DM_OK);
}

/**
 * @tc.name: UnregisterDisplayManagerAgent01
 * @tc.desc: UnregisterDisplayManagerAgent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, UnregisterDisplayManagerAgent01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IDisplayManagerAgent> displayManagerAgent= new DisplayManagerAgentDefault();
    DisplayManagerAgentType type = DisplayManagerAgentType::DISPLAY_POWER_EVENT_LISTENER;
    DMError ret = screenSessionManagerLite.UnregisterDisplayManagerAgent(displayManagerAgent, type);
    ASSERT_EQ(ret, DMError::DM_ERROR_NULLPTR);
}

/**
 * @tc.name: UnregisterDisplayManagerAgent02
 * @tc.desc: UnregisterDisplayManagerAgent
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, UnregisterDisplayManagerAgent02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    sptr<IDisplayManagerAgent> displayManagerAgent= new DisplayManagerAgentDefault();
    DisplayManagerAgentType type = DisplayManagerAgentType::DISPLAY_POWER_EVENT_LISTENER;
    DMError ret = screenSessionManagerLite.UnregisterDisplayManagerAgent(displayManagerAgent, type);
    ASSERT_EQ(ret, DMError::DM_OK);
}

/**
 * @tc.name: GetFoldDisplayMode01
 * @tc.desc: GetFoldDisplayMode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetFoldDisplayMode01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    FoldDisplayMode ret = screenSessionManagerLite.GetFoldDisplayMode();
    ASSERT_EQ(ret, FoldDisplayMode::UNKNOWN);
}

/**
 * @tc.name: GetFoldDisplayMode02
 * @tc.desc: GetFoldDisplayMode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetFoldDisplayMode02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    FoldDisplayMode ret = screenSessionManagerLite.GetFoldDisplayMode();
    ASSERT_EQ(ret, FoldDisplayMode::UNKNOWN);
}

/**
 * @tc.name: SetFoldDisplayMode
 * @tc.desc: SetFoldDisplayMode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, SetFoldDisplayMode, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    FoldDisplayMode displayMode = FoldDisplayMode::FULL;
    screenSessionManagerLite.SetFoldDisplayMode(displayMode);
    ASSERT_NE(screenSessionManagerLite.screenSessionManager_, nullptr);
}

/**
 * @tc.name: IsFoldable01
 * @tc.desc: IsFoldable
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, IsFoldable01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    bool ret = screenSessionManagerLite.IsFoldable();
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: IsFoldable02
 * @tc.desc: IsFoldable
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, IsFoldable02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    bool ret = screenSessionManagerLite.IsFoldable();
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: GetFoldStatus01
 * @tc.desc: GetFoldStatus
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetFoldStatus01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    FoldStatus ret = screenSessionManagerLite.GetFoldStatus();
    ASSERT_EQ(ret, FoldStatus::UNKNOWN);
}

/**
 * @tc.name: GetFoldStatus02
 * @tc.desc: GetFoldStatus
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetFoldStatus02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    FoldStatus ret = screenSessionManagerLite.GetFoldStatus();
    ASSERT_EQ(ret, FoldStatus::UNKNOWN);
}

/**
 * @tc.name: GetDefaultDisplayInfo01
 * @tc.desc: GetDefaultDisplayInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetDefaultDisplayInfo01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<DisplayInfo> ret = screenSessionManagerLite.GetDefaultDisplayInfo();
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: GetDefaultDisplayInfo02
 * @tc.desc: GetDefaultDisplayInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetDefaultDisplayInfo02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    sptr<DisplayInfo> ret = screenSessionManagerLite.GetDefaultDisplayInfo();
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: GetDisplayInfoById01
 * @tc.desc: GetDisplayInfoById
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetDisplayInfoById01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    DisplayId displayId = 0;
    sptr<DisplayInfo> ret = screenSessionManagerLite.GetDisplayInfoById(displayId);
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: GetDisplayInfoById02
 * @tc.desc: GetDisplayInfoById
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetDisplayInfoById02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    DisplayId displayId = 0;
    sptr<DisplayInfo> ret = screenSessionManagerLite.GetDisplayInfoById(displayId);
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: GetCutoutInfo01
 * @tc.desc: GetCutoutInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetCutoutInfo01, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    DisplayId displayId = 0;
    sptr<CutoutInfo> ret = screenSessionManagerLite.GetCutoutInfo(displayId);
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: GetCutoutInfo02
 * @tc.desc: GetCutoutInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, GetCutoutInfo02, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    screenSessionManagerLite.screenSessionManager_ = new ScreenSessionManagerProxy(iRemoteObjectMocker);
    DisplayId displayId = 0;
    sptr<CutoutInfo> ret = screenSessionManagerLite.GetCutoutInfo(displayId);
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.name: Clear
 * @tc.desc: Clear
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerLiteTest, Clear, Function | SmallTest | Level3)
{
    ScreenSessionManagerLite screenSessionManagerLite = ScreenSessionManagerLite();
    screenSessionManagerLite.Clear();
    ASSERT_EQ(screenSessionManagerLite.screenSessionManager_, nullptr);
}
}
} // namespace Rosen
} // namespace OHOS