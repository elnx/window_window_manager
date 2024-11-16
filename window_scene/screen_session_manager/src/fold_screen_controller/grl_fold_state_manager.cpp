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

#include "screen_session_manager/include/screen_session_manager.h"
#include "fold_screen_controller/grl_fold_state_manager.h"
#include "fold_screen_controller/grl_fold_sensor_manager.h"
#include "fold_screen_controller/fold_screen_policy.h"
#include "window_manager_hilog.h"

namespace OHOS {

namespace Rosen {

WM_IMPLEMENT_SINGLE_INSTANCE(GrlFoldStateManager)

void GrlFoldStateManager::DoAngleChangeFolded(GrlFoldStatusChangeEvents event)
{
    TLOGI(WmsLogTag::DMS, "GrlFoldStateManager::DoAngleChangeFolded()");
}

GrlFoldStateManager::GrlFoldStateManager()
{
    AddStateManagerMap(GrlFoldStatus::HALF_FOLDED,
        GrlFoldStatusChangeEvents::ANGLE_CHANGE_EXPANDED,
        GrlFoldStatus::EXPANDED,
        &GrlFoldStateManager::DoAngleChangeFolded);
}

GrlFoldStateManager::~GrlFoldStateManager() = default;

void GrlFoldStateManager::AddStateManagerMap(GrlFoldStatus curState,
    GrlFoldStatusChangeEvents event,
    GrlFoldStatus nextState,
    std::function<void (GrlFoldStatusChangeEvents)> action)
{
    stateManagerMap_[{curState, event}] = {nextState, action};
}

void GrlFoldStateManager::TransferState(GrlFoldStatus nextState)
{
    TLOGI(WmsLogTag::DMS, "TransferState from %{public}d to %{public}d", curState_.load(), nextState);
    curState_ .store(nextState);
}

FoldStatus GrlFoldStateManager::MatchGrlFoldStatusToFoldStatus(GrlFoldStatus GrlFoldStatus)
{
    switch (GrlFoldStatus) {
        case GrlFoldStatus::EXPANDED:
            return FoldStatus::EXPAND;
        case GrlFoldStatus::HALF_FOLDED:
            return FoldStatus::HALF_FOLD;
        case GrlFoldStatus::FOLDED:
            return FoldStatus::FOLDED;
        default:
            return FoldStatus::UNKNOWN;
    }
}

void GrlFoldStateManager::HandleDisPlayModeChange(FoldDisplayMode displayMode)
{
    ScreenSessionManager::GetInstance().NotifyDisplayModeChanged(displayMode);
}

void GrlFoldStateManager::HandleGrlFoldStatusChange(GrlFoldStatusChangeEvents event)
{
    GrlFoldStatus curState = curState_.load();
    GrlFoldStatus nextState = GrlFoldStatus::UNKNOWN;
    bool isTransfer = false;
    std::function<void (GrlFoldStatusChangeEvents)> action;

    auto item = stateManagerMap_.find({curState, event});
    if (item != stateManagerMap_.end()) {
        nextState = item->second.nextState;
        action = item->second.action;
        isTransfer = true;
    }

    if (isTransfer && action) {
        action(event);
        TransferState(nextState);
        // notify
        auto screenSession = ScreenSessionManager::GetInstance().GetDefaultScreenSession();
        if (screenSession == nullptr) {
            TLOGE(WmsLogTag::DMS, "screen session is null!");
            return;
        }
        ScreenId screenId = screenSession->GetScreenId();
        ScreenSessionManager::GetInstance().OnGrlFoldStatusChange(screenId, curState_.load());
        ScreenSessionManager::GetInstance().NotifyFoldStatusChanged(
            MatchGrlFoldStatusToFoldStatus(curState_.load()));
    }
}

GrlFoldStatus GrlFoldStateManager::GetCurrentStatus()
{
    return curState_.load();
}

void GrlFoldStateManager::SetCurrentStatus(GrlFoldStatus curState)
{
    curState_.store(curState);
}
} // Rosen
} // OHOS