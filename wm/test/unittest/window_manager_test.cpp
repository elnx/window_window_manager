/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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
#include "scene_board_judgement.h"
#include "window_manager.cpp"
#include "window_manager.h"
#include "window_manager_hilog.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
namespace {
std::string g_errLog;
void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char *tag,
    const char *msg)
{
    g_errLog += msg;
}

class MockWindowManager : public WindowManager {
public:
    MOCK_METHOD(WMError, RegisterWindowManagerAgentListener, (WindowManagerAgentType, const sptr<WindowManagerAgent>&),
        (override));
};

// Mock the functions in WindowAdapter to return ok.
class MockWindowAdapter : public WindowAdapter {
public:
    explicit MockWindowAdapter(const int32_t userId) : WindowAdapter(userId) {}
    ~MockWindowAdapter() = default;

    MOCK_METHOD(WMError, RegisterWindowManagerAgent, (WindowManagerAgentType, const sptr<IWindowManagerAgent>&),
        (override));
    MOCK_METHOD(WMError, UnregisterWindowManagerAgent, (WindowManagerAgentType, const sptr<IWindowManagerAgent>&),
        (override));
    MOCK_METHOD(WMError, GetVisibilityWindowInfo, (std::vector<sptr<WindowVisibilityInfo>>&), (override));
    MOCK_METHOD(WMError, NotifyScreenshotEvent, (ScreenshotEventType), (override));
    MOCK_METHOD(WMError, RegisterWindowPropertyChangeAgent,
        (WindowInfoKey, uint32_t, const sptr<IWindowManagerAgent>&), (override));

    WMError ListWindowInfo(const WindowInfoOption& windowInfoOption,
        std::vector<sptr<WindowInfo>>& infos) override
    {
        listWindowInfoCalled_ = true;
        lastWindowInfoOption_ = windowInfoOption;
        return WMError::WM_OK;
    }

    WMError UnregisterWindowPropertyChangeAgent(WindowInfoKey windowInfoKey, uint32_t interestInfo,
        const sptr<IWindowManagerAgent>& windowManagerAgent) override
    {
        return WMError::WM_OK;
    }

    WMError GetMainWindowSnapshot(const std::vector<int32_t>& windowIds,
        const WindowSnapshotConfiguration& config, const sptr<IRemoteObject>& callback) override
    {
        return WMError::WM_OK;
    }

    WMError SetSpecificWindowZIndex(WindowType windowType, int32_t zIndex, bool updateMap = true) override
    {
        return WMError::WM_OK;
    }

    WMError SetStartWindowBackgroundColor(
        const std::string& moduleName, const std::string& abilityName, uint32_t color, int32_t uid) override
    {
        lastModuleName_ = moduleName;
        lastAbilityName_ = abilityName;
        lastColor_ = color;
        lastUid_ = uid;
        return WMError::WM_OK;
    }

    static std::string lastModuleName_;
    static std::string lastAbilityName_;
    static uint32_t lastColor_;
    static int32_t lastUid_;

    bool listWindowInfoCalled_ = false;
    WindowInfoOption lastWindowInfoOption_;
};

std::string MockWindowAdapter::lastModuleName_;
std::string MockWindowAdapter::lastAbilityName_;
uint32_t MockWindowAdapter::lastColor_ = 0;
int32_t MockWindowAdapter::lastUid_ = 0;

class TestCameraFloatWindowChangedListener : public ICameraFloatWindowChangedListener {
public:
    void OnCameraFloatWindowChange(uint32_t accessTokenId, bool isShowing) override
    {
        WLOGI("TestCameraFloatWindowChangedListener [%{public}u, %{public}u]", accessTokenId, isShowing);
    };
};

class TestVisibilityChangedListener : public IVisibilityChangedListener {
public:
    void OnWindowVisibilityChanged(const std::vector<sptr<WindowVisibilityInfo>>& windowVisibilityInfo) override
    {
        WLOGI("TestVisibilityChangedListener");
    };
};

class CountingVisibilityChangedListener : public IVisibilityChangedListener {
public:
    void OnWindowVisibilityChanged(const std::vector<sptr<WindowVisibilityInfo>>& windowVisibilityInfo) override
    {
        ++count_;
        lastSize_ = windowVisibilityInfo.size();
    }
    int32_t count_ = 0;
    size_t lastSize_ = 0;
};

class TestWindowUpdateListener : public IWindowUpdateListener {
public:
    void OnWindowUpdate(const std::vector<sptr<AccessibilityWindowInfo>>& infos, WindowUpdateType type) override
    {
        WLOGI("TestWindowUpdateListener");
    };
};

class MockWindowInfoChangedListener : public IWindowInfoChangedListener {
public:
    int32_t count_ = 0;

    void OnWindowInfoChanged(const std::vector<std::unordered_map<WindowInfoKey,
        WindowChangeInfoType>>& windowInfoList) override
    {
        TLOGI(WmsLogTag::WMS_ATTRIBUTE, "MockWindowInfoChangedListener");
        ++count_;
    };
};

class TestWindowDisplayIdChangeListener : public IWindowInfoChangedListener {
public:
    void OnWindowInfoChanged(
        const WindowInfoList& windowInfoList) override
    {
        TLOGI(WmsLogTag::WMS_ATTRIBUTE, "TestWindowDisplayIdChangeListener");
    };
};

class TestWindowGlobalRectChangedListener : public IWindowInfoChangedListener {
public:
    void OnWindowInfoChanged(
        const WindowInfoList& windowInfoList) override
    {
        TLOGI(WmsLogTag::WMS_ATTRIBUTE, "TestWindowGlobalRectChangedListener");
    };
};

class TestWindowVisibilityStateListener : public IWindowInfoChangedListener {
public:
    void OnWindowInfoChanged(const WindowInfoList& windowInfoList) override
    {
        ++count_;
        received_ = windowInfoList;
    }
    int32_t count_ = 0;
    WindowInfoList received_;
};

class TestWindowModeChangedListener : public IWindowModeChangedListener {
public:
    void OnWindowModeUpdate(WindowModeType mode) override
    {
        WLOGI("TestWindowModeChangedListener");
    };
};

class TestSystemBarChangedListener : public ISystemBarChangedListener {
public:
    void OnSystemBarPropertyChange(DisplayId displayId, const SystemBarRegionTints& tints) override
    {
        WLOGI("TestSystemBarChangedListener");
    };
};

class TestWindowSystemBarPropertyChangedListener : public IWindowSystemBarPropertyChangedListener {
public:
    int32_t count_ = 0;
    void OnWindowSystemBarPropertyChanged(WindowType type, const SystemBarProperty& systemBarProperty) override
    {
        count_ = 1;
        TLOGI(WmsLogTag::WMS_IMMS, "TestSystemBarChangedListener");
    }
};

class TestWaterMarkFlagChangedListener : public IWaterMarkFlagChangedListener {
public:
    void OnWaterMarkFlagUpdate(bool showWaterMark) override
    {
        WLOGI("TestWaterMarkFlagChangeListener");
    };
};

class TestApplicationFocusChangedListener : public IApplicationFocusChangedListener {
public:
    void OnApplicationFocusUpdate(bool isFocused) override
    {
        TLOGI(WmsLogTag::WMS_FOCUS, "TestApplicationFocusChangedListener");
    };
};

class TestGestureNavigationEnabledChangedListener : public IGestureNavigationEnabledChangedListener {
public:
    void OnGestureNavigationEnabledUpdate(bool enable) override
    {
        WLOGI("TestGestureNavigationEnabledChangedListener");
    };
};

class TestDisplayInfoChangedListener : public IDisplayInfoChangedListener {
public:
    void OnDisplayInfoChange(const sptr<IRemoteObject>& token,
                             DisplayId displayId,
                             float density,
                             DisplayOrientation orientation) override
    {
        TLOGI(WmsLogTag::DMS, "TestDisplayInfoChangedListener");
    }
};

class TestVisibleWindowNumChangedListener : public IVisibleWindowNumChangedListener {
public:
    void OnVisibleWindowNumChange(const std::vector<VisibleWindowNumInfo>& visibleWindowNumInfo) override
    {
        for (const auto& num : visibleWindowNumInfo) {
            GTEST_LOG_(INFO) << "displayId " << num.displayId << ", visibleWindowNum " << num.visibleWindowNum;
        }
    };
};

class TestDrawingContentChangedListener : public IDrawingContentChangedListener {
public:
    void OnWindowDrawingContentChanged(const std::vector<sptr<WindowDrawingContentInfo>>& windowDrawingInfo)
    {
        TLOGI(WmsLogTag::DMS, "TestDrawingContentChangedListener");
    }
};

class TestFocusChangedListener : public IFocusChangedListener {
public:
    void OnFocused(const sptr<FocusChangeInfo>& focusChangeInfo)
    {
        TLOGI(WmsLogTag::DMS, "TestFocusChangedListener OnFocused()");
    }
    void OnUnfocused(const sptr<FocusChangeInfo>& focusChangeInfo)
    {
        TLOGI(WmsLogTag::DMS, "TestFocusChangedListener OnUnfocused()");
    }
};

class TestWindowStyleChangedListener : public IWindowStyleChangedListener {
public:
    void OnWindowStyleUpdate(WindowStyleType styleType)
    {
        TLOGI(WmsLogTag::DMS, "TestWindowStyleChangedListener");
    }
};

class TestWindowPidVisibilityChangedListener : public IWindowPidVisibilityChangedListener {
public:
    void NotifyWindowPidVisibilityChanged(const sptr<WindowPidVisibilityInfo>& info)
    {
        TLOGI(WmsLogTag::WMS_LIFE, "TestWindowPidVisibilityChangedListener");
    }
};

class TestIWindowLifeCycleListener : public IWindowLifeCycleListener {
public:
    void OnWindowDestroyed(const WindowLifeCycleInfo& lifeCycleInfo, void* jsWindowNapiValue) override
    {
        listenerLifeCycleInfo.windowId = lifeCycleInfo.windowId;
        listenerLifeCycleInfo.windowType = lifeCycleInfo.windowType;
        listenerLifeCycleInfo.windowName = lifeCycleInfo.windowName;
    }

    TestIWindowLifeCycleListener()
    {
        listenerLifeCycleInfo.windowId = 0;
        listenerLifeCycleInfo.windowType = WindowType::SYSTEM_WINDOW_END;
        listenerLifeCycleInfo.windowName = "";
    }

    WindowLifeCycleInfo listenerLifeCycleInfo;
};

class TestWindowSupportRotationListener : public IWindowSupportRotationListener {
    public:
    void OnSupportRotationChange(const SupportRotationInfo& supportRotationInfo)
    {
        listenerSupportRotationInfo.displayId_ = supportRotationInfo.displayId_;
        listenerSupportRotationInfo.persistentId_ = supportRotationInfo.persistentId_;
        listenerSupportRotationInfo.containerSupportRotation_ = supportRotationInfo.containerSupportRotation_;
        listenerSupportRotationInfo.sceneSupportRotation_ = supportRotationInfo.sceneSupportRotation_;
        listenerSupportRotationInfo.supportRotationChangeReason_ = supportRotationInfo.supportRotationChangeReason_;
    }

    TestWindowSupportRotationListener()
    {
        listenerSupportRotationInfo.displayId_ = 0;
        listenerSupportRotationInfo.persistentId_ = 0;
        listenerSupportRotationInfo.containerSupportRotation_ = {false, false, false, false};
        listenerSupportRotationInfo.sceneSupportRotation_ = {false, false, false, false};
        listenerSupportRotationInfo.supportRotationChangeReason_ = "test";
    }

    SupportRotationInfo  listenerSupportRotationInfo;
};

class TestWMSConnectionChangedListener : public IWMSConnectionChangedListener {
public:
    void OnConnected(int32_t userId, int32_t screenId) override {}
    void OnDisconnected(int32_t userId, int32_t screenId) override {}
};

class TestInterestWindowIdsListener : public IWindowInfoChangedListener {
public:
    void OnWindowInfoChanged(const WindowInfoList& windowInfoList) override
    {
        received_ = windowInfoList;
    }
    WindowInfoList received_;
};

class WindowManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    int32_t userId_ = 888;
    WindowManager* instance_ = nullptr;
    WindowAdapter* windowAdapter_ = nullptr;

    // Use mock, making windowAdapter return what expected.
    int32_t mockUserId_ = 999;
    WindowManager* mockInstance_ = nullptr;
    sptr<MockWindowAdapter> mockAdapter_ = nullptr;
};

void WindowManagerTest::SetUpTestCase() {}

void WindowManagerTest::TearDownTestCase() {}

void WindowManagerTest::SetUp()
{
    instance_ = &WindowManager::GetInstance(userId_);
    windowAdapter_ = &WindowAdapter::GetInstance(userId_);

    /**
     * Note: To mock WindowAdapter, we can mock WindowAdapter by create a mocked adapter instance and
     * insert it to windowAdapterMap_. Then, WindowAdapter::GetInstance(mockUserId_) will get it.
     */
    mockAdapter_ = sptr<MockWindowAdapter>::MakeSptr(mockUserId_);
    WindowAdapter::windowAdapterMap_[mockUserId_] = mockAdapter_;
    mockInstance_ = &WindowManager::GetInstance(mockUserId_);
}

void WindowManagerTest::TearDown()
{
    instance_ = nullptr;
    windowAdapter_ = nullptr;

    mockInstance_ = nullptr;
    mockAdapter_ = nullptr;

    // Must do this, otherwise may occur double free.
    WindowManager::RemoveInstanceByUserId(userId_);
    WindowManager::RemoveInstanceByUserId(mockUserId_);
    WindowAdapter::windowAdapterMap_.erase(userId_);
    WindowAdapter::windowAdapterMap_.erase(mockUserId_);
}

namespace TEST_CASE {
/**
 * @tc.name: NotifyApplicationFocusChangedResult
 * @tc.desc: NotifyApplicationFocusChangedResult
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyApplicationFocusChangedResult, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    bool isFocus = true;
    WindowManager::GetInstance().NotifyApplicationFocusChangedResult(isFocus);
    EXPECT_FALSE(g_errLog.find("Camera float window, accessTokenId=%{private}u, isShowing=%{public}u")
                 != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: WindowManager::RegisterApplicationFocusChangedListener
 * @tc.desc: check RegisterApplicationFocusChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterApplicationFocusChangedListener, TestSize.Level1)
{
    instance_->pImpl_->applicationFocusChangedListeners_.clear();

    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->RegisterApplicationFocusChangedListener(nullptr));

    auto listener = sptr<TestApplicationFocusChangedListener>::MakeSptr();
    instance_->RegisterApplicationFocusChangedListener(listener);
    EXPECT_EQ(1, instance_->pImpl_->applicationFocusChangedListeners_.size());

    // to check that the same listner can not be registered twice
    instance_->RegisterApplicationFocusChangedListener(listener);
    EXPECT_EQ(1, instance_->pImpl_->applicationFocusChangedListeners_.size());
}

/**
 * @tc.name: WindowManager::UnregisterApplicationFocusChangedListener
 * @tc.desc: check UnregisterApplicationFocusChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterApplicationFocusChangedListener, TestSize.Level1)
{
    WMError ret;
    sptr<IApplicationFocusChangedListener> listener = nullptr;

    // branch 1: check nullpter
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->UnregisterApplicationFocusChangedListener(nullptr));

    // branch 2: erase failed
    listener = sptr<TestApplicationFocusChangedListener>::MakeSptr();
    ret = instance_->UnregisterApplicationFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: erase success
    instance_->pImpl_->applicationFocusChangedListeners_.insert(listener);
    ret = instance_->UnregisterApplicationFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::GetVisibilityWindowInfo
 * @tc.desc: Create window with no WindowName and no abilityToken
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetVisibilityWindowInfo, TestSize.Level1)
{
    WMError ret;
    std::vector<sptr<WindowVisibilityInfo>> infos;

    // branch 1: mock WindowAdapter::GetVisibilityWindowInfo return failed.
    EXPECT_CALL(*mockAdapter_, GetVisibilityWindowInfo(_)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->GetVisibilityWindowInfo(infos);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::GetVisibilityWindowInfo return ok.
    EXPECT_CALL(*mockAdapter_, GetVisibilityWindowInfo(_)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->GetVisibilityWindowInfo(infos);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: ToggleShownStateForAllAppWindows
 * @tc.desc: ToggleShownStateForAllAppWindows ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ToggleShownStateForAllAppWindows, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    instance_->ToggleShownStateForAllAppWindows();
}

/**
 * @tc.name: Create01
 * @tc.desc: Create window with no WindowName and no abilityToken
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetAccessibilityWindowInfo01, TestSize.Level1)
{
    std::vector<sptr<AccessibilityWindowInfo>> infos;
    infos.clear();
    ASSERT_NE(nullptr, instance_);
    instance_->GetAccessibilityWindowInfo(infos);
}

/**
 * @tc.name: ConvertToRelativeCoordinateExtended
 * @tc.desc: ConvertToRelativeCoordinateExtended ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ConvertToRelativeCoordinateExtended, TestSize.Level1)
{
    Rect rect;
    Rect newRect;
    DisplayId newDisplayId = 0;
    rect = { 100, 2000, 400, 600 };
    auto ret = WindowManager::GetInstance().ConvertToRelativeCoordinateExtended(rect, newRect, newDisplayId);
    EXPECT_EQ(WMError::WM_DO_NOTHING, ret);
}

/**
 * @tc.name: GetUnreliableWindowInfo
 * @tc.desc: GetUnreliableWindowInfo ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetUnreliableWindowInfo, TestSize.Level1)
{
    int32_t windowId = 0;
    std::vector<sptr<UnreliableWindowInfo>> infos;
    ASSERT_NE(nullptr, instance_);
    instance_->GetUnreliableWindowInfo(windowId, infos);
}

/**
 * @tc.name: NotifyWindowVisibilityInfoChanged
 * @tc.desc: check NotifyWindowVisibilityInfoChanged notifies listeners
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWindowVisibilityInfoChanged, TestSize.Level1)
{
    auto oldListeners = instance_->pImpl_->windowVisibilityListeners_;
    instance_->pImpl_->windowVisibilityListeners_.clear();
    auto listener = sptr<CountingVisibilityChangedListener>::MakeSptr();
    instance_->pImpl_->windowVisibilityListeners_.insert(listener);

    std::vector<sptr<WindowVisibilityInfo>> windowVisibilityInfos;
    windowVisibilityInfos.emplace_back(sptr<WindowVisibilityInfo>::MakeSptr());

    instance_->pImpl_->NotifyWindowVisibilityInfoChanged(windowVisibilityInfos);
    EXPECT_EQ(1, listener->count_);
    EXPECT_EQ(windowVisibilityInfos.size(), listener->lastSize_);

    instance_->pImpl_->windowVisibilityListeners_ = oldListeners;
}

/**
 * @tc.name: ListWindowInfo
 * @tc.desc: check ListWindowInfo behavior
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ListWindowInfo, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    ASSERT_NE(nullptr, windowAdapter_);
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    WindowInfoOption option;
    option.windowInfoFilterOption = WindowInfoFilterOption::ALL;
    option.windowInfoTypeOption = WindowInfoTypeOption::ALL;
    option.displayId = 123; // arbitrary display id
    option.windowId = 456;
    std::vector<sptr<WindowInfo>> infos;

    auto ret = instance_->ListWindowInfo(option, infos);
    EXPECT_EQ(WMError::WM_ERROR_SAMGR, ret);

    ret = mockInstance_->ListWindowInfo(option, infos);
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_TRUE(mockAdapter_->listWindowInfoCalled_);
    EXPECT_EQ(option.displayId, mockAdapter_->lastWindowInfoOption_.displayId);
    EXPECT_EQ(option.windowId, mockAdapter_->lastWindowInfoOption_.windowId);
}

/**
 * @tc.name: WindowManager::GetSnapshotByWindowId
 * @tc.desc: Check GetSnapshotByWindowId
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetSnapshotByWindowId, TestSize.Level1)
{
    int32_t windowId = -1;
    std::shared_ptr<Media::PixelMap> pixelMap = nullptr;
    // No need to assert this function.
    ASSERT_NE(nullptr, instance_);
    instance_->GetSnapshotByWindowId(windowId, pixelMap);
}

/**
 * @tc.name: WindowManager::NotifyScreenshotEvent
 * @tc.desc: Check NotifyScreenshotEvent
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyScreenshotEvent, TestSize.Level1)
{
    WMError ret;
    auto type = ScreenshotEventType::SCROLL_SHOT_START;

    // branch 1: mock WindowAdapter::NotifyScreenshotEvent return failed.
    EXPECT_CALL(*mockAdapter_, NotifyScreenshotEvent(_)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->NotifyScreenshotEvent(type);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::NotifyScreenshotEvent return ok.
    EXPECT_CALL(*mockAdapter_, NotifyScreenshotEvent(_)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->NotifyScreenshotEvent(type);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: GetUIContentRemoteObj
 * @tc.desc: GetUIContentRemoteObj
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetUIContentRemoteObj, TestSize.Level1)
{
    sptr<IRemoteObject> remoteObj;
    ASSERT_NE(nullptr, instance_);
    instance_->GetUIContentRemoteObj(1, remoteObj);
}

/**
 * @tc.name: GetRootUIContentRemoteObj
 * @tc.desc: test GetRootUIContentRemoteObj rpc is ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetRootUIContentRemoteObj, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    DisplayId displayId = 0;
    sptr<IRemoteObject> uiContentRemoteObj = nullptr;
    auto expectRet = WindowAdapter::GetInstance(userId_).GetRootUIContentRemoteObj(displayId, uiContentRemoteObj);
    auto ret = instance_->GetRootUIContentRemoteObj(displayId, uiContentRemoteObj);
    EXPECT_EQ(ret, expectRet);
}

/**
 * @tc.name: GetFocusWindowInfo
 * @tc.desc: window GetFocusWindowInfo
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetFocusWindowInfo, TestSize.Level1)
{
    FocusChangeInfo focusInfo;
    DisplayId displayId = 0;
    ASSERT_NE(nullptr, instance_);
    instance_->GetFocusWindowInfo(focusInfo, displayId);
}

/**
 * @tc.name: MinimizeAllAppWindows
 * @tc.desc: window MinimizeAllAppWindows
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, MinimizeAllAppWindows, TestSize.Level1)
{
    DisplayId displayId = 0;
    ASSERT_NE(nullptr, instance_);
    instance_->MinimizeAllAppWindows(displayId);
}

/**
 * @tc.name: SetWindowLayoutMode
 * @tc.desc: window SetWindowLayoutMode
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetWindowLayoutMode, TestSize.Level1)
{
    WMError ret = WindowManager::GetInstance().SetWindowLayoutMode(WindowLayoutMode::BASE);
    ASSERT_EQ(ret, WMError::WM_OK);

    ret = WindowManager::GetInstance().SetWindowLayoutMode(WindowLayoutMode::TILE);
    ASSERT_EQ(ret, WMError::WM_OK);

    ret = WindowManager::GetInstance().SetWindowLayoutMode(WindowLayoutMode::END);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: SkipSnapshotForAppProcess
 * @tc.desc: check SkipSnapshotForAppProcess
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SkipSnapshotForAppProcess, TestSize.Level1)
{
    int32_t pid = 1000;
    bool skip = true;
    auto ret = WindowManager::GetInstance().SkipSnapshotForAppProcess(pid, skip);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UpdateCameraFloatWindowStatus
 * @tc.desc: UpdateCameraFloatWindowStatus
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UpdateCameraFloatWindowStatus, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    uint32_t accessTokenId = 0;
    bool isShowing = true;
    WindowManager::GetInstance().UpdateCameraFloatWindowStatus(accessTokenId, isShowing);
    EXPECT_FALSE(g_errLog.find("Camera float window, accessTokenId=%{private}u, isShowing=%{public}u")
        != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: NotifyWaterMarkFlagChangedResult
 * @tc.desc: NotifyWaterMarkFlagChangedResult
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWaterMarkFlagChangedResult, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    bool showwatermark = true;
    WindowManager::GetInstance().NotifyWaterMarkFlagChangedResult(showwatermark);
    EXPECT_FALSE(g_errLog.find("Camera float window, accessTokenId=%{private}u, isShowing=%{public}u")
        != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: NotifyGestureNavigationEnabledResult
 * @tc.desc: NotifyGestureNavigationEnabledResult
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyGestureNavigationEnabledResult, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    bool enable = true;
    WindowManager::GetInstance().NotifyGestureNavigationEnabledResult(enable);
    EXPECT_FALSE(g_errLog.find("Notify gesture navigation enable result, enable=%{public}d")
        != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: DumpSessionAll
 * @tc.desc: DumpSessionAll
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, DumpSessionAll, TestSize.Level1)
{
    std::vector<std::string> infos;
    infos.push_back("DumpSessionWithId");
    WMError res = WindowManager::GetInstance().DumpSessionAll(infos);
    ASSERT_EQ(WMError::WM_OK, res);
}

/**
 * @tc.name: DumpSessionWithId
 * @tc.desc: DumpSessionWithId
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, DumpSessionWithId, TestSize.Level1)
{
    std::vector<std::string> infos;
    infos.push_back("DumpSessionWithId");
    int32_t persistentId = 0;
    WMError res = WindowManager::GetInstance().DumpSessionWithId(persistentId, infos);
    ASSERT_EQ(WMError::WM_OK, res);
}

/**
 * @tc.name: GetWindowModeType01
 * @tc.desc: GetWindowModeType01
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetWindowModeType01, TestSize.Level1)
{
    std::vector<sptr<AccessibilityWindowInfo>> infos;
    infos.clear();
    WindowModeType windowModeType;
    ASSERT_NE(nullptr, instance_);
    instance_->GetWindowModeType(windowModeType);
}

/**
 * @tc.name: Test01
 * @tc.desc: Test01
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, Test01, TestSize.Level1)
{
    sptr<IWMSConnectionChangedListener> listener = nullptr;
    WMError res = WindowManager::GetInstance().RegisterWMSConnectionChangedListener(listener);
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, res);
    WMError res1 = WindowManager::GetInstance().UnregisterWMSConnectionChangedListener();
    ASSERT_EQ(WMError::WM_OK, res1);
    WindowManager::GetInstance().RaiseWindowToTop(5);
    WMError res3 = WindowManager::GetInstance().NotifyWindowExtensionVisibilityChange(5, 5, true);
    ASSERT_EQ(WMError::WM_OK, res3);
    WindowManager::GetInstance().ShiftAppWindowFocus(0, 1);
}

/**
 * @tc.name: RegisterDisplayInfoChangedListener
 * @tc.desc: check RegisterDisplayInfoChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterDisplayInfoChangedListener, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    instance_->pImpl_->displayInfoChangedListeners_.clear();

    sptr<IRemoteObject> targetToken = nullptr;
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->RegisterDisplayInfoChangedListener(targetToken, nullptr));

    targetToken = sptr<IRemoteObjectMocker>::MakeSptr();
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->RegisterDisplayInfoChangedListener(targetToken, nullptr));

    sptr<IDisplayInfoChangedListener> listener = sptr<TestDisplayInfoChangedListener>::MakeSptr();
    sptr<IDisplayInfoChangedListener> listener2 = sptr<TestDisplayInfoChangedListener>::MakeSptr();

    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->RegisterDisplayInfoChangedListener(nullptr, listener));
    ASSERT_EQ(0, instance_->pImpl_->displayInfoChangedListeners_.size());
    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());

    // to check that the same listner can not be registered twice
    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());

    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener2));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());
    auto iter = instance_->pImpl_->displayInfoChangedListeners_.find(targetToken);
    ASSERT_NE(instance_->pImpl_->displayInfoChangedListeners_.end(), iter);
    ASSERT_EQ(2, iter->second.size());
}

/**
 * @tc.name: UnregisterDisplayInfoChangedListener
 * @tc.desc: check UnregisterDisplayInfoChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterDisplayInfoChangedListener, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    instance_->pImpl_->displayInfoChangedListeners_.clear();

    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->UnregisterDisplayInfoChangedListener(nullptr, nullptr));

    sptr<IRemoteObject> targetToken = sptr<IRemoteObjectMocker>::MakeSptr();
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->UnregisterDisplayInfoChangedListener(targetToken, nullptr));

    sptr<IDisplayInfoChangedListener> listener = sptr<TestDisplayInfoChangedListener>::MakeSptr();
    ASSERT_EQ(WMError::WM_ERROR_NULLPTR, instance_->UnregisterDisplayInfoChangedListener(nullptr, listener));

    ASSERT_EQ(WMError::WM_OK, instance_->UnregisterDisplayInfoChangedListener(targetToken, listener));

    sptr<IRemoteObject> targetToken2 = sptr<IRemoteObjectMocker>::MakeSptr();
    sptr<IDisplayInfoChangedListener> listener2 = sptr<TestDisplayInfoChangedListener>::MakeSptr();

    // the same token can have multiple listeners
    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());
    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener2));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());
    auto iter = instance_->pImpl_->displayInfoChangedListeners_.find(targetToken);
    ASSERT_NE(instance_->pImpl_->displayInfoChangedListeners_.end(), iter);
    ASSERT_EQ(2, iter->second.size());

    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken2, listener));
    ASSERT_EQ(2, instance_->pImpl_->displayInfoChangedListeners_.size());

    ASSERT_EQ(WMError::WM_OK, instance_->UnregisterDisplayInfoChangedListener(targetToken, listener));
    ASSERT_EQ(1, iter->second.size());
    ASSERT_EQ(2, instance_->pImpl_->displayInfoChangedListeners_.size());

    ASSERT_EQ(WMError::WM_OK, instance_->UnregisterDisplayInfoChangedListener(targetToken, listener2));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());
    ASSERT_EQ(WMError::WM_OK, instance_->UnregisterDisplayInfoChangedListener(targetToken2, listener));
    ASSERT_EQ(0, instance_->pImpl_->displayInfoChangedListeners_.size());
}

/**
 * @tc.name: NotifyDisplayInfoChanged
 * @tc.desc: check NotifyDisplayInfoChanged
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyDisplayInfoChanged, TestSize.Level1)
{
    sptr<IRemoteObject> targetToken = sptr<IRemoteObjectMocker>::MakeSptr();
    DisplayId displayId = 0;
    float density = 0.2f;
    DisplayOrientation orientation = DisplayOrientation::UNKNOWN;

    instance_->pImpl_->displayInfoChangedListeners_.clear();
    instance_->pImpl_->NotifyDisplayInfoChanged(targetToken, displayId, density, orientation);

    sptr<IRemoteObject> targetToken2 = sptr<IRemoteObjectMocker>::MakeSptr();
    sptr<IDisplayInfoChangedListener> listener = sptr<TestDisplayInfoChangedListener>::MakeSptr();

    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken, listener));
    ASSERT_EQ(1, instance_->pImpl_->displayInfoChangedListeners_.size());
    instance_->pImpl_->NotifyDisplayInfoChanged(targetToken, displayId, density, orientation);

    ASSERT_EQ(WMError::WM_OK, instance_->RegisterDisplayInfoChangedListener(targetToken2, listener));
    ASSERT_EQ(2, instance_->pImpl_->displayInfoChangedListeners_.size());
    instance_->pImpl_->NotifyDisplayInfoChanged(targetToken, displayId, density, orientation);
    instance_->pImpl_->NotifyDisplayInfoChanged(targetToken2, displayId, density, orientation);
    // no repeated notification is sent if parameters do not change
    instance_->pImpl_->NotifyDisplayInfoChanged(targetToken, displayId, density, orientation);
}

/**
 * @tc.name: NotifyWindowStyleChange
 * @tc.desc: check NotifyWindowStyleChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWindowStyleChange, TestSize.Level1)
{
    WindowStyleType type = Rosen::WindowStyleType::WINDOW_STYLE_DEFAULT;
    auto ret = WindowManager::GetInstance().NotifyWindowStyleChange(type);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: GetWindowStyleType
 * @tc.desc: check GetWindowStyleType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetWindowStyleType, TestSize.Level1)
{
    WindowStyleType type;
    type = WindowManager::GetInstance().GetWindowStyleType();
    ASSERT_EQ(Rosen::WindowStyleType::WINDOW_STYLE_DEFAULT, type);
}

/**
 * @tc.name: ShiftAppWindowFocus01
 * @tc.desc: check ShiftAppWindowFocus
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ShiftAppWindowFocus01, TestSize.Level1)
{
    WMError ret = WindowManager::GetInstance().ShiftAppWindowFocus(0, 1);
    ASSERT_NE(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyDisplayInfoChange01
 * @tc.desc: check NotifyDisplayInfoChange, Token is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyDisplayInfoChange01, TestSize.Level1)
{
    WMError ret = WindowManager::GetInstance().NotifyDisplayInfoChange(nullptr, 1, 2, DisplayOrientation::PORTRAIT);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
}

/**
 * @tc.name: NotifyDisplayInfoChange02
 * @tc.desc: check NotifyDisplayInfoChange, Token is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyDisplayInfoChange02, TestSize.Level1)
{
    sptr<IRemoteObject> Token = sptr<IRemoteObjectMocker>::MakeSptr();
    WMError ret = WindowManager::GetInstance().NotifyDisplayInfoChange(Token, 1, 2, DisplayOrientation::PORTRAIT);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::Impl::NotifyFocused
 * @tc.desc: check WindowManager::Impl::NotifyFocused
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyFocused, TestSize.Level1)
{
    auto focusChangeInfo = sptr<FocusChangeInfo>::MakeSptr();
    auto listener = sptr<TestFocusChangedListener>::MakeSptr();
    ASSERT_NE(nullptr, instance_->pImpl_);
    instance_->pImpl_->focusChangedListeners_.insert(listener);
    instance_->pImpl_->NotifyFocused(focusChangeInfo);
    // No need to assert here.
}

/**
 * @tc.name: NotifyUnfocused01
 * @tc.desc: check NotifyUnfocused
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyUnfocused01, TestSize.Level1)
{
    sptr<FocusChangeInfo> focusChangeInfo = sptr<FocusChangeInfo>::MakeSptr();
    ASSERT_NE(focusChangeInfo, nullptr);

    WindowManager::GetInstance().pImpl_->NotifyUnfocused(focusChangeInfo);
}

/**
 * @tc.name: NotifyAccessibilityWindowInfo01
 * @tc.desc: check NotifyAccessibilityWindowInfo
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyAccessibilityWindowInfo01, TestSize.Level1)
{
    WMError ret = WindowManager::GetInstance().ShiftAppWindowFocus(0, 1);
    ASSERT_NE(WMError::WM_OK, ret);
    sptr<AccessibilityWindowInfo> info = sptr<AccessibilityWindowInfo>::MakeSptr();
    ASSERT_NE(info, nullptr);

    std::vector<sptr<AccessibilityWindowInfo>> infos;
    infos.push_back(info);
    WindowManager::GetInstance().pImpl_->NotifyAccessibilityWindowInfo(infos, WindowUpdateType::WINDOW_UPDATE_ACTIVE);

    infos.clear();
    infos.push_back(nullptr);
    WindowManager::GetInstance().pImpl_->NotifyAccessibilityWindowInfo(infos, WindowUpdateType::WINDOW_UPDATE_ACTIVE);
}

/**
 * @tc.name: NotifyVisibleWindowNumChanged01
 * @tc.desc: check NotifyVisibleWindowNumChanged
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyVisibleWindowNumChanged01, TestSize.Level1)
{
    std::vector<VisibleWindowNumInfo> visibleWindowNumInfo;
    WindowManager::GetInstance().pImpl_->visibleWindowNumChangedListeners_.clear();
    WindowManager::GetInstance().pImpl_->visibleWindowNumChangedListeners_.insert(nullptr);
    WindowManager::GetInstance().pImpl_->NotifyVisibleWindowNumChanged(visibleWindowNumInfo);

    sptr<IVisibleWindowNumChangedListener> listener = sptr<TestVisibleWindowNumChangedListener>::MakeSptr();
    ASSERT_NE(listener, nullptr);
    WindowManager::GetInstance().pImpl_->visibleWindowNumChangedListeners_.clear();
    WindowManager::GetInstance().pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    WindowManager::GetInstance().pImpl_->NotifyVisibleWindowNumChanged(visibleWindowNumInfo);
}

/**
 * @tc.name: NotifyWindowPidVisibilityChanged
 * @tc.desc: NotifyWindowPidVisibilityChanged
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWindowPidVisibilityChanged, TestSize.Level1)
{
    sptr<WindowPidVisibilityInfo> info = sptr<WindowPidVisibilityInfo>::MakeSptr();
    WindowManager::GetInstance().NotifyWindowPidVisibilityChanged(info);
    ASSERT_NE(info, nullptr);
}

/**
 * @tc.name: UpdateScreenLockStatusForApp
 * @tc.desc: check UpdateScreenLockStatusForApp
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UpdateScreenLockStatusForApp, TestSize.Level1)
{
    auto ret = WindowManager::GetInstance().UpdateScreenLockStatusForApp("", true);
    ASSERT_EQ(ret, WMError::WM_OK);
}

/**
 * @tc.name: GetDisplayIdByWindowId
 * @tc.desc: check GetDisplayIdByWindowId
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetDisplayIdByWindowId, TestSize.Level1)
{
    const std::vector<uint64_t> windowIds = { 1, 2 };
    std::unordered_map<uint64_t, DisplayId> windowDisplayIdMap;
    auto ret = WindowManager::GetInstance().GetDisplayIdByWindowId(windowIds, windowDisplayIdMap);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetGlobalDragResizeType
 * @tc.desc: check SetGlobalDragResizeType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetGlobalDragResizeType, TestSize.Level1)
{
    DragResizeType dragResizeType = DragResizeType::RESIZE_EACH_FRAME;
    auto ret = WindowManager::GetInstance().SetGlobalDragResizeType(dragResizeType);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: GetGlobalDragResizeType
 * @tc.desc: check GetGlobalDragResizeType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetGlobalDragResizeType, TestSize.Level1)
{
    DragResizeType dragResizeType = DragResizeType::RESIZE_TYPE_UNDEFINED;
    auto ret = WindowManager::GetInstance().GetGlobalDragResizeType(dragResizeType);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetAppDragResizeType
 * @tc.desc: check SetAppDragResizeType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetAppDragResizeType, TestSize.Level1)
{
    DragResizeType dragResizeType = DragResizeType::RESIZE_EACH_FRAME;
    const std::string bundleName = "test";
    auto ret = WindowManager::GetInstance().SetAppDragResizeType(bundleName, dragResizeType);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: GetAppDragResizeType
 * @tc.desc: check GetAppDragResizeType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetAppDragResizeType, TestSize.Level1)
{
    DragResizeType dragResizeType = DragResizeType::RESIZE_TYPE_UNDEFINED;
    const std::string bundleName = "test";
    auto ret = WindowManager::GetInstance().GetAppDragResizeType(bundleName, dragResizeType);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: EffectiveDragResizeType
 * @tc.desc: test EffectiveDragResizeType
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, EffectiveDragResizeType, TestSize.Level1)
{
    DragResizeType dragResizeType = DragResizeType::RESIZE_TYPE_UNDEFINED;
    const std::string bundleName = "test";

    DragResizeType globalDragResizeType = DragResizeType::RESIZE_WHEN_DRAG_END;
    DragResizeType appDragResizeType = DragResizeType::RESIZE_EACH_FRAME;
    WindowManager::GetInstance().SetGlobalDragResizeType(globalDragResizeType);
    WindowManager::GetInstance().SetAppDragResizeType(bundleName, appDragResizeType);
    WindowManager::GetInstance().GetAppDragResizeType(bundleName, dragResizeType);
    ASSERT_EQ(dragResizeType, globalDragResizeType);
    WindowManager::GetInstance().SetGlobalDragResizeType(DragResizeType::RESIZE_TYPE_UNDEFINED);
    WindowManager::GetInstance().GetAppDragResizeType(bundleName, dragResizeType);
    ASSERT_EQ(dragResizeType, appDragResizeType);
}

/**
 * @tc.name: SetAppKeyFramePolicy01
 * @tc.desc: check SetAppKeyFramePolicy enable
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetAppKeyFramePolicy01, TestSize.Level1)
{
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    const std::string bundleName = "test";
    KeyFramePolicy keyFramePolicy;
    keyFramePolicy.dragResizeType_ = DragResizeType::RESIZE_KEY_FRAME;
    keyFramePolicy.animationDelay_ = 200;
    auto ret = WindowManager::GetInstance().SetAppKeyFramePolicy(bundleName, keyFramePolicy);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetAppKeyFramePolicy02
 * @tc.desc: check SetAppKeyFramePolicy disable
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetAppKeyFramePolicy02, TestSize.Level1)
{
    const std::string bundleName = "test";
    KeyFramePolicy keyFramePolicy;
    keyFramePolicy.dragResizeType_ = DragResizeType::RESIZE_TYPE_UNDEFINED;
    auto ret = WindowManager::GetInstance().SetAppKeyFramePolicy(bundleName, keyFramePolicy);
    ASSERT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyWMSConnected
 * @tc.desc: check NotifyWMSConnected
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWMSConnected, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    int32_t userId = 0;
    int32_t screenId = 0;
    sptr<IWMSConnectionChangedListener> listener = sptr<TestWMSConnectionChangedListener>::MakeSptr();

    // branch 1: wmsConnectionChangedListener_ is null
    instance_->pImpl_->wmsConnectionChangedListener_ = nullptr;
    instance_->pImpl_->NotifyWMSConnected(userId, screenId);
    EXPECT_TRUE(g_errLog.find("listener is null") != std::string::npos);

    // branch 2: on connected
    instance_->pImpl_->wmsConnectionChangedListener_ = listener;
    instance_->pImpl_->NotifyWMSConnected(userId, screenId);
    EXPECT_TRUE(g_errLog.find("WMS on connected") != std::string::npos);

    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: Impl::NotifyWMSDisconnected
 * @tc.desc: check NotifyWMSDisconnected
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWMSDisconnected, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    int32_t userId = 0;
    int32_t screenId = 0;
    sptr<IWMSConnectionChangedListener> listener = sptr<TestWMSConnectionChangedListener>::MakeSptr();

    // branch 1: wmsConnectionChangedListener_ is null
    instance_->pImpl_->wmsConnectionChangedListener_ = nullptr;
    instance_->pImpl_->NotifyWMSDisconnected(userId, screenId);
    EXPECT_TRUE(g_errLog.find("listener is null") != std::string::npos);

    // branch 2: On disconnected
    instance_->pImpl_->wmsConnectionChangedListener_ = listener;
    instance_->pImpl_->NotifyWMSDisconnected(userId, screenId);
    EXPECT_TRUE(g_errLog.find("WMS on disconnected") != std::string::npos);

    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: GetAllWindowLayoutInfo
 * @tc.desc: check GetAllWindowLayoutInfo
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetAllWindowLayoutInfo, TestSize.Level1)
{
    DisplayId displayId = 1;
    std::vector<sptr<WindowLayoutInfo>> infos;
    auto ret = WindowManager::GetInstance().GetAllWindowLayoutInfo(displayId, infos);
    ASSERT_EQ(WindowAdapter::GetInstance().GetAllWindowLayoutInfo(displayId, infos), ret);
}

/**
 * @tc.name: GetTopNavDestinationName
 * @tc.desc: test GetTopNavDestinationName rpc is ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetTopNavDestinationName, TestSize.Level1)
{
    int32_t windowId = 888;
    std::string topNavDestName;
    ASSERT_NE(nullptr, instance_);
    instance_->GetTopNavDestinationName(windowId, topNavDestName);
}

/**
 * @tc.name: SetWatermarkImageForApp
 * @tc.desc: test SetWatermarkImageForApp rpc is ok
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetWatermarkImageForApp, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    instance_->SetWatermarkImageForApp(nullptr);
}

/**
 * @tc.name: ShiftAppWindowPointerEvent
 * @tc.desc: check ShiftAppWindowPointerEvent
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ShiftAppWindowPointerEvent, TestSize.Level1)
{
    int32_t sourceWindowId = 1;
    int32_t targetWindowId = 1;
    int32_t fingerId = 0;
    ASSERT_NE(nullptr, instance_);
    instance_->ShiftAppWindowPointerEvent(sourceWindowId, targetWindowId, fingerId);
}

/**
 * @tc.name: OnWMSConnectionChanged
 * @tc.desc: check OnWMSConnectionChanged
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, OnWMSConnectionChanged, TestSize.Level1)
{
    int32_t userId = 1;
    int32_t screenId = 1;
    int32_t isConnected = 1;

    WMError ret_1 = WindowManager::GetInstance().ShiftAppWindowFocus(0, 1);
    ASSERT_NE(WMError::WM_OK, ret_1);
    WindowManager::GetInstance().OnWMSConnectionChanged(userId, screenId, isConnected);

    isConnected = 0;
    WMError ret_2 = WindowManager::GetInstance().ShiftAppWindowFocus(0, 1);
    ASSERT_NE(WMError::WM_OK, ret_2);
    WindowManager::GetInstance().OnWMSConnectionChanged(userId, screenId, isConnected);
}

/**
 * @tc.name: RequestFocus
 * @tc.desc: check RequestFocus
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RequestFocus, TestSize.Level1)
{
    int32_t persistentId = 1;
    bool isFocused = true;
    bool byForeground = true;
    WindowFocusChangeReason reason = WindowFocusChangeReason::CLICK;
    ASSERT_NE(nullptr, instance_);
    auto result = instance_->RequestFocus(persistentId, isFocused, byForeground, reason);
    ASSERT_NE(result, WMError::WM_OK);
}

/**
 * @tc.name: MinimizeByWindowId
 * @tc.desc: Check MinimizeByWindowId
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, MinimizeByWindowId, TestSize.Level1)
{
    auto& windowManager = WindowManager::GetInstance();
    std::vector<int32_t> windowIds;
    WMError ret_1 = windowManager.MinimizeByWindowId(windowIds);
    ASSERT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret_1);
    windowIds = {-1, 0};
    WMError ret_2 = windowManager.MinimizeByWindowId(windowIds);
    ASSERT_EQ(WMError::WM_OK, ret_2);
}

/**
 * @tc.name: ProcessRegisterWindowInfoChangeCallback
 * @tc.desc: Check ProcessRegisterWindowInfoChangeCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ProcessRegisterWindowInfoChangeCallback, Function | SmallTest | Level2)
{
    WMError ret;
    WindowInfoKey observedInfo;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    WMError::WM_ERROR_NULLPTR;
    // branch 1: case VISIBILITY_STATE
    observedInfo = WindowInfoKey::VISIBILITY_STATE;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 2: case DISPLAY_ID
    observedInfo = WindowInfoKey::VISIBILITY_STATE;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 3: case WINDOW_RECT
    observedInfo = WindowInfoKey::WINDOW_RECT;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 4: case WINDOW_MODE
    observedInfo = WindowInfoKey::WINDOW_MODE;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 5: case FLOATING_SCALE
    observedInfo = WindowInfoKey::FLOATING_SCALE;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 6: case MID_SCENE
    observedInfo = WindowInfoKey::MID_SCENE;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 7: case WINDOW_GLOBAL_RECT
    observedInfo = WindowInfoKey::WINDOW_GLOBAL_RECT;
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));

    // branch 8: default
    observedInfo = static_cast<WindowInfoKey>(-1);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM,
              instance_->ProcessRegisterWindowInfoChangeCallback(observedInfo, listener));
}

/**
 * @tc.name: ProcessUnregisterWindowInfoChangeCallback01
 * @tc.desc: Check ProcessUnregisterWindowInfoChangeCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ProcessUnregisterWindowInfoChangeCallback01, Function | SmallTest | Level2)
{
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    sptr<IWindowInfoChangedListener> listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    WindowInfoKey observedInfo = WindowInfoKey::VISIBILITY_STATE;
    auto ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    observedInfo = WindowInfoKey::DISPLAY_ID;
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    observedInfo = WindowInfoKey::WINDOW_RECT;
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    observedInfo = WindowInfoKey::BUNDLE_NAME;
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    observedInfo = WindowInfoKey::MID_SCENE;
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    observedInfo = WindowInfoKey::WINDOW_GLOBAL_RECT;
    ret = WindowManager::GetInstance().ProcessUnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowInfoChangeCallback
 * @tc.desc: Check RegisterWindowInfoChangeCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowInfoChangeCallback, Function | SmallTest | Level2)
{
    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    auto interestInfoSizeOld = listener->GetInterestInfo().size();
    std::unordered_set<WindowInfoKey> observedInfo;
    observedInfo.insert(WindowInfoKey::VISIBILITY_STATE);
    auto ret = instance_->RegisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_EQ(interestInfoSizeOld + 1, listener->GetInterestInfo().size());

    std::unordered_set<WindowInfoKey> observedInfo1;
    observedInfo1.insert(WindowInfoKey::BUNDLE_NAME);
    ret = instance_->RegisterWindowInfoChangeCallback(observedInfo1, listener);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);

    ret = instance_->RegisterWindowInfoChangeCallback(observedInfo, nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    listener->SetInterestWindowIds({1, 2, 3});
    interestInfoSizeOld = listener->GetInterestInfo().size();
    ret = instance_->RegisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(interestInfoSizeOld + 1, listener->GetInterestInfo().size());
}

/**
 * @tc.name: UnregisterWindowInfoChangeCallback01
 * @tc.desc: Check UnregisterWindowInfoChangeCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowInfoChangeCallback01, Function | SmallTest | Level2)
{
    sptr<IWindowInfoChangedListener> listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    auto interestInfoSizeOld = listener->GetInterestInfo().size();
    std::unordered_set<WindowInfoKey> observedInfo;
    observedInfo.insert(WindowInfoKey::VISIBILITY_STATE);
    auto ret = WindowManager::GetInstance().UnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_EQ(interestInfoSizeOld + 1, listener->GetInterestInfo().size());
    std::unordered_set<WindowInfoKey> observedInfo1;
    observedInfo1.insert(WindowInfoKey::BUNDLE_NAME);
    ret = WindowManager::GetInstance().UnregisterWindowInfoChangeCallback(observedInfo1, listener);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PARAM, ret);
    ret = WindowManager::GetInstance().UnregisterWindowInfoChangeCallback(observedInfo, nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);
    listener->SetInterestWindowIds({1, 2, 3});
    interestInfoSizeOld = listener->GetInterestInfo().size();
    ret = WindowManager::GetInstance().UnregisterWindowInfoChangeCallback(observedInfo, listener);
    EXPECT_EQ(interestInfoSizeOld + 1, listener->GetInterestInfo().size());
}

/**
 * @tc.name: NotifyWindowVisibilityStateChanged
 * @tc.desc: NotifyWindowVisibilityStateChanged
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWindowVisibilityStateChanged, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    instance_->pImpl_->windowVisibilityStateListeners_.clear();

    auto listener = sptr<TestInterestWindowIdsListener>::MakeSptr();
    ASSERT_NE(nullptr, listener);
    listener->AddInterestInfo(WindowInfoKey::WINDOW_ID);
    listener->AddInterestInfo(WindowInfoKey::VISIBILITY_STATE);
    instance_->pImpl_->windowVisibilityStateListeners_.insert(listener);

    std::vector<sptr<WindowVisibilityInfo>> windowVisibilityInfos;
    sptr<WindowVisibilityInfo> info = sptr<WindowVisibilityInfo>::MakeSptr();
    info->windowId_ = 10;
    info->visibilityState_ = WindowVisibilityState::WINDOW_VISIBILITY_STATE_NO_OCCLUSION;
    windowVisibilityInfos.push_back(info);

    instance_->pImpl_->NotifyWindowVisibilityStateChanged(windowVisibilityInfos);

    ASSERT_EQ(static_cast<size_t>(1), listener->received_.size());
    const auto& windowChangeInfo = listener->received_.front();
    EXPECT_EQ(static_cast<size_t>(1), windowChangeInfo.count(WindowInfoKey::WINDOW_ID));
    EXPECT_EQ(static_cast<uint32_t>(10), std::get<uint32_t>(windowChangeInfo.at(WindowInfoKey::WINDOW_ID)));
    EXPECT_EQ(static_cast<size_t>(1), windowChangeInfo.count(WindowInfoKey::VISIBILITY_STATE));
    EXPECT_EQ(WindowVisibilityState::WINDOW_VISIBILITY_STATE_NO_OCCLUSION,
        std::get<WindowVisibilityState>(windowChangeInfo.at(WindowInfoKey::VISIBILITY_STATE)));
}

/**
 * @tc.name: WindowManager::RegisterDisplayIdChangedListener
 * @tc.desc: check RegisterDisplayIdChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterDisplayIdChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterDisplayIdChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterDisplayIdChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterDisplayIdChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterDisplayIdChangedListener01
 * @tc.desc: check UnregisterDisplayIdChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterDisplayIdChangedListener01, Function | SmallTest | Level2)
{
    ASSERT_NE(nullptr, instance_);
    auto oldListeners = instance_->pImpl_->windowDisplayIdChangeListeners_;
    instance_->pImpl_->windowDisplayIdChangeListeners_.clear();

    // check nullpter
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, instance_->UnregisterDisplayIdChangedListener(nullptr));

    sptr<TestWindowDisplayIdChangeListener> listener1 = sptr<TestWindowDisplayIdChangeListener>::MakeSptr();
    sptr<TestWindowDisplayIdChangeListener> listener2 = sptr<TestWindowDisplayIdChangeListener>::MakeSptr();
    instance_->UnregisterDisplayIdChangedListener(listener1);

    instance_->RegisterVisibilityStateChangedListener(listener1);
    instance_->RegisterVisibilityStateChangedListener(listener2);

    EXPECT_EQ(WMError::WM_OK, instance_->UnregisterDisplayIdChangedListener(listener1));
    EXPECT_EQ(WMError::WM_OK, instance_->UnregisterDisplayIdChangedListener(listener2));
    EXPECT_EQ(0, instance_->pImpl_->windowDisplayIdChangeListeners_.size());

    instance_->pImpl_->windowDisplayIdChangeListeners_.emplace_back(listener1);
    EXPECT_EQ(WMError::WM_OK, instance_->UnregisterDisplayIdChangedListener(listener1));
    EXPECT_EQ(0, instance_->pImpl_->windowDisplayIdChangeListeners_.size());

    instance_->pImpl_->windowDisplayIdChangeListeners_ = oldListeners;
}

/**
 * @tc.name: WindowManager::RegisterDisplayIdChangedListener
 * @tc.desc: check RegisterFloatingScaleChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterFloatingScaleChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterFloatingScaleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterFloatingScaleChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterFloatingScaleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterFloatingScaleChangedListener
 * @tc.desc: check UnregisterFloatingScaleChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterFloatingScaleChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->UnregisterFloatingScaleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: return failed
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->floatingScaleChangeListeners_.clear();
    instance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->UnregisterFloatingScaleChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok
    mockInstance_->pImpl_->floatingScaleChangeListeners_.clear();
    mockInstance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    ret = mockInstance_->UnregisterFloatingScaleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyFloatingScaleChange
 * @tc.desc: check NotifyFloatingScaleChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyFloatingScaleChange, TestSize.Level1)
{
    WindowInfoList windowInfoList;
    windowInfoList.push_back({{WindowInfoKey::DISPLAY_ID, static_cast<uint64_t>(5)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(2)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(3)}});

    auto& windowManager = WindowManager::GetInstance();
    windowManager.pImpl_->floatingScaleChangeListeners_.clear();
    windowManager.pImpl_->NotifyFloatingScaleChange(windowInfoList);

    windowManager.pImpl_->floatingScaleChangeListeners_.push_back(nullptr);
    windowManager.pImpl_->NotifyFloatingScaleChange(windowInfoList);

    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();

    windowManager.pImpl_->NotifyFloatingScaleChange(windowInfoList);
    EXPECT_EQ(listener->count_, 0);

    windowManager.pImpl_->floatingScaleChangeListeners_.push_back(listener);
    windowManager.pImpl_->NotifyFloatingScaleChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);

    listener->SetInterestWindowIds({ 9 });
    windowManager.pImpl_->NotifyFloatingScaleChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);
}

/**
 * @tc.name: WindowManager::RegisterMidSceneChangedListener
 * @tc.desc: check RegisterMidSceneChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterMidSceneChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterMidSceneChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterMidSceneChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterMidSceneChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterMidSceneChangedListener
 * @tc.desc: check UnregisterMidSceneChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterMidSceneChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->UnregisterMidSceneChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: return failed
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->UnregisterMidSceneChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok
    listener->AddInterestInfo(Rosen::WindowInfoKey::MID_SCENE);
    listener->AddInterestInfo(Rosen::WindowInfoKey::NONE);
    mockInstance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    ret = mockInstance_->UnregisterMidSceneChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyMidSceneStatusChange01
 * @tc.desc: check NotifyMidSceneStatusChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyMidSceneStatusChange01, TestSize.Level1)
{
    WindowInfoList windowInfoList;
    windowInfoList.push_back({{WindowInfoKey::MID_SCENE, true}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(2)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(3)}});

    auto& windowManager = WindowManager::GetInstance();
    windowManager.pImpl_->midSceneStatusChangeListeners_.clear();
    windowManager.pImpl_->NotifyMidSceneStatusChange(windowInfoList);

    windowManager.pImpl_->midSceneStatusChangeListeners_.push_back(nullptr);
    windowManager.pImpl_->NotifyMidSceneStatusChange(windowInfoList);

    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();

    windowManager.pImpl_->NotifyMidSceneStatusChange(windowInfoList);
    EXPECT_EQ(listener->count_, 0);

    windowManager.pImpl_->midSceneStatusChangeListeners_.push_back(listener);
    windowManager.pImpl_->NotifyMidSceneStatusChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);

    listener->SetInterestWindowIds({ 9 });
    windowManager.pImpl_->NotifyMidSceneStatusChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);
}

/**
 * @tc.name: WindowManager::RegisterWindowModeChangedListenerForPropertyChange
 * @tc.desc: check RegisterWindowModeChangedListenerForPropertyChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowModeChangedListenerForPropertyChange, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterWindowModeChangedListenerForPropertyChange
 * @tc.desc: check UnregisterWindowModeChangedListenerForPropertyChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowModeChangedListenerForPropertyChange, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->UnregisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: return failed
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->UnregisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok
    mockInstance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    ret = mockInstance_->UnregisterWindowModeChangedListenerForPropertyChange(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyWindowModeChangeForPropertyChange
 * @tc.desc: check NotifyWindowModeChangeForPropertyChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWindowModeChangeForPropertyChange, TestSize.Level1)
{
    WindowInfoList windowInfoList;
    windowInfoList.push_back({{WindowInfoKey::DISPLAY_ID, static_cast<uint64_t>(5)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(2)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(3)}});

    auto& windowManager = WindowManager::GetInstance();
    windowManager.pImpl_->windowModeChangeListeners_.clear();
    windowManager.pImpl_->NotifyWindowModeChangeForPropertyChange(windowInfoList);
 
    windowManager.pImpl_->windowModeChangeListeners_.push_back(nullptr);
    windowManager.pImpl_->NotifyWindowModeChangeForPropertyChange(windowInfoList);

    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();

    windowManager.pImpl_->NotifyWindowModeChangeForPropertyChange(windowInfoList);
    EXPECT_EQ(listener->count_, 0);

    windowManager.pImpl_->windowModeChangeListeners_.push_back(listener);
    windowManager.pImpl_->NotifyWindowModeChangeForPropertyChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);

    listener->SetInterestWindowIds({ 9 });
    windowManager.pImpl_->NotifyWindowModeChangeForPropertyChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);
}

/**
 * @tc.name: NotifyDisplayIdChange
 * @tc.desc: check NotifyDisplayIdChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyDisplayIdChange, TestSize.Level1)
{
    WindowInfoList windowInfoList;
    windowInfoList.push_back({{WindowInfoKey::DISPLAY_ID, static_cast<uint64_t>(5)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(2)}});
    windowInfoList.push_back({{WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(3)}});

    auto& windowManager = WindowManager::GetInstance();
    windowManager.pImpl_->windowDisplayIdChangeListeners_.clear();
    windowManager.pImpl_->NotifyDisplayIdChange(windowInfoList);
 
    windowManager.pImpl_->windowDisplayIdChangeListeners_.push_back(nullptr);
    windowManager.pImpl_->NotifyDisplayIdChange(windowInfoList);

    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();

    windowManager.pImpl_->NotifyDisplayIdChange(windowInfoList);
    EXPECT_EQ(listener->count_, 0);

    windowManager.pImpl_->windowDisplayIdChangeListeners_.push_back(listener);
    windowManager.pImpl_->NotifyDisplayIdChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);

    listener->SetInterestWindowIds({ 9 });
    windowManager.pImpl_->NotifyDisplayIdChange(windowInfoList);
    EXPECT_EQ(listener->count_, 1);
}

/**
 * @tc.name: WindowManager::RegisterRectChangedListener
 * @tc.desc: check RegisterRectChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterRectChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterRectChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterRectChangedListener
 * @tc.desc: check UnregisterRectChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterRectChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->UnregisterRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: return failed
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->UnregisterRectChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok
    mockInstance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    ret = mockInstance_->UnregisterRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterGlobalRectChangedListener
 * @tc.desc: check RegisterGlobalRectChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterGlobalRectChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = mockInstance_->RegisterGlobalRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: mock WindowAdapter::RegisterWindowPropertyChangeAgent return failed.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterGlobalRectChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::RegisterWindowPropertyChangeAgent return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowPropertyChangeAgent(_, _, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterGlobalRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterGlobalRectChangedListener
 * @tc.desc: check UnregisterGlobalRectChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterGlobalRectChangedListener, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->UnregisterGlobalRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: return failed
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->windowGlobalRectChangeListeners_.clear();
    instance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->UnregisterGlobalRectChangedListener(listener);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok
    mockInstance_->pImpl_->windowGlobalRectChangeListeners_.clear();
    mockInstance_->pImpl_->windowPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    ret = mockInstance_->UnregisterGlobalRectChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetStartWindowBackgroundColor
 * @tc.desc: SetStartWindowBackgroundColor
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetStartWindowBackgroundColor, TestSize.Level1)
{
    ASSERT_NE(nullptr, mockInstance_);
    const std::string moduleName = "testModule";
    const std::string abilityName = "testAbility";
    const uint32_t color = 0x12345678;

    WMError ret = mockInstance_->SetStartWindowBackgroundColor(moduleName, abilityName, color);
    EXPECT_EQ(WMError::WM_OK, ret);
    EXPECT_EQ(moduleName, MockWindowAdapter::lastModuleName_);
    EXPECT_EQ(abilityName, MockWindowAdapter::lastAbilityName_);
    EXPECT_EQ(color, MockWindowAdapter::lastColor_);
}

/**
 * @tc.name: AnimateTo01
 * @tc.desc: check AnimateTo
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, AnimateTo01, Function | SmallTest | Level2)
{
    int32_t windowId = 1;
    WindowAnimationProperty animationProperty;
    WindowAnimationOption animationOption;
    animationProperty.targetScale = 1.5f;

    ASSERT_NE(nullptr, instance_);
    instance_->AnimateTo(windowId, animationProperty, animationOption);
}

/**
 * @tc.name: RegisterWindowLifeCycleListener01
 * @tc.desc: check RegisterWindowLifeCycleCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowLifeCycleListener01, TestSize.Level1)
{
    WMError ret;
    sptr<TestIWindowLifeCycleListener> listener = sptr<TestIWindowLifeCycleListener>::MakeSptr();
    ret = WindowManager::GetInstance().RegisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    ret = WindowManager::GetInstance().RegisterWindowLifeCycleCallback(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    ret = WindowManager::GetInstance().RegisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: UnregisterWindowLifeCycleListener01
 * @tc.desc: check UnregisterWindowLifeCycleCallback
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowLifeCycleListener01, TestSize.Level1)
{
    WMError ret;
    sptr<TestIWindowLifeCycleListener> listener = sptr<TestIWindowLifeCycleListener>::MakeSptr();
    ret = WindowManager::GetInstance().UnregisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    ret = WindowManager::GetInstance().UnregisterWindowLifeCycleCallback(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    ret = WindowManager::GetInstance().UnregisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: NotifyWMSWindowDestroyed01
 * @tc.desc: check NotifyWMSWindowDestroyed
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWMSWindowDestroyed01, TestSize.Level1)
{
    WMError ret;
    sptr<TestIWindowLifeCycleListener> listener = sptr<TestIWindowLifeCycleListener>::MakeSptr();
    ret = WindowManager::GetInstance().RegisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    WindowLifeCycleInfo lifeCycleInfo;
    lifeCycleInfo.windowId = 101;
    lifeCycleInfo.windowType = WindowType::APP_WINDOW_BASE;
    lifeCycleInfo.windowName = "window101";
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_EQ(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_EQ(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_EQ(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);

    lifeCycleInfo.windowId = 102;
    lifeCycleInfo.windowType = WindowType::APP_SUB_WINDOW_BASE;
    lifeCycleInfo.windowName = "window102";
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_EQ(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_EQ(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_EQ(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);

    lifeCycleInfo.windowId = 103;
    lifeCycleInfo.windowType = WindowType::SYSTEM_WINDOW_BASE;
    lifeCycleInfo.windowName = "window103";
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_EQ(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_EQ(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_EQ(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);

    lifeCycleInfo.windowId = 104;
    lifeCycleInfo.windowType = WindowType::ABOVE_APP_SYSTEM_WINDOW_BASE;
    lifeCycleInfo.windowName = "window104";
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_EQ(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_EQ(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_EQ(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);

    lifeCycleInfo.windowId = 105;
    lifeCycleInfo.windowType = WindowType::SYSTEM_SUB_WINDOW_BASE;
    lifeCycleInfo.windowName = "window105";
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_EQ(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_EQ(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_EQ(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);
}

/**
 * @tc.name: NotifyWMSWindowDestroyed02
 * @tc.desc: check NotifyWMSWindowDestroyed
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifyWMSWindowDestroyed02, TestSize.Level1)
{
    WMError ret;
    sptr<TestIWindowLifeCycleListener> listener = sptr<TestIWindowLifeCycleListener>::MakeSptr();
    ret = WindowManager::GetInstance().UnregisterWindowLifeCycleCallback(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    WindowLifeCycleInfo lifeCycleInfo;
    lifeCycleInfo.windowId = 101;
    lifeCycleInfo.windowType = WindowType::APP_WINDOW_BASE;
    lifeCycleInfo.windowName = "window101";
    auto func = [](const std::string& windowName) {
        std::cout << "window name: " << windowName << std::endl;
        return napi_value();
    };
    WindowManager::GetInstance().RegisterGetJSWindowCallback(func);
    WindowManager::GetInstance().NotifyWMSWindowDestroyed(lifeCycleInfo);
    EXPECT_NE(lifeCycleInfo.windowId, listener->listenerLifeCycleInfo.windowId);
    EXPECT_NE(lifeCycleInfo.windowType, listener->listenerLifeCycleInfo.windowType);
    EXPECT_NE(lifeCycleInfo.windowName, listener->listenerLifeCycleInfo.windowName);
}

/**
 * @tc.name: AddSessionBlackList01
 * @tc.desc: check AddSessionBlackList
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, AddSessionBlackList01, TestSize.Level1)
{
    WMError ret;
    std::unordered_set<std::string> bundleNames;
    std::unordered_set<std::string> privacyWindowTags;
    ret = WindowManager::GetInstance().AddSessionBlackList(bundleNames, privacyWindowTags);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PERMISSION, ret);
}

/**
 * @tc.name: RemoveSessionBlackList01
 * @tc.desc: check RemoveSessionBlackList
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RemoveSessionBlackList01, TestSize.Level1)
{
    WMError ret;
    std::unordered_set<std::string> bundleNames;
    std::unordered_set<std::string> privacyWindowTags;
    ret = WindowManager::GetInstance().RemoveSessionBlackList(bundleNames, privacyWindowTags);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_PERMISSION, ret);
}

/**
 * @tc.name: WindowManager::GetInstance(const int32_t userId)
 * @tc.desc: normal function
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetInstanceMultiUser, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    int32_t userId;

    // branch 1: set userId=-1
    userId = -1;
    WindowManager::GetInstance(userId);
    EXPECT_FALSE(g_errLog.find("Create a new instance") != std::string::npos);

    // branch 2: create new instance
    userId = 100;
    WindowManager::GetInstance(userId);
    EXPECT_TRUE(g_errLog.find("Create a new instance") != std::string::npos);

    // branch 3: cover windowManagerMap_.size() > MAX_INSTANCE_NUM
    for (int32_t i = 100; i < 125; ++i) {
        WindowManager::GetInstance(i);
    }
    EXPECT_TRUE(g_errLog.find("Can not create a new instance") != std::string::npos);

    // The following code must be executed. Otherwise, double free occurs.
    for (int32_t i = 100; i < 125; ++i) {
        WindowManager::RemoveInstanceByUserId(i);
    }
    LOG_SetCallback(nullptr);
}


/**
 * @tc.name: UpdateOutline
 * @tc.desc: normal function
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UpdateOutline, TestSize.Level1)
{
    OutlineParams params;
    WMError ret = WindowManager::GetInstance().UpdateOutline(nullptr, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    sptr<IRemoteObject> remoteObject = sptr<IRemoteObjectMocker>::MakeSptr();
    ret = WindowManager::GetInstance().UpdateOutline(remoteObject, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    params.type_ = OutlineType::OUTLINE_FOR_WINDOW;
    params.outlineStyleParams_.outlineWidth_ = 0;
    ret = WindowManager::GetInstance().UpdateOutline(remoteObject, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    params.outlineStyleParams_.outlineWidth_ = OUTLINE_WIDTH_MAX + 1;
    ret = WindowManager::GetInstance().UpdateOutline(remoteObject, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    params.outlineStyleParams_.outlineWidth_ = OUTLINE_WIDTH_DEFAULT;
    params.outlineStyleParams_.outlineShape_ = OutlineShape::OUTLINE_SHAPE_END;
    ret = WindowManager::GetInstance().UpdateOutline(remoteObject, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);

    params.outlineStyleParams_.outlineShape_ = OutlineShape::OUTLINE_SHAPE_FOUR_CORNERS;
    params.outlineStyleParams_.outlineColor_ = 0x00ffffff  + 1; // 0x00ffffff: color has no alpha byte.
    ret = WindowManager::GetInstance().UpdateOutline(remoteObject, params);
    EXPECT_EQ(ret, WMError::WM_ERROR_INVALID_PARAM);
}

/**
 * @tc.name: RegisterWMSConnectionChangedListener
 * @tc.desc: normal function
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWMSConnectionChangedListener, TestSize.Level1)
{
    ASSERT_NE(nullptr, instance_);
    sptr<IWMSConnectionChangedListener> listener = new TestWMSConnectionChangedListener();
    instance_->RegisterWMSConnectionChangedListener(listener);
}

/**
 * @tc.name: GetAllMainWindowInfo
 * @tc.desc: check GetAllMainWindowInfo
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetAllMainWindowInfo, TestSize.Level1)
{
    std::vector<sptr<MainWindowInfo>> infos;
    ASSERT_NE(nullptr, instance_);
    instance_->GetAllMainWindowInfo(infos);
}

/**
 * @tc.name: GetMainWindowSnapshot
 * @tc.desc: check GetMainWindowSnapshot
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetMainWindowSnapshot, TestSize.Level1)
{
    WMError ret;
    std::vector<int32_t> windowIds;
    WindowSnapshotConfiguration configs;
    sptr<IRemoteObject> callback = nullptr;

    // branch 1: return failed
    ret = instance_->GetMainWindowSnapshot(windowIds, configs, callback);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 2: use mock and return ok
    ret = mockInstance_->GetMainWindowSnapshot(windowIds, configs, callback);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: SetSpecificSystemWindowZIndex
 * @tc.desc: SetSpecificSystemWindowZIndex
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, SetSpecificSystemWindowZIndex, TestSize.Level1)
{
    WMError ret;

    // branch 1: return failed
    windowAdapter_->isProxyValid_ = true;
    windowAdapter_->windowManagerServiceProxy_ = nullptr;
    ret = instance_->SetSpecificSystemWindowZIndex(WindowType::WINDOW_TYPE_WALLET_SWIPE_CARD, 20);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 2: use mock and return ok
    ret = mockInstance_->SetSpecificSystemWindowZIndex(WindowType::WINDOW_TYPE_WALLET_SWIPE_CARD, 20);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowSupportRotationListener
 * @tc.desc: RegisterWindowSupportRotationListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowSupportRotationListener, Function | SmallTest | Level2)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowSupportRotationListener> listener = nullptr;

    // branch 1: listener is nullptr
    ret = instance_->RegisterWindowSupportRotationListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: use mock and mock WindowManager::RegisterWindowManagerAgentListener return failed.
    listener = sptr<TestWindowSupportRotationListener>::MakeSptr();
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3: mock WindowManager::RegisterWindowManagerAgentListener return ok.
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillRepeatedly(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowSupportRotationListener(listener);

    // branch 4: listener is already registered.
    ret = mockWindowManager.RegisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowSupportRotationListener
 * @tc.desc: UnregisterWindowSupportRotationListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowSupportRotationListener, Function | SmallTest | Level2)
{
    WMError ret;
    auto listener = sptr<TestWindowSupportRotationListener>::MakeSptr();
    auto agent = sptr<WindowManagerAgent>::MakeSptr();

    // branch 1: listener is null
    ret = instance_->UnregisterWindowSupportRotationListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: pImpl_->windowSupportRotationListenerAgent_ is null
    instance_->pImpl_->windowSupportRotationListeners_.emplace_back(listener);
    ret = instance_->UnregisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: mock WindowAdapter::UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowSupportRotationListenerAgent_ = agent;
    mockInstance_->pImpl_->windowSupportRotationListeners_.emplace_back(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: mock WindowAdapter::UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowSupportRotationListenerAgent_ = agent;
    mockInstance_->pImpl_->windowSupportRotationListeners_.emplace_back(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: GetWindowInfoListByInterestWindowIds_NullListener
 * @tc.desc: GetWindowInfoListByInterestWindowIds_NullListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetWindowInfoListByInterestWindowIds_NullListener, Function | SmallTest | Level2)
{
    WindowInfoList windowInfoList;
    std::unordered_map<WindowInfoKey, WindowChangeInfoType> info;
    info.emplace(WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1));
    windowInfoList.emplace_back(info);

    auto result = mockInstance_->pImpl_->GetWindowInfoListByInterestWindowIds(nullptr, windowInfoList);
    EXPECT_EQ(windowInfoList, result);
}

/**
 * @tc.name: GetWindowInfoListByInterestWindowIds_EmptyInterestIds
 * @tc.desc: GetWindowInfoListByInterestWindowIds_EmptyInterestIds
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetWindowInfoListByInterestWindowIds_EmptyInterestIds, Function | SmallTest | Level2)
{
    auto listener = sptr<TestInterestWindowIdsListener>::MakeSptr();
    WindowInfoList windowInfoList;
    std::unordered_map<WindowInfoKey, WindowChangeInfoType> info;
    info.emplace(WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1));
    windowInfoList.emplace_back(info);

    auto result = mockInstance_->pImpl_->GetWindowInfoListByInterestWindowIds(listener, windowInfoList);
    EXPECT_EQ(windowInfoList, result);
}

/**
 * @tc.name: GetWindowInfoListByInterestWindowIds_FilterMatch
 * @tc.desc: GetWindowInfoListByInterestWindowIds_FilterMatch
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, GetWindowInfoListByInterestWindowIds_FilterMatch, Function | SmallTest | Level2)
{
    auto listener = sptr<TestInterestWindowIdsListener>::MakeSptr();
    listener->AddInterestWindowId(1);

    WindowInfoList windowInfoList;
    std::unordered_map<WindowInfoKey, WindowChangeInfoType> info1;
    info1.emplace(WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(1));
    std::unordered_map<WindowInfoKey, WindowChangeInfoType> info2;
    info2.emplace(WindowInfoKey::WINDOW_ID, static_cast<uint32_t>(2));
    windowInfoList.emplace_back(info1);
    windowInfoList.emplace_back(info2);

    auto result = mockInstance_->pImpl_->GetWindowInfoListByInterestWindowIds(listener, windowInfoList);
    ASSERT_EQ(1u, result.size());
    EXPECT_EQ(info1, result.front());
}

/**
 * @tc.name: NotifySupportRotationChange
 * @tc.desc: NotifySupportRotationChange
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, NotifySupportRotationChange, Function | SmallTest | Level2)
{
    WMError ret;
    sptr<TestWindowSupportRotationListener> listener = sptr<TestWindowSupportRotationListener>::MakeSptr();
    ret = WindowManager::GetInstance().RegisterWindowSupportRotationListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    SupportRotationInfo supportRotationInfo;
    supportRotationInfo.displayId_ = 0;
    supportRotationInfo.persistentId_ = 0;
    supportRotationInfo.containerSupportRotation_ = {false, false, false, false};
    supportRotationInfo.sceneSupportRotation_ = {false, false, false, false};
    supportRotationInfo.supportRotationChangeReason_ = "test";
    WindowManager::GetInstance().NotifySupportRotationChange(supportRotationInfo);
    EXPECT_EQ(supportRotationInfo.displayId_, listener->listenerSupportRotationInfo.displayId_);
    EXPECT_EQ(supportRotationInfo.persistentId_, listener->listenerSupportRotationInfo.persistentId_);
    EXPECT_EQ(supportRotationInfo.supportRotationChangeReason_,
        listener->listenerSupportRotationInfo.supportRotationChangeReason_);
}

/**
 * @tc.name: WindowManager::ActiveFaultAgentReregister
 * @tc.desc: check ActiveFaultAgentReregister
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, ActiveFaultAgentReregister, TestSize.Level1)
{
    WMError ret;
    auto type = WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_FOCUS;
    auto agent = sptr<WindowManagerAgent>::MakeSptr();

    // branch 1: make isWMSProxyValid is true.
    windowAdapter_->isProxyValid_ = true;
    ret = instance_->ActiveFaultAgentReregister(type, agent);
    EXPECT_EQ(WMError::WM_ERROR_INVALID_CALLING, ret);

    // branch 2: make isWMSProxyValid is false.
    windowAdapter_->isProxyValid_ = false;
    ret = instance_->ActiveFaultAgentReregister(type, agent);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowManagerAgentListener
 * @tc.desc: check RegisterWindowManagerAgentListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowManagerAgentListener, TestSize.Level1)
{
    WMError ret;
    auto type = WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_FOCUS;
    auto agent = sptr<WindowManagerAgent>::MakeSptr();

    // branch 1: agent is nullptr
    ret = instance_->RegisterWindowManagerAgentListener(type, nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: use mock and mock WindowAdapter::RegisterWindowManagerAgent return failed.
    EXPECT_CALL(*mockAdapter_, RegisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    mockAdapter_->isProxyValid_ = true; // make WindowManager::ActiveFaultAgentReregister return failed
    ret = mockInstance_->RegisterWindowManagerAgentListener(type, agent);
    EXPECT_NE(WMError::WM_OK, ret);

    // branch 3: use mock and return ok.
    EXPECT_CALL(*mockAdapter_, RegisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->RegisterWindowManagerAgentListener(type, agent);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * Note: The test cases involving the WindowManager::RegisterListenerHelper or
 * WindowManager::UnregisterListenerHelper APIs are as follows.
 */
namespace LISTENER_REGISTER_AND_UNREGISTER {
/**
 * @tc.name: WindowManager::RegisterFocusChangedListener
 * @tc.desc: check RegisterFocusChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterFocusChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IFocusChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestFocusChangedListener>::MakeSptr();
    instance_->pImpl_->focusChangedListeners_.insert(listener);
    ret = instance_->RegisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isFocusChangedAgentRegistered_ = true;
    instance_->pImpl_->focusChangedListeners_.clear();
    ret = instance_->RegisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterFocusChangedListener
 * @tc.desc: check UnregisterFocusChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterFocusChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestFocusChangedListener>::MakeSptr();
    auto listener2 = sptr<TestFocusChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterFocusChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->focusChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterFocusChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm anget
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isFocusChangedAgentRegistered_ = false;
    ret = mockInstance_->UnregisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isFocusChangedAgentRegistered_ = true;
    mockInstance_->pImpl_->focusChangedListenerAgent_ = nullptr;
    mockInstance_->pImpl_->focusChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock WindowAdapter::UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->focusChangedListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->focusChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock WindowAdapter::UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->focusChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterFocusChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowModeChangedListener
 * @tc.desc: check RegisterWindowModeChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowModeChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowModeChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWindowModeChangedListener>::MakeSptr();
    instance_->pImpl_->windowModeListeners_.insert(listener);
    ret = instance_->RegisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowModeAgentRegistered_ = true;
    instance_->pImpl_->windowModeListeners_.clear();
    ret = instance_->RegisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowModeChangedListener
 * @tc.desc: check UnregisterWindowModeChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowModeChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWindowModeChangedListener>::MakeSptr();
    auto listener2 = sptr<TestWindowModeChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWindowModeChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowModeListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowModeChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowModeAgentRegistered_ = false;
    ret = mockInstance_->UnregisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowModeAgentRegistered_ = true;
    mockInstance_->pImpl_->windowModeListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowModeListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowModeListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowModeListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowModeListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowModeChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterSystemBarChangedListener
 * @tc.desc: check RegisterSystemBarChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterSystemBarChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<ISystemBarChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestSystemBarChangedListener>::MakeSptr();
    instance_->pImpl_->systemBarChangedListeners_.insert(listener);
    ret = instance_->RegisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isSystemBarAgentRegistered_ = true;
    instance_->pImpl_->systemBarChangedListeners_.clear();
    ret = instance_->RegisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterSystemBarChangedListener
 * @tc.desc: check UnregisterSystemBarChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterSystemBarChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestSystemBarChangedListener>::MakeSptr();
    auto listener2 = sptr<TestSystemBarChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterSystemBarChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->systemBarChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterSystemBarChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isSystemBarAgentRegistered_ = false;
    ret = mockInstance_->UnregisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isSystemBarAgentRegistered_ = true;
    mockInstance_->pImpl_->systemBarChangedListenerAgent_ = nullptr;
    mockInstance_->pImpl_->systemBarChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->systemBarChangedListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->systemBarChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->systemBarChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterSystemBarChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowUpdateListener
 * @tc.desc: check RegisterWindowUpdateListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowUpdateListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowUpdateListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWindowUpdateListener>::MakeSptr();
    instance_->pImpl_->windowUpdateListeners_.insert(listener);
    ret = instance_->RegisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowUpdateRegistered_ = true;
    instance_->pImpl_->windowUpdateListeners_.clear();
    ret = instance_->RegisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowUpdateListener
 * @tc.desc: check UnregisterWindowUpdateListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowUpdateListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWindowUpdateListener>::MakeSptr();
    auto listener2 = sptr<TestWindowUpdateListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWindowUpdateListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowUpdateListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowUpdateListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowUpdateRegistered_ = false;
    ret = mockInstance_->UnregisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowUpdateRegistered_ = true;
    mockInstance_->pImpl_->windowUpdateListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowUpdateListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowUpdateListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowUpdateListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowUpdateListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowUpdateListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterVisibilityChangedListener
 * @tc.desc: check RegisterVisibilityChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterVisibilityChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IVisibilityChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestVisibilityChangedListener>::MakeSptr();
    instance_->pImpl_->windowVisibilityListeners_.insert(listener);
    ret = instance_->RegisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowVisibilityRegistered_ = true;
    instance_->pImpl_->windowVisibilityListeners_.clear();
    ret = instance_->RegisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterVisibilityChangedListener
 * @tc.desc: check UnregisterVisibilityChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterVisibilityChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestVisibilityChangedListener>::MakeSptr();
    auto listener2 = sptr<TestVisibilityChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterVisibilityChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowVisibilityListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibilityChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowVisibilityRegistered_ = false;
    ret = mockInstance_->UnregisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowVisibilityRegistered_ = true;
    mockInstance_->pImpl_->windowVisibilityListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowVisibilityListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowVisibilityListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowVisibilityListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowVisibilityListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterVisibilityStateChangedListener
 * @tc.desc: check RegisterVisibilityStateChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterVisibilityStateChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowInfoChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    instance_->pImpl_->windowVisibilityStateListeners_.insert(listener);
    ret = instance_->RegisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowVisibilityStateRegistered_ = true;
    instance_->pImpl_->windowVisibilityStateListeners_.clear();
    ret = instance_->RegisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterVisibilityStateChangedListener
 * @tc.desc: check UnregisterVisibilityStateChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterVisibilityStateChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<MockWindowInfoChangedListener>::MakeSptr();
    auto listener2 = sptr<MockWindowInfoChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowVisibilityStateListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowVisibilityStateRegistered_ = false;
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowVisibilityStateRegistered_ = true;
    mockInstance_->pImpl_->windowVisibilityStateListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowVisibilityStateListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowVisibilityStateListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowVisibilityStateListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowVisibilityStateListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterVisibilityStateChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterDrawingContentChangedListener
 * @tc.desc: check RegisterDrawingContentChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterDrawingContentChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IDrawingContentChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestDrawingContentChangedListener>::MakeSptr();
    instance_->pImpl_->windowDrawingContentListeners_.insert(listener);
    ret = instance_->RegisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowDrawingContentRegistered_ = true;
    instance_->pImpl_->windowDrawingContentListeners_.clear();
    ret = instance_->RegisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterDrawingContentChangedListener
 * @tc.desc: check UnregisterDrawingContentChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterDrawingContentChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestDrawingContentChangedListener>::MakeSptr();
    auto listener2 = sptr<TestDrawingContentChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterDrawingContentChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowDrawingContentListeners_.insert(listener);
    ret = mockInstance_->UnregisterDrawingContentChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowDrawingContentRegistered_ = false;
    ret = mockInstance_->UnregisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowDrawingContentRegistered_ = true;
    mockInstance_->pImpl_->windowDrawingContentListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowDrawingContentListeners_.insert(listener);
    ret = mockInstance_->UnregisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowDrawingContentListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowDrawingContentListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowDrawingContentListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterDrawingContentChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterCameraFloatWindowChangedListener
 * @tc.desc: check RegisterCameraFloatWindowChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterCameraFloatWindowChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<ICameraFloatWindowChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestCameraFloatWindowChangedListener>::MakeSptr();
    instance_->pImpl_->cameraFloatWindowChangedListeners_.insert(listener);
    ret = instance_->RegisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isCameraFloatWindowRegistered_ = true;
    instance_->pImpl_->cameraFloatWindowChangedListeners_.clear();
    ret = instance_->RegisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterCameraFloatWindowChangedListener
 * @tc.desc: check UnregisterCameraFloatWindowChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterCameraFloatWindowChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestCameraFloatWindowChangedListener>::MakeSptr();
    auto listener2 = sptr<TestCameraFloatWindowChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->cameraFloatWindowChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isCameraFloatWindowRegistered_ = false;
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isCameraFloatWindowRegistered_ = true;
    mockInstance_->pImpl_->cameraFloatWindowChangedListenerAgent_ = nullptr;
    mockInstance_->pImpl_->cameraFloatWindowChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->cameraFloatWindowChangedListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->cameraFloatWindowChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->cameraFloatWindowChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterCameraFloatWindowChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWaterMarkFlagChangedListener
 * @tc.desc: check RegisterWaterMarkFlagChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWaterMarkFlagChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWaterMarkFlagChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWaterMarkFlagChangedListener>::MakeSptr();
    instance_->pImpl_->waterMarkFlagChangeListeners_.insert(listener);
    ret = instance_->RegisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWaterMarkFlagRegistered_ = true;
    instance_->pImpl_->waterMarkFlagChangeListeners_.clear();
    ret = instance_->RegisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWaterMarkFlagChangedListener
 * @tc.desc: check UnregisterWaterMarkFlagChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWaterMarkFlagChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWaterMarkFlagChangedListener>::MakeSptr();
    auto listener2 = sptr<TestWaterMarkFlagChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->waterMarkFlagChangeListeners_.insert(listener);
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWaterMarkFlagRegistered_ = false;
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWaterMarkFlagRegistered_ = true;
    mockInstance_->pImpl_->waterMarkFlagChangeAgent_ = nullptr;
    mockInstance_->pImpl_->waterMarkFlagChangeListeners_.insert(listener);
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->waterMarkFlagChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->waterMarkFlagChangeListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->waterMarkFlagChangeListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWaterMarkFlagChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterGestureNavigationEnabledChangedListener
 * @tc.desc: check RegisterGestureNavigationEnabledChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterGestureNavigationEnabledChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IGestureNavigationEnabledChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestGestureNavigationEnabledChangedListener>::MakeSptr();
    instance_->pImpl_->gestureNavigationEnabledListeners_.insert(listener);
    ret = instance_->RegisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isGestureNavigationEnabledRegistered_ = true;
    instance_->pImpl_->gestureNavigationEnabledListeners_.clear();
    ret = instance_->RegisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterGestureNavigationEnabledChangedListener
 * @tc.desc: check UnregisterGestureNavigationEnabledChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterGestureNavigationEnabledChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestGestureNavigationEnabledChangedListener>::MakeSptr();
    auto listener2 = sptr<TestGestureNavigationEnabledChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->gestureNavigationEnabledListeners_.insert(listener);
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isGestureNavigationEnabledRegistered_ = false;
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isGestureNavigationEnabledRegistered_ = true;
    mockInstance_->pImpl_->gestureNavigationEnabledAgent_ = nullptr;
    mockInstance_->pImpl_->gestureNavigationEnabledListeners_.insert(listener);
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->gestureNavigationEnabledAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->gestureNavigationEnabledListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->gestureNavigationEnabledListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterGestureNavigationEnabledChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterVisibleWindowNumChangedListener
 * @tc.desc: check RegisterVisibleWindowNumChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterVisibleWindowNumChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IVisibleWindowNumChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestVisibleWindowNumChangedListener>::MakeSptr();
    instance_->pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    ret = instance_->RegisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isVisibleWindowNumRegistered_ = true;
    instance_->pImpl_->visibleWindowNumChangedListeners_.clear();
    ret = instance_->RegisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterVisibleWindowNumChangedListener
 * @tc.desc: check UnregisterVisibleWindowNumChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterVisibleWindowNumChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestVisibleWindowNumChangedListener>::MakeSptr();
    auto listener2 = sptr<TestVisibleWindowNumChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isVisibleWindowNumRegistered_ = false;
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isVisibleWindowNumRegistered_ = true;
    mockInstance_->pImpl_->visibleWindowNumChangedListenerAgent_ = nullptr;
    mockInstance_->pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->visibleWindowNumChangedListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->visibleWindowNumChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterVisibleWindowNumChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowStyleChangedListener
 * @tc.desc: check RegisterWindowStyleChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowStyleChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowStyleChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWindowStyleChangedListener>::MakeSptr();
    instance_->pImpl_->windowStyleListeners_.insert(listener);
    ret = instance_->RegisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowStyleAgentRegistered_ = true;
    instance_->pImpl_->windowStyleListeners_.clear();
    ret = instance_->RegisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowStyleChangedListener
 * @tc.desc: check UnregisterWindowStyleChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowStyleChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWindowStyleChangedListener>::MakeSptr();
    auto listener2 = sptr<TestWindowStyleChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWindowStyleChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowStyleListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowStyleChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowStyleAgentRegistered_ = false;
    ret = mockInstance_->UnregisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowStyleAgentRegistered_ = true;
    mockInstance_->pImpl_->windowStyleListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowStyleListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowStyleListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowStyleListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowStyleListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowStyleChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowPidVisibilityChangedListener
 * @tc.desc: check RegisterWindowPidVisibilityChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowPidVisibilityChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowPidVisibilityChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWindowPidVisibilityChangedListener>::MakeSptr();
    instance_->pImpl_->windowPidVisibilityListeners_.insert(listener);
    ret = instance_->RegisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowPidVisibilityAgentRegistered = true;
    instance_->pImpl_->windowPidVisibilityListeners_.clear();
    ret = instance_->RegisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowPidVisibilityChangedListener
 * @tc.desc: check UnregisterWindowPidVisibilityChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowPidVisibilityChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWindowPidVisibilityChangedListener>::MakeSptr();
    auto listener2 = sptr<TestWindowPidVisibilityChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowPidVisibilityListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowPidVisibilityAgentRegistered = false;
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowPidVisibilityAgentRegistered = true;
    mockInstance_->pImpl_->windowPidVisibilityListenerAgent_ = nullptr;
    mockInstance_->pImpl_->windowPidVisibilityListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowPidVisibilityListenerAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowPidVisibilityListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowPidVisibilityListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowPidVisibilityChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::RegisterWindowSystemBarPropertyChangedListener
 * @tc.desc: check RegisterWindowSystemBarPropertyChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, RegisterWindowSystemBarPropertyChangedListener, TestSize.Level1)
{
    WMError ret;
    MockWindowManager mockWindowManager;
    sptr<IWindowSystemBarPropertyChangedListener> listener = nullptr;

    // branch 1
    ret = instance_->RegisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: make listener is already registered.
    listener = sptr<TestWindowSystemBarPropertyChangedListener>::MakeSptr();
    instance_->pImpl_->windowSystemBarPropertyChangedListeners_.insert(listener);
    ret = instance_->RegisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: make isAgentRegistered is true.
    instance_->pImpl_->isWindowSystemBarPropertyAgentRegistered = true;
    instance_->pImpl_->windowSystemBarPropertyChangedListeners_.clear();
    ret = instance_->RegisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 4: Use mock window manager, begin to register agent.
    // branch 4-1: mock RegisterWindowManagerAgentListener return failed
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _))
        .WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockWindowManager.RegisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 4-2: mock RegisterWindowManagerAgentListener return ok
    EXPECT_CALL(mockWindowManager, RegisterWindowManagerAgentListener(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockWindowManager.RegisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}

/**
 * @tc.name: WindowManager::UnregisterWindowSystemBarPropertyChangedListener
 * @tc.desc: check UnregisterWindowSystemBarPropertyChangedListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowManagerTest, UnregisterWindowSystemBarPropertyChangedListener, TestSize.Level1)
{
    WMError ret;
    auto listener = sptr<TestWindowSystemBarPropertyChangedListener>::MakeSptr();
    auto listener2 = sptr<TestWindowSystemBarPropertyChangedListener>::MakeSptr();

    // branch 1: listener is null
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(nullptr);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 2: listener is not registered and container is not empty.
    mockInstance_->pImpl_->windowSystemBarPropertyChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(listener2);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3: unregister wm agent
    // branch 3-1: make isAgentRegistered is false.
    mockInstance_->pImpl_->isWindowSystemBarPropertyAgentRegistered = false;
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);

    // branch 3-2: make isAgentRegistered is true and agent is nullptr
    mockInstance_->pImpl_->isWindowSystemBarPropertyAgentRegistered = true;
    mockInstance_->pImpl_->windowSystemBarPropertyChangeAgent_ = nullptr;
    mockInstance_->pImpl_->windowSystemBarPropertyChangedListeners_.insert(listener);
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-3: mock UnregisterWindowManagerAgent return failed
    mockInstance_->pImpl_->windowSystemBarPropertyChangeAgent_ = sptr<WindowManagerAgent>::MakeSptr();
    mockInstance_->pImpl_->windowSystemBarPropertyChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_ERROR_NULLPTR));
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_ERROR_NULLPTR, ret);

    // branch 3-4: mock UnregisterWindowManagerAgent return ok
    mockInstance_->pImpl_->windowSystemBarPropertyChangedListeners_.insert(listener);
    EXPECT_CALL(*mockAdapter_, UnregisterWindowManagerAgent(_, _)).WillOnce(Return(WMError::WM_OK));
    ret = mockInstance_->UnregisterWindowSystemBarPropertyChangedListener(listener);
    EXPECT_EQ(WMError::WM_OK, ret);
}
} // namespace LISTENER_REGISTER_AND_UNREGISTER
} // namespace TEST_CASE
} // namespace
} // namespace OHOS::Rosen
