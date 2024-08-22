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

#include "multi_screen_manager.h"

namespace OHOS::Rosen {
WM_IMPLEMENT_SINGLE_INSTANCE(MultiScreenManager)

MultiScreenManager::MultiScreenManager()
{
    TLOGI(WmsLogTag::DMS, "init multi screen manager");
}

MultiScreenManager::~MultiScreenManager()
{
    TLOGI(WmsLogTag::DMS, "destructor multi screen manager");
}

void MultiScreenManager::FilterPhysicalAndVirtualScreen(const std::vector<ScreenId>& allScreenIds,
    std::vector<ScreenId>& physicalScreenIds, std::vector<ScreenId>& virtualScreenIds)
{
    TLOGI(WmsLogTag::DMS, "filter physical and virtual screen enter allScreen size: %{public}u",
        static_cast<uint32_t>(allScreenIds.size()));
    sptr<ScreenSession> defaultSession = ScreenSessionManager::GetInstance().GetDefaultScreenSession();
    if (defaultSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "fail to get defaultSession");
        return;
    }
    ScreenId defaultScreenId = defaultSession->GetScreenId();
    for (ScreenId screenId : allScreenIds) {
        auto screenSession = ScreenSessionManager::GetInstance().GetScreenSession(screenId);
        if (screenSession == nullptr) {
            continue;
        }
        if (screenSession->GetScreenId() == defaultScreenId) {
            continue;
        }
        if (screenSession->GetMirrorScreenType() == MirrorScreenType::PHYSICAL_MIRROR) {
            physicalScreenIds.emplace_back(screenId);
        } else if (screenSession->GetMirrorScreenType() == MirrorScreenType::VIRTUAL_MIRROR) {
            virtualScreenIds.emplace_back(screenId);
        } else {
            TLOGI(WmsLogTag::DMS, "mirror screen type error");
        }
    }
    TLOGI(WmsLogTag::DMS, "filter physical and virtual screen end");
}

DMError MultiScreenManager::VirtualScreenMirrorSwitch(const ScreenId mainScreenId,
    const std::vector<ScreenId>& screenIds, ScreenId& screenGroupId)
{
    TLOGI(WmsLogTag::DMS, "virtual screen mirror switch enter size: %{public}u",
        static_cast<uint32_t>(screenIds.size()));
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:VirtualScreenMirrorSwitch start");
    auto mainScreen = ScreenSessionManager::GetInstance().GetScreenSession(mainScreenId);
    if (mainScreen == nullptr) {
        TLOGE(WmsLogTag::DMS, "screen session null fail mainScreenId: %{public}" PRIu64, mainScreenId);
        return DMError::DM_ERROR_INVALID_PARAM;
    }
    DMError ret = ScreenSessionManager::GetInstance().SetMirror(mainScreenId, screenIds);
    if (ret != DMError::DM_OK) {
        TLOGE(WmsLogTag::DMS, "virtual screen mirror switch error: %{public}d", ret);
        return ret;
    }
    if (ScreenSessionManager::GetInstance().GetAbstractScreenGroup(mainScreen->groupSmsId_) == nullptr) {
        TLOGE(WmsLogTag::DMS, "get screen group failed main screenId: %{public}" PRIu64, mainScreenId);
        return DMError::DM_ERROR_NULLPTR;
    }
    screenGroupId = mainScreen->groupSmsId_;
    TLOGI(WmsLogTag::DMS, "virtual screen mirror switch end");
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:VirtualScreenMirrorSwitch end");
    return ret;
}

DMError MultiScreenManager::PhysicalScreenMirrorSwitch(const std::vector<ScreenId>& screenIds)
{
    sptr<ScreenSession> defaultSession = ScreenSessionManager::GetInstance().GetDefaultScreenSession();
    if (defaultSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "fail to get defaultSession");
        return DMError::DM_ERROR_NULLPTR;
    }
    TLOGI(WmsLogTag::DMS, "enter physical screen switch to mirror screen size: %{public}u",
        static_cast<uint32_t>(screenIds.size()));
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:PhysicalScreenMirrorSwitch start");
    NodeId nodeId = defaultSession->GetDisplayNode() == nullptr ? 0 : defaultSession->GetDisplayNode()->GetId();
    for (ScreenId physicalScreenId : screenIds) {
        auto screenSession = ScreenSessionManager::GetInstance().GetScreenSession(physicalScreenId);
        if (screenSession == nullptr) {
            continue;
        }
        TLOGI(WmsLogTag::DMS, "switch to mirror physical ScreenId: %{public}" PRIu64, physicalScreenId);
        std::shared_ptr<RSDisplayNode> displayNode = screenSession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->RemoveFromTree();
        }
        screenSession->ReleaseDisplayNode();
        RSDisplayNodeConfig config = { screenSession->screenId_, true, nodeId };
        screenSession->CreateDisplayNode(config);
    }
    TLOGI(WmsLogTag::DMS, "physical screen switch to mirror end");
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:PhysicalScreenMirrorSwitch end");
    return DMError::DM_OK;
}

DMError MultiScreenManager::PhysicalScreenUniqueSwitch(const std::vector<ScreenId>& screenIds)
{
    TLOGI(WmsLogTag::DMS, "enter physical screen unique switch screen size: %{public}u",
        static_cast<uint32_t>(screenIds.size()));
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:PhysicalScreenUniqueSwitch start");
    for (ScreenId physicalScreenId : screenIds) {
        auto screenSession = ScreenSessionManager::GetInstance().GetScreenSession(physicalScreenId);
        if (screenSession == nullptr) {
            continue;
        }
        TLOGI(WmsLogTag::DMS, "switch to unique physical ScreenId: %{public}" PRIu64, physicalScreenId);
        std::shared_ptr<RSDisplayNode> displayNode = screenSession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->RemoveFromTree();
        }
        screenSession->ReleaseDisplayNode();
        RSDisplayNodeConfig config = { screenSession->screenId_ };
        screenSession->CreateDisplayNode(config);
        ScreenSessionManager::GetInstance().OnVirtualScreenChange(physicalScreenId, ScreenEvent::CONNECTED);
    }
    TLOGI(WmsLogTag::DMS, "physical screen unique switch end");
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:PhysicalScreenUniqueSwitch end");
    return DMError::DM_OK;
}

DMError MultiScreenManager::VirtualScreenUniqueSwitch(sptr<ScreenSession> screenSession,
    const std::vector<ScreenId>& screenIds)
{
    if (screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "screenSession is null");
        return DMError::DM_ERROR_NULLPTR;
    }
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:VirtualScreenUniqueSwitch start");
    TLOGI(WmsLogTag::DMS, "start virtual screen unique switch size: %{public}u",
        static_cast<uint32_t>(screenIds.size()));
    auto group = ScreenSessionManager::GetInstance().GetAbstractScreenGroup(screenSession->groupSmsId_);
    if (group == nullptr) {
        group = ScreenSessionManager::GetInstance().AddToGroupLocked(screenSession, true);
        if (group == nullptr) {
            TLOGE(WmsLogTag::DMS, "group is nullptr");
            return DMError::DM_ERROR_NULLPTR;
        }
        ScreenSessionManager::GetInstance().NotifyScreenGroupChanged(screenSession->ConvertToScreenInfo(),
            ScreenGroupChangeEvent::ADD_TO_GROUP);
    }
    Point point;
    std::vector<Point> startPoints;
    startPoints.insert(startPoints.begin(), screenIds.size(), point);
    ScreenSessionManager::GetInstance().ChangeScreenGroup(group, screenIds, startPoints,
        true, ScreenCombination::SCREEN_UNIQUE);

    for (ScreenId uniqueScreenId : screenIds) {
        auto uniqueScreen = ScreenSessionManager::GetInstance().GetScreenSession(uniqueScreenId);
        if (uniqueScreen != nullptr) {
            uniqueScreen->SetScreenCombination(ScreenCombination::SCREEN_UNIQUE);
            ScreenSessionManager::GetInstance().NotifyScreenChanged(uniqueScreen->ConvertToScreenInfo(),
                ScreenChangeEvent::SCREEN_SWITCH_CHANGE);
        }
        // virtual screen create callback to notify scb
        ScreenSessionManager::GetInstance().OnVirtualScreenChange(uniqueScreenId, ScreenEvent::CONNECTED);
    }
    HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "dms:VirtualScreenUniqueSwitch end");
    TLOGI(WmsLogTag::DMS, "virtual screen switch to unique and notify scb end");
    return DMError::DM_OK;
}

DMError MultiScreenManager::UniqueSwitch(const std::vector<ScreenId>& screenIds)
{
    DMError switchStatus = DMError::DM_OK;
    std::vector<ScreenId> virtualScreenIds;
    std::vector<ScreenId> physicalScreenIds;
    if (screenIds.empty()) {
        TLOGI(WmsLogTag::DMS, "mirror to unique switch screen size empty");
        return switchStatus;
    }
    TLOGI(WmsLogTag::DMS, "enter mirror to unique switch screen size: %{public}u",
        static_cast<uint32_t>(screenIds.size()));
    FilterPhysicalAndVirtualScreen(screenIds, physicalScreenIds, virtualScreenIds);

    if (!virtualScreenIds.empty()) {
        switchStatus = ScreenSessionManager::GetInstance().VirtualScreenUniqueSwitch(virtualScreenIds);
        TLOGI(WmsLogTag::DMS, "virtual screen switch to unique result: %{public}d", switchStatus);
    }
    if (!physicalScreenIds.empty()) {
        switchStatus = PhysicalScreenUniqueSwitch(physicalScreenIds);
        TLOGI(WmsLogTag::DMS, "physical screen switch to unique result: %{public}d", switchStatus);
    }
    TLOGI(WmsLogTag::DMS, "mirror switch to unique end");
    return switchStatus;
}

DMError MultiScreenManager::MirrorSwitch(const ScreenId mainScreenId, const std::vector<ScreenId>& screenIds,
    ScreenId& screenGroupId)
{
    DMError switchStatus = DMError::DM_OK;
    std::vector<ScreenId> virtualScreenIds;
    std::vector<ScreenId> physicalScreenIds;
    if (screenIds.empty()) {
        TLOGI(WmsLogTag::DMS, "mirror switch screen size empty");
        return switchStatus;
    }
    TLOGI(WmsLogTag::DMS, "enter mirror switch screen size: %{public}u", static_cast<uint32_t>(screenIds.size()));
    FilterPhysicalAndVirtualScreen(screenIds, physicalScreenIds, virtualScreenIds);

    if (!virtualScreenIds.empty()) {
        switchStatus = VirtualScreenMirrorSwitch(mainScreenId, virtualScreenIds, screenGroupId);
        TLOGI(WmsLogTag::DMS, "virtual screen switch to mirror result: %{public}d", switchStatus);
    }
    if (!physicalScreenIds.empty()) {
        screenGroupId = 1;
        switchStatus = PhysicalScreenMirrorSwitch(physicalScreenIds);
        TLOGI(WmsLogTag::DMS, "physical screen switch to mirror result: %{public}d", switchStatus);
    }
    TLOGI(WmsLogTag::DMS, "mirror switch end switchStatus: %{public}d", switchStatus);
    return switchStatus;
}

void MultiScreenManager::MultiScreenModeChange(sptr<ScreenSession> firstSession, sptr<ScreenSession> secondarySession,
    const std::string& operateType)
{
    TLOGE(WmsLogTag::DMS, "huangji enter");
    ScreenCombination firstCombination = firstSession->GetScreenCombination();
    if (firstCombination == ScreenCombination::SCREEN_MAIN) {
        DofirstMainChange(firstSession, secondarySession, operateType);
    } else if (firstCombination == ScreenCombination::SCREEN_MIRROR) {
        DofirstMirrorChange(firstSession, secondarySession, operateType);
    } else if (firstCombination == ScreenCombination::SCREEN_EXTAND) {
        DofirstExtandChange(firstSession, secondarySession, operateType);
    } else {
        TLOGE(WmsLogTag::DMS, "huangji first screen status error");
    }
}

void MultiScreenManager::DofirstMainChange(sptr<ScreenSession> firstSession, sptr<ScreenSession> secondarySession,
    const std::string& operateType)
{
    TLOGE(WmsLogTag::DMS, "huangji enter");
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        return;
    }
    firstSession->SetScreenCombination(ScreenCombination::SCREEN_MAIN);
    ScreenCombination secondaryCombination = secondarySession->GetScreenCombination();
    if (operateType == "extand") {
        if (secondaryCombination == ScreenCombination::SCREEN_MIRROR) { //mirror to extand 4,6
            TLOGI(WmsLogTag::DMS, "huangji exec switch extand");
            std::shared_ptr<RSDisplayNode> displayNode = secondarySession->GetDisplayNode();
            if (displayNode != nullptr) {
                displayNode->RemoveFromTree();
            }
            secondarySession->SetScreenCombination(ScreenCombination::SCREEN_EXTAND);
            secondarySession->ReleaseDisplayNode();
            RSDisplayNodeConfig config = { secondarySession->screenId_ };
            secondarySession->setIsExtand(true);
            firstSession->setIsExtand(false);
            secondarySession->CreateDisplayNode(config);
            scbClient->OnScreenConnectionChanged(secondarySession->GetScreenId(), ScreenEvent::CONNECTED,
                secondarySession->GetRSScreenId(), secondarySession->GetName(), secondarySession->GetIsExtand());
            TLOGI(WmsLogTag::DMS, "huangji exec switch mirror to extand 4/6 end");
        } else {
            TLOGI(WmsLogTag::DMS, "huangji already extand no need to change");
        }
    } else if (operateType == "mirror") {
        TLOGI(WmsLogTag::DMS, "huangji exec switch mirror");
        if (secondaryCombination == ScreenCombination::SCREEN_EXTAND) { // mirror to extand 12,14
            /*这里要将第二个屏的窗口迁移到第一个屏上面去，然后将第二个屏切换为镜像 */
            /*创造镜像*/
            scbClient->OnScreenConnectionChanged(secondarySession->GetScreenId(), ScreenEvent::DISCONNECTED,
                secondarySession->GetRSScreenId(), secondarySession->GetName(), secondarySession->GetIsExtand());
            /*创建第一个屏的镜像*/
            std::shared_ptr<RSDisplayNode> displayNode = secondarySession->GetDisplayNode();
            if (displayNode != nullptr) {
                displayNode->RemoveFromTree();
            }
            NodeId nodeId = firstSession->GetDisplayNode() == nullptr ? 0 : firstSession->GetDisplayNode()->GetId();
            secondarySession->ReleaseDisplayNode();
            secondarySession->SetScreenCombination(ScreenCombination::SCREEN_MIRROR);
            secondarySession->setIsExtand(true);
            firstSession->setIsExtand(false);
            RSDisplayNodeConfig config = { secondarySession->screenId_, true, nodeId };
            secondarySession->CreateDisplayNode(config);
            TLOGI(WmsLogTag::DMS, "huangji exec switch mirror 12/14 end");
        } else {
            TLOGE(WmsLogTag::DMS, "huangji already mirror no need to change");
        } 
    } else {
            TLOGE(WmsLogTag::DMS, "huangji param error!");
    }  
}

void MultiScreenManager::DofirstMirrorChange(sptr<ScreenSession> firstSession, sptr<ScreenSession> secondarySession,
    const std::string& operateType)
{
    TLOGE(WmsLogTag::DMS, "huangji enter");
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        return;
    }
    if (operateType == "extand") { // 1, 7
        /* 3, 将 secondarySession 切为扩展屏*/
        TLOGI(WmsLogTag::DMS, "huangji exec switch extand");
        secondarySession->setIsExtand(true);
        secondarySession->SetScreenCombination(ScreenCombination::SCREEN_EXTAND);

        /*1, 将 firstSession 从镜像切为主屏*/
        std::shared_ptr<RSDisplayNode> displayNode = firstSession->GetDisplayNode();
        if (displayNode != nullptr) {
                displayNode->RemoveFromTree();
        }
        firstSession->SetScreenCombination(ScreenCombination::SCREEN_MAIN);
        firstSession->ReleaseDisplayNode();
        RSDisplayNodeConfig config = { firstSession->screenId_ };
        firstSession->setIsExtand(false);
        firstSession->CreateDisplayNode(config);
        ScreenSessionManager::GetInstance().SetDefaultScreenId(firstSession->GetScreenId());

        scbClient->OnScreenConnectionChanged(firstSession->GetScreenId(), ScreenEvent::CONNECTED,
            firstSession->GetRSScreenId(), firstSession->GetName(), firstSession->GetIsExtand());
        
        /* 2, 将 secondarySession 的窗口迁移到 firstsession */
        TLOGI(WmsLogTag::DMS, "-------huangji mainScreenId:%{public}" PRIu64", extandScreenId=%{public}" PRIu64,
            firstSession->GetScreenId(), secondarySession->GetScreenId());
        secondarySession->ScreenExtandChange(firstSession->GetScreenId(), secondarySession->GetScreenId());

        TLOGI(WmsLogTag::DMS, "-------huangji exec switch extand 1/7 end");
    } else if (operateType == "mirror") { // 2 3 5 8
        /* 1, 将 firstSession 从镜像切为主屏*/
        TLOGI(WmsLogTag::DMS, "huangji exec switch mirror");
        std::shared_ptr<RSDisplayNode> displayNode = firstSession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->RemoveFromTree();
        }
        firstSession->SetScreenCombination(ScreenCombination::SCREEN_MAIN);
        firstSession->ReleaseDisplayNode();
        RSDisplayNodeConfig config = { firstSession->screenId_ };
        firstSession->setIsExtand(false);
        firstSession->CreateDisplayNode(config);
        ScreenSessionManager::GetInstance().SetDefaultScreenId(firstSession->GetScreenId());
        scbClient->OnScreenConnectionChanged(firstSession->GetScreenId(), ScreenEvent::CONNECTED,
            firstSession->GetRSScreenId(), firstSession->GetName(), firstSession->GetIsExtand());
        /* 2, 将 secondarySession 的窗口迁移到 firstsession */
        /* 3, 将 secondarySessionq 切为镜像模式*/
        /* 创建镜像 */
        scbClient->OnScreenConnectionChanged(secondarySession->GetScreenId(), ScreenEvent::DISCONNECTED,
            secondarySession->GetRSScreenId(), secondarySession->GetName(), secondarySession->GetIsExtand());
        /* 创建内屏的镜像 */
        displayNode = secondarySession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->RemoveFromTree();
        }
        NodeId nodeId = firstSession->GetDisplayNode() == nullptr ? 0 :firstSession->GetDisplayNode()->GetId();
        secondarySession->ReleaseDisplayNode();
        secondarySession->SetScreenCombination(ScreenCombination::SCREEN_MIRROR);
        secondarySession->setIsExtand(true);
        config = {secondarySession->screenId_, true, nodeId };
        secondarySession->CreateDisplayNode(config);
        TLOGI(WmsLogTag::DMS, "huangji exec switch mirror 2/3/5/8 end");
    } else {
        TLOGE(WmsLogTag::DMS, "huangji param error!");
    }
}

void MultiScreenManager::DofirstExtandChange(sptr<ScreenSession> firstSession, sptr<ScreenSession> secondarySession,
    const std::string& operateType)
{
    TLOGE(WmsLogTag::DMS, "huangji enter");
    sptr<IScreenSessionManagerClient> scbClient = ScreenSessionManager::GetInstance().GetClientProxy();
    if (scbClient == nullptr) {
        return;
    }
    if (operateType == "extand") { // 9 11 13 15
        /* firstSession 设置为主屏*/
        TLOGI(WmsLogTag::DMS, "huangji exec switch extand");
        firstSession->setIsExtand(false);
        firstSession->SetScreenCombination(ScreenCombination::SCREEN_MAIN);
        ScreenSessionManager::GetInstance().SetDefaultScreenId(firstSession->GetScreenId());

        /* secondarySession 设置为扩展屏*/
        secondarySession->setIsExtand(true);
        secondarySession->SetScreenCombination(ScreenCombination::SCREEN_EXTAND);
        TLOGI(WmsLogTag::DMS, "huangji mainScreenId:%{public}" PRIu64", extandScreenId=%{public}" PRIu64, firstSession->GetScreenId(), secondarySession->GetScreenId());
        secondarySession->ScreenExtandChange(firstSession->GetScreenId(), secondarySession->GetScreenId());
        TLOGE(WmsLogTag::DMS, "huangji exec switch extand 9/11/13/15 end");
        /* 接下来是交换主副屏的窗口 需要调整窗口的交换接口 */
    } else if (operateType == "mirror") { //10 16
        /* firstSession 设置为主屏 */
        TLOGE(WmsLogTag::DMS, "huangji exec switch mirror");
        firstSession->setIsExtand(false);
        firstSession->SetScreenCombination(ScreenCombination::SCREEN_MAIN);
        ScreenSessionManager::GetInstance().SetDefaultScreenId(firstSession->GetScreenId());
        TLOGI(WmsLogTag::DMS, "huangji mainScreenId:%{public}" PRIu64", extandScreenId=%{public}" PRIu64, firstSession->GetScreenId(), secondarySession->GetScreenId());
        firstSession->ScreenExtandChange(firstSession->GetScreenId(), secondarySession->GetScreenId());
        /* secondarySession 窗口迁移到 fitstSession 合并两个屏幕的窗口一起到 firstSession */
        /* 创建镜像 */
        scbClient->OnScreenConnectionChanged(secondarySession->GetScreenId(), ScreenEvent::DISCONNECTED,
            secondarySession->GetRSScreenId(), secondarySession->GetName(), secondarySession->GetScreenId());
        /* 创建内屏的镜像 */
        std::shared_ptr<RSDisplayNode> displayNode = secondarySession->GetDisplayNode();
        if (displayNode != nullptr) {
            displayNode->RemoveFromTree();
        }
        NodeId nodeId = firstSession->GetDisplayNode() == nullptr ? 0 :firstSession->GetDisplayNode()->GetId();
        secondarySession->ReleaseDisplayNode();
        secondarySession->SetScreenCombination(ScreenCombination::SCREEN_MIRROR);
        secondarySession->setIsExtand(true);
        RSDisplayNodeConfig config = {secondarySession->screenId_, true, nodeId };
        secondarySession->CreateDisplayNode(config);
        TLOGI(WmsLogTag::DMS, "huangji exec switch mirror 10/16 end");
    } else {
        TLOGE(WmsLogTag::DMS, "huangji param error!");
    }
}
} // namespace OHOS::Rosen
