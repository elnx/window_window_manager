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

#include "pip_window_manager.h"

#include "parameters.h"
#include "pip_window_controller.h"
#include "window_manager_hilog.h"
#include "window_scene_session_impl.h"
#include "scene_board_judgement.h"

namespace OHOS {
namespace Rosen {
namespace {
const std::string ACTION_CLOSE = "close";
const std::string ACTION_PRE_RESTORE = "pre_restore";
const std::string ACTION_RESTORE = "restore";
const std::string ACTION_DESTROY = "destroy";
const std::string ACTION_PREPARE_SOURCE = "prepare_source";
const std::string ACTION_LOCATE_SOURCE = "locate_source";
const std::string ACTION_BACKGROUND_AUTO_START = "background_auto_start";

const std::map<std::string, std::function<void()>> PIP_ACTION_MAP {
    {ACTION_CLOSE, PiPWindowManager::DoActionClose},
    {ACTION_PRE_RESTORE, PiPWindowManager::DoPreRestore},
    {ACTION_RESTORE, PiPWindowManager::DoRestore},
    {ACTION_PREPARE_SOURCE, PiPWindowManager::DoPrepareSource},
    {ACTION_LOCATE_SOURCE, PiPWindowManager::DoLocateSource},
    {ACTION_DESTROY, PiPWindowManager::DoDestroy},
    {ACTION_BACKGROUND_AUTO_START, PiPWindowManager::AutoStartPipWindow},
};
}

sptr<PiPControllerBase> PiPWindowManager::activeController_ = nullptr;
wptr<PiPWindowController> PiPWindowManager::autoStartController_ = nullptr;
std::map<int32_t, wptr<PiPWindowController>> PiPWindowManager::autoStartControllerMap_ = {};
std::map<int32_t, sptr<PiPControllerBase>> PiPWindowManager::windowToControllerMap_ = {};
ani_ref PiPWindowManager::innerCallbackRef_ = nullptr;

PiPWindowManager::PiPWindowManager()
{
}

PiPWindowManager::~PiPWindowManager()
{
}

bool PiPWindowManager::IsSupportPiP()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]IsSupportPiP");
    return SceneBoardJudgement::IsSceneBoardEnabled();
}

bool PiPWindowManager::ShouldAbortPipStart()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]ShouldAbortPipStart");
    return activeController_ != nullptr && activeController_->GetControllerState() == PiPWindowState::STATE_STARTING;
}

void PiPWindowManager::PutPipControllerInfo(int32_t windowId, sptr<PiPControllerBase> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]PutPipControllerInfo windowId %{public}u", windowId);
    windowToControllerMap_.insert(std::make_pair(windowId, pipController));
}

void PiPWindowManager::RemovePipControllerInfo(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]RemovePipControllerInfo windowId %{public}u", windowId);
    windowToControllerMap_.erase(windowId);
}

sptr<PiPControllerBase> PiPWindowManager::GetPipControllerInfo(int32_t windowId)
{
    if (windowToControllerMap_.empty() || windowToControllerMap_.find(windowId) == windowToControllerMap_.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "error, windowId: %{public}d not registered!", windowId);
        return nullptr;
    }
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]GetPipControllerInfo windowId: %{public}d", windowId);
    return windowToControllerMap_[windowId];
}

bool PiPWindowManager::HasActiveController()
{
    return activeController_ != nullptr;
}

bool PiPWindowManager::IsActiveController(wptr<PiPControllerBase> pipController)
{
    if (!HasActiveController()) {
        return false;
    }
    bool res = pipController.GetRefPtr() == activeController_.GetRefPtr();
    TLOGD(WmsLogTag::WMS_PIP, "[ANI][wm]IsActiveController res: %{public}u", res);
    return res;
}

void PiPWindowManager::SetActiveController(sptr<PiPControllerBase> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]SetActiveController");
    activeController_ = pipController;
}

void PiPWindowManager::RemoveActiveController(wptr<PiPControllerBase> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]RemoveActiveController");
    if (HasActiveController() && pipController.GetRefPtr() == activeController_.GetRefPtr()) {
        activeController_ = nullptr;
    }
}

void PiPWindowManager::AttachAutoStartController(int32_t handleId,
    wptr<PiPWindowController> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]AttachAutoStartController handleId: %{public}u", handleId);
    if (pipController == nullptr) {
        return;
    }
    autoStartController_ = pipController;
    autoStartControllerMap_[handleId] = pipController;
}

void PiPWindowManager::DetachAutoStartController(int32_t handleId,
    wptr<PiPWindowController> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DetachAutoStartController handleId: %{public}u", handleId);
    if (autoStartController_ == nullptr) {
        TLOGW(WmsLogTag::WMS_PIP, "detach failed as none autoStartController exist");
        return;
    }
    if (pipController != nullptr && pipController.GetRefPtr() != autoStartController_.GetRefPtr()) {
        TLOGW(WmsLogTag::WMS_PIP, "not same pip controller");
        return;
    }
    autoStartController_ = nullptr;
    autoStartControllerMap_.erase(handleId);
}

bool PiPWindowManager::IsAttachedToSameWindow(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]IsAttachedToSameWindow windowId: %{public}u", windowId);
    if (!HasActiveController()) {
        return false;
    }
    return activeController_->GetMainWindowId() == windowId;
}

sptr<Window> PiPWindowManager::GetCurrentWindow()
{
    if (!HasActiveController()) {
        return nullptr;
    }
    return activeController_->GetPipWindow();
}

void PiPWindowManager::DoPreRestore()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoPreRestore");
    if (auto controller = GetActiveController()) {
        controller->PreRestorePictureInPicture();
    }
}

void PiPWindowManager::DoRestore()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoRestore");
    if (auto controller = GetActiveController()) {
        controller->RestorePictureInPictureWindow();
    }
}

void PiPWindowManager::DoPrepareSource()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoPrepareSource");
    if (auto controller = GetActiveController()) {
        controller->PrepareSource();
    }
}

void PiPWindowManager::DoLocateSource()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoLocateSource");
    if (auto controller = GetActiveController()) {
        controller->LocateSource();
    }
}

void PiPWindowManager::DoClose(bool destroyWindow, bool byPriority)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoClose destroyWindow:%{public}d, byPriority:%{public}d", destroyWindow, byPriority);
    if (auto controller = GetActiveController()) {
        AniStopPipType currentStopType = AniStopPipType::NULL_STOP;
        if (!byPriority) {
            currentStopType = AniStopPipType::USER_STOP;
        } else {
            currentStopType = AniStopPipType::OTHER_PACKAGE_STOP;
        }
        controller->StopPictureInPicture(destroyWindow, currentStopType, !byPriority);
    }
}

void PiPWindowManager::DoActionClose()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoActionClose");
    DoClose(true, false);
}

void PiPWindowManager::DoDestroy()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoDestroy");
    if (auto controller = GetActiveController()) {
        controller->DestroyPictureInPictureWindow();
    }
}

void PiPWindowManager::DoActionEvent(const std::string& actionName, int32_t status)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoActionEvent, actionName: %{public}s", actionName.c_str());
    auto func = PIP_ACTION_MAP.find(actionName);
    if (func == PIP_ACTION_MAP.end()) {
        TLOGI(WmsLogTag::WMS_PIP, "through pass");
        if (auto controller = GetActiveController()) {
            controller->DoActionEvent(actionName, status);
        }
        return;
    }
    func->second();
}

void PiPWindowManager::DoControlEvent(PiPControlType controlType, PiPControlStatus status)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]DoControlEvent controlType:%{public}u, status:%{public}d", controlType, status);
    if (auto controller = GetActiveController()) {
        controller->DoControlEvent(controlType, status);
    }
}

void PiPWindowManager::AutoStartPipWindow()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]AutoStartPipWindow");
    if (autoStartController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "autoStartController_ is null");
        return;
    }
    auto autoStartController = autoStartController_.promote();
    if (autoStartController == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "autoStartController is null");
        return;
    }
    if (autoStartController->GetPiPNavigationId().empty() || autoStartController->IsTypeNodeEnabled()) {
        TLOGI(WmsLogTag::WMS_PIP, "No use navigation for auto start");
        autoStartController->StartPictureInPicture(AniStartPipType::AUTO_START);
        return;
    }
    sptr<WindowSessionImpl> mainWindow = WindowSceneSessionImpl::GetMainWindowWithId(
        autoStartController->GetMainWindowId());
    if (mainWindow) {
        auto navController = NavigationController::GetNavigationController(mainWindow->GetUIContent(),
            autoStartController->GetPiPNavigationId());
        if (!navController) {
            TLOGE(WmsLogTag::WMS_PIP, "navController is nullptr");
            return;
        }
        if (navController->IsNavDestinationInTopStack()) {
            int handleId = navController->GetTopHandle();
            if (autoStartControllerMap_.empty() ||
                autoStartControllerMap_.find(handleId) == autoStartControllerMap_.end()) {
                TLOGE(WmsLogTag::WMS_PIP, "GetNavController info error, %{public}d not registered", handleId);
                return;
            }
            auto wptrPipController = autoStartControllerMap_[handleId];
            if (wptrPipController == nullptr) {
                TLOGE(WmsLogTag::WMS_PIP, "wptrPipController is nullptr");
                return;
            }
            auto pipController = wptrPipController.promote();
            if (!pipController) {
                TLOGE(WmsLogTag::WMS_PIP, "pipController is nullptr");
                return;
            }
            pipController->StartPictureInPicture(AniStartPipType::AUTO_START);
        } else {
            TLOGE(WmsLogTag::WMS_PIP, "Top is not navDestination");
        }
    }
}

void PiPWindowManager::PipSizeChange(double width, double height, double scale)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]PipSizeChange");
    if (auto controller = GetActiveController()) {
        controller->PipSizeChange(width, height, scale);
    }
}

bool PiPWindowManager::GetPipEnabled()
{
    return true;
}

}
}

