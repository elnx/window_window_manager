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

const std::map<std::string, std::function<void(uint32_t windowId)>> PIP_ACTION_MAP {
    {ACTION_CLOSE, PictureInPictureManager::DoActionClose},
    {ACTION_REQUEST_CLOSE, PictureInPictureManager::DoActionCloseByRequest},
    {ACTION_PANEL_CLOSE, PictureInPictureManager::DoActionCloseByPanel},
    {ACTION_DUMPSTER_CLOSE, PictureInPictureManager::DoActionCloseByDumpster},
    {ACTION_PRE_RESTORE, PictureInPictureManager::DoPreRestore},
    {ACTION_RESTORE, PictureInPictureManager::DoRestore},
    {ACTION_PREPARE_SOURCE, PictureInPictureManager::DoPrepareSource},
    {ACTION_LOCATE_SOURCE, PictureInPictureManager::DoLocateSource},
    {ACTION_DESTROY, PictureInPictureManager::DoDestroy},
    {ACTION_BACKGROUND_AUTO_START, PictureInPictureManager::AutoStartPipWindow},
};
}

sptr<PictureInPictureControllerBase> PictureInPictureManager::activeController_ = nullptr;
wptr<PictureInPictureController> PictureInPictureManager::autoStartController_ = nullptr;
std::list<wptr<PictureInPictureControllerBase>> PictureInPictureManager::activeControllerList_ = {};
std::map<int32_t, wptr<PictureInPictureController>> PictureInPictureManager::autoStartControllerMap_ = {};
std::map<uint32_t, sptr<PictureInPictureControllerBase>> PictureInPictureManager::windowToControllerMap_ = {};
std::map<uint32_t, std::vector<wptr<PictureInPictureController>>>
    PictureInPictureManager::mainWindowToAutoStartControllerMap_ = {};
std::map<std::string, uint32_t> PictureInPictureManager::windowNameToControllerIdMap_ = {};
std::shared_ptr<NativeReference> PictureInPictureManager::innerCallbackRef_ = nullptr;
std::map<std::string, uint32_t> PictureInPictureManager::pipWindowCountMap_ = {};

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

bool PictureInPictureManager::isTypeSupported(uint32_t type)
{
    auto templateConfig = pipConfig_.FindTemplateConfig(type);
    return templateConfig != nullptr;
}

bool PictureInPictureManager::isExceedLimitCount(uint32_t type)
{
    auto templateConfig = pipConfig_.FindTemplateConfig(type);
    if (templateConfig == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "can not find template config of %{public}d", type);
        return true;
    }
    uint32_t activeCount = GetSameGroupCreateCount(type);
    TLOGI(WmsLogTag::WMS_PIP, "template %{public}d can create count %{public}u, already create %{public}u", type,
        templateConfig->count_, activeCount);
    return activeCount >= templateConfig->count_;
}

uint32_t PictureInPictureManager::GetSameGroupCreateCount(uint32_t type)
{
    uint32_t count = 0;
    for (auto &weakController : activeControllerList_) {
        auto controller = weakController.promote();
        if (controller == nullptr) {
            continue;
        }
        if (pipConfig_.isSameGroup(controller->GetTemplateType(), type)) {
            count++;
        }
    }
    return count;
}

void PictureInPictureManager::PutPipControllerInfo(uint32_t windowId,
    sptr<PictureInPictureControllerBase> pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId %{public}u", windowId);
    windowToControllerMap_.insert(std::make_pair(windowId, pipController));
}

void PictureInPictureManager::RemovePipControllerInfo(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "windowId %{public}u", windowId);
    windowToControllerMap_.erase(windowId);
}

sptr<PictureInPictureControllerBase> PictureInPictureManager::GetPipControllerInfo(uint32_t windowId)
{
    if (windowToControllerMap_.empty() || windowToControllerMap_.find(windowId) == windowToControllerMap_.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "error, windowId: %{public}d not registered!", windowId);
        return nullptr;
    }
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}d", windowId);
    return windowToControllerMap_[windowId];
}

bool PictureInPictureManager::HasActiveController()
{
    return !activeControllerList_.empty();
}

bool PictureInPictureManager::IsActiveController(wptr<PictureInPictureControllerBase> pipController)
{
    std::lock_guard<std::mutex> lock(controllerMutex_);
    return IsActiveControllerInner(pipController);
}

bool PictureInPictureManager::IsActiveControllerInner(wptr<PictureInPictureControllerBase> pipController)
{
    if (!HasActiveController()) {
        return false;
    }
    for (auto &controller : activeControllerList_) {
        if (pipController.GetRefPtr() == controller.GetRefPtr()) {
            return true;
        }
    }
    return false;
}

void PictureInPictureManager::AddActiveController(sptr<PictureInPictureControllerBase> pipController)
{
    std::lock_guard<std::mutex> lock(controllerMutex_);
    TLOGI(WmsLogTag::WMS_PIP, "add active controller");
    if (IsActiveControllerInner(pipController)) {
        TLOGI(WmsLogTag::WMS_PIP, "already is active controller");
        return;
    }
    activeControllerList_.push_back(pipController);
    auto templateConfig = pipConfig_.FindTemplateConfig(pipController->GetTemplateType());
    if (templateConfig == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "can not find template config when add active controller");
        return;
    }
    templateConfig->createCount_++;
}

void PictureInPictureManager::RemoveActiveController(wptr<PictureInPictureControllerBase> pipController)
{
    std::lock_guard<std::mutex> lock(controllerMutex_);
    TLOGI(WmsLogTag::WMS_PIP, "RemoveActiveController");
    if (!HasActiveController()) {
        TLOGI(WmsLogTag::WMS_PIP, "do not have active controller");
        return;
    }
    activeControllerList_.remove_if([pipController](auto controller) {
        return pipController.GetRefPtr() == controller.GetRefPtr();
    });
}

sptr<PictureInPictureControllerBase> PictureInPictureManager::GetActiveController(uint32_t windowId)
{
    std::lock_guard<std::mutex> lock(controllerMutex_);
    for (auto &controller : activeControllerList_) {
        auto activeController = controller.promote();
        if (activeController == nullptr) {
            continue;
        }
        auto pipWindow = activeController->GetPipWindow();
        if (pipWindow == nullptr) {
            continue;
        }
        if (pipWindow->GetWindowId() == windowId) {
            return activeController;
        }
    }
    return nullptr;
}

bool PictureInPictureManager::IsAutoStartControllerEmplty()
{
    TLOGI(WmsLogTag::WMS_PIP, "current auto start controller map size %{public}u",
        mainWindowToAutoStartControllerMap_.size());
    return mainWindowToAutoStartControllerMap_.empty();
}

void PictureInPictureManager::AttachAutoStartController(int32_t handleId,
    wptr<PictureInPictureController> pipController, uint32_t mainWindowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "handleId: %{public}d, mainWindowId: %{public}u", handleId, mainWindowId);
    if (pipController == nullptr) {
        return;
    }
    autoStartControllerMap_[handleId] = pipController;
    if (mainWindowToAutoStartControllerMap_.count(mainWindowId) == 0) {
        TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}u is not in map, create new key", mainWindowId);
        mainWindowToAutoStartControllerMap_[mainWindowId] = {};
    }
    mainWindowToAutoStartControllerMap_[mainWindowId].push_back(pipController);
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}u add new auto start controller %{public}p, current size %{public}u",
        mainWindowId, pipController.GetRefPtr(), mainWindowToAutoStartControllerMap_[mainWindowId].size());
}

void PictureInPictureManager::DetachAutoStartController(int32_t handleId,
    wptr<PictureInPictureController> pipController, uint32_t mainWindowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "handleId: %{public}d, windowId: %{public}u", handleId, mainWindowId);
    auto iter = mainWindowToAutoStartControllerMap_.find(mainWindowId);
    if (iter == mainWindowToAutoStartControllerMap_.end() || pipController == nullptr) {
        TLOGW(WmsLogTag::WMS_PIP, "this mainWindow do not have auto start controller or pip controller is null");
        return;
    }
    auto &autoStartControllerVecotr = iter->second;
    for (auto it = autoStartControllerVecotr.begin(); it != autoStartControllerVecotr.end();) {
        if (pipController.GetRefPtr() == it->GetRefPtr()) {
            TLOGI(WmsLogTag::WMS_PIP, "find controller and remove from vector, %{public}p", pipController.GetRefPtr());
            autoStartControllerMap_.erase(handleId);
            it = autoStartControllerVecotr.erase(it);  // erase 返回下一个有效迭代器
        } else {
            ++it;  // 否则继续遍历
        }
    }
    TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}u remove auto start controller%{public}p, current size %{public}u",
        mainWindowId, pipController.GetRefPtr(), autoStartControllerVecotr.size());
    if (autoStartControllerVecotr.empty()) {
        TLOGI(WmsLogTag::WMS_PIP, "windowId: %{public}u has no auto start controller, clear it", mainWindowId);
        mainWindowToAutoStartControllerMap_.erase(mainWindowId);
    }
}

bool PictureInPictureManager::IsAttachedToSameWindow(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "IsAttachedToSameWindow main windowId: %{public}u", windowId);
    if (!HasActiveController()) {
        return false;
    }
    for (auto &controller : activeControllerList_) {
        auto activeController = controller.promote();
        if (activeController == nullptr) {
            continue;
        }
        if (activeController->GetMainWindowId() == windowId) {
            return true;
        }
    }
    return false;
}

sptr<Window> PictureInPictureManager::GetFirstWindow(uint32_t type)
{
    if (!HasActiveController()) {
        return nullptr;
    }
    for (auto &weakController : activeControllerList_) {
        auto controller = weakController.promote();
        if (controller == nullptr) {
            continue;
        }
        if (pipConfig_.isSameGroup(controller->GetTemplateType(), type)) {
            return controller->GetPipWindow();
        }
    }
    return nullptr;
}

void PictureInPictureManager::DoPreRestore(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->PreRestorePictureInPicture();
    }
}

void PictureInPictureManager::DoRestore(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->RestorePictureInPictureWindow();
    }
}

void PictureInPictureManager::DoPrepareSource(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->PrepareSource();
    }
}

void PictureInPictureManager::DoLocateSource(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->LocateSource();
    }
}

void PictureInPictureManager::DoClose(bool destroyWindow, bool byPriority, uint32_t windowId, bool closeAll)
{
    TLOGI(WmsLogTag::WMS_PIP, "destroyWindow:%{public}d, byPriority:%{public}d, windowId %{public}u",
        destroyWindow, byPriority, windowId);
    if (closeAll) { // close所有窗口
        for (const auto& [windowId, controller] : windowToControllerMap_) {
            DoCloseInner(controller, destroyWindow, byPriority, PiPStateChangeReason::OTHER);
        }
        return;
    }
    if (auto controller = GetPipControllerInfo(windowId)) {
        DoCloseInner(controller, destroyWindow, byPriority, PiPStateChangeReason::OTHER);
    }
}

void PictureInPictureManager::DoCloseWithReason(bool destroyWindow, bool byPriority, uint32_t windowId,
    PiPStateChangeReason reason)
{
    TLOGI(WmsLogTag::WMS_PIP, "do close %{public}d, destroyWindow:%{public}d, byPriority:%{public}d",
        windowId, destroyWindow, byPriority);
    if (auto controller = GetActiveController(windowId)) {
        DoCloseInner(controller, destroyWindow, byPriority, reason);
    }
}

void PictureInPictureManager::DoCloseInner(const sptr<PictureInPictureControllerBase> &controller, bool destroyWindow,
    bool byPriority, PiPStateChangeReason reason)
{
    if (controller == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "destroyWindow:%{public}d, byPriority:%{public}d, controller is null",
            destroyWindow, byPriority);
        return;
    }

    StopPipType currentStopType = StopPipType::NULL_STOP;
    if (!byPriority) {
        currentStopType = StopPipType::USER_STOP;
    } else {
        currentStopType = StopPipType::OTHER_PACKAGE_STOP;
    }
    controller->SetStateChangeReason(reason);
    controller->StopPictureInPicture(destroyWindow, currentStopType, !byPriority);
}

void PictureInPictureManager::DoActionClose(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    DoClose(true, false, windowId);
}

void PictureInPictureManager::DoActionCloseByRequest(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    DoCloseWithReason(true, false, windowId, PiPStateChangeReason::REQUEST_DELETE);
}
 
void PictureInPictureManager::DoActionCloseByPanel(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    DoCloseWithReason(true, false, windowId, PiPStateChangeReason::PANEL_ACTION_DELETE);
}
 
void PictureInPictureManager::DoActionCloseByDumpster(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    DoCloseWithReason(true, false, windowId, PiPStateChangeReason::DRAG_DELETE);
}

void PictureInPictureManager::DoDestroy(uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetPipControllerInfo(windowId)) {
        controller->DestroyPictureInPictureWindow();
    }
}

void PictureInPictureManager::DoActionEvent(const std::string& actionName, int32_t status, uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in, windowId %{public}u", windowId);
    auto func = PIP_ACTION_MAP.find(actionName);
    if (func == PIP_ACTION_MAP.end()) {
        TLOGI(WmsLogTag::WMS_PIP, "through pass");
        if (auto controller = GetActiveController(windowId)) {
            controller->DoActionEvent(actionName, status);
        }
        return;
    }
    func->second(windowId);
}

void PictureInPictureManager::DoControlEvent(PiPControlType controlType, PiPControlStatus status,
    uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "controlType:%{public}u, enabled:%{public}d", controlType, status);
    if (auto controller = GetActiveController(windowId)) {
        controller->DoControlEvent(controlType, status);
    }
}

void PictureInPictureManager::AutoStartPipWindow(uint32_t mainWindowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (mainWindowToAutoStartControllerMap_[mainWindowId].empty()) {
        TLOGE(WmsLogTag::WMS_PIP, "mainWindowToAutoStartControllerMap_ is null");
        return;
    }
    auto autoStartcontrollerVector = mainWindowToAutoStartControllerMap_[mainWindowId];
    for (auto autoStartControllerWeak : autoStartcontrollerVector) {
        auto autoStartController = autoStartControllerWeak.promote();
        if (autoStartController == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "autoStartController is null");
            continue;
        }
        AutoStartSinglePipWindow(autoStartController);
    }
}

void PictureInPictureManager::AutoStartSinglePipWindow(const sptr<PictureInPictureController> &autoStartController)
{
    autoStartController->SetStateChangeReason(PiPStateChangeReason::AUTO_START);
    if (autoStartController->GetPiPNavigationId().empty() || autoStartController->IsTypeNodeEnabled()) {
        TLOGI(WmsLogTag::WMS_PIP, "No use navigation for auto start");
        autoStartController->StartPictureInPicture(StartPipType::AUTO_START);
        return;
    }
    sptr<WindowSessionImpl> mainWindow = WindowSceneSessionImpl::GetMainWindowWithId(
        autoStartController->GetMainWindowId());
    if (mainWindow == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "mainWindow is null");
        return;
    }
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
        pipController->StartPictureInPicture(StartPipType::AUTO_START);
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "Top is not navDestination");
    }
}

void PictureInPictureManager::PipSizeChange(double width, double height, double scale, uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetActiveController(windowId)) {
        controller->PipSizeChange(width, height, scale);
    }
}

void PictureInPictureManager::DoActiveStatusChangeEvent(bool status, uint32_t windowId)
{
    TLOGI(WmsLogTag::WMS_PIP, "in");
    if (auto controller = GetActiveController(windowId)) {
        controller->ActiveStatusChange(status);
    }
}

bool PictureInPictureManager::GetPipEnabled()
{
    bool isPipEnabled = false;
    SingletonContainer::Get<WindowAdapter>().GetIsPipEnabled(isPipEnabled);
    return isPipEnabled;
}

void PictureInPictureManager::SetPipConfig(const PipConfig &pipConfig)
{
    TLOGI(WmsLogTag::WMS_PIP, "SetPipConfig in");
    pipConfig_ = pipConfig;
}

PipConfig PictureInPictureManager::GetPipConfig()
{
    return pipConfig_;
}

}
}
