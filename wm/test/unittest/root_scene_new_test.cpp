/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include <event_handler.h>
#include <gtest/gtest.h>
#include <input_manager.h>
#include <ui_content.h>
#include "mock_uicontent.h"
#include <viewport_config.h>
#include "root_scene.h"
#include "screen_scene.h"

#include "app_mgr_client.h"
#include "mock_uicontent.h"
#include "singleton.h"
#include "singleton_container.h"

#include "vsync_station.h"
#include "window_manager_hilog.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
const uint32_t MOCK_LEM_SUB_WIDTH = 340;
const uint32_t MOCK_LEM_SUB_HEIGHT = 340;
namespace {
    std::string g_errLog;
    void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char *tag,
        const char *msg)
    {
        g_errLog = msg;
    }
}
class RootSceneNewTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;
};

void RootSceneNewTest::SetUpTestCase() {}

void RootSceneNewTest::TearDownTestCase() {}

void RootSceneNewTest::SetUp() {}

void RootSceneNewTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
}

namespace {
/**
 * @tc.name: LoadContent01
 * @tc.desc: context is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, LoadContent01, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.LoadContent("a", nullptr, nullptr, nullptr);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: UpdateViewportConfig01
 * @tc.desc: UpdateViewportConfig Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateViewportConfig01, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    RootScene rootScene;
    Rect rect;

    rootScene.uiContent_ = nullptr;
    rootScene.UpdateViewportConfig(rect, WindowSizeChangeReason::UNDEFINED);
    EXPECT_FALSE(g_errLog.find("uiContent_ is nullptr!") != std::string::npos);

    rootScene.uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene.UpdateViewportConfig(rect, WindowSizeChangeReason::UNDEFINED);

    rect.width_ = MOCK_LEM_SUB_WIDTH;
    rect.height_ = MOCK_LEM_SUB_HEIGHT;
    rootScene.UpdateViewportConfig(rect, WindowSizeChangeReason::UNDEFINED);
    EXPECT_EQ(1, rootScene.GetWindowId());
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: UpdateConfiguration
 * @tc.desc: UpdateConfiguration Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateConfiguration, TestSize.Level1)
{
    RootScene rootScene;
    sptr<RootScene> staticRootScene = sptr<RootScene>::MakeSptr();
    wptr<Window> weakWindow(staticRootScene);
    rootScene.AddRootScene(DEFAULT_DISPLAY_ID, weakWindow);
    rootScene.AddRootScene(100, nullptr);

    std::shared_ptr<AppExecFwk::Configuration> configuration = std::make_shared<AppExecFwk::Configuration>();
    rootScene.uiContent_ = nullptr;
    rootScene.UpdateConfiguration(configuration);

    rootScene.uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene.UpdateConfiguration(configuration);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: UpdateConfigurationForSpecified
 * @tc.desc: UpdateConfigurationForSpecified Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateConfigurationForSpecified, TestSize.Level1)
{
    RootScene rootScene;
    std::shared_ptr<AppExecFwk::Configuration> configuration;
    std::shared_ptr<Global::Resource::ResourceManager> resourceManager;

    rootScene.uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene.UpdateConfigurationForSpecified(configuration, resourceManager);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: UpdateConfigurationForAll
 * @tc.desc: UpdateConfigurationForAll Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateConfigurationForAll, TestSize.Level1)
{
    RootScene rootScene;
    std::shared_ptr<AppExecFwk::Configuration> configuration = std::make_shared<AppExecFwk::Configuration>();

    auto prevStaticRootScene = RootScene::staticRootScene_;
    rootScene.UpdateConfigurationForAll(configuration);

    sptr<RootScene> staticRootScene = sptr<RootScene>::MakeSptr();
    RootScene::staticRootScene_ = staticRootScene;
    rootScene.UpdateConfigurationForAll(configuration);

    RootScene::staticRootScene_ = prevStaticRootScene;
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: RegisterInputEventListener01
 * @tc.desc: RegisterInputEventListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterInputEventListener01, TestSize.Level1)
{
    sptr<RootScene> rootScene = sptr<RootScene>::MakeSptr();
    rootScene->RegisterInputEventListener();
    EXPECT_EQ(1, rootScene->GetWindowId());
}

/**
 * @tc.name: RequestVsyncErr
 * @tc.desc: RequestVsync Test Err
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RequestVsyncErr, TestSize.Level1)
{
    RootScene rootScene;
    std::shared_ptr<VsyncCallback> vsyncCallback = std::make_shared<VsyncCallback>();
    rootScene.RequestVsync(vsyncCallback);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: GetVSyncPeriod
 * @tc.desc: GetVSyncPeriod Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetVSyncPeriod, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.GetVSyncPeriod();
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: FlushFrameRate
 * @tc.desc: FlushFrameRate Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, FlushFrameRate, TestSize.Level1)
{
    RootScene rootScene;
    uint32_t rate = 120;
    int32_t animatorExpectedFrameRate = -1;
    rootScene.FlushFrameRate(rate, animatorExpectedFrameRate);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetFrameLayoutFinishCallback
 * @tc.desc: SetFrameLayoutFinishCallback Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetFrameLayoutFinishCallback, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.SetFrameLayoutFinishCallback(nullptr);
    ASSERT_EQ(rootScene.frameLayoutFinishCb_, nullptr);

    rootScene.uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene.SetFrameLayoutFinishCallback(nullptr);
    ASSERT_EQ(rootScene.frameLayoutFinishCb_, nullptr);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetUiDvsyncSwitch
 * @tc.desc: SetUiDvsyncSwitch Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetUiDvsyncSwitchSucc, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.SetUiDvsyncSwitch(true);
    rootScene.SetUiDvsyncSwitch(false);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetUiDvsyncSwitch
 * @tc.desc: SetUiDvsyncSwitch Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetUiDvsyncSwitchErr, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.SetUiDvsyncSwitch(true);
    rootScene.SetUiDvsyncSwitch(false);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetTouchEvent
 * @tc.desc: SetTouchEvent Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetTouchEventSucc, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.SetTouchEvent(0);
    rootScene.SetTouchEvent(1);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetTouchEvent
 * @tc.desc: SetTouchEvent Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetTouchEventErr, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.SetTouchEvent(0);
    rootScene.SetTouchEvent(1);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: IsLastFrameLayoutFinished
 * @tc.desc: IsLastFrameLayoutFinished Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, IsLastFrameLayoutFinished, TestSize.Level1)
{
    RootScene rootScene;
    auto ret = rootScene.IsLastFrameLayoutFinished();
    EXPECT_EQ(ret, true);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: OnFlushUIParams
 * @tc.desc: OnFlushUIParams Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, OnFlushUIParams, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.OnFlushUIParams();
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: OnBundleUpdated
 * @tc.desc: OnBundleUpdated Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, OnBundleUpdated, TestSize.Level1)
{
    RootScene rootScene;
    std::string bundleName = "test";
    rootScene.OnBundleUpdated(bundleName);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetDisplayOrientation
 * @tc.desc: SetDisplayOrientation Test01
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetDisplayOrientationTest01, TestSize.Level1)
{
    RootScene rootScene;
    int32_t orientation = 0;
    rootScene.SetDisplayOrientation(orientation);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: SetDisplayOrientation
 * @tc.desc: SetDisplayOrientation Test02
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, SetDisplayOrientationTest02, TestSize.Level1)
{
    RootScene rootScene;
    int32_t orientation = 100;
    rootScene.SetDisplayOrientation(orientation);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: RegisterAvoidAreaChangeListener
 * @tc.desc: RegisterAvoidAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterAvoidAreaChangeListener001, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.updateRootSceneAvoidAreaCallback_ = [] {};
    sptr<IAvoidAreaChangedListener> listener = sptr<IAvoidAreaChangedListener>::MakeSptr();
    auto ret = rootScene.RegisterAvoidAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: RegisterAvoidAreaChangeListener
 * @tc.desc: RegisterAvoidAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterAvoidAreaChangeListener002, TestSize.Level1)
{
    RootScene rootScene;
    rootScene.updateRootSceneAvoidAreaCallback_ = [] {};
    sptr<IAvoidAreaChangedListener> listener = nullptr;
    auto ret = rootScene.RegisterAvoidAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: UnregisterAvoidAreaChangeListener
 * @tc.desc: UnregisterAvoidAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UnregisterAvoidAreaChangeListener001, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IAvoidAreaChangedListener> listener = sptr<IAvoidAreaChangedListener>::MakeSptr();
    auto ret = rootScene.UnregisterAvoidAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterAvoidAreaChangeListener
 * @tc.desc: UnregisterAvoidAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UnregisterAvoidAreaChangeListener002, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IAvoidAreaChangedListener> listener = nullptr;
    auto ret = rootScene.UnregisterAvoidAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: NotifyAvoidAreaChangeForRoot
 * @tc.desc: NotifyAvoidAreaChangeForRoot Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, NotifyAvoidAreaChangeForRoot, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IAvoidAreaChangedListener> listener = sptr<IAvoidAreaChangedListener>::MakeSptr();
    ASSERT_NE(nullptr, listener);
    rootScene.avoidAreaChangeListeners_.insert(listener);
    AvoidAreaType type = AvoidAreaType::TYPE_SYSTEM_GESTURE;
    AvoidArea avoidArea;
    rootScene.NotifyAvoidAreaChangeForRoot(new AvoidArea(avoidArea), type);
}

/**
 * @tc.name: GetAvoidAreaByType
 * @tc.desc: GetAvoidAreaByType Test err
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetAvoidAreaByType, TestSize.Level1)
{
    RootScene rootScene;
    AvoidAreaType type = AvoidAreaType::TYPE_SYSTEM_GESTURE;
    AvoidArea avoidArea;
    rootScene.getSessionAvoidAreaByTypeCallback_ = nullptr;

    auto ret = rootScene.GetAvoidAreaByType(type, avoidArea);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: GetAvoidAreaByTypeTest
 * @tc.desc: GetAvoidAreaByType Test err
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetAvoidAreaByTypeTest, TestSize.Level1)
{
    RootScene rootScene;
    AvoidAreaType type = AvoidAreaType::TYPE_SYSTEM_GESTURE;
    AvoidArea avoidArea;
    AvoidArea testAvoidArea;
    testAvoidArea.topRect_ = {1, 1, 1, 1};
    GetSessionAvoidAreaByTypeCallback func = [testAvoidArea](AvoidAreaType type)->AvoidArea {
        return testAvoidArea;
    };
    rootScene.getSessionAvoidAreaByTypeCallback_ = func;

    auto ret = rootScene.GetAvoidAreaByType(type, avoidArea, Rect::EMPTY_RECT, 15);
    EXPECT_EQ(WMError::WM_DO_NOTHING, ret);
}

/**
 * @tc.name: GetAvoidAreaByTypeTest001
 * @tc.desc: GetAvoidAreaByType Test err
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetAvoidAreaByTypeTest001, TestSize.Level1)
{
    RootScene rootScene;
    AvoidAreaType type = AvoidAreaType::TYPE_SYSTEM_GESTURE;
    AvoidArea avoidArea;
    AvoidArea testAvoidArea;
    testAvoidArea.topRect_ = {1, 1, 1, 1};
    GetSessionAvoidAreaByTypeCallback func = [testAvoidArea](AvoidAreaType type)->AvoidArea {
        return testAvoidArea;
    };
    rootScene.getSessionAvoidAreaByTypeCallback_ = func;

    constexpr int32_t API_VERSION_18 = 18;
    auto ret = rootScene.GetAvoidAreaByType(type, avoidArea, Rect::EMPTY_RECT, API_VERSION_18);
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_EQ(avoidArea.topRect_, testAvoidArea.topRect_);
}

/**
 * @tc.name: UpdateConfigurationSync
 * @tc.desc: UpdateConfigurationSync Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateConfigurationSync, TestSize.Level1)
{
    RootScene rootScene;
    sptr<RootScene> staticRootScene = sptr<RootScene>::MakeSptr();
    wptr<Window> weakWindow(staticRootScene);
    rootScene.AddRootScene(DEFAULT_DISPLAY_ID, weakWindow);
    rootScene.AddRootScene(100, nullptr);
    std::shared_ptr<AppExecFwk::Configuration> configuration = std::make_shared<AppExecFwk::Configuration>();

    rootScene.uiContent_ = nullptr;
    rootScene.UpdateConfigurationSync(configuration);
    rootScene.uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene.UpdateConfigurationSync(configuration);
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: UpdateConfigurationSyncForAll
 * @tc.desc: UpdateConfigurationSyncForAll Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UpdateConfigurationSyncForAll, TestSize.Level1)
{
    RootScene rootScene;
    std::shared_ptr<AppExecFwk::Configuration> configuration = std::make_shared<AppExecFwk::Configuration>();

    auto prevStaticRootScene = RootScene::staticRootScene_;
    rootScene.UpdateConfigurationSyncForAll(configuration);

    sptr<RootScene> staticRootScene;
    RootScene::staticRootScene_ = staticRootScene;
    rootScene.UpdateConfigurationSyncForAll(configuration);

    RootScene::staticRootScene_ = prevStaticRootScene;
    EXPECT_EQ(1, rootScene.GetWindowId());
}

/**
 * @tc.name: IsSystemWindow
 * @tc.desc: IsSystemWindow Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, IsSystemWindow, TestSize.Level1)
{
    RootScene rootScene;
    bool res = rootScene.IsSystemWindow();
    EXPECT_EQ(true, res);
}

/**
 * @tc.name: IsAppWindow
 * @tc.desc: IsAppWindow Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, IsAppWindow, TestSize.Level1)
{
    RootScene rootScene;
    bool res = rootScene.IsAppWindow();
    EXPECT_EQ(false, res);
}

/**
 * @tc.name: RegisterOccupiedAreaChangeListener
 * @tc.desc: RegisterOccupiedAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterOccupiedAreaChangeListener, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IOccupiedAreaChangeListener> listener = sptr<IOccupiedAreaChangeListener>::MakeSptr();
    auto ret = rootScene.RegisterOccupiedAreaChangeListener(listener);
    ASSERT_EQ(WMError::WM_OK, ret);
    listener = nullptr;
    ret = rootScene.RegisterOccupiedAreaChangeListener(listener);
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: RegisterOccupiedAreaChangeListener
 * @tc.desc: RegisterOccupiedAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterOccupiedAreaChangeListener001, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IOccupiedAreaChangeListener> listener = sptr<IOccupiedAreaChangeListener>::MakeSptr();
    auto ret = rootScene.RegisterOccupiedAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: RegisterOccupiedAreaChangeListener
 * @tc.desc: RegisterOccupiedAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RegisterOccupiedAreaChangeListener002, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IOccupiedAreaChangeListener> listener = nullptr;
    auto ret = rootScene.RegisterOccupiedAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: UnregisterOccupiedAreaChangeListener
 * @tc.desc: UnregisterOccupiedAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UnregisterOccupiedAreaChangeListener001, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IOccupiedAreaChangeListener> listener = sptr<IOccupiedAreaChangeListener>::MakeSptr();
    auto ret = rootScene.UnregisterOccupiedAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterOccupiedAreaChangeListener
 * @tc.desc: UnregisterOccupiedAreaChangeListener Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, UnregisterOccupiedAreaChangeListener002, TestSize.Level1)
{
    RootScene rootScene;
    sptr<IOccupiedAreaChangeListener> listener = nullptr;
    auto ret = rootScene.UnregisterOccupiedAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
}

/**
 * @tc.name: NotifyOccupiedAreaChangeForRoot
 * @tc.desc: NotifyOccupiedAreaChangeForRoot Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, NotifyOccupiedAreaChangeForRoot, TestSize.Level1)
{
    auto rootScene = sptr<RootScene>::MakeSptr();
    sptr<IOccupiedAreaChangeListener> listener = sptr<IOccupiedAreaChangeListener>::MakeSptr();
    ASSERT_NE(nullptr, listener);
    auto ret = rootScene->RegisterOccupiedAreaChangeListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    sptr<OccupiedAreaChangeInfo> info = nullptr;
    rootScene->NotifyOccupiedAreaChangeForRoot(info);
    info = sptr<OccupiedAreaChangeInfo>::MakeSptr();
    ASSERT_NE(nullptr, info);
    rootScene->NotifyOccupiedAreaChangeForRoot(info);
}

/**
 * @tc.name: GetRSNodeByStringIDTest
 * @tc.desc: For GetRSNodeByStringID Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetRSNodeByStringIDTest, TestSize.Level1)
{
    string stringId = "GetRSNodeByStringIDTest";
    sptr<RootScene> rootScene = sptr<RootScene>::MakeSptr();
    rootScene->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    rootScene->SetTopWindowBoundaryByID(stringId);
    rootScene->OnBundleUpdated(stringId);

    auto res = rootScene->GetRSNodeByStringID(stringId);
    EXPECT_EQ(res, nullptr);
}

/**
 * @tc.name: GetRSNodeByStringIDTest001
 * @tc.desc: For GetRSNodeByStringID Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetRSNodeByStringIDTest001, TestSize.Level1)
{
    string stringId = "GetRSNodeByStringIDTest";
    sptr<RootScene> rootScene = sptr<RootScene>::MakeSptr();
    rootScene->uiContent_ = nullptr;
    rootScene->SetTopWindowBoundaryByID(stringId);
    rootScene->OnBundleUpdated(stringId);

    auto res = rootScene->GetRSNodeByStringID(stringId);
    EXPECT_EQ(res, nullptr);
}

/**
 * @tc.name: GetStatusBarHeight
 * @tc.desc: GetStatusBarHeight test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, GetStatusBarHeight, TestSize.Level1)
{
    RootScene rootScene;
    auto height = rootScene.GetStatusBarHeight();
    EXPECT_EQ(0, height);
    rootScene.getStatusBarHeightCallback_ = []() -> uint32_t { return 100; };
    height = rootScene.GetStatusBarHeight();
    EXPECT_EQ(100, height);
}

/**
 * @tc.name: AddRootScene
 * @tc.desc: For AddRootScene Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, AddRootScene, TestSize.Level1)
{
    sptr<RootScene> rootScene = sptr<RootScene>::MakeSptr();
    sptr<ScreenScene> screenScene = sptr<ScreenScene>::MakeSptr("AddRootScene");
    rootScene->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    wptr<Window> weakWindow(rootScene);
    wptr<Window> weakWindow1(screenScene);
    rootScene->AddRootScene(1, weakWindow);
    rootScene->AddRootScene(12, weakWindow1);

    auto res = rootScene->GetUIContentByDisplayId(1);
    EXPECT_EQ(res.second, true);
    res = rootScene->GetUIContentByDisplayId(12);
    EXPECT_EQ(res.second, true);
}

/**
 * @tc.name: RemoveRootScene
 * @tc.desc: For RemoveRootScene Test
 * @tc.type: FUNC
 */
HWTEST_F(RootSceneNewTest, RemoveRootScene, TestSize.Level1)
{
    sptr<RootScene> rootScene = sptr<RootScene>::MakeSptr();
    rootScene->uiContent_ = std::make_unique<Ace::UIContentMocker>();
    wptr<Window> weakWindow(rootScene);
    rootScene->AddRootScene(0, weakWindow);

    auto res = rootScene->GetUIContentByDisplayId(0);
    EXPECT_EQ(res.second, true);
    rootScene->RemoveRootScene(0);
    res = rootScene->GetUIContentByDisplayId(0);
    EXPECT_EQ(res.second, false);
}

} // namespace
} // namespace Rosen
} // namespace OHOS