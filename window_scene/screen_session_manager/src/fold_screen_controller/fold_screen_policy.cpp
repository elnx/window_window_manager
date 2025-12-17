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

#include "fold_screen_controller/fold_screen_policy.h"
#include "window_manager_hilog.h"
#include "screen_session_manager.h"

namespace OHOS::Rosen {
const uint32_t MODE_CHANGE_TIMEOUT_MS = 2000;
FoldScreenPolicy::FoldScreenPolicy() = default;
FoldScreenPolicy::~FoldScreenPolicy() = default;

bool FoldScreenPolicy::ChangeScreenDisplayMode(FoldDisplayMode displayMode, DisplayModeChangeReason reason)
    { return false; }

void FoldScreenPolicy::LockDisplayStatus(bool locked)
{
    lockDisplayStatus_ = locked;
}

DMError FoldScreenPolicy::ManageScreenDisplayModeChange(FoldDisplayMode displayMode,
    DisplayModeChangeReason reason = DisplayModeChangeReason::DEFAULT)
{
    if (reason == DisplayModeChangeReason::FORCE_LOCKED || reason == DisplayModeChangeReason::UNLOCKED_TO_PHYSICAL) {
        if (ChangeScreenDisplayMode(displayMode, reason)) {
            TLOGI(WmsLogTag::DMS,
                "Lock or Unlock to displayMode: %{public}d with reason: %{public}d success!", displayMode, reason);
            return DMError::DM_OK;
        } else {
            TLOGI(WmsLogTag::DMS,
                "Lock or Unlock to displayMode: %{public}d with reason: %{public}d failed!", displayMode, reason);
            return DMError::DM_ERROR_UNKNOWN;
        }
    }

    if (!GetPhysicalFoldLockFlag()) {
        TLOGI(WmsLogTag::DMS, "Change screen display mode: %{public}d with default reason", displayMode);
        ChangeScreenDisplayMode(displayMode);
        return DMError::DM_OK;
    } else {
        TLOGW(WmsLogTag::DMS,
            "Locked in display mode: %{public}d, currentDisplayMode_: %{public}d,"
            "can't change to display mode: %{public}d",
            GetTargetModeMatchStatus(GetForcedFoldStatus()), currentDisplayMode_, displayMode);
        return DMError::DM_ERROR_RATION_LOCKED;
    }
}

bool FoldScreenPolicy::IsFoldStatusSupported(const std::unordered_set<FoldStatus>& suppoeredFoldStatus,
    FoldStatus targetFoldStatus) const
{
    return supportedFoldStatus.find(targetFoldStatus) != supportedFoldStatus.end();
}

bool FoldScreenPolicy::GetPhysicalFoldLockFlag() const
{
    return physicalFoldLockFlag_.load(std::memory_order_relaxed);
}

void FoldScreenPolicy::SetPhysicalFoldLockFlag(bool physicalFoldLockFlag)
{
    TLOGI(WmsLogTag::DMS, "Set physicalFoldLockFlag_ as %{public}d", physicalFoldLockFlag);
    physicalFoldLockFlag_.store(physicalFoldLockFlag, std::memory_order_relaxed);
}



void FoldScreenPolicy::SendSensorResult(FoldStatus foldStatus) {}

ScreenId FoldScreenPolicy::GetCurrentScreenId()
{
    return screenId_;
}
sptr<FoldCreaseRegion> FoldScreenPolicy::GetCurrentFoldCreaseRegion()
{
    return currentFoldCreaseRegion_;
}

FoldCreaseRegion FoldScreenPolicy::GetLiveCreaseRegion()
{
    std::lock_guard<std::mutex> lock_mode(liveCreaseRegionMutex_);
    return liveCreaseRegion_;
}

void FoldScreenPolicy::SetOnBootAnimation(bool onBootAnimation)
{
    onBootAnimation_ = onBootAnimation;
}

void FoldScreenPolicy::UpdateForPhyScreenPropertyChange() {}

FoldDisplayMode FoldScreenPolicy::GetScreenDisplayMode()
{
    std::lock_guard<std::recursive_mutex> lock_mode(displayModeMutex_);
    return lastDisplayMode_;
}

bool FoldScreenPolicy::GetPhysicalFoldStatus() const
{
    return lastFoldStatus_;
}

FoldStatus FoldScreenPolicy::GetForcedFoldStatus() const
{
    return forcedFoldStatus_.load(std::memory_order_relaxed);
}

void FoldScreenPolicy::SetForcedFoldStatus(FoldStatus targetFoldStatus)
{
    TLOGI(WmsLogTag::DMS, "Set forceFoldStatus_ as %{public}d", targetFoldStatus);
    forceFoldStatus_.store(targetFoldStatus, std::memory_order_relaxed);
}

DMError FoldScreenPolicy::ForceSetFoldStatusAndLock(FoldStatus targetFoldStatus)
{
    if (!IsFoldStatusSupported(GetSupportedFoldStatus(), targetFoldStatus)) {
        TLOGE(WmsLogTag::DMS, "current device does not support this fold status: %{public}d", targetFoldStatus);
        return DMError::DM_ERROR_DEVICE_NOT_SUPPORT;
    }
    bool wasFoldStatusLocked = GetPhysicalFoldLockFlag();
    FoldStatus previousForcedFoldStatus = GetForcedFoldStatus();
    if (!wasFoldStatusLocked) {
        SetPhysicalFoldLockFlag(true);
    }
    SetForceFoldStatus(targetFoldStatus);
    FoldDisplayMode targetDisplayMode = GetTargetModeMatchStatus(targetFoldStatus);

    if (currentDisplayMode_ == targetDisplayMode) {
        TLOGI(WmsLogTag::DMS, "Already in target displayMode: %{public}d. No mode change needed, but status is updated",
            targetDisplayMode);
        if (previousForcedFoldStatus != targetDisplayMode) {
            ScreenSessionManager::GetInstance().NotifyFoldStatusChanged(targetFoldStatus);
        }
        return DMError::DM_OK;
    }
    TLOGI(WmsLogTag::DMS, "Current displaymode %{public}d is different from target: %{public}d, attempting mode change",
        currentDisplayMode_, targetDisplayMode);
    DMError ret = ManageScreenDisplayModeChange(targetDisplayMode, DisplayModeChangeReason::FORCE_LOCKED);
    if (ret == DMError::DM_OK) {
        TLOGI(WmsLogTag::DMS, "Force to set fold status: %{public}d success!", targetFoldStatus);
        ScreenSessionManager::GetInstance().NotifyFoldStatusChanged(targetFoldStatus);
    } else {
        TLOGW(WmsLogTag::DMS, "Force to set fold status: %{public}d failed, return previous status", targetFoldStatus);
        SetPhysicalFoldLockFlag(wasFoldStatusLocked);
        SetForcedFoldStatus(previousForcedFoldStatus);
    }
    return ret;
}

DMError FoldScreenPolicy::RestorePhysicalFoldStatus()
{
    if (!GetPhysicalFoldLockFlag()) {
        TLOGW(WmsLogTag::DMS, "physicalFoldLockFlag_ already been false");
        return DMError::DM_ERROR_ROTATION_UNLOCKED;
    }
    bool wasFoldStatusLocked = GetPhysicalFoldLockFlag();
    FoldStatus previousForcedFoldStatus = GetForcedFoldStatus();
    SetPhysicalFoldLockFlag(false);
    SetForcedFoldStatus(FoldStatus::UNKNOWN);
    FoldStatus lastFoldStatus = GetPhysicalFoldStatus();
    FoldDisplayMode targetDisplayMode = GetModeMatchStatus();

    if (currentDisplayMode_ == targetDisplayMode) {
        TLOGI(WmsLogTag::DMS, "Already in target displayMode: %{public}d. No mode change needed, but status is updated",
            targetDisplayMode);
        if (previousForcedFoldStatus != targetDisplayMode) {
            ScreenSessionManager::GetInstance().NotifyFoldStatusChanged(targetFoldStatus);
        }
        return DMError::DM_OK;
    }
    TLOGI(WmsLogTag::DMS, "Current displaymode %{public}d is different from target: %{public}d, attempting mode change",
        currentDisplayMode_, targetDisplayMode);
    DMError ret = ManageScreenDisplayModeChange(targetDisplayMode, DisplayModeChangeReason::UNLOCKED_TO_PHYSICAL);
    if (ret == DMError::DM_OK) {
        TLOGI(WmsLogTag::DMS, "Restore to set fold status: %{public}d success!", lastFoldStatus);
        ScreenSessionManager::GetInstance().NotifyFoldStatusChanged(lastFoldStatus);
    } else {
        TLOGW(WmsLogTag::DMS, "Restore to set fold status: %{public}d failed, return previous status", lastFoldStatus);
        SetPhysicalFoldLockFlag(wasFoldStatusLocked);
        SetForcedFoldStatus(previousForcedFoldStatus);
    }
    return ret;
}

void FoldScreenPolicy::SetFoldStatus(FoldStatus foldStatus)
{
    TLOGI(WmsLogTag::DMS, "FoldStatus: %{public}d", foldStatus);
    currentFoldStatus_ = foldStatus;
    lastFoldStatus_ = foldStatus;
}

std::chrono::steady_clock::time_point FoldScreenPolicy::GetStartTimePoint()
{
    return startTimePoint_;
}

bool FoldScreenPolicy::GetIsFirstFrameCommitReported()
{
    return isFirstFrameCommitReported_;
}

void FoldScreenPolicy::SetIsFirstFrameCommitReported(bool isFirstFrameCommitReported)
{
    isFirstFrameCommitReported_ = isFirstFrameCommitReported;
}

void FoldScreenPolicy::ClearState()
{
    currentDisplayMode_ = FoldDisplayMode::UNKNOWN;
    currentFoldStatus_ = FoldStatus::UNKNOWN;
}

void FoldScreenPolicy::ExitCoordination() {};

void FoldScreenPolicy::ChangeOnTentMode(FoldStatus currentState) {}

void FoldScreenPolicy::ChangeOffTentMode() {}

bool FoldScreenPolicy::GetModeChangeRunningStatus()
{
    TLOGE(WmsLogTag::DMS, "GetdisplayModeRunningStatus: %{public}d", GetdisplayModeRunningStatus());
    auto currentTime = std::chrono::steady_clock::now();
    auto intervalMs = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startTimePoint_).count();
    if (intervalMs > MODE_CHANGE_TIMEOUT_MS) {
        TLOGE(WmsLogTag::DMS, "mode change timeout.");
        return false;
    }
    return GetdisplayModeRunningStatus();
}

bool FoldScreenPolicy::GetdisplayModeRunningStatus()
{
    return displayModeChangeRunning_.load();
}

FoldDisplayMode FoldScreenPolicy::GetLastCacheDisplayMode()
{
    return lastCachedisplayMode_.load();
}

void FoldScreenPolicy::SetLastCacheDisplayMode(FoldDisplayMode mode)
{
    lastCachedisplayMode_ = mode;
}

int64_t FoldScreenPolicy::getFoldingElapsedMs()
{
    if (endTimePoint_ < startTimePoint_) {
        TLOGE(WmsLogTag::DMS, "invalid timepoint. endTimePoint less startTimePoint");
        return 0;
    }
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(endTimePoint_ - startTimePoint_).count();
    return static_cast<int64_t>(elapsed);
}

void FoldScreenPolicy::AddOrRemoveDisplayNodeToTree(ScreenId screenId, int32_t command) {};

Drawing::Rect FoldScreenPolicy::GetScreenSnapshotRect()
{
    Drawing::Rect snapshotRect = {0, 0, 0, 0};
    return snapshotRect;
}

void FoldScreenPolicy::SetMainScreenRegion(DMRect& mainScreenRegion) {}

void FoldScreenPolicy::SetIsClearingBootAnimation(bool isClearingBootAnimation) {}

void FoldScreenPolicy::GetAllCreaseRegion(std::vector<FoldCreaseRegionItem>& foldCreaseRegionItems) const {}

const std::unordered_set<FoldStatus>& FoldScreenPolicy::GetSupportedFoldStatus() const
{
    static const std::unordered_set<FoldStatus> supportedStatus = {
        FoldStatus::UNKNOWN
    };
    return supportedStatus;
}
} // namespace OHOS::Rosen