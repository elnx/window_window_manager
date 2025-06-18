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
#include "ui_effect_manager.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen {
WM_IMPLEMENT_SINGLE_INSTANCE(UIEffectManager);
void UIEffectManager::RegisterUIEffectSetParamCallback(NotifyUIEffectSetParamFunc func)
{
    onWindowFilerSetParam_ = func;
}

void UIEffectManager::RegisterUIEffectAnimateToCallback(NotifyUIEffectAnimateToFunc func)
{
    onUIEffectAnimateTo_ = func;
}

WMError UIEffectManager::CreateUIEffectController(const sptr<IUIEffectControllerClient>& controllerClient,
    sptr<IUIEffectController>& controller, int32_t& id)
{
    if (!onWindowFilerSetParam_ || !onUIEffectAnimateTo_) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "scb not register animation func!");
        return WMError::WM_ERROR_NULLPTR;
    }
    static std::atomic<int32_t> globalControllerId = 0;
    globalControllerId++;
    id = globalControllerId;
    sptr<UIEffectControllerClientDeath> controllerDeath = sptr<UIEffectControllerClientDeath>::MakeSptr(
        [id, this] () { EraseUIEffectController(id); }
    );
    if (!controllerClient->AsObject() || !controllerClient->AsObject()->AddDeathRecipient(controllerDeath)) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "Failed to add death recipient");
    }
    sptr<UIEffectController> newController =
        sptr<UIEffectController>::MakeSptr(id, onWindowFilerSetParam_, onUIEffectAnimateTo_);
    std::unique_lock<std::mutex> lock(UIEffectControllerMapMutex_);
    UIEffectControllerMap_[id] = {newController, controllerClient};
    controller = newController;
    TLOGI(WmsLogTag::WMS_ANIMATION, "create ui effect success, fid: %{public}d, map size %{public}zu", id,
        UIEffectControllerMap_.size());
    return WMError::WM_OK;
}

void UIEffectManager::EraseUIEffectController(int32_t id)
{
    std::unique_lock<std::mutex> lock(UIEffectControllerMapMutex_);
    UIEffectControllerMap_.erase(id);
}
}