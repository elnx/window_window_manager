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

#include "multi_screen_mode_change_manaegr.h"

#include <transaction/rs_transaction.h>

#include "window_manager_hilog.h"

namespace OHOS::Rosen{
WM_IMPLEMENT_SINGLE_INSTANCE(MultiScreenModeChangeManager)
namespace {
const std::string SCREEN_EXTEND = "extend";
const std::string SCREEN_MIRROR = "mirror";
}

void MultiScreenModeChangeManager::InitMultiScreenModeMap()
{
    if(HandleMultiScreenModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen mode change map has init!");
        return ;
    }
    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_EXTEND}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerMainExternalExtendChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };
    
    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_MIRROR}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerMainExternalExtendChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };
    
    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_EXTEND, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerMainExternalExtendChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };

    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_MIRROR, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerMainExternalExtendChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };
}

DMError MultiScreenModeChangeManager::OnMultiScreenModeChangeRequest(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen, const std::string& operateType)
{
    DMError handleRet = DMError::DM_OK;
    if (innerScreen == nullptr || externalScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "parameters nullptr.");
        return DMError::DM_ERROR_NULLPTR;
    }
    ScreenCombination innerTargetCombination = ScreenCombination::SCREEN_MAIN;
    ScreenCombination externalTargetCombination = operateType == SSCREEN_EXTEND ?
        ScreenCombination::SCREEN_EXTEND : ScreenCombination::SCREEN_MIRROR;

    TLOGE(WmsLogTag::DMS, "main_extend innerScreen id=%{public}" PRIu64" combination=(%{public}d -> %{public}d)",
        innerScreen->GetRSScreenId(), innerScreen->GetScreenCombination(), innerTargetCombination);

    TLOGE(WmsLogTag::DMS, "main_extend externalScreen screenId=%{public}" PRIu64
        " combination=(%{public}d -> %{public}d)", externalScreen->GetRSScreenId(),
        externalScreen->GetScreenCombination(), externalTargetCombination);

    auto modeHandleCall = HandleMultiScreenModeChangeMap_.find({innerScreen->GetScreenCombination(),
        externalScreen->GetScreenCombination()});
    if (modeHandleCall != HandleMultiScreenModeChangeMap_.end()) {
        auto modeHandleFuncion = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, innerTargetCombination, externalScreen, externalTargetCombination);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find function handle!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

/* inner main and external extend change*/
void MultiScreenModeChangeManager::InitMultiScreenInnerMainExternalExtendModeModeChangeMap()
{
    if (HandleMultiScreenInnerMainExternalExtendModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen inner main external extend mode change map has init!");
        return;
    }
}
}