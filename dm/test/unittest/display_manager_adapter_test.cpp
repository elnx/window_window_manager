/*
 * Copyright (c) 2022-2022 Huawei Device Co., Ltd.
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
#include "display_manager_adapter.h"
#include "display_manager.h"
#include "screen_manager.h"
#include "display_manager_proxy.h"
#include "window_scene.h"
#include "scene_board_judgement.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class DisplayManagerAdapterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void DisplayManagerAdapterTest::SetUpTestCase()
{
}

void DisplayManagerAdapterTest::TearDownTestCase()
{
}

void DisplayManagerAdapterTest::SetUp()
{
}

void DisplayManagerAdapterTest::TearDown()
{
}

namespace {
/**
 * @tc.name: GetDisplayInfo
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetDisplayInfo, TestSize.Level1)
{
    sptr<DisplayInfo> info = DisplayManagerAdapter::GetInstance().GetDisplayInfo(DISPLAY_ID_INVALID);
    ASSERT_EQ(info, nullptr);
}

/**
 * @tc.name: GetCutoutInfo
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetCutoutInfo, TestSize.Level1)
{
    sptr<CutoutInfo> info = DisplayManagerAdapter::GetInstance().GetCutoutInfo(DISPLAY_ID_INVALID);
    ASSERT_EQ(info, nullptr);
}

/**
 * @tc.name: GetCutoutInfoWithRotation
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetCutoutInfoWithRotation, Function | SmallTest | Level2)
{
    int32_t rotation = 0;
    sptr<CutoutInfo> info = DisplayManagerAdapter::GetInstance().
        GetCutoutInfoWithRotation(DISPLAY_ID_INVALID, rotation);
    ASSERT_EQ(info, nullptr);
}

/**
 * @tc.name: GetScreenSupportedColorGamuts
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenSupportedColorGamuts, TestSize.Level1)
{
    std::vector<ScreenColorGamut> colorGamuts;
    DMError err = ScreenManagerAdapter::GetInstance().GetScreenSupportedColorGamuts(0, colorGamuts);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetScreenColorGamut
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenColorGamut, TestSize.Level1)
{
    std::vector<ScreenColorGamut> colorGamuts;
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenColorGamut(0, -1);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    } else {
        ASSERT_EQ(err, DMError::DM_ERROR_INVALID_PARAM);
    }
}

/**
 * @tc.name: GetScreenColorGamut
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenColorGamut, TestSize.Level1)
{
    ScreenColorGamut colorGamut;
    DMError err = ScreenManagerAdapter::GetInstance().GetScreenColorGamut(0, colorGamut);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetScreenGamutMap
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenGamutMap, TestSize.Level1)
{
    ScreenGamutMap gamutMap;
    DMError err = ScreenManagerAdapter::GetInstance().GetScreenGamutMap(0, gamutMap);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    } else {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    }
}

/**
 * @tc.name: SetScreenGamutMap
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenGamutMap, TestSize.Level1)
{
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenGamutMap(0, GAMUT_MAP_CONSTANT);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    } else {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    }
}

/**
 * @tc.name: SetScreenColorTransform
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenColorTransform, TestSize.Level1)
{
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenColorTransform(0);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: SetFreeze
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetFreeze, TestSize.Level1)
{
    std::vector<DisplayId> displayIds;
    bool ret = DisplayManagerAdapter::GetInstance().SetFreeze(displayIds, false);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    } else {
        ASSERT_FALSE(ret);
    }
}

/**
 * @tc.name: GetScreenGroupInfoById
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenGroupInfoById, TestSize.Level1)
{
    auto info = ScreenManagerAdapter::GetInstance().GetScreenGroupInfoById(SCREEN_ID_INVALID);
    ASSERT_EQ(info, nullptr);
}

/**
 * @tc.name: GetScreenInfo
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenInfo, TestSize.Level1)
{
    sptr<ScreenInfo> info = ScreenManagerAdapter::GetInstance().GetScreenInfo(SCREEN_ID_INVALID);
    ASSERT_EQ(info, nullptr);
}

/**
 * @tc.name: OnRemoteDied
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, OnRemoteDied, TestSize.Level1)
{
    sptr<IRemoteObject::DeathRecipient> dmsDeath_ = nullptr;
    dmsDeath_ = new(std::nothrow) DMSDeathRecipient(ScreenManagerAdapter::GetInstance());
    dmsDeath_->OnRemoteDied(nullptr);
    EXPECT_NE(nullptr, dmsDeath_);
}

/**
 * @tc.name: OnRemoteDied01
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, OnRemoteDied01, TestSize.Level1)
{
    sptr<IRemoteObject::DeathRecipient> dmsDeath =
        new (std::nothrow) DMSDeathRecipient(ScreenManagerAdapter::GetInstance());
    ScreenManagerAdapter::GetInstance().InitDMSProxy();
    sptr<IRemoteObject> remoteObject;
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        remoteObject = ScreenManagerAdapter::GetInstance().screenSessionManagerServiceProxy_->AsObject();
    } else {
        remoteObject = DisplayManagerAdapter::GetInstance().displayManagerServiceProxy_->AsObject();
    }
    wptr<IRemoteObject> wptrDeath = remoteObject;
    dmsDeath->OnRemoteDied(wptrDeath);
    EXPECT_NE(nullptr, dmsDeath);
}

/**
 * @tc.name: Clear
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, Clear, TestSize.Level1)
{
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        ScreenManagerAdapter::GetInstance().InitDMSProxy();
        ScreenManagerAdapter::GetInstance().Clear();
        ASSERT_FALSE(ScreenManagerAdapter::GetInstance().isProxyValid_);
    } else {
        DisplayManagerAdapter::GetInstance().InitDMSProxy();
        DisplayManagerAdapter::GetInstance().Clear();
        ASSERT_FALSE(DisplayManagerAdapter::GetInstance().isProxyValid_);
    }
}

/**
 * @tc.name: Clear01
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, Clear01, TestSize.Level1)
{
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        ScreenManagerAdapter::GetInstance().InitDMSProxy();
        ScreenManagerAdapter::GetInstance().screenSessionManagerServiceProxy_ = nullptr;
        ScreenManagerAdapter::GetInstance().Clear();
        ASSERT_FALSE(ScreenManagerAdapter::GetInstance().isProxyValid_);
    } else {
        DisplayManagerAdapter::GetInstance().InitDMSProxy();
        DisplayManagerAdapter::GetInstance().displayManagerServiceProxy_ = nullptr;
        DisplayManagerAdapter::GetInstance().Clear();
        ASSERT_FALSE(DisplayManagerAdapter::GetInstance().isProxyValid_);
    }
}

/**
 * @tc.name: DisableMirror
 * @tc.desc: DisableMirror test
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, DisableMirror, TestSize.Level1)
{
    DMError ret = ScreenManagerAdapter::GetInstance().DisableMirror(false);
    ASSERT_NE(DMError::DM_OK, ret);
}

/**
 * @tc.name: HasImmersiveWindow
 * @tc.desc: test HasImmersiveWindow
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, HasImmersiveWindow, TestSize.Level1)
{
    bool immersive = false;
    DMError ret = DisplayManagerAdapter::GetInstance().HasImmersiveWindow(0u, immersive);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(ret, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(ret, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetPixelFormat
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetPixelFormat, TestSize.Level1)
{
    GraphicPixelFormat pixelFormat = GraphicPixelFormat{GRAPHIC_PIXEL_FMT_CLUT8};
    DMError err = ScreenManagerAdapter::GetInstance().GetPixelFormat(0, pixelFormat);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetPixelFormat
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetPixelFormat, TestSize.Level1)
{
    GraphicPixelFormat pixelFormat = GraphicPixelFormat{GRAPHIC_PIXEL_FMT_CLUT8};
    DMError err = ScreenManagerAdapter::GetInstance().SetPixelFormat(0, pixelFormat);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetSupportedHDRFormats
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetSupportedHDRFormats, TestSize.Level1)
{
    std::vector<ScreenHDRFormat> hdrFormats;
    DMError err = ScreenManagerAdapter::GetInstance().GetSupportedHDRFormats(0, hdrFormats);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetScreenHDRFormat
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenHDRFormat, TestSize.Level1)
{
    ScreenHDRFormat hdrFormat = ScreenHDRFormat{NOT_SUPPORT_HDR};
    DMError err = ScreenManagerAdapter::GetInstance().GetScreenHDRFormat(0, hdrFormat);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetScreenHDRFormat
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenHDRFormat, TestSize.Level1)
{
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenHDRFormat(0, 0);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetSupportedColorSpaces
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetSupportedColorSpaces, TestSize.Level1)
{
    std::vector<GraphicCM_ColorSpaceType> colorSpaces;
    DMError err = ScreenManagerAdapter::GetInstance().GetSupportedColorSpaces(0, colorSpaces);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetScreenColorSpace
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetScreenColorSpace, TestSize.Level1)
{
    GraphicCM_ColorSpaceType colorSpace = GraphicCM_ColorSpaceType::GRAPHIC_CM_COLORSPACE_NONE;
    DMError err = ScreenManagerAdapter::GetInstance().GetScreenColorSpace(0, colorSpace);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetScreenColorSpace
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenColorSpace, TestSize.Level1)
{
    GraphicCM_ColorSpaceType colorSpace = GraphicCM_ColorSpaceType::GRAPHIC_CM_COLORSPACE_NONE;
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenColorSpace(0, colorSpace);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_ERROR_RENDER_SERVICE_FAILED);
    }
}

/**
 * @tc.name: DestroyVirtualScreen
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, DestroyVirtualScreen, TestSize.Level1)
{
    VirtualScreenOption option = {"virtualScreen01", 480, 320, 2.0, nullptr, 0};
    ScreenId id = ScreenManager::GetInstance().CreateVirtualScreen(option);
    DMError err = ScreenManagerAdapter::GetInstance().DestroyVirtualScreen(id);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: SetVirtualMirrorScreenCanvasRotation
 * @tc.desc: test SetVirtualMirrorScreenCanvasRotation
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetVirtualMirrorScreenCanvasRotation, TestSize.Level1)
{
    bool canvasRotation = false;
    DMError ret = ScreenManagerAdapter::GetInstance().SetVirtualMirrorScreenCanvasRotation(0, canvasRotation);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(ret, DMError::DM_OK);
    } else {
        ASSERT_EQ(ret, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetScreenRotationLocked
 * @tc.desc: test SetScreenRotationLocked
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenRotationLocked, TestSize.Level1)
{
    bool isLocked = false;
    DMError ret = ScreenManagerAdapter::GetInstance().SetScreenRotationLocked(isLocked);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(ret, DMError::DM_OK);
    } else {
        ASSERT_EQ(ret, DMError::DM_OK);
    }
}

/**
 * @tc.name: IsScreenRotationLocked
 * @tc.desc: test IsScreenRotationLocked
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, IsScreenRotationLocked, TestSize.Level1)
{
    bool isLocked = false;
    DMError ret = ScreenManagerAdapter::GetInstance().IsScreenRotationLocked(isLocked);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(ret, DMError::DM_OK);
    } else {
        ASSERT_EQ(ret, DMError::DM_OK);
    }
}

/**
 * @tc.name: SetSpecifiedScreenPower
 * @tc.desc: test SetSpecifiedScreenPower
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetSpecifiedScreenPower, TestSize.Level1)
{
    ScreenPowerState state = ScreenPowerState::POWER_ON;
    PowerStateChangeReason reason = PowerStateChangeReason::POWER_BUTTON;
    bool ret = ScreenManagerAdapter::GetInstance().SetSpecifiedScreenPower(0, state, reason);
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    } else {
        ASSERT_FALSE(ret);
    }
}

/**
 * @tc.name: SetOrientation
 * @tc.desc: SetOrientation success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetOrientation, TestSize.Level1)
{
    Orientation orientation = Orientation::BEGIN;
    DMError err = ScreenManagerAdapter::GetInstance().SetOrientation(0, orientation);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: WakeUpBegin
 * @tc.desc: test WakeUpBegin
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, WakeUpBegin, TestSize.Level1)
{
    PowerStateChangeReason reason = PowerStateChangeReason::POWER_BUTTON;
    bool ret = DisplayManagerAdapter::GetInstance().WakeUpBegin(reason);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_FALSE(ret);
    } else {
        ASSERT_TRUE(ret);
    }
}

/**
 * @tc.name: WakeUpEnd
 * @tc.desc: test WakeUpEnd
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, WakeUpEnd, TestSize.Level1)
{
    bool ret = DisplayManagerAdapter::GetInstance().WakeUpEnd();
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    } else {
        ASSERT_TRUE(ret);
    }
}

/**
 * @tc.name: SuspendBegin
 * @tc.desc: test SuspendBegin
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SuspendBegin, TestSize.Level1)
{
    PowerStateChangeReason reason = PowerStateChangeReason::POWER_BUTTON;
    bool ret = DisplayManagerAdapter::GetInstance().SuspendBegin(reason);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    } else {
        ASSERT_TRUE(ret);
    }
}

/**
 * @tc.name: SuspendEnd
 * @tc.desc: test SuspendEnd
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SuspendEnd, TestSize.Level1)
{
    bool ret = DisplayManagerAdapter::GetInstance().SuspendEnd();
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    } else {
        ASSERT_TRUE(ret);
    }
}

/**
 * @tc.name: SetDisplayState
 * @tc.desc: test SetDisplayState
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetDisplayState, TestSize.Level1)
{
    DisplayState state = DisplayState{1};
    bool ret = DisplayManagerAdapter::GetInstance().SetDisplayState(state);
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_TRUE(ret);
    }
}

/**
 * @tc.name: MakeMirror
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, MakeMirror, TestSize.Level1)
{
    std::vector<ScreenId> mirrorScreenId;
    ScreenId screenGroupId;
    DMError err = ScreenManagerAdapter::GetInstance().MakeMirror(0, mirrorScreenId, screenGroupId);
    ASSERT_EQ(err, DMError::DM_ERROR_INVALID_PARAM);
}

/**
 * @tc.name: StopMirror
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, StopMirror, TestSize.Level1)
{
    std::vector<ScreenId> mirrorScreenIds;
    DMError err = ScreenManagerAdapter::GetInstance().StopMirror(mirrorScreenIds);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: HasPrivateWindow
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, HasPrivateWindow, TestSize.Level1)
{
    bool hasPrivateWindow = false;
    DMError err = DisplayManagerAdapter::GetInstance().HasPrivateWindow(0, hasPrivateWindow);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(DMError::DM_OK, err);
    } else {
        ASSERT_EQ(DMError::DM_OK, err);
    }
}

/**
 * @tc.name: AddSurfaceNodeToDisplay
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, AddSurfaceNodeToDisplay, TestSize.Level1)
{
    RSSurfaceNodeConfig rsSurfaceNodeConfig;
    std::shared_ptr<RSSurfaceNode> surfaceNode = std::make_shared<RSSurfaceNode>(rsSurfaceNodeConfig, true, 0);
    DMError err = DisplayManagerAdapter::GetInstance().AddSurfaceNodeToDisplay(0, surfaceNode);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(DMError::DM_ERROR_NULLPTR, err);
    } else {
        ASSERT_EQ(DMError::DM_OK, err);
    }
}

/**
 * @tc.name: RemoveSurfaceNodeFromDisplay
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, RemoveSurfaceNodeFromDisplay, TestSize.Level1)
{
    RSSurfaceNodeConfig rsSurfaceNodeConfig;
    std::shared_ptr<RSSurfaceNode> surfaceNode = std::make_shared<RSSurfaceNode>(rsSurfaceNodeConfig, true, 0);
    DMError err = DisplayManagerAdapter::GetInstance().RemoveSurfaceNodeFromDisplay(0, surfaceNode);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(DMError::DM_ERROR_NULLPTR, err);
    } else {
        ASSERT_EQ(DMError::DM_OK, err);
    }
}

/**
 * @tc.name: MakeExpand
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, MakeExpand, TestSize.Level1)
{
    std::vector<ScreenId> screenId;
    std::vector<Point> startPoint;
    ScreenId screenGroupId;
    DMError err = ScreenManagerAdapter::GetInstance().MakeExpand(screenId, startPoint, screenGroupId);
    ASSERT_EQ(err, DMError::DM_ERROR_INVALID_PARAM);
}

/**
 * @tc.name: StopExpand
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, StopExpand, TestSize.Level1)
{
    std::vector<ScreenId> expandScreenIds;
    DMError err = ScreenManagerAdapter::GetInstance().StopExpand(expandScreenIds);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: RemoveVirtualScreenFromGroup
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, RemoveVirtualScreenFromGroup, TestSize.Level1)
{
    std::vector<ScreenId> screens;
    int resultValue = 0;
    std::function<void()> func = [&]() {
        ScreenManagerAdapter::GetInstance().RemoveVirtualScreenFromGroup(screens);
        resultValue = 1;
    };
    func();
    ASSERT_EQ(resultValue, 1);
}

/**
 * @tc.name: SetScreenActiveMode
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenActiveMode, TestSize.Level1)
{
    VirtualScreenOption defaultOption = {"virtualScreen02", 480, 320, 2.0, nullptr, 0};
    ScreenId id = ScreenManager::GetInstance().CreateVirtualScreen(defaultOption);
    DMError err = ScreenManagerAdapter::GetInstance().SetScreenActiveMode(id, 100);
    ASSERT_EQ(err, DMError::DM_OK);
    ScreenManagerAdapter::GetInstance().DestroyVirtualScreen(id);
}

/**
 * @tc.name: SetVirtualPixelRatio
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetVirtualPixelRatio, TestSize.Level1)
{
    VirtualScreenOption defaultOption = {"virtualScreen03", 480, 320, 2.0, nullptr, 0};
    ScreenId id = ScreenManager::GetInstance().CreateVirtualScreen(defaultOption);
    DMError err = ScreenManagerAdapter::GetInstance().SetVirtualPixelRatio(id, 0);
    ASSERT_EQ(err, DMError::DM_OK);
    ScreenManagerAdapter::GetInstance().DestroyVirtualScreen(id);
}

/**
 * @tc.name: SetResolution
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetResolution, TestSize.Level1)
{
    VirtualScreenOption defaultOption = {"virtualScreen04", 480, 320, 2.0, nullptr, 0};
    ScreenId id = ScreenManager::GetInstance().CreateVirtualScreen(defaultOption);
    DMError err = ScreenManagerAdapter::GetInstance().SetResolution(id, 70, 100, 1);
    ASSERT_EQ(err, DMError::DM_OK);
    ScreenManagerAdapter::GetInstance().DestroyVirtualScreen(id);
}

/**
 * @tc.name: ResizeVirtualScreen
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, ResizeVirtualScreen, TestSize.Level1)
{
    DMError err = ScreenManagerAdapter::GetInstance().ResizeVirtualScreen(0, 70, 100);
    ASSERT_EQ(err, DMError::DM_OK);
}

/**
 * @tc.name: MakeUniqueScreen
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, MakeUniqueScreen, TestSize.Level1)
{
    std::vector<ScreenId> screenIds;
    std::vector<DisplayId> displayIds;
    DMError err = ScreenManagerAdapter::GetInstance().MakeUniqueScreen(screenIds, displayIds);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_ERROR_INVALID_PARAM);
    }
}

/**
 * @tc.name: GetAvailableArea
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetAvailableArea, TestSize.Level1)
{
    DMRect area;
    DMError err = DisplayManagerAdapter::GetInstance().GetAvailableArea(0, area);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(err, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(err, DMError::DM_OK);
    }
}

/**
 * @tc.name: GetAllDisplayPhysicalResolution
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetAllDisplayPhysicalResolution, TestSize.Level1)
{
    auto allSize = DisplayManagerAdapter::GetInstance().GetAllDisplayPhysicalResolution();
    ASSERT_FALSE(allSize.empty());
}

/**
 * @tc.name: SetDisplayScale
 * @tc.desc: SetDisplayScale test
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetDisplayScale, TestSize.Level1)
{
    DisplayManagerAdapter& displayManagerAdapter = DisplayManagerAdapter::GetInstance();
    constexpr float scaleX = 1.0f;
    constexpr float scaleY = 1.0f;
    constexpr float pivotX = 0.5f;
    constexpr float pivotY = 0.5f;
    sptr<DisplayInfo> displayInfo = displayManagerAdapter.GetDefaultDisplayInfo();
    ASSERT_NE(displayInfo, nullptr);
    ScreenId screenId = displayInfo->GetScreenId();
    displayManagerAdapter.SetDisplayScale(screenId, scaleX, scaleY, pivotX, pivotY);
}

/**
 * @tc.name: GetPrimaryDisplayInfo
 * @tc.desc: GetPrimaryDisplayInfo test
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetPrimaryDisplayInfo, TestSize.Level1)
{
    DisplayManagerAdapter& displayManagerAdapter = DisplayManagerAdapter::GetInstance();
    sptr<DisplayInfo> displayInfo = displayManagerAdapter.GetPrimaryDisplayInfo();
    ASSERT_NE(displayInfo, nullptr);
}

/**
 * @tc.name: SetScreenSkipProtectedWindow
 * @tc.desc: SetScreenSkipProtectedWindow test
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, SetScreenSkipProtectedWindow, TestSize.Level1)
{
    const std::vector<ScreenId> screenIds = {1001, 1002};
    bool isEnable = true;
    auto result = ScreenManagerAdapter::GetInstance().SetScreenSkipProtectedWindow(screenIds, isEnable);
    ASSERT_EQ(result, DMError::DM_OK);
}

/**
 * @tc.name: GetDisplayCapability
 * @tc.desc: GetDisplayCapability test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterTest, GetDisplayCapability, TestSize.Level1)
{
    std::string capabilitInfo;
    auto result = DisplayManagerAdapter::GetInstance().GetDisplayCapability(capabilitInfo);
    if (!SceneBoardJudgement::IsSceneBoardEnabled()) {
        ASSERT_EQ(result, DMError::DM_ERROR_DEVICE_NOT_SUPPORT);
    } else {
        ASSERT_EQ(result, DMError::DM_OK);
    }
}
}
}
}
