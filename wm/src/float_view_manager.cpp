/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
#include "float_view_manager.h"

#include "window.h"
#include "window_manager_hilog.h"
 
namespace OHOS {
namespace Rosen {
namespace {
const std::string ACTION_CLOSE = "close";

const std::map<std::string, std::function<void()>> FW_ACTION_MAP {
    {ACTION_CLOSE, FloatViewManager::DoActionClose},
};
}

sptr<FloatViewController> FloatViewManager::activeController_ = nullptr;

bool FloatViewManager::IsSupportFloatView()
{
    return true;
}

bool FloatViewManager::HasActiveController()
{
    return activeController_ != nullptr;
}

bool FloatViewManager::IsActiveController(const wptr<FloatViewController>& fwController)
{
    if (!HasActiveController()) {
        return false;
    }
    bool res = fwController.GetRefPtr() == activeController_.GetRefPtr();
    return res;
}

void FloatViewManager::SetActiveController(const sptr<FloatViewController>& fwController)
{
    activeController_ = fwController;
}

void FloatViewManager::RemoveActiveController(const wptr<FloatViewController>& fwController)
{
    if (HasActiveController() && fwController.GetRefPtr() == activeController_.GetRefPtr()) {
        activeController_ = nullptr;
    }
}

void FloatViewManager::DoActionEvent(const std::string& actionName)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "in, actionName %{public}s", actionName.c_str());
    auto func = FW_ACTION_MAP.find(actionName);
    if (func == FW_ACTION_MAP.end()) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "no func to process");
        return;
    }
    func->second();
}

void FloatViewManager::DoActionClose()
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "close in");
    if (auto controller = GetActiveController()) {
        controller->StopFloatView();
    }
}

void FloatViewManager::SyncFwWindowInfo(uint32_t windowId, const FloatViewWindowInfo& windowInfo)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "SyncFwWindowInfo in");
    if (auto controller = GetActiveController()) {
        controller->SyncWindowInfo(windowId, windowInfo);
    }
}

void FloatViewManager::SyncFwLimits(uint32_t windowId, const FloatViewLimits& limits)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "SyncFwLimits in");
    if (auto controller = GetActiveController()) {
        controller->SyncLimits(windowId, limits);
    }
}
} // namespace Rosen
} // namespace OHOS
