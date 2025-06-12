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
#include "ui_effect_controller.h"

#include "session_permission.h"
#include "ui_effect_controller_common.h"
#include "window_manager_hilog.h"
namespace OHOS::Rosen {
void UIEffectControllerClientDeath::OnRemoteDied(const wptr<IRemoteObject>& remote)
{
    if (remote == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "remote is null");
        return;
    }
    sptr<IRemoteObject> object = remote.promote();
    if (!object) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "object is null");
        return;
    }
    TLOGE(WmsLogTag::WMS_ANIMATION, "object is null");
    if (eraseFunc_) {
        eraseFunc_();
    } else {
        TLOGE(WmsLogTag::WMS_ANIMATION, "failed due to eraseFunc nullptr");
    }
}

UIEffectController::UIEffectController(int32_t id,
    SetParamFunc paramCallback, AnimateToFunc animateCallback)
{
    id_ = id;
    setParamCallback_ = paramCallback;
    animateToCallback_ = animateCallback;
}

WMError UIEffectController::SetParam(const sptr<UIEffectParam>& param)
{
    if (!SessionPermission::IsSystemCalling() && !SessionPermission::IsStartByHdcd()) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "not system calling, permission denied!");
        return WMError::WM_ERROR_NOT_SYSTEM_APP;
    }
    if (setParamCallback_) {
        setParamCallback_(id_, param);
        return WMError::WM_OK;
    } else {
        TLOGE(WmsLogTag::WMS_ANIMATION, "setParamCallback not exist, fid: %{public}d", id_);
        return WMError::WM_ERROR_NULLPTR;
    }
}

WMError UIEffectController::AnimateTo(const sptr<UIEffectParam>& param,
    const sptr<WindowAnimationOption>& config, const sptr<WindowAnimationOption>& interruptOption)
{
    if (!SessionPermission::IsSystemCalling() && !SessionPermission::IsStartByHdcd()) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "not system calling, permission denied!");
        return WMError::WM_ERROR_NOT_SYSTEM_APP;
    }
    if (animateToCallback_) {
        animateToCallback_(id_, param, config, interruptOption);
        return WMError::WM_OK;
    } else {
        TLOGE(WmsLogTag::WMS_ANIMATION, "animateToCallback not exist, fid: %{public}d", id_);
        return WMError::WM_ERROR_NULLPTR;
    }
}
}