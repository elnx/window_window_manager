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

#include "screen_session_manager_extension.h"
#include "screen_session.h"
#include "screen_session_manager.h"
#include <csignal>
#include <cstdint>
#include <ctime>
#include <iomanip>
#include <string_ex.h>
#include <unique_fd.h>
#include <unordered_set>
#include "input_manager.h"

#include <hitrace_meter.h>
#ifdef DEVICE_STATUS_ENABLE
#include <interaction_manager.h>
#endif // DEVICE_STATUS_ENABLE
#include <hisysevent.h>
#include <input_manager.h>
#include <ipc_skeleton.h>
#include <parameter.h>
#include <parameters.h>
#include <privacy_kit.h>
#include <screen_power_utils.h>
#include <system_ability_definition.h>
#include <transaction/rs_interfaces.h>
#include <xcollie/watchdog.h>

#include "dm_common.h"
#include "fold_screen_state_internel.h"
#ifdef WM_MULTI_SCREEN_ENABLE
#include "multi_screen_change_utils.h"
#include "multi_screen_manager.h"
#include "multi_screen_power_change_manager.h"
#endif
#include "connection/screen_cast_connection.h"
#include "connection/screen_snapshot_picker_connection.h"
#include "dms_xcollie.h"
#include "mock_session_manager_service.h"
#include "param_update/param_update_helper.h"
#include "permission.h"
#include "pipeline/rs_node_map.h"
#include "publish/screen_session_publish.h"
#include "rs_adapter.h"
#include "scene_board_judgement.h"
#include "screen_cache.h"
#include "screen_rotation_property.h"
#include "screen_scene_config.h"
#include "screen_sensor_connector.h"
#include "screen_sensor_plugin.h"
#include "screen_session_dumper.h"
#include "screen_setting_helper.h"
#include "session_permission.h"
#include "surface_capture_future.h"
#include "sys_cap_util.h"
#include "window_manager_hilog.h"
#ifdef POWERMGR_DISPLAY_MANAGER_ENABLE
#include <display_power_mgr_client.h>
#endif
#ifdef FOLD_ABILITY_ENABLE
#include "fold_screen_controller/secondary_fold_sensor_manager.h"
#include "fold_screen_controller/super_fold_policy.h"
#include "fold_screen_controller/super_fold_sensor_manager.h"
#include "fold_screen_controller/super_fold_state_manager.h"
#endif
#include "screen_aod_plugin.h"
#include "wm_single_instance.h"

using namespace OHOS::Rosen;
using OHOS::sptr;
const int32_t PRODUCT_CODE_SIZE = 4;

sptr<ScreenSession> 
    PcScreenBehavior::GetPhysicalScreenSession(ScreenId screenId, ScreenId defScreenId, ScreenProperty property)
{
    TLOGI(WmsLogTag::DMS, "PC: Creating physical screen session %{public}lu", screenId);
    ScreenSessionConfig config = {
        .screenId = screenId,
        .rsId = screenId,
        .defaultScreenId = defScreenId,
        .property = property,
    };
    return new ScreenSession(config, ScreenSessionReason::CREATE_SESSION_FOR_REAL);
}

sptr<ScreenSession> 
    PcScreenBehavior::GetPhysicalScreenSession(ScreenId screenId) const
{
    TLOGI(WmsLogTag::DMS, "GetPhysicalScreenSession is not supported on pc");
    return nullptr;
}
void PcScreenBehavior::FreeDisplayMirrorNodeInner(const sptr<ScreenSession> mirrorSession)
{
    if (mirrorSession == nullptr) {
        TLOGI(WmsLogTag::DMS, "mirrorSession is null");
        return;
    }
    {
        std::shared_ptr<RSDisplayNode> displayNode = mirrorSession->GetDisplayNode();
        if (displayNode == nullptr) {
            TLOGI(WmsLogTag::DMS, "displayNode is null");
            return;
        }
        displayNode->RemoveFromTree();
        mirrorSession->ReleaseDisplayNode();
    }
    TLOGI(WmsLogTag::DMS, "free displayNode on pc");
    RSTransactionAdapter::FlushImplicitTransaction(mirrorSession->GetRSUIContext());
}

void PcScreenBehavior::OnScreenChange(ScreenId screenId, ScreenEvent screenEvent, ScreenChangeReason reason)
{
    if (reason == ScreenChangeReason::HWCDEAD) {
        NotifyAbnormalScreenConnectChange(screenId);
        TLOGW(WmsLogTag::DMS,
              "screenId: %{public}" PRIu64 " ScreenChangeReason: %{public}d",
              screenId,
              static_cast<int>(reason));
        return;
    }
    OnScreenChangeForPC(screenId, screenEvent, reason);
}

void PcScreenBehavior::GetAndMergeEdidInfo(sptr<ScreenSession> screenSession)
{
    ScreenId screenId = screenSession->GetScreenId();
    struct BaseEdid edid;
    if (!GetEdid(screenId, edid)) {
        TLOGE(WmsLogTag::DMS, "get EDID failed.");
        return;
    }
    std::string serialNumber = ConvertEdidToString(edid);
    screenSession->SetSerialNumber(serialNumber);
    if (!edid.displayProductName_.empty()) {
        screenSession->SetName(edid.displayProductName_);
    } else {
        std::string productCodeStr;
        std::string connector = "-";
        std::ostringstream oss;
        oss << std::hex << std::uppercase << std::setw(PRODUCT_CODE_SIZE) << std::setfill('0') << edid.productCode_;
        productCodeStr = oss.str();
        screenSession->SetName(edid.manufacturerName_ + connector + productCodeStr);
    }
}

void PcScreenBehavior::HandleScreenConnectEvent(sptr<ScreenSession> screenSession, 
    ScreenId screenId, ScreenEvent screenEvent)
{
    bool phyMirrorEnable = IsDefaultMirrorMode(screenId);
    HandlePhysicalMirrorConnect(screenSession, phyMirrorEnable);
    auto clientProxy = GetClientProxy();
#ifdef FOLD_ABILITY_ENABLE
    if (FoldScreenStateInternel::IsSuperFoldDisplayDevice()) {
        SuperFoldStateManager::GetInstance().RefreshExternalRegion();
    }
    if (foldScreenController_ != nullptr) {
        if ((screenId == 0 || (screenId == SCREEN_ID_MAIN && isCoordinationFlag_ == true)) && clientProxy) {
            TLOGW(WmsLogTag::DMS,"event: connect %{public}" PRIu64 ", %{public}" PRIu64", "
                  "name=%{public}s",screenId, screenSession->GetRSScreenId(), screenSession->GetName().c_str());
            clientProxy->OnScreenConnectionChanged(GetSessionOption(screenSession, screenId), screenEvent);
        }
        return;
    }
#endif
    if (clientProxy) {
        {
            std::unique_lock<std::mutex> lock(displayAddMutex_);
            needWaitAvailableArea_ = true;
        }
        clientProxy->OnScreenConnectionChanged(GetSessionOption(screenSession, screenId), screenEvent);
        sptr<ScreenSession> internalSession = GetInternalScreenSession();
        if (!RecoverRestoredMultiScreenMode(screenSession)) {
            SetMultiScreenDefaultRelativePosition();
            ReportHandleScreenEvent(ScreenEvent::CONNECTED, ScreenCombination::SCREEN_EXTEND);
        }
        sptr<ScreenSession> newInternalSession = GetInternalScreenSession();
        if (newInternalSession != nullptr && internalSession != nullptr &&
            internalSession->GetScreenId() != newInternalSession->GetScreenId()) {
            TLOGW(WmsLogTag::DMS, "main screen changed, reset screenSession.");
            screenSession = internalSession;
        }
        SetExtendedScreenFallbackPlan(screenSession->GetScreenId());
    }
    if (phyMirrorEnable) {
        NotifyScreenConnected(screenSession->ConvertToScreenInfo());
        // when display add, need wait update available area, ensure display info is accurate
        WaitUpdateAvailableAreaForPc();
        NotifyDisplayCreate(screenSession->ConvertToDisplayInfo());
    }
    TLOGW(WmsLogTag::DMS, "connect end. ScreenId: %{public}" PRIu64, screenId);
}

DMError PcScreenBehavior::GetDisplayCapability(std::string& capabilitInfo)
{
    if (isFoldDevice) {
        if (FoldScreenStateInternel::IsSecondaryDisplayFoldDevice()) {
            return GetSecondaryDisplayCapability(capabilitInfo);
        }
        return GetFoldableDeviceCapability(capabilitInfo);
    }
    if (FoldScreenStateInternel::IsSuperFoldDisplayDevice()) {
        return GetSuperFoldCapability(capabilitInfo);
    }

    std::vector<std::string> orientation = ORIENTATION_DEFAULT;
    if (!FoldScreenStateInternel::IsSuperFoldDisplayDevice()) {
        orientation = { "1", "0", "3", "2" };
    }
    nlohmann::ordered_json jsonDisplayCapabilityList;
    jsonDisplayCapabilityList["capability"] = nlohmann::json::array();
    nlohmann::ordered_json capabilityInfo = GetCapabilityJson(FoldStatus::UNKNOWN, FoldDisplayMode::UNKNOWN,
        ROTATION_DEFAULT, orientation);
    jsonDisplayCapabilityList["capability"].push_back(std::move(capabilityInfo));

    capabilitInfo = jsonDisplayCapabilityList.dump();
    return DMError::DM_OK;
}

sptr<ScreenSession> ScreenSessionManager::GetOrCreateScreenSession(ScreenId screenId)
{
    TLOGW(WmsLogTag::DMS, "ENTER. ScreenId: %{public}" PRIu64 "", screenId);
    sptr<ScreenSession> screenSession = GetScreenSession(screenId);
    if (screenSession) {
        TLOGW(WmsLogTag::DMS, "screenSession Exist ScreenId: %{public}" PRIu64, screenId);
        return screenSession;
    }
    std::lock_guard<std::recursive_mutex> lock_phy(phyScreenPropMapMutex_);
    if (phyScreenPropMap_.size() > 1) {
        // pc is none, pad&&phone is mirror
        TLOGW(WmsLogTag::DMS, "Only Support one External screen.");
        return nullptr;
    }
    screenIdManager_.UpdateScreenId(screenId, screenId);

    ScreenProperty property;
    CreateScreenProperty(screenId, property);
    TLOGW(WmsLogTag::DMS, "call create screen property end");
    screenEventTracker_.RecordEvent("CreateScreenProperty by rsInterface success.");
    {
        std::lock_guard<std::recursive_mutex> lock_phy(phyScreenPropMapMutex_);
        phyScreenPropMap_[screenId] = property;
    }

    if (HandleFoldScreenSessionCreate(screenId) == false) {
        return nullptr;
    }

    sptr<ScreenSession> session = GetScreenSessionInner(screenId, property);
    if (session == nullptr) {
        TLOGE(WmsLogTag::DMS, "get screen session fail ScreenId: %{public}" PRIu64, screenId);
        return session;
    }
    session->RegisterScreenChangeListener(this);
    InitExtendScreenDensity(session, property);
    InitAbstractScreenModesInfo(session);
    session->groupSmsId_ = 1;
    {
        std::lock_guard<std::recursive_mutex> lock(screenSessionMapMutex_);
        screenSessionMap_[screenId] = session;
    }
    SetMultiScreenFrameControl();
    screenEventTracker_.RecordEvent("create screen session success.");
    SetHdrFormats(GetPhyScreenId(screenId), session);
    SetColorSpaces(GetPhyScreenId(screenId), session);
    SetSupportedRefreshRate(session);
    if (session->GetFakeScreenSession() != nullptr) {
        std::vector<uint32_t> supportedRefreshRateFake = session->GetSupportedRefreshRate();
        sptr<ScreenSession> screenSessionFake = session->GetFakeScreenSession();
        screenSessionFake->SetSupportedRefreshRate(std::move(supportedRefreshRateFake));
    }
    RegisterRefreshRateChangeListener();
    TLOGW(WmsLogTag::DMS, "CreateScreenSession success. ScreenId: %{public}" PRIu64 "", screenId);
    return session;
}