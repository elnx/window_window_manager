/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "window_manager.h"

#include <algorithm>
#include <cinttypes>
#include <mutex>

#include "window_adapter.h"
#include "window_display_change_adapter.h"
#include "window_manager_agent.h"
#include "window_manager_hilog.h"
#include "wm_common.h"

#define RETURN_IF_RET_NOT_OK(tag, ret, fmt, ...) \
    do {                                         \
        if ((ret) != WMError::WM_OK) {           \
            TLOGE(tag, fmt, ##__VA_ARGS__);      \
            return (ret);                        \
        }                                        \
    } while (false)                              \

#define RETURN_IF_PARAM_IS_NULL(tag, param, ...)                 \
    do {                                                         \
        if (!param) {                                            \
            TLOGE(tag, "The %{public}s cannot be null", #param); \
            return __VA_ARGS__;                                  \
        }                                                        \
    } while (false)                                              \

namespace OHOS {
namespace Rosen {

WM_IMPLEMENT_SINGLE_INSTANCE(WindowManager)

class WindowManager::Impl {
public:
    WMError RegisterWMSConnectionChangedListener(const sptr<IWMSConnectionChangedListener>& listener);
    WMError UnregisterWMSConnectionChangedListener();
    WMError RegisterFocusChangedListener(const sptr<IFocusChangedListener>& listener);
    WMError UnregisterFocusChangedListener(const sptr<IFocusChangedListener>& listener);
    WMError RegisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener);
    WMError UnregisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener);
    WMError RegisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener);
    WMError UnregisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener);
    WMError RegisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener);
    WMError UnregisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener);
    WMError RegisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener);
    WMError UnregisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener);
    WMError RegisterDrawingContentChangedListener(const sptr<IDrawingContentChangedListener>& listener);
    WMError UnregisterDrawingContentChangedListener(const sptr<IDrawingContentChangedListener>& listener);
    WMError RegisterCameraFloatWindowChangedListener(const sptr<ICameraFloatWindowChangedListener>& listener);
    WMError UnregisterCameraFloatWindowChangedListener(const sptr<ICameraFloatWindowChangedListener>& listener);
    WMError RegisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener);
    WMError UnregisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener);
    WMError RegisterGestureNavigationEnabledChangedListener(
        const sptr<IGestureNavigationEnabledChangedListener>& listener);
    WMError UnregisterGestureNavigationEnabledChangedListener(
        const sptr<IGestureNavigationEnabledChangedListener>& listener);
    WMError RegisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                               const sptr<IDisplayInfoChangedListener>& listener);
    WMError UnregisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                                 const sptr<IDisplayInfoChangedListener>& listener);
    WMError RegisterWindowPidVisibilityChangedListener(const sptr<IWindowPidVisibilityChangedListener>& listener);
    WMError UnregisterWindowPidVisibilityChangedListener(const sptr<IWindowPidVisibilityChangedListener>& listener);
    WMError RegisterVisibleWindowNumChangedListener(const sptr<IVisibleWindowNumChangedListener>& listener);
    WMError UnregisterVisibleWindowNumChangedListener(const sptr<IVisibleWindowNumChangedListener>& listener);
    WMError RegisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener);
    WMError UnregisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener);
    void NotifyWMSConnectionChanged(int32_t userId, int32_t screenId, bool isConnected);
    void UpdateFocusChangeInfo(const sptr<FocusChangeInfo>& focusChangeInfo, bool focused);
    void NotifyWindowModeChange(WindowModeType type);
    void NotifySystemBarChanged(DisplayId displayId, const SystemBarRegionTints& tints);
    void NotifyAccessibilityWindowInfo(const std::vector<sptr<AccessibilityWindowInfo>>& infos, WindowUpdateType type);
    void NotifyWindowVisibilityInfoChanged(const std::vector<sptr<WindowVisibilityInfo>>& windowVisibilityInfos);
    void NotifyWindowDrawingContentInfoChanged(
        const std::vector<sptr<WindowDrawingContentInfo>>& windowDrawingContentInfos);
    void UpdateCameraFloatWindowStatus(uint32_t accessTokenId, bool isShowing);
    void NotifyWaterMarkFlagChangedResult(bool showWaterMark);
    void NotifyGestureNavigationEnabledResult(bool enable);
    void NotifyVisibleWindowNumChanged(const std::vector<VisibleWindowNumInfo>& visibleWindowNumInfo);
    WMError NotifyDisplayInfoChange(const sptr<IRemoteObject>& token, DisplayId displayId,
                                    float density, DisplayOrientation orientation);
    WMError NotifyWindowStyleChange(WindowStyleType type);
    void NotifyWindowPidVisibilityChanged(const sptr<WindowPidVisibilityInfo>& info);

    static inline SingletonDelegator<WindowManager> delegator_;

private:
    WMError RegisterAgent(const WmsLogTag tag,
                          const WindowManagerAgentType targetAgentType,
                          sptr<WindowManagerAgent>& targetAgent);
    template <typename ListenerType>
    WMError UnregisterAgent(const WmsLogTag tag,
                            std::vector<sptr<ListenerType>>& relatedListeners,
                            const WindowManagerAgentType targetAgentType,
                            sptr<WindowManagerAgent>& targetAgent);
    template <typename ListenerType>
    WMError RegisterListener(const WmsLogTag tag,
                             const sptr<ListenerType>& sourceListener,
                             sptr<ListenerType>& targetListener,
                             bool overlayable = false);
    template <typename ListenerType>
    WMError RegisterListener(const WmsLogTag tag,
                             const sptr<ListenerType>& sourceListener,
                             std::vector<sptr<ListenerType>>& targetListeners);
    template <typename ListenerType>
    WMError UnregisterListener(const WmsLogTag tag,
                               sptr<ListenerType>& targetListener);
    template <typename ListenerType>
    WMError UnregisterListener(const WmsLogTag tag,
                               const sptr<ListenerType>& sourceListener,
                               std::vector<sptr<ListenerType>>& targetListeners);
    template <typename ListenerType>
    WMError RegisterListenerAndAgent(const WmsLogTag tag,
                                     const char* callerFuncName,
                                     const sptr<ListenerType>& sourceListener,
                                     std::vector<sptr<ListenerType>>& targetListeners,
                                     const WindowManagerAgentType targetAgentType,
                                     sptr<WindowManagerAgent>& targetAgent);
    template <typename ListenerType>
    WMError UnregisterListenerAndAgent(const WmsLogTag tag,
                                       const char* callerFuncName,
                                       const sptr<ListenerType>& sourceListener,
                                       std::vector<sptr<ListenerType>>& targetListeners,
                                       const WindowManagerAgentType targetAgentType,
                                       sptr<WindowManagerAgent>& targetAgent);
    template <typename ListenerType>
    std::vector<sptr<ListenerType>> GetListeners(const std::vector<sptr<ListenerType>>& targetListeners);

    std::mutex mutex_;
    sptr<IWMSConnectionChangedListener> wmsConnectionChangedListener_;
    std::vector<sptr<IFocusChangedListener>> focusChangedListeners_;
    sptr<WindowManagerAgent> focusChangedListenerAgent_;
    std::vector<sptr<IWindowModeChangedListener>> windowModeListeners_;
    sptr<WindowManagerAgent> windowModeListenerAgent_;
    std::vector<sptr<ISystemBarChangedListener>> systemBarChangedListeners_;
    sptr<WindowManagerAgent> systemBarChangedListenerAgent_;
    std::vector<sptr<IWindowUpdateListener>> windowUpdateListeners_;
    sptr<WindowManagerAgent> windowUpdateListenerAgent_;
    std::vector<sptr<IVisibilityChangedListener>> windowVisibilityListeners_;
    sptr<WindowManagerAgent> windowVisibilityListenerAgent_;
    std::vector<sptr<IDrawingContentChangedListener>> windowDrawingContentListeners_;
    sptr<WindowManagerAgent> windowDrawingContentListenerAgent_;
    std::vector<sptr<ICameraFloatWindowChangedListener>> cameraFloatWindowChangedListeners_;
    sptr<WindowManagerAgent> cameraFloatWindowChangedListenerAgent_;
    std::vector<sptr<IWaterMarkFlagChangedListener>> waterMarkFlagChangeListeners_;
    sptr<WindowManagerAgent> waterMarkFlagChangeAgent_;
    std::vector<sptr<IGestureNavigationEnabledChangedListener>> gestureNavigationEnabledListeners_;
    sptr<WindowManagerAgent> gestureNavigationEnabledAgent_;
    std::map<sptr<IRemoteObject>,
             std::vector<sptr<WindowDisplayChangeAdapter>>> displayInfoChangedListeners_;
    std::vector<sptr<IWindowPidVisibilityChangedListener>> windowPidVisibilityListeners_;
    sptr<WindowManagerAgent> windowPidVisibilityListenerAgent_;
    std::vector<sptr<IVisibleWindowNumChangedListener>> visibleWindowNumChangedListeners_;
    sptr<WindowManagerAgent> visibleWindowNumChangedListenerAgent_;
    std::vector<sptr<IWindowStyleChangedListener>> windowStyleListeners_;
    sptr<WindowManagerAgent> windowStyleListenerAgent_;
    // above guarded by mutex_
};

WMError WindowManager::Impl::RegisterAgent(const WmsLogTag tag,
                                           const WindowManagerAgentType targetAgentType,
                                           sptr<WindowManagerAgent>& targetAgent)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (!targetAgent) {
        targetAgent = sptr<WindowManagerAgent>::MakeSptr();
    }
    auto ret = WindowAdapter::GetInstance().RegisterWindowManagerAgent(targetAgentType, targetAgent);
    if (ret != WMError::WM_OK) {
        TLOGE(tag, "Failed to register the WindowManagerAgent, type: %{public}u, ret: %{public}d",
              targetAgentType, ret);
        targetAgent = nullptr;
    }
    return ret;
}

template <typename ListenerType>
WMError WindowManager::Impl::UnregisterAgent(const WmsLogTag tag,
                                             std::vector<sptr<ListenerType>>& relatedListeners,
                                             const WindowManagerAgentType targetAgentType,
                                             sptr<WindowManagerAgent>& targetAgent)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (relatedListeners.empty() && targetAgent) {
        auto ret = SingletonContainer::Get<WindowAdapter>().UnregisterWindowManagerAgent(targetAgentType, targetAgent);
        RETURN_IF_RET_NOT_OK(tag, ret,
                             "Failed to unregister the WindowManagerAgent, type: %{public}u, ret: %{public}d",
                             targetAgentType, ret);
        targetAgent = nullptr;
    }
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::RegisterListener(const WmsLogTag tag,
                                              const sptr<ListenerType>& sourceListener,
                                              sptr<ListenerType>& targetListener,
                                              bool overlayable)
{
    RETURN_IF_PARAM_IS_NULL(tag, sourceListener, WMError::WM_ERROR_NULLPTR);
    std::lock_guard<std::mutex> lock(mutex_);
    if (!overlayable && targetListener) {
        TLOGW(tag, "The listener is already registered");
    } else {
        targetListener = sourceListener;
    }
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::RegisterListener(const WmsLogTag tag,
                                              const sptr<ListenerType>& sourceListener,
                                              std::vector<sptr<ListenerType>>& targetListeners)
{
    RETURN_IF_PARAM_IS_NULL(tag, sourceListener, WMError::WM_ERROR_NULLPTR);
    std::lock_guard<std::mutex> lock(mutex_);
    if (std::find(targetListeners.begin(), targetListeners.end(), sourceListener) != targetListeners.end()) {
        TLOGW(tag, "The listener is already registered");
    } else {
        targetListeners.emplace_back(sourceListener);
    }
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::UnregisterListener(const WmsLogTag tag,
                                                sptr<ListenerType>& targetListener)
{
    std::lock_guard<std::mutex> lock(mutex_);
    targetListener = nullptr;
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::UnregisterListener(const WmsLogTag tag,
                                                const sptr<ListenerType>& sourceListener,
                                                std::vector<sptr<ListenerType>>& targetListeners)
{
    RETURN_IF_PARAM_IS_NULL(tag, sourceListener, WMError::WM_ERROR_NULLPTR);
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = std::find(targetListeners.begin(), targetListeners.end(), sourceListener);
    if (iter == targetListeners.end()) {
        TLOGW(tag, "Cannot find the listener");
    } else {
        targetListeners.erase(iter);
    }
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::RegisterListenerAndAgent(const WmsLogTag tag,
                                                      const char* callerFuncName,
                                                      const sptr<ListenerType>& sourceListener,
                                                      std::vector<sptr<ListenerType>>& targetListeners,
                                                      const WindowManagerAgentType targetAgentType,
                                                      sptr<WindowManagerAgent>& targetAgent)
{
    TLOGI(tag, "%{public}s: Enter", callerFuncName);
    WMError ret = RegisterAgent(tag, targetAgentType, targetAgent);
    RETURN_IF_RET_NOT_OK(tag, ret, "%{public}s: Failed to register the agent, ret: %{public}d", callerFuncName, ret);
    ret = RegisterListener(tag, sourceListener, targetListeners);
    RETURN_IF_RET_NOT_OK(tag, ret, "%{public}s: Failed to register the listener, ret: %{public}d",
                         callerFuncName, ret);
    return WMError::WM_OK;
}

template <typename ListenerType>
WMError WindowManager::Impl::UnregisterListenerAndAgent(const WmsLogTag tag,
                                                        const char* callerFuncName,
                                                        const sptr<ListenerType>& sourceListener,
                                                        std::vector<sptr<ListenerType>>& targetListeners,
                                                        const WindowManagerAgentType targetAgentType,
                                                        sptr<WindowManagerAgent>& targetAgent)
{
    TLOGI(tag, "%{public}s: Enter", callerFuncName);
    WMError ret = UnregisterListener(tag, sourceListener, targetListeners);
    RETURN_IF_RET_NOT_OK(tag, ret, "%{public}s: Failed to unregister the listener, ret: %{public}d",
                         callerFuncName, ret);
    ret = UnregisterAgent(tag, targetListeners, targetAgentType, targetAgent);
    RETURN_IF_RET_NOT_OK(tag, ret, "%{public}s: Failed to unregister the agent, ret: %{public}d",
                         callerFuncName, ret);
    return WMError::WM_OK;
}

template <typename ListenerType>
std::vector<sptr<ListenerType>> WindowManager::Impl::GetListeners(
    const std::vector<sptr<ListenerType>>& targetListeners)
{
    std::lock_guard<std::mutex> lock(mutex_);
    return targetListeners;
}

WMError WindowManager::Impl::RegisterWMSConnectionChangedListener(const sptr<IWMSConnectionChangedListener>& listener)
{
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::WMS_MULTI_USER, listener, WMError::WM_ERROR_NULLPTR);
    int32_t clientUserId = GetUserIdByUid(getuid());
    if (clientUserId != SYSTEM_USERID) {
        TLOGE(WmsLogTag::WMS_MULTI_USER, "Permission denied! Not U0 user, uid: %{public}d", clientUserId);
        return WMError::WM_ERROR_INVALID_PERMISSION;
    }
    auto ret = RegisterListener(WmsLogTag::WMS_MULTI_USER, listener, wmsConnectionChangedListener_);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_MULTI_USER, ret, "Failed to register the listener, ret: %{public}d", ret);
    ret = SingletonContainer::Get<WindowAdapter>().RegisterWMSConnectionChangedListener(
        [this](int32_t userId, int32_t screenId, bool isConnected) {
            NotifyWMSConnectionChanged(userId, screenId, isConnected);
        });
    if (ret != WMError::WM_OK) {
        UnregisterListener(WmsLogTag::WMS_MULTI_USER, wmsConnectionChangedListener_);
        TLOGE(WmsLogTag::WMS_MULTI_USER, "Failed to register the listener, ret: %{public}d", ret);
    } else {
        TLOGI(WmsLogTag::WMS_MULTI_USER, "Successfully registered the listener");
    }
    return ret;
}

WMError WindowManager::Impl::UnregisterWMSConnectionChangedListener()
{
    auto ret = UnregisterListener(WmsLogTag::WMS_MULTI_USER, wmsConnectionChangedListener_);
    if (ret!= WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_MULTI_USER, "Failed to unregister the listener, ret: %{public}d", ret);
    } else {
        TLOGI(WmsLogTag::WMS_MULTI_USER, "Successfully unregistered the listener");
    }
    return ret;
}

WMError WindowManager::Impl::RegisterFocusChangedListener(const sptr<IFocusChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_FOCUS, __func__,
                                    listener, focusChangedListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_FOCUS,
                                    focusChangedListenerAgent_);
}

WMError WindowManager::Impl::UnregisterFocusChangedListener(const sptr<IFocusChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_FOCUS, __func__,
                                      listener, focusChangedListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_FOCUS,
                                      focusChangedListenerAgent_);
}

WMError WindowManager::Impl::RegisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                    listener, windowModeListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_MODE,
                                    windowModeListenerAgent_);
}

WMError WindowManager::Impl::UnregisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                      listener, windowModeListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_MODE,
                                      windowModeListenerAgent_);
}

WMError WindowManager::Impl::RegisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_ATTRIBUTE, __func__,
                                    listener, systemBarChangedListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_SYSTEM_BAR,
                                    systemBarChangedListenerAgent_);
}

WMError WindowManager::Impl::UnregisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_ATTRIBUTE, __func__,
                                      listener, systemBarChangedListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_SYSTEM_BAR,
                                      systemBarChangedListenerAgent_);
}

WMError WindowManager::Impl::RegisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                    listener, windowUpdateListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_UPDATE,
                                    windowUpdateListenerAgent_);
}

WMError WindowManager::Impl::UnregisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                      listener, windowUpdateListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_UPDATE,
                                      windowUpdateListenerAgent_);
}

WMError WindowManager::Impl::RegisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_ATTRIBUTE, __func__,
                                    listener, windowVisibilityListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_VISIBILITY,
                                    windowVisibilityListenerAgent_);
}

WMError WindowManager::Impl::UnregisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_ATTRIBUTE, __func__,
                                      listener, windowVisibilityListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_VISIBILITY,
                                      windowVisibilityListenerAgent_);
}

WMError WindowManager::Impl::RegisterDrawingContentChangedListener(const sptr<IDrawingContentChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                    listener, windowDrawingContentListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_DRAWING_STATE,
                                    windowDrawingContentListenerAgent_);
}

WMError WindowManager::Impl::UnregisterDrawingContentChangedListener(
    const sptr<IDrawingContentChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                      listener, windowDrawingContentListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_DRAWING_STATE,
                                      windowDrawingContentListenerAgent_);
}

WMError WindowManager::Impl::RegisterCameraFloatWindowChangedListener(
    const sptr<ICameraFloatWindowChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                    listener, cameraFloatWindowChangedListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_CAMERA_FLOAT,
                                    cameraFloatWindowChangedListenerAgent_);
}

WMError WindowManager::Impl::UnregisterCameraFloatWindowChangedListener(
    const sptr<ICameraFloatWindowChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                      listener, cameraFloatWindowChangedListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_CAMERA_FLOAT,
                                      cameraFloatWindowChangedListenerAgent_);
}

WMError WindowManager::Impl::RegisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                    listener, waterMarkFlagChangeListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WATER_MARK_FLAG,
                                    waterMarkFlagChangeAgent_);
}

WMError WindowManager::Impl::UnregisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                      listener, waterMarkFlagChangeListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WATER_MARK_FLAG,
                                      waterMarkFlagChangeAgent_);
}

WMError WindowManager::Impl::RegisterGestureNavigationEnabledChangedListener(
    const sptr<IGestureNavigationEnabledChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                    listener, gestureNavigationEnabledListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_GESTURE_NAVIGATION_ENABLED,
                                    gestureNavigationEnabledAgent_);
}

WMError WindowManager::Impl::UnregisterGestureNavigationEnabledChangedListener(
    const sptr<IGestureNavigationEnabledChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::DEFAULT, __func__,
                                      listener, gestureNavigationEnabledListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_GESTURE_NAVIGATION_ENABLED,
                                      gestureNavigationEnabledAgent_);
}

WMError WindowManager::Impl::RegisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                                                const sptr<IDisplayInfoChangedListener>& listener)
{
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::DMS, token, WMError::WM_ERROR_NULLPTR);
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::DMS, listener, WMError::WM_ERROR_NULLPTR);
    std::lock_guard<std::mutex> lock(mutex_);
    auto& listeners = displayInfoChangedListeners_[token];
    auto listerneIter = std::find_if(listeners.begin(), listeners.end(),
                                     [&listener](const sptr<WindowDisplayChangeAdapter>& item) {
                                         return listener == item->GetListener();
                                     });
    if (listerneIter != listeners.end()) {
        TLOGW(WmsLogTag::DMS, "The listener is already registered");
        return WMError::WM_OK;
    }
    auto listenerAdapter = sptr<WindowDisplayChangeAdapter>::MakeSptr(token, listener);
    listeners.emplace_back(listenerAdapter);
    TLOGD(WmsLogTag::DMS, "Successfully registered the listener");
    return WMError::WM_OK;
}

WMError WindowManager::Impl::UnregisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                                                  const sptr<IDisplayInfoChangedListener>& listener)
{
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::DMS, token, WMError::WM_ERROR_NULLPTR);
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::DMS, listener, WMError::WM_ERROR_NULLPTR);
    std::lock_guard<std::mutex> lock(mutex_);
    auto tokenIter = displayInfoChangedListeners_.find(token);
    if (tokenIter == displayInfoChangedListeners_.end()) {
        TLOGW(WmsLogTag::DMS, "Cannot find the ability token");
        return WMError::WM_OK;
    }
    auto& listeners = tokenIter->second;
    auto listerneIter = std::find_if(listeners.begin(), listeners.end(),
                                     [&listener](sptr<WindowDisplayChangeAdapter>& item) {
                                         return listener == item->GetListener();
                                     });
    if (listerneIter == listeners.end()) {
        TLOGW(WmsLogTag::DMS, "Cannot find the listener");
        return WMError::WM_OK;
    }
    listeners.erase(listerneIter);
    if (listeners.empty()) {
        displayInfoChangedListeners_.erase(tokenIter);
    }
    TLOGD(WmsLogTag::DMS, "Successfully unregistered the listener");
    return WMError::WM_OK;
}

WMError WindowManager::Impl::RegisterWindowPidVisibilityChangedListener(
    const sptr<IWindowPidVisibilityChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_LIFE, __func__,
                                    listener, windowPidVisibilityListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_PID_VISIBILITY,
                                    windowPidVisibilityListenerAgent_);
}

WMError WindowManager::Impl::UnregisterWindowPidVisibilityChangedListener(
    const sptr<IWindowPidVisibilityChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_LIFE, __func__,
                                      listener, windowPidVisibilityListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_PID_VISIBILITY,
                                      windowPidVisibilityListenerAgent_);
}

WMError WindowManager::Impl::RegisterVisibleWindowNumChangedListener(
    const sptr<IVisibleWindowNumChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                    listener, visibleWindowNumChangedListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_VISIBLE_WINDOW_NUM,
                                    visibleWindowNumChangedListenerAgent_);
}

WMError WindowManager::Impl::UnregisterVisibleWindowNumChangedListener(
    const sptr<IVisibleWindowNumChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                      listener, visibleWindowNumChangedListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_VISIBLE_WINDOW_NUM,
                                      visibleWindowNumChangedListenerAgent_);
}

WMError WindowManager::Impl::RegisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener)
{
    return RegisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                    listener, windowStyleListeners_,
                                    WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_STYLE,
                                    windowStyleListenerAgent_);
}

WMError WindowManager::Impl::UnregisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener)
{
    return UnregisterListenerAndAgent(WmsLogTag::WMS_MAIN, __func__,
                                      listener, windowStyleListeners_,
                                      WindowManagerAgentType::WINDOW_MANAGER_AGENT_TYPE_WINDOW_STYLE,
                                      windowStyleListenerAgent_);
}

void WindowManager::Impl::NotifyWMSConnectionChanged(int32_t userId, int32_t screenId, bool isConnected)
{
    TLOGI(WmsLogTag::WMS_MULTI_USER, "userId: %{public}d, screenId: %{public}d, isConnected: %{public}d",
          userId, screenId, isConnected);
    sptr<IWMSConnectionChangedListener> copiedListener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        copiedListener = wmsConnectionChangedListener_;
    }
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::WMS_MULTI_USER, copiedListener);
    if (isConnected) {
        copiedListener->OnConnected(userId, screenId);
    } else {
        copiedListener->OnDisconnected(userId, screenId);
    }
}

void WindowManager::Impl::UpdateFocusChangeInfo(const sptr<FocusChangeInfo>& focusChangeInfo, bool focused)
{
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::WMS_FOCUS, focusChangeInfo);
    TLOGD(WmsLogTag::WMS_FOCUS,
          "focused: %{public}d, windowId: %{public}u, displayId: %{public}" PRIu64", pid: %{public}d, "
          "uid: %{public}d, windowType: %{public}u",
          focused, focusChangeInfo->windowId_, focusChangeInfo->displayId_, focusChangeInfo->pid_,
          focusChangeInfo->uid_, static_cast<uint32_t>(focusChangeInfo->windowType_));
    for (auto& listener : GetListeners(focusChangedListeners_)) {
        if (focused) {
            listener->OnFocused(focusChangeInfo);
        } else {
            listener->OnUnfocused(focusChangeInfo);
        }
    }
}

void WindowManager::Impl::NotifyWindowModeChange(WindowModeType type)
{
    TLOGI(WmsLogTag::WMS_MAIN, "type: %{public}d", static_cast<uint8_t>(type));
    for (auto& listener : GetListeners(windowModeListeners_)) {
        listener->OnWindowModeUpdate(type);
    }
}

void WindowManager::Impl::NotifySystemBarChanged(DisplayId displayId, const SystemBarRegionTints& tints)
{
    for (const auto& tint : tints) {
        TLOGD(WmsLogTag::DEFAULT,
              "type: %{public}d, enable: %{public}d, backgroundColor: %{public}x, contentColor: %{public}x, "
              "region: [%{public}d, %{public}d, %{public}d, %{public}d]",
              tint.type_, tint.prop_.enable_, tint.prop_.backgroundColor_, tint.prop_.contentColor_,
              tint.region_.posX_, tint.region_.posY_, tint.region_.width_, tint.region_.height_);
    }
    for (auto& listener : GetListeners(systemBarChangedListeners_)) {
        listener->OnSystemBarPropertyChange(displayId, tints);
    }
}

void WindowManager::Impl::NotifyAccessibilityWindowInfo(const std::vector<sptr<AccessibilityWindowInfo>>& infos,
                                                        WindowUpdateType type)
{
    if (infos.empty()) {
        TLOGE(WmsLogTag::DEFAULT, "The infos is empty");
        return;
    }
    for (auto& info : infos) {
        if (info == nullptr) {
            TLOGD(WmsLogTag::WMS_MAIN, "The info is nullptr");
            continue;
        }
        TLOGD(WmsLogTag::WMS_MAIN,
              "wid[%{public}u], innerWid_[%{public}u], uiNodeId_[%{public}u], "
              "rect[%{public}d %{public}d %{public}d %{public}d], "
              "isFocused[%{public}d], isDecorEnable[%{public}d], displayId[%{public}" PRIu64"], layer[%{public}u], "
              "mode[%{public}u], type[%{public}u], updateType[%{public}d], bundle[%{public}s]",
              info->wid_, info->innerWid_, info->uiNodeId_,
              info->windowRect_.width_, info->windowRect_.height_, info->windowRect_.posX_, info->windowRect_.posY_,
              info->focused_, info->isDecorEnable_, info->displayId_, info->layer_,
              info->mode_, info->type_, type, info->bundleName_.c_str());
        for (const auto& rect : info->touchHotAreas_) {
            TLOGD(WmsLogTag::WMS_MAIN,
                  "window touch hot areas rect[x=%{public}d,y=%{public}d,w=%{public}d,h=%{public}d]",
                  rect.posX_, rect.posY_, rect.width_, rect.height_);
        }
    }
    for (auto& listener : GetListeners(windowUpdateListeners_)) {
        listener->OnWindowUpdate(infos, type);
    }
}

void WindowManager::Impl::NotifyWindowVisibilityInfoChanged(
    const std::vector<sptr<WindowVisibilityInfo>>& windowVisibilityInfos)
{
    TLOGD(WmsLogTag::DEFAULT, "Notify listeners about the windowVisibilityInfos");
    for (auto& listener : GetListeners(windowVisibilityListeners_)) {
        listener->OnWindowVisibilityChanged(windowVisibilityInfos);
    }
}

void WindowManager::Impl::NotifyWindowDrawingContentInfoChanged(
    const std::vector<sptr<WindowDrawingContentInfo>>& windowDrawingContentInfos)
{
    TLOGD(WmsLogTag::DEFAULT, "Notify listeners about the windowDrawingContentInfos");
    for (auto& listener : GetListeners(windowDrawingContentListeners_)) {
        listener->OnWindowDrawingContentChanged(windowDrawingContentInfos);
    }
}

void WindowManager::Impl::UpdateCameraFloatWindowStatus(uint32_t accessTokenId, bool isShowing)
{
    TLOGD(WmsLogTag::DEFAULT,
          "Camera float window, accessTokenId: %{private}u, isShowing: %{public}u", accessTokenId, isShowing);
    for (auto& listener : GetListeners(cameraFloatWindowChangedListeners_)) {
        listener->OnCameraFloatWindowChange(accessTokenId, isShowing);
    }
}

void WindowManager::Impl::NotifyWaterMarkFlagChangedResult(bool showWaterMark)
{
    TLOGI(WmsLogTag::DEFAULT, "showWaterMark: %{public}d", showWaterMark);
    for (auto& listener : GetListeners(waterMarkFlagChangeListeners_)) {
        listener->OnWaterMarkFlagUpdate(showWaterMark);
    }
}

void WindowManager::Impl::NotifyGestureNavigationEnabledResult(bool enable)
{
    TLOGI(WmsLogTag::DEFAULT, "enable: %{public}d", enable);
    for (auto& listener : GetListeners(gestureNavigationEnabledListeners_)) {
        listener->OnGestureNavigationEnabledUpdate(enable);
    }
}

void WindowManager::Impl::NotifyVisibleWindowNumChanged(const std::vector<VisibleWindowNumInfo>& visibleWindowNumInfo)
{
    for (auto& listener : GetListeners(visibleWindowNumChangedListeners_)) {
        listener->OnVisibleWindowNumChange(visibleWindowNumInfo);
    }
}

WMError WindowManager::Impl::NotifyDisplayInfoChange(const sptr<IRemoteObject>& token, DisplayId displayId,
                                                     float density, DisplayOrientation orientation)
{
    TLOGD(WmsLogTag::DMS, "displayId: %{public}" PRIu64 ", density: %{public}f, orientation: %{public}d",
          displayId, density, orientation);
    RETURN_IF_PARAM_IS_NULL(WmsLogTag::DMS, token, WMError::WM_ERROR_INVALID_PARAM);
    std::vector<sptr<WindowDisplayChangeAdapter>> displayInfoChangedListeners;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto iter = displayInfoChangedListeners_.find(token);
        if (iter == displayInfoChangedListeners_.end()) {
            TLOGW(WmsLogTag::DMS, "Token not found in listener list, skipping display info change notification");
            return WMError::WM_OK;
        }
        displayInfoChangedListeners = iter->second;
    }
    for (auto& listener : displayInfoChangedListeners) {
        listener->OnDisplayInfoChange(token, displayId, density, orientation);
    }
    return WMError::WM_OK;
}

WMError WindowManager::Impl::NotifyWindowStyleChange(WindowStyleType type)
{
    TLOGI(WmsLogTag::WMS_MAIN, "type: %{public}d", static_cast<uint8_t>(type));
    for (auto& listener : GetListeners(windowStyleListeners_)) {
        listener->OnWindowStyleUpdate(type);
    }
    return WMError::WM_OK;
}

void WindowManager::Impl::NotifyWindowPidVisibilityChanged(const sptr<WindowPidVisibilityInfo>& info)
{
    for (auto& listener : GetListeners(windowPidVisibilityListeners_)) {
        listener->NotifyWindowPidVisibilityChanged(info);
    }
}

WindowManager::WindowManager() : pImpl_(std::make_unique<Impl>())
{
}

WindowManager::~WindowManager() = default;

WMError WindowManager::RegisterWMSConnectionChangedListener(const sptr<IWMSConnectionChangedListener>& listener)
{
    return pImpl_->RegisterWMSConnectionChangedListener(listener);
}

WMError WindowManager::UnregisterWMSConnectionChangedListener()
{
    return pImpl_->UnregisterWMSConnectionChangedListener();
}

WMError WindowManager::RegisterFocusChangedListener(const sptr<IFocusChangedListener>& listener)
{
    return pImpl_->RegisterFocusChangedListener(listener);
}

WMError WindowManager::UnregisterFocusChangedListener(const sptr<IFocusChangedListener>& listener)
{
    return pImpl_->UnregisterFocusChangedListener(listener);
}

WMError WindowManager::RegisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener)
{
    return pImpl_->RegisterWindowModeChangedListener(listener);
}

WMError WindowManager::UnregisterWindowModeChangedListener(const sptr<IWindowModeChangedListener>& listener)
{
    return pImpl_->UnregisterWindowModeChangedListener(listener);
}

WMError WindowManager::GetWindowModeType(WindowModeType& windowModeType) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetWindowModeType(windowModeType);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to get window mode type");
    return ret;
}

WMError WindowManager::RegisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener)
{
    return pImpl_->RegisterSystemBarChangedListener(listener);
}

WMError WindowManager::UnregisterSystemBarChangedListener(const sptr<ISystemBarChangedListener>& listener)
{
    return pImpl_->UnregisterSystemBarChangedListener(listener);
}

WMError WindowManager::RegisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener)
{
    return pImpl_->RegisterWindowUpdateListener(listener);
}

WMError WindowManager::UnregisterWindowUpdateListener(const sptr<IWindowUpdateListener>& listener)
{
    return pImpl_->UnregisterWindowUpdateListener(listener);
}

WMError WindowManager::RegisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener)
{
    return pImpl_->RegisterVisibilityChangedListener(listener);
}

WMError WindowManager::UnregisterVisibilityChangedListener(const sptr<IVisibilityChangedListener>& listener)
{
    return pImpl_->UnregisterVisibilityChangedListener(listener);
}

WMError WindowManager::RegisterDrawingContentChangedListener(const sptr<IDrawingContentChangedListener>& listener)
{
    return pImpl_->RegisterDrawingContentChangedListener(listener);
}

WMError WindowManager::UnregisterDrawingContentChangedListener(const sptr<IDrawingContentChangedListener>& listener)
{
    return pImpl_->UnregisterDrawingContentChangedListener(listener);
}

WMError WindowManager::RegisterCameraFloatWindowChangedListener(
    const sptr<ICameraFloatWindowChangedListener>& listener)
{
    return pImpl_->RegisterCameraFloatWindowChangedListener(listener);
}

WMError WindowManager::UnregisterCameraFloatWindowChangedListener(
    const sptr<ICameraFloatWindowChangedListener>& listener)
{
    return pImpl_->UnregisterCameraFloatWindowChangedListener(listener);
}

WMError WindowManager::RegisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener)
{
    return pImpl_->RegisterWaterMarkFlagChangedListener(listener);
}

WMError WindowManager::UnregisterWaterMarkFlagChangedListener(const sptr<IWaterMarkFlagChangedListener>& listener)
{
    return pImpl_->UnregisterWaterMarkFlagChangedListener(listener);
}

WMError WindowManager::RegisterGestureNavigationEnabledChangedListener(
    const sptr<IGestureNavigationEnabledChangedListener>& listener)
{
    return pImpl_->RegisterGestureNavigationEnabledChangedListener(listener);
}

WMError WindowManager::UnregisterGestureNavigationEnabledChangedListener(
    const sptr<IGestureNavigationEnabledChangedListener>& listener)
{
    return pImpl_->UnregisterGestureNavigationEnabledChangedListener(listener);
}

WMError WindowManager::RegisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                                          const sptr<IDisplayInfoChangedListener>& listener)
{
    return pImpl_->RegisterDisplayInfoChangedListener(token, listener);
}

WMError WindowManager::UnregisterDisplayInfoChangedListener(const sptr<IRemoteObject>& token,
                                                            const sptr<IDisplayInfoChangedListener>& listener)
{
    return pImpl_->UnregisterDisplayInfoChangedListener(token, listener);
}

WMError WindowManager::RegisterWindowPidVisibilityChangedListener(
    const sptr<IWindowPidVisibilityChangedListener>& listener)
{
    return pImpl_->RegisterWindowPidVisibilityChangedListener(listener);
}

WMError WindowManager::UnregisterWindowPidVisibilityChangedListener(
    const sptr<IWindowPidVisibilityChangedListener>& listener)
{
    return pImpl_->UnregisterWindowPidVisibilityChangedListener(listener);
}

WMError WindowManager::NotifyDisplayInfoChange(const sptr<IRemoteObject>& token, DisplayId displayId,
                                               float density, DisplayOrientation orientation)
{
    return pImpl_->NotifyDisplayInfoChange(token, displayId, density, orientation);
}

WMError WindowManager::MinimizeAllAppWindows(DisplayId displayId)
{
    TLOGD(WmsLogTag::DEFAULT, "displayId: %{public}" PRIu64, displayId);
    return SingletonContainer::Get<WindowAdapter>().MinimizeAllAppWindows(displayId);
}

WMError WindowManager::ToggleShownStateForAllAppWindows()
{
    TLOGD(WmsLogTag::DEFAULT, "Enter");
    return SingletonContainer::Get<WindowAdapter>().ToggleShownStateForAllAppWindows();
}

WMError WindowManager::SetWindowLayoutMode(WindowLayoutMode mode)
{
    TLOGD(WmsLogTag::DEFAULT, "mode: %{public}u", mode);
    WMError ret  = SingletonContainer::Get<WindowAdapter>().SetWindowLayoutMode(mode);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to set layout mode");
    return ret;
}

WMError WindowManager::GetAccessibilityWindowInfo(std::vector<sptr<AccessibilityWindowInfo>>& infos) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetAccessibilityWindowInfo(infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to get window info");
    return ret;
}

WMError WindowManager::GetUnreliableWindowInfo(int32_t windowId,
                                               std::vector<sptr<UnreliableWindowInfo>>& infos) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetUnreliableWindowInfo(windowId, infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to get unreliable window info");
    return ret;
}

WMError WindowManager::ListWindowInfo(const WindowInfoOption& windowInfoOption,
    std::vector<sptr<WindowInfo>>& infos) const
{
    TLOGI(WmsLogTag::WMS_ATTRIBUTE, "windowInfoOption: %{public}u %{public}u %{public}" PRIu64" %{public}d",
        static_cast<WindowInfoFilterOptionDataType>(windowInfoOption.windowInfoFilterOption),
        static_cast<WindowInfoTypeOptionDataType>(windowInfoOption.windowInfoTypeOption),
        windowInfoOption.displayId, windowInfoOption.windowId);
    WMError ret = SingletonContainer::Get<WindowAdapter>().ListWindowInfo(windowInfoOption, infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed to list window info");
    return ret;
}

WMError WindowManager::GetAllWindowLayoutInfo(DisplayId displayId, std::vector<sptr<WindowLayoutInfo>>& infos) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetAllWindowLayoutInfo(displayId, infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed to get all window layout info");
    return ret;
}

WMError WindowManager::GetVisibilityWindowInfo(std::vector<sptr<WindowVisibilityInfo>>& infos) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetVisibilityWindowInfo(infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to get window visibility info");
    return ret;
}

WMError WindowManager::SetGestureNavigationEnabled(bool enable) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().SetGestureNavigationEnabled(enable);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to set gesture navigation enabled");
    return ret;
}

void WindowManager::GetFocusWindowInfo(FocusChangeInfo& focusInfo, DisplayId displayId)
{
    SingletonContainer::Get<WindowAdapter>().GetFocusWindowInfo(focusInfo, displayId);
}

WMError WindowManager::DumpSessionAll(std::vector<std::string>& infos)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().DumpSessionAll(infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to dump session all");
    return ret;
}

WMError WindowManager::DumpSessionWithId(int32_t persistentId, std::vector<std::string>& infos)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().DumpSessionWithId(persistentId, infos);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to dump session with id");
    return ret;
}

WMError WindowManager::GetUIContentRemoteObj(int32_t windowId, sptr<IRemoteObject>& uiContentRemoteObj)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetUIContentRemoteObj(windowId, uiContentRemoteObj);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret,
                         "Failed to get UIContentRemoteObj, persistentId: %{public}d, ret: %{public}d",
                         windowId, ret);
    return ret;
}

WMError WindowManager::RaiseWindowToTop(int32_t persistentId)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().RaiseWindowToTop(persistentId);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to raise window to top");
    return ret;
}

WMError WindowManager::NotifyWindowExtensionVisibilityChange(int32_t pid, int32_t uid, bool visible)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().NotifyWindowExtensionVisibilityChange(pid, uid, visible);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to notify WindowExtension visibility change");
    return ret;
}

WMError WindowManager::ShiftAppWindowFocus(int32_t sourcePersistentId, int32_t targetPersistentId)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().ShiftAppWindowFocus(sourcePersistentId, targetPersistentId);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_FOCUS, ret, "Failed to shift application window focus");
    return ret;
}

WMError WindowManager::GetSnapshotByWindowId(int32_t windowId, std::shared_ptr<Media::PixelMap>& pixelMap)
{
    return SingletonContainer::Get<WindowAdapter>().GetSnapshotByWindowId(windowId, pixelMap);
}

WMError WindowManager::RegisterVisibleWindowNumChangedListener(const sptr<IVisibleWindowNumChangedListener>& listener)
{
    return pImpl_->RegisterVisibleWindowNumChangedListener(listener);
}

WMError WindowManager::UnregisterVisibleWindowNumChangedListener(
    const sptr<IVisibleWindowNumChangedListener>& listener)
{
    return pImpl_->UnregisterVisibleWindowNumChangedListener(listener);
}

WMError WindowManager::RegisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener)
{
    return pImpl_->RegisterWindowStyleChangedListener(listener);
}

WMError WindowManager::UnregisterWindowStyleChangedListener(const sptr<IWindowStyleChangedListener>& listener)
{
    return pImpl_->UnregisterWindowStyleChangedListener(listener);
}

WMError WindowManager::SkipSnapshotForAppProcess(int32_t pid, bool skip)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().SkipSnapshotForAppProcess(pid, skip);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed to skip");
    return ret;
}

WindowStyleType WindowManager::GetWindowStyleType()
{
    WindowStyleType styleType;
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetWindowStyleType(styleType);
    if (ret != WMError::WM_OK) {
        TLOGE(WmsLogTag::DEFAULT, "Failed, ret: %{public}d", ret);
    }
    return styleType;
}

WMError WindowManager::SetProcessWatermark(int32_t pid, const std::string& watermarkName, bool isEnabled)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().SetProcessWatermark(pid, watermarkName, isEnabled);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::GetWindowIdsByCoordinate(DisplayId displayId, int32_t windowNumber,
                                                int32_t x, int32_t y, std::vector<int32_t>& windowIds) const
{
    WMError ret = SingletonContainer::Get<WindowAdapter>()
                      .GetWindowIdsByCoordinate(displayId, windowNumber, x, y, windowIds);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed to get windowIds by coordinate");
    return ret;
}

WMError WindowManager::UpdateScreenLockStatusForApp(const std::string& bundleName, bool isRelease)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().UpdateScreenLockStatusForApp(bundleName, isRelease);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed to update screen lock status");
    return ret;
}

WMError WindowManager::GetDisplayIdByWindowId(const std::vector<uint64_t>& windowIds,
                                              std::unordered_map<uint64_t, DisplayId>& windowDisplayIdMap)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetDisplayIdByWindowId(windowIds, windowDisplayIdMap);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_ATTRIBUTE, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::SetGlobalDragResizeType(DragResizeType dragResizeType)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().SetGlobalDragResizeType(dragResizeType);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::GetGlobalDragResizeType(DragResizeType& dragResizeType)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetGlobalDragResizeType(dragResizeType);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::SetAppDragResizeType(const std::string& bundleName, DragResizeType dragResizeType)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().SetAppDragResizeType(bundleName, dragResizeType);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::GetAppDragResizeType(const std::string& bundleName, DragResizeType& dragResizeType)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>().GetAppDragResizeType(bundleName, dragResizeType);
    RETURN_IF_RET_NOT_OK(WmsLogTag::DEFAULT, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

WMError WindowManager::ShiftAppWindowPointerEvent(int32_t sourceWindowId, int32_t targetWindowId)
{
    WMError ret = SingletonContainer::Get<WindowAdapter>()
                      .ShiftAppWindowPointerEvent(sourceWindowId, targetWindowId);
    RETURN_IF_RET_NOT_OK(WmsLogTag::WMS_PC, ret, "Failed, ret: %{public}d", ret);
    return ret;
}

void WindowManager::UpdateFocusChangeInfo(const sptr<FocusChangeInfo>& focusChangeInfo, bool focused) const
{
    pImpl_->UpdateFocusChangeInfo(focusChangeInfo, focused);
}

void WindowManager::UpdateWindowModeTypeInfo(WindowModeType type) const
{
    pImpl_->NotifyWindowModeChange(type);
}

void WindowManager::UpdateSystemBarRegionTints(DisplayId displayId, const SystemBarRegionTints& tints) const
{
    pImpl_->NotifySystemBarChanged(displayId, tints);
}

void WindowManager::NotifyAccessibilityWindowInfo(const std::vector<sptr<AccessibilityWindowInfo>>& infos,
                                                  WindowUpdateType type) const
{
    pImpl_->NotifyAccessibilityWindowInfo(infos, type);
}

void WindowManager::UpdateWindowVisibilityInfo(
    const std::vector<sptr<WindowVisibilityInfo>>& windowVisibilityInfos) const
{
    pImpl_->NotifyWindowVisibilityInfoChanged(windowVisibilityInfos);
}

void WindowManager::UpdateWindowDrawingContentInfo(
    const std::vector<sptr<WindowDrawingContentInfo>>& windowDrawingContentInfos) const
{
    pImpl_->NotifyWindowDrawingContentInfoChanged(windowDrawingContentInfos);
}

void WindowManager::UpdateCameraFloatWindowStatus(uint32_t accessTokenId, bool isShowing) const
{
    pImpl_->UpdateCameraFloatWindowStatus(accessTokenId, isShowing);
}

void WindowManager::NotifyWaterMarkFlagChangedResult(bool showWaterMark) const
{
    pImpl_->NotifyWaterMarkFlagChangedResult(showWaterMark);
}

void WindowManager::NotifyGestureNavigationEnabledResult(bool enable) const
{
    pImpl_->NotifyGestureNavigationEnabledResult(enable);
}

void WindowManager::UpdateVisibleWindowNum(const std::vector<VisibleWindowNumInfo>& visibleWindowNumInfo)
{
    pImpl_->NotifyVisibleWindowNumChanged(visibleWindowNumInfo);
}

WMError WindowManager::NotifyWindowStyleChange(WindowStyleType type)
{
    return pImpl_->NotifyWindowStyleChange(type);
}

void WindowManager::NotifyWindowPidVisibilityChanged(const sptr<WindowPidVisibilityInfo>& info) const
{
    pImpl_->NotifyWindowPidVisibilityChanged(info);
}
} // namespace Rosen
} // namespace OHOS
