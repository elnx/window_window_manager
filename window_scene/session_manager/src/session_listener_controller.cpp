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

#include "session_listener_controller.h"

#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "SessionListenerController"};
}
constexpr int32_t MAX_LIFECYCLE_LISTENER_MAP_SIZE = 256;
const std::string LISTEN_ALL_BUNDLES = "listenAllBundles";

WSError SessionListenerController::AddSessionListener(const sptr<ISessionListener>& listener)
{
    if (!listener) {
        WLOGFE("listener is invalid");
        return WSError::WS_ERROR_INVALID_PARAM;
    }

    std::lock_guard guard(listenerLock_);
    auto it = std::find_if(sessionListeners_.begin(), sessionListeners_.end(),
                           [&listener](const sptr<ISessionListener>& item) {
                               return item && item->AsObject() == listener->AsObject();
                           });
    if (it != sessionListeners_.end()) {
        WLOGFW("listener was already added");
        return WSError::WS_OK;
    }

    if (!listenerDeathRecipient_) {
        auto task = [weakThis = weak_from_this()](const wptr<IRemoteObject>& remote) {
            if (auto controller = weakThis.lock()) {
                controller->OnListenerDied(remote);
            }
        };
        listenerDeathRecipient_ = sptr<ListenerDeathRecipient>::MakeSptr(task);
    }
    if (auto listenerObject = listener->AsObject(); listenerObject && listenerObject->IsProxyObject()) {
        listenerObject->AddDeathRecipient(listenerDeathRecipient_);
    }
    sessionListeners_.emplace_back(listener);
    WLOGFI("success");
    return WSError::WS_OK;
}

void SessionListenerController::DelSessionListener(const sptr<ISessionListener>& listener)
{
    if (!listener) {
        WLOGFE("listener is invalid");
        return;
    }

    std::lock_guard guard(listenerLock_);
    auto it = std::find_if(sessionListeners_.begin(), sessionListeners_.end(),
                           [&listener](const sptr<ISessionListener>& item) {
                               return item && item->AsObject() == listener->AsObject();
                           });
    if (it != sessionListeners_.end()) {
        WLOGFI("success");
        if (auto listenerObject = listener->AsObject(); listenerObject && listenerObject->IsProxyObject()) {
            listenerObject->RemoveDeathRecipient(listenerDeathRecipient_);
        }
        sessionListeners_.erase(it);
    }
}

void SessionListenerController::NotifySessionCreated(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionCreated, persistentId);
}

void SessionListenerController::NotifySessionDestroyed(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionDestroyed, persistentId);
}

void SessionListenerController::HandleUnInstallApp(const std::list<int32_t>& sessions)
{
    for (auto id : sessions) {
        CallListeners(&ISessionListener::OnMissionDestroyed, id);
    }
}

void SessionListenerController::NotifySessionSnapshotChanged(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionSnapshotChanged, persistentId);
}

void SessionListenerController::NotifySessionMovedToFront(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionMovedToFront, persistentId);
}

void SessionListenerController::NotifySessionFocused(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    TLOGI(WmsLogTag::WMS_FOCUS, "Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionFocused, persistentId);
}

void SessionListenerController::NotifySessionUnfocused(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    TLOGI(WmsLogTag::WMS_FOCUS, "Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionUnfocused, persistentId);
}

void SessionListenerController::NotifySessionIconChanged(int32_t persistentId,
                                                         const std::shared_ptr<OHOS::Media::PixelMap>& icon)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionIconUpdated, persistentId, icon);
}

void SessionListenerController::NotifySessionClosed(SessionInfo& sessionInfo)
{
    int32_t persistentId = sessionInfo.persistentId_;
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionClosed, persistentId);
    NotifyLifecycleEvent(ISessionLifecycleListener::SessionLifecycleEvent::DESTROYED, sessionInfo);
}

void SessionListenerController::NotifySessionLabelUpdated(int32_t persistentId)
{
    if (persistentId == -1) {
        return;
    }
    WLOGFI("Id:%{public}d", persistentId);
    CallListeners(&ISessionListener::OnMissionLabelUpdated, persistentId);
}

void SessionListenerController::OnListenerDied(const wptr<IRemoteObject>& remote)
{
    WLOGFD("in");
    auto remoteObj = remote.promote();
    if (!remoteObj) {
        WLOGFD("invalid remote object");
        return;
    }
    remoteObj->RemoveDeathRecipient(listenerDeathRecipient_);

    std::lock_guard guard(listenerLock_);
    auto it = std::find_if(sessionListeners_.begin(), sessionListeners_.end(),
                           [&remoteObj](const sptr<ISessionListener>& item) {
                               return item && item->AsObject() == remoteObj;
                           });
    if (it != sessionListeners_.end()) {
        WLOGFI("SessionListener removed on died");
        sessionListeners_.erase(it);
    }
}

template<typename F, typename... Args>
void SessionListenerController::CallListeners(F func, Args&&... args)
{
    std::vector<sptr<ISessionListener>> sessionListenersTemp;
    {
        std::lock_guard guard(listenerLock_);
        WLOGFD("size:%{public}d", static_cast<int32_t>(sessionListeners_.size()));
        sessionListenersTemp = sessionListeners_;
    }
    for (auto listener : sessionListenersTemp) {
        if (listener) {
            (listener->*func)(std::forward<Args>(args)...);
        }
    }
}

void SessionListenerController::ConstructPayload(
    ISessionLifecycleListener::LifecycleEventPayload& payload, const SessionInfo& sessionInfo)
{
    payload.bundleName_ = sessionInfo.bundleName_;
    payload.moduleName_ = sessionInfo.moduleName_;
    payload.abilityName_ = sessionInfo.abilityName_;
    payload.appIndex_ = sessionInfo.appIndex;
    payload.persistentId_ = sessionInfo.persistentId_;
}

WMError SessionListenerController::RegisterSessionLifecycleListener(
    const sptr<ISessionLifecycleListener>& listener, const std::vector<int32_t>& persistentIdList)
{
    if (!listener) {
        WLOGFE("listener is invalid.");
        return WMError::WM_ERROR_INVALID_PARAM;
    }
    if (listenerMapById_.size() > MAX_LIFECYCLE_LISTENER_MAP_SIZE) {
        WLOGFW("The number of listeners has reached the upper limit.");
        return WMError::WM_ERROR_INVALID_OPERATION;
    }
    std::lock_guard guard(lifecycleListenerLock_);
    if (!ListenerDeathRecipient_) {
        auto task = [weakThis = weak_from_this()](const wptr<IRemoteObejct>& remote) {
            if (auto controller = weakThis.lock()) {
                controller->OnListenerDied(remote);
            }
        };
        ListenerDeathRecipient_ = sptr<ListenerDeathRecipient>::MakeSptr(task);
    }
    auto listenerObject = listener->AsObject()
    if (listenerObject) {
        listenerObject->AddDeathRecipient(ListenerDeathRecipient_);
    }
    for (const int32_t id : persistentIdList) {
        auto it = std::find_if(listenerMapById_.begin(), listenerMapById_.end(),
            [id](const std::pair<int32_t, std::vector<sptr<ISessionLifecycleListener>>>& pair) {
                return pair.first == id;
            });
        if (it != listenerMapById_.end()) {
            it->second.emplace_back(listener);
        } else {
            std::vector<sptr<ISessionLifecycleListener>> newListenerList;
            newListenerList.emplace_back(listener);
            listenerMapById_.emplace(id, newListenerList);
        }
    }
    WLOGFI("Register SessionLifecycleListener By Id success.");
    return WMError::WM_OK;
}

WMError SessionListenerController::RegisterSessionLifecycleListener(
    const sptr<ISessionLifecycleListener>& listener, const std::vector<std::string>& bundleNameList)
{
    if (!listener) {
        WLOGFE("listener is invalid.");
        return WMError::WM_ERROR_INVALID_PARAM;
    }
    if (listenerMapById_.size() > MAX_LIFECYCLE_LISTENER_MAP_SIZE) {
        WLOGFW("The number of listeners has reached the upper limit.");
        return WMError::WM_ERROR_INVALID_OPERATION;
    }
    std::lock_guard guard(lifecycleListenerLock_);
    if (!ListenerDeathRecipient_) {
        auto task = [weakThis = weak_from_this()](const wptr<IRemoteObejct>& remote) {
            if (auto controller = weakThis.lock()) {
                controller->OnListenerDied(remote);
            }
        };
        ListenerDeathRecipient_ = sptr<ListenerDeathRecipient>::MakeSptr(task);
    }
    auto listenerObject = listener->AsObject()
    if (listenerObject) {
        listenerObject->AddDeathRecipient(ListenerDeathRecipient_);
    }
    std::vector<std::string> targetBundleList = bundleNameList;
    if (targetBundleList.empty()) {
        targetBundleList.emplace_back(LISTEN_ALL_BUNDLES);
    }
    for (const int32_t bundleName : targetBundleList) {
        auto it = std::find_if(listenerMapByBundle_.begin(), listenerMapByBundle_.end(),
            [id](const std::pair<int32_t, std::vector<sptr<ISessionLifecycleListener>>>& pair) {
                return pair.first == bundleName;
            });
        if (it != listenerMapByBundle_.end()) {
            it->second.emplace_back(listener);
        } else {
            std::vector<sptr<ISessionLifecycleListener>> newListenerList;
            newListenerList.emplace_back(listener);
            listenerMapByBundle_.emplace(bundleName, newListenerList);
        }
    }
    WLOGFI("Register SessionLifecycleListener By Bundle success.");
    return WMError::WM_OK;
}

WMError SessionListenerController::UnregisterSessionLifecycleListener(const sptr<ISessionLifecycleListener>& listener)
{
    if (!listener) {
        WLOGFE("listener is invalid.");
        return WMError::WM_ERROR_INVALID_PARAM;
    }
    std::lock_guard guard(lifecycleListenerLock_);
    const sptr<IRemoteObject> target = listener->AsObject();

    auto compareByAsObject = [target](const sptr<ISessionLifecycleListener>& item) {
        return (item != nullptr) && (item->AsObject() == target);
    };

    for (auto it = listenerMapById_.begin(); it != listenerMapById_.end();) {
        auto& listeners = it->second;
        listeners.erase(std::remove_if(listeners.begin(), listeners.end(), compareByAsObject), listeners.end());
        if (listeners.empty()) {
            it = listenerMapById_.erase(it);
        } else {
            ++it;
        }
    }

    for (auto it = listenerMapByBundle_.begin(); it != listenerMapByBundle_.end();) {
        auto& listeners = it->second;
        listeners.erase(std::remove_if(listeners.begin(), listeners.end(), compareByAsObject), listeners.end());
        if (listeners.empty()) {
            it = listenerMapByBundle_.erase(it);
        } else {
            ++it;
        }
    }
    WLOGFI("Session Lifecycle Listener Unregister success.");
    return WMError::WM_OK;
}

void SessionListenerController::NotifySessionLifecycleEvent(
    ISessionLifecycleListener::SessionLifecycleEvent event, const SessionInfo& sessionInfo)
{
    std::string bundleName = sessionInfo.bundleName_;
    int32_t persistentId = sessionInfo.persistentId_;
    if (persistentId == -1) {
        WLOGFE("invalid persistentId!");
        return;
    }
    ISessionLifecycleListener::LifecycleEventPayload paylod;
    ConstructPayload(payload, sessionInfo);
    NotifyMissionEvent(event, persistentId);
    WLOGFI("start notify listeners, bundleName:%{public}s, Id:%{public}d, state:%{public}d",
        bundleName.c_str(), persistentId, event);

    std::lock_guard guard(lifecycleListenerLock_);

    auto itById = std::find_if(listenerMapById_.begin(), listenerMapById_.end(),
        [persistentId](const std::pair<int32_t, std::vector<sptr<ISessionLifecycleListener>>>& pair) {
            return pair.first == persistentId;
        });
    if (itById != listenerMapById_.end()) {
        const std::vector<sptr<ISessionLifecycleListener>>& listeners = itById->second;
        for (const auto& listener : listeners) {
            WLOGFI("notify listener by id");
            listener->OnLifecycleEvent(event, payload);
        }
    }

    auto itByBundle = std::find_if(listenerMapByBundle_.begin(), listenerMapByBundle_.end(),
        [bundleName](const std::pair<std::string, std::vector<sptr<ISessionLifecycleListener>>>& pair) {
            return pair.first == bundleName;
        });
    if (itByBundle != listenerMapByBundle_.end()) {
        const std::vector<sptr<ISessionLifecycleListener>>& listeners = itByBundle->second;
        for (const auto& listener : listeners) {
            WLOGFI("notify listener by bundle");
            listener->OnLifecycleEvent(event, payload);
        }
    }

    auto itByAllBundles = listenerMapByBundle_.find(LISTEN_ALL_BUNDLES);
    if (itByAllBundles != listenerMapByBundle_.end()) {
        const std::vector<sptr<ISessionLifecycleListener>>& listeners = itByAllBundles->second;
        for (const auto& listener : listeners) {
            WLOGFI("notify listener of all bundles");
            listener->OnLifecycleEvent(event, payload);
        }
    }
}

void SessionListenerController::NotifyMissionEvent(
    ISessionLifecycleListener::SessionLifecycleEvent event, int32_t persistentId)
{
    switch (event) {
        case ISessionLifecycleListener::SessionLifecycleEvent::CREATED:
            NotifySessionCreated(persistentId);
            break;
        case ISessionLifecycleListener::SessionLifecycleEvent::DESTROYED:
            NotifySessionDestroyed(persistentId);
            break;
        default:
            break;
    }
}
} // namespace Rosen
} // namespace OHOS
