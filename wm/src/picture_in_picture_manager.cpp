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

#include "picture_in_picture_manager.h"

#include <nlohmann/json.hpp>
#include "parameters.h"
#include "picture_in_picture_controller.h"
#include "window_adapter.h"
#include "window_manager_hilog.h"
#include "window_scene_session_impl.h"

namespace OHOS {
namespace Rosen {
namespace {
const std::string ACTION_CLOSE = "close";
const std::string ACTION_REQUEST_CLOSE = "request_close";
const std::string ACTION_PANEL_CLOSE = "panel_close";
const std::string ACTION_DUMPSTER_CLOSE = "dumpster_close";
const std::string ACTION_PRE_RESTORE = "pre_restore";
const std::string ACTION_RESTORE = "restore";
const std::string ACTION_DESTROY = "destroy";
const std::string ACTION_PREPARE_SOURCE = "prepare_source";
const std::string ACTION_LOCATE_SOURCE = "locate_source";
const std::string ACTION_BACKGROUND_AUTO_START = "background_auto_start";

const std::map<std::string, std::function<void(int32_t)>> PIP_ACTION_MAP {
    {ACTION_CLOSE, PictureInPictureManager::DoActionClose},
    {ACTION_REQUEST_CLOSE, PictureInPictureManager::DoActionCloseByRequest},
    {ACTION_PANEL_CLOSE, PictureInPictureManager::DoActionCloseByPanel},
    {ACTION_DUMPSTER_CLOSE, PictureInPictureManager::DoActionCloseByDumpster},
    {ACTION_PRE_RESTORE, PictureInPictureManager::DoPreRestore},
    {ACTION_RESTORE, PictureInPictureManager::DoRestore},
    {ACTION_PREPARE_SOURCE, PictureInPictureManager::DoPrepareSource},
    {ACTION_LOCATE_SOURCE, PictureInPictureManager::DoLocateSource},
    {ACTION_DESTROY, PictureInPictureManager::DoDestroy},
    {ACTION_BACKGROUND_AUTO_START, [](int32_t windowId) { PictureInPictureManager::AutoStartPipWindow(windowId); }},
};
}

wptr<PictureInPictureController> PictureInPictureManager::autoStartController_ = nullptr;
std::map<int32_t, wptr<PictureInPictureController>> PictureInPictureManager::autoStartControllerMap_ = {};
std::map<uint32_t, std::vector<wptr<PictureInPictureController>>> PictureInPictureManager::mainWindowToAutoStartControllersMap_ = {};
std::map<int32_t, sptr<PictureInPictureControllerBase>> PictureInPictureManager::windowToControllerMap_ = {};
std::mutex PictureInPictureManager::controllerMapMutex_;
std::shared_ptr<NativeReference> PictureInPictureManager::innerCallbackRef_ = nullptr;
std::vector<PiPGroupConfig> PictureInPictureManager::pipMultiConfig_ = {
    {1, {PiPTemplateType::VIDEO_PLAY, PiPTemplateType::VIDEO_CALL, PiPTemplateType::VIDEO_MEETING, PiPTemplateType::VIDEO_LIVE}, 1},
    {2, {PiPTemplateType::VIDEO_DRIVE}, 2}
};

PictureInPictureManager::PictureInPictureManager()
{
}

PictureInPictureManager::~PictureInPictureManager()
{
}

bool PictureInPictureManager::IsSupportPiP()
{
    bool isSupportPiPFlag = false;
    SingletonContainer::Get<WindowAdapter>().GetIsPipEnabled(isSupportPiPFlag);
    return isSupportPiPFlag;
}

bool PictureInPictureManager::ShouldAbortPipStart()
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    for (auto& [windowId, controller] : windowToControllerMap_) {
        if (controller != nullptr && controller->GetControllerState() == PiPWindowState::STATE_STARTING) {
            return true;
        }
    }
    return false;
}

void PictureInPictureManager::PutPipControllerInfo(int32_t windowId, sptr<PictureInPictureControllerBase> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId %{public}u", windowId);
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    windowToControllerMap_.insert(std::make_pair(windowId, pipController));
}

void PictureInPictureManager::RemovePipControllerInfo(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId %{public}u", windowId);
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    windowToControllerMap_.erase(windowId);
}

sptr<PictureInPictureControllerBase> PictureInPictureManager::GetPipControllerInfo(int32_t windowId)
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    if (windowToControllerMap_.empty() || windowToControllerMap_.find(windowId) == windowToControllerMap_.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "error, windowId: %{public}d not registered!", windowId);
        return nullptr;
    }
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    return windowToControllerMap_[windowId];
}

bool PictureInPictureManager::HasActiveController()
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    return !windowToControllerMap_.empty();
}

bool PictureInPictureManager::IsActiveController(wptr<PictureInPictureControllerBase> pipController)
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    for (auto& [_, controller] : windowToControllerMap_) {
        if (controller.GetRefPtr() == pipController.GetRefPtr()) {
            return true;
        }
    }
    return false;
}

void PictureInPictureManager::SetActiveController(sptr<PictureInPictureControllerBase> pipController)
{
}

void PictureInPictureManager::RemoveActiveController(wptr<PictureInPictureControllerBase> pipController)
{
}

void PictureInPictureManager::AttachAutoStartController(int32_t handleId,
    wptr<PictureInPictureController> pipController)
{
    TLOGD(WmsLogTag::WMS_PIP, "handleId: %{public}u", handleId);
    if (pipController == nullptr) {
        return;
    }
    autoStartController_ = pipController;
    autoStartControllerMap_[handleId] = pipController;
    auto controller = pipController.promote();
    if (controller != nullptr) {
        mainWindowToAutoStartControllersMap_[controller->GetMainWindowId()].push_back(pipController);
    }
}

void PictureInPictureManager::DetachAutoStartController(int32_t handleId,
    wptr<PictureInPictureController> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "handleId: %{public}u", handleId);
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
    auto controller = pipController.promote();
    if (controller != nullptr) {
        uint32_t mainWindowId = controller->GetMainWindowId();
        auto it = mainWindowToAutoStartControllersMap_.find(mainWindowId);
        if (it != mainWindowToAutoStartControllersMap_.end()) {
            auto& controllers = it->second;
            controllers.erase(std::remove(controllers.begin(), controllers.end(), pipController), controllers.end());
            if (controllers.empty()) {
                mainWindowToAutoStartControllersMap_.erase(it);
            }
        }
    }
}

bool PictureInPictureManager::IsAttachedToSameWindow(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}u", windowId);
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    for (auto& [_, controller] : windowToControllerMap_) {
        if (controller != nullptr && controller->GetMainWindowId() == windowId) {
            return true;
        }
    }
    return false;
}

sptr<Window> PictureInPictureManager::GetGetCurrentWindowByMainWindowId(uint32_t windowId)
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    for (auto& [_, controller] : windowToControllerMap_) {
        if (controller != nullptr && controller->GetMainWindowId() == windowId) {
            return controller->GetPipWindow();
        }
    }
    return nullptr;
}

sptr<Window> PictureInPictureManager::GetCurrentWindow()
{
    std::lock_guard<std::mutex> lock(controllerMapMutex_);
    if (!windowToControllerMap_.empty()) {
        return windowToControllerMap_.begin()->second->GetPipWindow();
    }
    return nullptr;
}

void PictureInPictureManager::DoPreRestore(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->PreRestorePictureInPicture();
    }
}

void PictureInPictureManager::DoRestore(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->RestorePictureInPictureWindow();
    }
}

void PictureInPictureManager::DoPrepareSource(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->PrepareSource();
    }
}

void PictureInPictureManager::DoLocateSource(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->LocateSource();
    }
}

void PictureInPictureManager::DoClose(int32_t windowId, bool destroyWindow, bool byPriority)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d, destroyWindow:%{public}d, byPriority:%{public}d",
        windowId, destroyWindow, byPriority);
    if (auto controller = GetPipControllerInfo(windowId)) {
        StopPipType currentStopType = StopPipType::NULL_STOP;
        if (!byPriority) {
            currentStopType = StopPipType::USER_STOP;
        } else {
            currentStopType = StopPipType::OTHER_PACKAGE_STOP;
        }
        controller->SetStateChangeReason(PiPStateChangeReason::OTHER);
        controller->StopPictureInPicture(destroyWindow, currentStopType, !byPriority);
    }
}

void PictureInPictureManager::DoCloseWithReason(int32_t windowId, bool destroyWindow, bool byPriority,
    PiPStateChangeReason reason)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d, destroyWindow:%{public}d, byPriority:%{public}d",
        windowId, destroyWindow, byPriority);
    if (auto controller = GetPipControllerInfo(windowId)) {
        StopPipType currentStopType = StopPipType::NULL_STOP;
        if (!byPriority) {
            currentStopType = StopPipType::USER_STOP;
        } else {
            currentStopType = StopPipType::OTHER_PACKAGE_STOP;
        }
        controller->SetStateChangeReason(reason);
        controller->StopPictureInPicture(destroyWindow, currentStopType, !byPriority);
    }
}

void PictureInPictureManager::DoActionClose(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    DoClose(windowId, true, false);
}

void PictureInPictureManager::DoActionCloseByRequest(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    DoCloseWithReason(windowId, true, false, PiPStateChangeReason::REQUEST_DELETE);
}

void PictureInPictureManager::DoActionCloseByPanel(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    DoCloseWithReason(windowId, true, false, PiPStateChangeReason::PANEL_ACTION_DELETE);
}

void PictureInPictureManager::DoActionCloseByDumpster(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    DoCloseWithReason(windowId, true, false, PiPStateChangeReason::DRAG_DELETE);
}

void PictureInPictureManager::DoDestroy(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->DestroyPictureInPictureWindow();
    }
}

void PictureInPictureManager::DoActionEvent(int32_t windowId, const std::string& actionName, int32_t status)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d, actionName: %{public}s", windowId, actionName.c_str());
    auto func = PIP_ACTION_MAP.find(actionName);
    if (func == PIP_ACTION_MAP.end()) {
        TLOGI(WmsLogTag::WMS_PIP, "through pass");
        if (auto controller = GetPipControllerInfo(windowId)) {
            controller->DoActionEvent(actionName, status);
        }
        return;
    }
    func->second(windowId);
}

void PictureInPictureManager::DoControlEvent(int32_t windowId, PiPControlType controlType, PiPControlStatus status)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d, controlType:%{public}u, status:%{public}d",
        windowId, controlType, status);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->DoControlEvent(controlType, status);
    }
}

void PictureInPictureManager::AutoStartPipWindow(int32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "mainWindowId: %{public}d", windowId);
    auto it = mainWindowToAutoStartControllersMap_.find(static_cast<uint32_t>(windowId));
    if (it == mainWindowToAutoStartControllersMap_.end() || it->second.empty()) {
        TLOGE(WmsLogTag::WMS_PIP, "no autoStartController registered for mainWindow: %{public}d", windowId);
        return;
    }
    auto controllers = it->second;
    for (auto& wptrPipController : controllers) {
        auto pipController = wptrPipController.promote();
        if (pipController == nullptr) {
            continue;
        }
        pipController->SetStateChangeReason(PiPStateChangeReason::AUTO_START);
        if (pipController->GetPiPNavigationId().empty() || pipController->IsTypeNodeEnabled()) {
            TLOGI(WmsLogTag::WMS_PIP, "No use navigation for auto start");
            pipController->StartPictureInPicture(StartPipType::AUTO_START);
            continue;
        }
        sptr<WindowSessionImpl> mainWindow = WindowSceneSessionImpl::GetMainWindowWithId(
            pipController->GetMainWindowId());
        if (mainWindow) {
            auto navController = NavigationController::GetNavigationController(mainWindow->GetUIContent(),
                pipController->GetPiPNavigationId());
            if (!navController) {
                TLOGE(WmsLogTag::WMS_PIP, "navController is nullptr");
                continue;
            }
            if (navController->IsNavDestinationInTopStack()) {
                int handleId = navController->GetTopHandle();
                if (autoStartControllerMap_.empty() ||
                    autoStartControllerMap_.find(handleId) == autoStartControllerMap_.end()) {
                    TLOGE(WmsLogTag::WMS_PIP, "GetNavController info error, %{public}d not registered", handleId);
                    continue;
                }
                auto wptrHandlePipController = autoStartControllerMap_[handleId];
                auto handlePipController = wptrHandlePipController.promote();
                if (handlePipController) {
                    handlePipController->StartPictureInPicture(StartPipType::AUTO_START);
                }
            } else {
                TLOGE(WmsLogTag::WMS_PIP, "Top is not navDestination");
            }
        }
    }
}

void PictureInPictureManager::PipSizeChange(int32_t windowId, double width, double height, double scale)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->PipSizeChange(width, height, scale);
    }
}

void PictureInPictureManager::DoActiveStatusChangeEvent(int32_t windowId, bool status)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d, status: %{public}d", windowId, status);
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->ActiveStatusChange(status);
    }
}

bool PictureInPictureManager::GetPipEnabled()
{
    bool isPipEnabled = false;
    SingletonContainer::Get<WindowAdapter>().GetIsPipEnabled(isPipEnabled);
    return isPipEnabled;
}

void PictureInPictureManager::SetMultiPipConfig(const std::string& config)
{
    TLOGI(WmsLogTag::WMS_PIP, "config: %{public}s", config.c_str());
    if (config.empty()) {
        return;
    }
    nlohmann::json root = nlohmann::json::parse(config, nullptr, false);
    if (root.is_discarded()) {
        TLOGE(WmsLogTag::WMS_PIP, "json parse failed");
        return;
    }
    if (root.contains("groups") && root["groups"].is_array()) {
        std::vector<PiPGroupConfig> newConfigs;
        for (auto& group : root["groups"]) {
            PiPGroupConfig groupConfig;
            groupConfig.groupId = group.value("groupId", 0u);
            groupConfig.maxCount = group.value("maxCount", 1u);
            if (group.contains("types") && group["types"].is_array()) {
                for (auto& type : group["types"]) {
                    groupConfig.types.push_back(static_cast<PiPTemplateType>(type.get<uint32_t>()));
                }
            }
            newConfigs.push_back(groupConfig);
        }
        if (!newConfigs.empty()) {
            pipMultiConfig_ = newConfigs;
        }
    }
}

const std::vector<PiPGroupConfig>& PictureInPictureManager::GetMultiPipConfig()
{
    return pipMultiConfig_;
}

}
}
