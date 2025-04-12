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

#include "multi_screen_mode_change_manager.h"

#include <transaction/rs_transaction.h>

#include "window_manager_hilog.h"

namespace OHOS::Rosen {
WM_IMPLEMENT_SINGLE_INSTANCE(MultiScreenModeChangeManager)
namespace {
const std::string SCREEN_EXTEND = "extend";
const std::string SCREEN_MIRROR = "mirror";
}

void MultiScreenModeChangeManager::InitMultiScreenModeChangeMap()
{
    if (HandleMultiScreenModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen mode change map has init!");
        return;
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
                return HandleInnerMainExternalMirrorChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };
    
    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_EXTEND, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerExtendExternalMainChange(innerScreen, innerTargetCombination,
                    externalScreen, externalTargetCombination);
            };

    HandleMultiScreenModeChangeMap_[{ ScreenCombination::SCREEN_MIRROR, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
            sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination) {
                return HandleInnerMirrorExternalMainChange(innerScreen, innerTargetCombination,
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
    ScreenCombination externalTargetCombination = operateType == SCREEN_EXTEND ?
        ScreenCombination::SCREEN_EXTEND : ScreenCombination::SCREEN_MIRROR;

    TLOGE(WmsLogTag::DMS, "main_extend innerScreen id=%{public}" PRIu64" combination=(%{public}d -> %{public}d)",
        innerScreen->GetRSScreenId(), innerScreen->GetScreenCombination(), innerTargetCombination);

    TLOGE(WmsLogTag::DMS, "main_extend externalScreen screenId=%{public}" PRIu64
        " combination=(%{public}d -> %{public}d)", externalScreen->GetRSScreenId(),
        externalScreen->GetScreenCombination(), externalTargetCombination);

    auto modeHandleCall = HandleMultiScreenModeChangeMap_.find({innerScreen->GetScreenCombination(),
        externalScreen->GetScreenCombination()});
    if (modeHandleCall != HandleMultiScreenModeChangeMap_.end()) {
        auto modeHandleFunction = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, innerTargetCombination, externalScreen, externalTargetCombination);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find function handler!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

/* inner main external extend change */
void MultiScreenModeChangeManager::InitMultiScreenInnerMainExternalExtendModeModeChangeMap()
{
    if (HandleMultiScreenInnerMainExternalExtendModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen inner main external extend mode change map has init!");
        return;
    }
    /* inner main external extend change to inner main external mirror */
    HandleMultiScreenInnerMainExternalExtendModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_MIRROR}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalExtendToInnerMainExternalMirrorChange(innerScreen, externalScreen);
        };
    /* inner main external extend change to inner extend external main */
    HandleMultiScreenInnerMainExternalExtendModeChangeMap_[{
        ScreenCombination::SCREEN_EXTEND, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalExtendToInnerExtendExternalMainChange(innerScreen, externalScreen);
        };
    /* inner main external extend change to inner mirror external main */
    HandleMultiScreenInnerMainExternalExtendModeChangeMap_[{
        ScreenCombination::SCREEN_MIRROR, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalExtendToInnerMirrorExternalMainChange(innerScreen, externalScreen);
        };
}

/* inner main external mirror change */
void MultiScreenModeChangeManager::InitMultiScreenInnerMainExternalMirrorModeModeChangeMap()
{
    if (HandleMultiScreenInnerMainExternalMirrorModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen inner main external mirror mode change map has init!");
        return;
    }
    /* inner main external mirror change to inner main external extend */
    HandleMultiScreenInnerMainExternalMirrorModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_EXTEND}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalMirrorToInnerMainExternalExtendChange(innerScreen, externalScreen);
        };
    /* inner main external mirror change to inner mirror external main */
    HandleMultiScreenInnerMainExternalMirrorModeChangeMap_[{
        ScreenCombination::SCREEN_MIRROR, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalMirrorToInnerMirrorExternalMainChange(innerScreen, externalScreen);
        };
    /* inner main external mirror change to inner extend external main */
    HandleMultiScreenInnerMainExternalMirrorModeChangeMap_[{
        ScreenCombination::SCREEN_EXTEND, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMainExternalMirrorToInnerExtendExternalMainChange(innerScreen, externalScreen);
        };
}

/* inner extend external main change */
void MultiScreenModeChangeManager::InitMultiScreenInnerExtendExternalMainModeModeChangeMap()
{
    if (HandleMultiScreenInnerExtendExternalMainModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen inner extend external main mode change map has init!");
        return;
    }
    /* inner extend external main change to inner mirror external main */
    HandleMultiScreenInnerExtendExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_MIRROR, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerExtendExternalMainToInnerMirrorExternalMainChange(innerScreen, externalScreen);
        };
    /* inner extend external main change to inner main external extend */
    HandleMultiScreenInnerExtendExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_EXTEND}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerExtendExternalMainToInnerMainExternalExtendChange(innerScreen, externalScreen);
        };
    /* inner extend external main change to inner main external mirror */
    HandleMultiScreenInnerExtendExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_MIRROR}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerExtendExternalMainToInnerMainExternalMirrorChange(innerScreen, externalScreen);
        };
}

/* inner mirror external main change */
void MultiScreenModeChangeManager::InitMultiScreenInnerMirrorExternalMainModeModeChangeMap()
{
    if (HandleMultiScreenInnerMirrorExternalMainModeChangeMap_.size() != 0) {
        TLOGW(WmsLogTag::DMS, "recovery multi screen inner mirror external main mode change map has init!");
        return;
    }
    /* inner mirror external main change to inner extend external main */
    HandleMultiScreenInnerMirrorExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_EXTEND, ScreenCombination::SCREEN_MAIN}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMirrorExternalMainToInnerExtendExternalMainChange(innerScreen, externalScreen);
        };
    /* inner mirror external main change to inner main external mirror */
    HandleMultiScreenInnerMirrorExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_MIRROR}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMirrorExternalMainToInnerMainExternalMirrorChange(innerScreen, externalScreen);
        };
    /* inner mirror external main change to inner main external extend */
    HandleMultiScreenInnerMirrorExternalMainModeChangeMap_[{
        ScreenCombination::SCREEN_MAIN, ScreenCombination::SCREEN_EXTEND}] =
        [this](sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen) {
            return HandleInnerMirrorExternalMainToInnerMainExternalExtendChange(innerScreen, externalScreen);
        };
}

DMError MultiScreenModeChangeManager::HandleInnerMainExternalExtendChange(
    sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
    sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination)
{
    DMError handleRet = DMError::DM_OK;
    if (innerScreen == nullptr || externalScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "parameters nullptr.");
        return DMError::DM_ERROR_NULLPTR;
    }
    auto modeHandleCall = HandleMultiScreenInnerMainExternalExtendModeChangeMap_.find(
        {innerTargetCombination, externalTargetCombination});
    if (modeHandleCall != HandleMultiScreenInnerMainExternalExtendModeChangeMap_.end()) {
        auto modeHandleFunction = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, externalScreen);
        SetExternalScreenOffScreenRendering(innerScreen, externalScreen);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find inner main external extend function handler!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

DMError MultiScreenModeChangeManager::HandleInnerMainExternalMirrorChange(
    sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
    sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination)
{
    DMError handleRet = DMError::DM_OK;
    if (innerScreen == nullptr || externalScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "parameters nullptr.");
        return DMError::DM_ERROR_NULLPTR;
    }
    auto modeHandleCall = HandleMultiScreenInnerMainExternalMirrorModeChangeMap_.find(
        {innerTargetCombination, externalTargetCombination});
    if (modeHandleCall != HandleMultiScreenInnerMainExternalMirrorModeChangeMap_.end()) {
        auto modeHandleFunction = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, externalScreen);
        SetExternalScreenOffScreenRendering(innerScreen, externalScreen);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find inner main external mirror function handler!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

DMError MultiScreenModeChangeManager::HandleInnerExtendExternalMainChange(
    sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
    sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination)
{
    DMError handleRet = DMError::DM_OK;
    if (innerScreen == nullptr || externalScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "parameters nullptr.");
        return DMError::DM_ERROR_NULLPTR;
    }
    auto modeHandleCall = HandleMultiScreenInnerExtendExternalMainModeChangeMap_.find(
        {innerTargetCombination, externalTargetCombination});
    if (modeHandleCall != HandleMultiScreenInnerExtendExternalMainModeChangeMap_.end()) {
        auto modeHandleFunction = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, externalScreen);
        SetExternalScreenOffScreenRendering(innerScreen, externalScreen);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find inner extend external main function handler!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

DMError MultiScreenModeChangeManager::HandleInnerMirrorExternalMainChange(
    sptr<ScreenSession>& innerScreen, ScreenCombination innerTargetCombination,
    sptr<ScreenSession>& externalScreen, ScreenCombination externalTargetCombination)
{
    DMError handleRet = DMError::DM_OK;
    if (innerScreen == nullptr || externalScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "parameters nullptr.");
        return DMError::DM_ERROR_NULLPTR;
    }
    auto modeHandleCall = HandleMultiScreenInnerMirrorExternalMainModeChangeMap_.find(
        {innerTargetCombination, externalTargetCombination});
    if (modeHandleCall != HandleMultiScreenInnerMirrorExternalMainModeChangeMap_.end()) {
        auto modeHandleFunction = modeHandleCall->second;
        handleRet = modeHandleFunction(innerScreen, externalScreen);
        SetExternalScreenOffScreenRendering(innerScreen, externalScreen);
    } else {
        TLOGE(WmsLogTag::DMS, "failed to find inner mirror external main function handler!");
        handleRet = DMError::DM_ERROR_INVALID_CALLING;
    }
    return handleRet;
}

void MultiScreenModeChangeManager::ScreenMainPositionChange(sptr<ScreenSession>& screenSession)
{
    screenSession->SetStartPosition(0, 0);
    screenSession->PropertyChange(screenSession->GetScreenProperty(),
        ScreenPropertyChangeReason::RELATIVE_POSITION_CHANGE);
    {
        std::shared_ptr<RSDisplayNode> displayNode = screenSession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->SetDisplayOffset(0, 0);
        } else {
            TLOGW(WmsLogTag::DMS, "displayNode is null");
        }
    }
    RSTransaction::FlushImplicitTransaction();
}

void MultiScreenModeChangeManager::ScreenExtendPositionChange(sptr<ScreenSession>& innerScreen,
    sptr<ScreenSession>& externalScreen)
{
    innerScreen->SetStartPosition(0, 0);
    innerScreen->PropertyChange(innerScreen->GetScreenProperty(),
        ScreenPropertyChangeReason::RELATIVE_POSITION_CHANGE);
    externalScreen->SetStartPosition(innerScreen->GetScreenProperty().GetBounds().rect_.GetWidth(), 0);
    externalScreen->PropertyChange(externalScreen->GetScreenProperty(),
        ScreenPropertyChangeReason::RELATIVE_POSITION_CHANGE);
    {
        std::shared_ptr<RSDisplayNode> innerNode = innerScreen->GetDisplayNode();
        std::shared_ptr<RSDisplayNode> externalNode = externalScreen->GetDisplayNode();
        if (innerNode && externalNode) {
            innerNode->SetDisplayOffset(0, 0);
            externalNode->SetDisplayOffset(innerScreen->GetScreenProperty().GetBounds().rect_.GetWidth(), 0);
        } else {
            TLOGW(WmsLogTag::DMS, "displayNode is null");
        }
    }
    RSTransaction::FlushImplicitTransaction();
}

DMError MultiScreenModeChangeManager::ScreenDisplayNodeChange(sptr<ScreenSession>& innerScreen,
    sptr<ScreenSession>& externalScreen)
{
    auto innerNode = innerScreen->GetDisplayNode();
    auto externalNode = externalScreen->GetDisplayNode();
    if (innerNode == nullptr || externalNode == nullptr) {
        TLOGE(WmsLogTag::DMS, "displayNode is null");
        if (externalNode == nullptr) {
            TLOGE(WmsLogTag::DMS, "main_extend externalNode is null");
        }
        if (innerNode == nullptr) {
            TLOGE(WmsLogTag::DMS, "main_extend innerNode is null");
        }
        return DMError::DM_ERROR_NULLPTR;
    }
    externalScreen->SetDisplayNode(innerNode);
    innerScreen->SetDisplayNode(externalNode);
    return DMError::DM_OK;
}

void MultiScreenModeChangeManager::ScreenPropertyChangeNotify(sptr<ScreenSession> innerScreen,
    sptr<ScreenSession> externalScreen)
{
    if (innerScreen != nullptr) {
        ScreenProperty property = innerScreen->GetScreenProperty();
        property.SetPropertyChangeReason("screen mode change");
        TLOGE(WmsLogTag::DMS, "main_extend property change screenId=%{public}" PRIu64, innerScreen->GetScreenId());
        innerScreen->PropertyChange(property, ScreenPropertyChangeReason::CHANGE_MODE);
        ScreenSessionManager::GetInstance().NotifyScreenChanged(innerScreen->ConvertToScreenInfo(),
            ScreenChangeEvent::CHANGE_MODE);
        ScreenSessionManager::GetInstance().NotifyDisplayChanged(innerScreen->ConvertToDisplayInfo(),
            DisplayChangeEvent::DISPLAY_SIZE_CHANGED);
    }
    if (externalScreen != nullptr) {
        ScreenProperty property = externalScreen->GetScreenProperty();
        property.SetPropertyChangeReason("screen mode change");
        TLOGE(WmsLogTag::DMS, "main_extend property change screenId=%{public}" PRIu64, externalScreen->GetScreenId());
        externalScreen->PropertyChange(property, ScreenPropertyChangeReason::CHANGE_MODE);
        ScreenSessionManager::GetInstance().NotifyScreenChanged(externalScreen->ConvertToScreenInfo(),
            ScreenChangeEvent::CHANGE_MODE);
        ScreenSessionManager::GetInstance().NotifyDisplayChanged(externalScreen->ConvertToDisplayInfo(),
            DisplayChangeEvent::DISPLAY_SIZE_CHANGED);
    }
}

void MultiScreenModeChangeManager::ScreenDensityChangeNotify(sptr<ScreenSession> innerScreen,
    sptr<ScreenSession> externalScreen)
{
    if (innerScreen != nullptr) {
        ScreenSessionManager::GetInstance().SetVirtualPixelRatio(innerScreen->GetScreenId(),
            innerScreen->GetScreenProperty().GetVirtualPixelRatio());
    }
    if (externalScreen != nullptr) {
        ScreenSessionManager::GetInstance().SetVirtualPixelRatio(externalScreen->GetScreenId(),
            externalScreen->GetScreenProperty().GetVirtualPixelRatio());
    }
}

void MultiScreenModeChangeManager::SetScreenExtendStatus(sptr<IScreenSessionManagerClient> scbClient,
    sptr<ScreenSession>& screenScreen, ScreenCombination combination)
{
    screenScreen->SetScreenCombination(combination);
    scbClient->SetScreenCombinationById(screenScreen->GetScreenId(), combination);
    if (combination == ScreenCombination::SCREEN_MAIN) {
        screenScreen->SetIsExtend(false);
    } else {
        screenScreen->SetIsExtend(true);
    }
}

void MultiScreenModeChangeManager::CreateExtendSession(sptr<ScreenSession>& screenSession)
{
    screenSession->SetScreenCombination(ScreenCombination::SCREEN_EXTEND);
    screenSession->SetIsExtend(true);
    RSDisplayNodeConfig config = { screenSession->rsId_, false, INVALID_NODEID };
    screenSession->ReuseDisplayNode(config);
}

void MultiScreenModeChangeManager::CreateMirrorSession(sptr<ScreenSession>& screenSession,
    std::shared_ptr<RSDisplayNode>& displayNode)
{
    screenSession->SetScreenCombination(ScreenCombination::SCREEN_MIRROR);
    screenSession->SetIsExtend(true);
    RSDisplayNodeConfig config = { screenSession->rsId_, true, displayNode->GetId() };
    screenSession->ReuseDisplayNode(config);
}

void MultiScreenModeChangeManager::NotifyClientCreateExtendSessionOnly(sptr<IScreenSessionManagerClient>& scbClient,
    sptr<ScreenSession>& screenSession)
{
    if (scbClient == nullptr || screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "displayNode/client/mainSession is nullptr.");
        return;
    }
    TLOGW(WmsLogTag::DMS, "notify client create session only");
    CreateExtendSession(screenSession);
    scbClient->OnCreateScreenSessionOnly(screenSession->GetScreenId(), screenSession->GetRSScreenId(),
        screenSession->GetName(), screenSession->GetIsExtend());
}

void MultiScreenModeChangeManager::NotifyClientCreateMirrorSessionOnly(sptr<IScreenSessionManagerClient>& scbClient,
    sptr<ScreenSession>& screenSession, sptr<ScreenSession>& mainSession)
{
    if (scbClient == nullptr || screenSession == nullptr ||
        mainSession == nullptr || mainSession->GetDisplayNode() == nullptr) {
        TLOGE(WmsLogTag::DMS, "displayNode/client/mainSession is nullptr.");
        return;
    }
    TLOGW(WmsLogTag::DMS, "notify client create session only");
    std::shared_ptr<RSDisplayNode> mainNode = mainSession->GetDisplayNode();
    CreateMirrorSession(screenSession, mainNode);
    scbClient->OnCreateScreenSessionOnly(screenSession->GetScreenId(), screenSession->GetRSScreenId(),
        screenSession->GetName(), screenSession->GetIsExtend());
}

void MultiScreenModeChangeManager::ScreenChangeToMirrorMode(sptr<IScreenSessionManagerClient> scbClient,
    sptr<ScreenSession>& screenSession, std::shared_ptr<RSDisplayNode>& displayNode)
{
    if (scbClient == nullptr || displayNode == nullptr) {
        TLOGE(WmsLogTag::DMS, "displayNode/client is nullptr.");
        return;
    }
    SessionOption option = {
        .rsId_ = screenSession->GetRSScreenId(),
        .name_ = screenSession->GetName(),
        .isExtend_ = screenSession->GetIsExtend(),
        .innerName_ = screenSession->GetInnerName(),
        .screenId_ = screenSession->GetScreenId(),
    };

    /* step1: notify client external screen disconnect */
    scbClient->OnScreenConnectionChanged(option, ScreenEvent::DISCONNECTED);

    /* step2: create external screen mirror */
    CreateMirrorSession(screenSession, displayNode);
}

void MultiScreenModeChangeManager::ScreenChangeToExtendMode(sptr<IScreenSessionManagerClient> scbClient,
    sptr<ScreenSession>& screenSession)
{
    /* step1: create external screen mirror */
    CreateExtendSession(screenSession);

    SessionOption option = {
        .rsId_ = screenSession->GetRSScreenId(),
        .name_ = screenSession->GetName(),
        .isExtend_ = screenSession->GetIsExtend(),
        .innerName_ = screenSession->GetInnerName(),
        .screenId_ = screenSession->GetScreenId(),
    };

    /* step2: notify client external screen disconnect */
    scbClient->OnScreenConnectionChanged(option, ScreenEvent::CONNECTED);
}

DMError MultiScreenModeChangeManager::ScreenDisplayNodeChangeNotify(sptr<IScreenSessionManagerClient> scbClient,
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    ScreenId innerScreenId = innerScreen->GetScreenId();
    ScreenId externalScreenId = externalScreen->GetScreenId();
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreenId, innerScreen->GetRSScreenId());

    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreenId, externalScreen->GetRSScreenId());

    /* step1: scb client change display node */
    bool changeRet = scbClient->OnExtendDisplayNodeChange(innerScreenId, externalScreenId);
    if (!changeRet) {
        TLOGE(WmsLogTag::DMS, "client display node change failed.");
        return DMError::DM_ERROR_REMOTE_CREATE_FAILED;
    }
    return DMError::DM_OK;
}

void MultiScreenModeChangeManager::SetExternalScreenOffScreenRendering(sptr<ScreenSession>& innerScreen,
    sptr<ScreenSession>& externalScreen)
{
    TLOGE(WmsLogTag::DMS, "inner screen offScreen rendering.");
    innerScreen->SetScreenOffScreenRendering();

    TLOGE(WmsLogTag::DMS, "external screen offScreen rendering.");
    externalScreen->SetScreenOffScreenRendering();
}

/* inner main external extend change to inner main external mirror */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalExtendToInnerMainExternalMirrorChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    std::shared_ptr<RSDisplayNode> mainNode = innerScreen->GetDisplayNode();
    if (mainNode == nullptr) {
        TLOGE(WmsLogTag::DMS, "main screensession node is null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step2: create external screen mirror */
    ScreenChangeToMirrorMode(scbClient, externalScreen, mainNode);

    /* step3: change inner screen combination */
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MIRROR);
    /* step4: set inner screen position */
    ScreenMainPositionChange(innerScreen);
    TLOGW(WmsLogTag::DMS, "inner main external extend to inner main external mirror end.");
    return DMError::DM_OK;
}

/* inner main external extend change to inner extend external main */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalExtendToInnerExtendExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: change client displayNode */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: scb client change display node */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }
    
    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step4: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenMainPositionChange.");
    ScreenMainPositionChange(innerScreen);

    /* step5: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step6: dpi change*/
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);

    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_EXTEND);
    return DMError::DM_OK;
}

/* inner main external extend change to inner mirror external main */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalExtendToInnerMirrorExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: change client displayNode */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: scb client change display node */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }
    
    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step4: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenMainPositionChange.");
    ScreenMainPositionChange(innerScreen);

    /* step5: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step6: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);

    /* step7: notify client external screen disconnect and create mirror node */
    std::shared_ptr<RSDisplayNode> mainNode = innerScreen->GetDisplayNode();
    ScreenChangeToMirrorMode(scbClient, externalScreen, mainNode);

    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MIRROR);

    return DMError::DM_OK;
}

/* inner main external mirror change to inner main external extend */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalMirrorToInnerMainExternalExtendChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }
    TLOGE(WmsLogTag::DMS, "main_extend inner main external mirror to inner main external extend.");
    /* step2: change external screen from mirror to extend */
    ScreenChangeToExtendMode(scbClient, externalScreen);

    /* step3: set inner screen combination */
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_EXTEND);

    /* step4: set relative position */
    ScreenExtendPositionChange(innerScreen, externalScreen);
    return DMError::DM_OK;
}

/* inner main external mirror change to inner mirror external main */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalMirrorToInnerMirrorExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: change client displayNode */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }
    /* step3: change external screen from mirror to extend */
    TLOGE(WmsLogTag::DMS, "main_extend NotifyClientCreateMirrorSessionOnly.");
    /* step4: create session for client */
    NotifyClientCreateMirrorSessionOnly(scbClient, externalScreen, innerScreen);
    
    /* step5: notify scb change displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step6: Change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenMainPositionChange.");
    ScreenMainPositionChange(innerScreen);

    /* step7: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step8: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MIRROR);
    return DMError::DM_OK;
}

/* inner main external mirror change to inner extend external main */
DMError MultiScreenModeChangeManager::HandleInnerMainExternalMirrorToInnerExtendExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: create screen session for client */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: notify client create session only */
    NotifyClientCreateExtendSessionOnly(scbClient, externalScreen);
    
    /* step4: notify scb change displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step5: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenExtendPositionChange.");
    ScreenExtendPositionChange(innerScreen, externalScreen);

    /* step6: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step7: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_EXTEND);

    return DMError::DM_OK;
}

/* inner extend external main change to inner mirror external main */
DMError MultiScreenModeChangeManager::HandleInnerExtendExternalMainToInnerMirrorExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: notify client screen disconnect */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: create external screen mirror */
    std::shared_ptr<RSDisplayNode> externalNode = externalScreen->GetDisplayNode();
    ScreenChangeToMirrorMode(scbClient, innerScreen, externalNode);
    
    /* step4: change inner screen combination */
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MIRROR);
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MAIN);
    /* step5: set inner screen position */
    ScreenMainPositionChange(externalScreen);
    return DMError::DM_OK;
}

/* inner extend external main change to inner main external extend */
DMError MultiScreenModeChangeManager::HandleInnerExtendExternalMainToInnerMainExternalExtendChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: create screenSession for client */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: notify scb change displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step4: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenExtendPositionChange.");
    ScreenExtendPositionChange(innerScreen, externalScreen);

    /* step5: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);
    
    /* step6: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_EXTEND);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MAIN);

    return DMError::DM_OK;
}

/* inner extend external main change to inner main external mirror */
DMError MultiScreenModeChangeManager::HandleInnerExtendExternalMainToInnerMainExternalMirrorChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: create screenSession for client */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }

    /* step3: notify scb change displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step4: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenMainPositionChange.");
    ScreenMainPositionChange(externalScreen);

    /* step5: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);
    
    /* step6: dpi change*/
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, externalScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);

    /* step7: notify client external screen disconnect and create mirror node */
    std::shared_ptr<RSDisplayNode> externalNode = externalScreen->GetDisplayNode();
    ScreenChangeToMirrorMode(scbClient, innerScreen, externalNode);

    /* step8: change inner screen combination */
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MIRROR);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MAIN);
    return DMError::DM_OK;
}

/* inner mirror external main change to inner extend external main */
DMError MultiScreenModeChangeManager::HandleInnerMirrorExternalMainToInnerExtendExternalMainChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: create inner extend mode */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }
    ScreenChangeToExtendMode(scbClient, innerScreen);

    /* step3: change external screen combination */
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_EXTEND);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MAIN);

    /* step4: set inner screen position */
    ScreenExtendPositionChange(externalScreen, innerScreen);
    return DMError::DM_OK;
}

/* inner mirror external main change to inner main external mirror */
DMError MultiScreenModeChangeManager::HandleInnerMirrorExternalMainToInnerMainExternalMirrorChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_MIRROR) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    /* step2: create client inner session only */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }
    NotifyClientCreateMirrorSessionOnly(scbClient, innerScreen, externalScreen);

    /* step3: notify client change displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    /* step4: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenMainPositionChange.");
    ScreenMainPositionChange(innerScreen);

    /* step5: notify external screen property change */
    TLOGE(WmsLogTag::DMS, "main_extend propertyChange innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step6: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio innerScreenId=%{public}" PRIu64", externalRsId=%{public}"
        PRIu64, innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    
    ScreenDensityChangeNotify(innerScreen, nullptr);

    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_MIRROR);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MAIN);
    return DMError::DM_OK;
}

/* inner mirror external main change to inner main external extend */
DMError MultiScreenModeChangeManager::HandleInnerMirrorExternalMainToInnerMainExternalExtendChange(
    sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen)
{
    /* step1: check current combination */
    if (innerScreen->GetScreenCombination() == ScreenCombination::SCREEN_MAIN &&
        externalScreen->GetScreenCombination() == ScreenCombination::SCREEN_EXTEND) {
            TLOGE(WmsLogTag::DMS, "current combination not change.");
            return DMError::DM_OK;
    }
    /* step2: create client inner session only */
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        TLOGE(WmsLogTag::DMS, "scbClient null");
        return DMError::DM_ERROR_NULLPTR;
    }
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64,
        innerScreen->GetScreenId(), innerScreen->GetRSScreenId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64,
        externalScreen->GetScreenId(), externalScreen->GetRSScreenId());

    NotifyClientCreateExtendSessionOnly(scbClient, innerScreen);

    /* step3: change client and local displayNode */
    DMError displayNodeChangeRet = ScreenDisplayNodeChangeNotify(scbClient, innerScreen, externalScreen);
    if (displayNodeChangeRet != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "change displayNode failed.");
        return displayNodeChangeRet;
    }

    /* change physical screen info between inner and external screen */
    ScreenSessionManager::GetInstance().ScreenPhysicalInfoChange(innerScreen, externalScreen);

    ScreenChangeToExtendMode(scbClient, innerScreen);

    /* step4: notify external screen property change */
    ScreenPropertyChangeNotify(innerScreen, externalScreen);

    /* step5: dpi change */
    TLOGE(WmsLogTag::DMS, "main_extend SetVirtualPixelRatio screenId=%{public}" PRIu64, innerScreen->GetScreenId());
    ScreenDensityChangeNotify(innerScreen, externalScreen);
    
    /* step6: set inner and external screen combination */
    SetScreenExtendStatus(scbClient, innerScreen, ScreenCombination::SCREEN_EXTEND);
    SetScreenExtendStatus(scbClient, externalScreen, ScreenCombination::SCREEN_MAIN);

    /* step7: notify client create screen componet */
    TLOGE(WmsLogTag::DMS, "main_extend innerScreenId=%{public}" PRIu64", innerRsId=%{public}" PRIu64
        "nodeId=%{public}" PRIu64, innerScreen->GetScreenId(), innerScreen->GetRSScreenId(),
        innerScreen->GetDisplayNode()->GetId());
    TLOGE(WmsLogTag::DMS, "main_extend externalScreenId=%{public}" PRIu64", externalRsId=%{public}" PRIu64
        "nodeId=%{public}" PRIu64, externalScreen->GetScreenId(), externalScreen->GetRSScreenId(),
        externalScreen->GetDisplayNode()->GetId());

    /* step8: change position */
    TLOGE(WmsLogTag::DMS, "main_extend ScreenExtendPositionChange.");
    ScreenExtendPositionChange(innerScreen, externalScreen);
    return DMError::DM_OK;
}

MultiScreenModeChangeManager::MultiScreenModeChangeManager()
{
    /* init screen mode change map */
    InitMultiScreenModeChangeMap();

    /* init inner main external extend mode change map */
    InitMultiScreenInnerMainExternalExtendModeModeChangeMap();

    /* init inner main external mirror mode change map */
    InitMultiScreenInnerMainExternalMirrorModeModeChangeMap();

    /* init inner extend external main mode change map */
    InitMultiScreenInnerExtendExternalMainModeModeChangeMap();

    /* init inner mirror external main mode change map */
    InitMultiScreenInnerMirrorExternalMainModeModeChangeMap();

    TLOGW(WmsLogTag::DMS, "init multi screen mode change map.");
}

MultiScreenModeChangeManager::~MultiScreenModeChangeManager()
{
    HandleMultiScreenModeChangeMap_.clear();
    HandleMultiScreenInnerMainExternalExtendModeChangeMap_.clear();
    HandleMultiScreenInnerMainExternalMirrorModeChangeMap_.clear();
    HandleMultiScreenInnerExtendExternalMainModeChangeMap_.clear();
    HandleMultiScreenInnerMirrorExternalMainModeChangeMap_.clear();
    TLOGI(WmsLogTag::DMS, "destructor");
}
} // namespace OHOS::Rosen