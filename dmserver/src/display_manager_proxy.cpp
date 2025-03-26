/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "display_manager_proxy.h"

#include <cinttypes>
#include <ipc_types.h>
#include <parcel.h>
#include <ui/rs_surface_node.h>
#include "marshalling_helper.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_DISPLAY, "DisplayManagerProxy"};
}

#define DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError) do { \
    if (FAILED(errCode)) { \
        return DMError::DM_ERROR_IPC_FAILED; \
    } \
    return static_cast<DMError>(dmError); \
} while (0)

sptr<DisplayInfo> DisplayManagerProxy::GetDefaultDisplayInfo()
{
    sptr<DisplayInfo> displayInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetDefaultDisplayInfo(displayInfo);
    if (FAILED(errCode) || displayInfo == nullptr) {
        return nullptr;
    }
    return displayInfo;
}

sptr<DisplayInfo> DisplayManagerProxy::GetDisplayInfoById(DisplayId displayId)
{
    sptr<DisplayInfo> displayInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetDisplayInfoById(displayId, displayInfo);
    if (FAILED(errCode) || displayInfo == nullptr) {
        return nullptr;
    }
    return displayInfo;
}

sptr<DisplayInfo> DisplayManagerProxy::GetVisibleAreaDisplayInfoById(DisplayId displayId)
{
    sptr<DisplayInfo> displayInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetVisibleAreaDisplayInfoById(displayId, displayInfo);
    if (FAILED(errCode) || displayInfo == nullptr) {
        return nullptr;
    }
    return displayInfo;
}

sptr<DisplayInfo> DisplayManagerProxy::GetDisplayInfoByScreen(ScreenId screenId)
{
    sptr<DisplayInfo> displayInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetDisplayInfoByScreen(screenId, displayInfo);
    if (FAILED(errCode) || displayInfo == nullptr) {
        return nullptr;
    }
    return displayInfo;
}

ScreenId DisplayManagerProxy::CreateVirtualScreen(VirtualScreenOption virtualOption,
    const sptr<IRemoteObject>& displayManagerAgent)
{
    ErrCode errCode;
    ScreenId screenId = 0;
    if (virtualOption.surface_ && virtualOption.surface_->GetProducer()) {
        errCode = displayManagerIpcProxy_->CreateVirtualScreen(virtualOption, displayManagerAgent, screenId,
            virtualOption.surface_->GetProducer());
    } else {
        errCode = displayManagerIpcProxy_->CreateVirtualScreen(virtualOption, displayManagerAgent, screenId);
    }
    if (FAILED(errCode)) {
        return 0;
    }
    return screenId;
}

DMError DisplayManagerProxy::DestroyVirtualScreen(ScreenId screenId)
{
    ErrCode errCode = displayManagerIpcProxy_->DestroyVirtualScreen(screenId, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetVirtualScreenSurface(ScreenId screenId, sptr<IBufferProducer> surface)
{
    ErrCode errCode = displayManagerIpcProxy_->SetVirtualScreenSurface(screenId, surface, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetOrientation(ScreenId screenId, Orientation orientation)
{
    ErrCode errCode = displayManagerIpcProxy_->SetOrientation(screenId, static_cast<uint32_t>(orientation), dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

std::shared_ptr<Media::PixelMap> DisplayManagerProxy::GetDisplaySnapshot(DisplayId displayId,
    DmErrorCode* errorCode, bool isUseDma)
{
    int32_t errorCodeOut = 0;
    std::shared_ptr<Media::PixelMap> pixelMap;
    ErrCode errCode = displayManagerIpcProxy_->GetDisplaySnapshot(displayId, errorCodeOut, isUseDma, pixelMap);
    if (errorCode != nullptr) {
        *errorCode = static_cast<DmErrorCode>(errorCodeOut);
    }
    if (FAILED(errCode) || pixelMap == nullptr) {
        return nullptr;
    }
    return pixelMap;
}

DMError DisplayManagerProxy::GetScreenSupportedColorGamuts(ScreenId screenId,
    std::vector<ScreenColorGamut>& colorGamuts)
{
    std::vector<uint32_t> colorGamutsOut;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenSupportedColorGamuts(screenId, colorGamutsOut, dmError_);
    for (auto colorGamut : colorGamutsOut) {
        colorGamuts.push_back(static_cast<ScreenColorGamut>(colorGamut));
    }
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::GetScreenColorGamut(ScreenId screenId, ScreenColorGamut& colorGamut)
{
    uint32_t colorGamutOut;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenColorGamut(screenId, colorGamutOut, dmError_);
    colorGamut = static_cast<ScreenColorGamut>(colorGamutOut);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetScreenColorGamut(ScreenId screenId, int32_t colorGamutIdx)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenColorGamut(screenId, colorGamutIdx, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::GetScreenGamutMap(ScreenId screenId, ScreenGamutMap& gamutMap)
{
    uint32_t gamutMapOut;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenGamutMap(screenId, gamutMapOut, dmError_);
    gamutMap = static_cast<ScreenGamutMap>(gamutMapOut);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetScreenGamutMap(ScreenId screenId, ScreenGamutMap gamutMap)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenGamutMap(screenId, static_cast<uint32_t>(gamutMap), dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetScreenColorTransform(ScreenId screenId)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenColorTransform(screenId);
    if (FAILED(errCode)) {
        return DMError::DM_ERROR_IPC_FAILED;
    }
    return DMError::DM_OK;
}

DMError DisplayManagerProxy::GetPixelFormat(ScreenId screenId, GraphicPixelFormat& pixelFormat)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("GetPixelFormat: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("GetPixelFormat: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId))) {
        WLOGFW("GetPixelFormat: WriteUint64 uint64_t failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_GET_PIXEL_FORMAT),
        data, reply, option) != ERR_NONE) {
        WLOGFW("GetPixelFormat: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
        }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    if (ret != DMError::DM_OK) {
        return ret;
    }
    pixelFormat = static_cast<GraphicPixelFormat>(reply.ReadUint32());
    return ret;
}

DMError DisplayManagerProxy::SetPixelFormat(ScreenId screenId, GraphicPixelFormat pixelFormat)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("SetPixelFormat: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("SetPixelFormat: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId)) || !data.WriteInt32(pixelFormat)) {
        WLOGFW("SetPixelFormat: WriteUint64 screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_PIXEL_FORMAT),
        data, reply, option) != ERR_NONE) {
        WLOGFW("SetPixelFormat: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    return static_cast<DMError>(reply.ReadInt32());
}

DMError DisplayManagerProxy::GetSupportedHDRFormats(ScreenId screenId, std::vector<ScreenHDRFormat>& hdrFormats)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("GetSupportedHDRFormats: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("GetSupportedHDRFormats: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId))) {
        WLOGFW("GetSupportedHDRFormats: WriteUint64 screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_GET_SUPPORTED_HDR_FORMAT),
        data, reply, option) != ERR_NONE) {
        WLOGFW("GetSupportedHDRFormats: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    if (ret != DMError::DM_OK) {
        return ret;
    }
    MarshallingHelper::UnmarshallingVectorObj<ScreenHDRFormat>(reply, hdrFormats,
        [](Parcel& parcel, ScreenHDRFormat& hdrFormat) {
            uint32_t value;
            bool res = parcel.ReadUint32(value);
            hdrFormat = static_cast<ScreenHDRFormat>(value);
            return res;
        }
    );
    return ret;
}

DMError DisplayManagerProxy::GetScreenHDRFormat(ScreenId screenId, ScreenHDRFormat& hdrFormat)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("GetScreenHDRFormat: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("GetScreenHDRFormat: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId))) {
        WLOGFW("GetScreenHDRFormat: WriteUint64 uint64_t failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_GET_HDR_FORMAT),
        data, reply, option) != ERR_NONE) {
        WLOGFW("GetScreenHDRFormat: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    if (ret != DMError::DM_OK) {
        return ret;
    }
    hdrFormat = static_cast<ScreenHDRFormat>(reply.ReadUint32());
    return ret;
}

DMError DisplayManagerProxy::SetScreenHDRFormat(ScreenId screenId, int32_t modeIdx)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("SetScreenHDRFormat: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("SetScreenHDRFormat: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId)) || !data.WriteInt32(modeIdx)) {
        WLOGFW("SetScreenHDRFormat: WriteUint64 screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_HDR_FORMAT),
        data, reply, option) != ERR_NONE) {
        WLOGFW("SetScreenHDRFormat: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    return static_cast<DMError>(reply.ReadInt32());
}

DMError DisplayManagerProxy::GetSupportedColorSpaces(ScreenId screenId,
    std::vector<GraphicCM_ColorSpaceType>& colorSpaces)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("GetSupportedColorSpaces: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("GetSupportedColorSpaces: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId))) {
        WLOGFW("GetSupportedColorSpaces: WriteUint64 screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_GET_SUPPORTED_COLOR_SPACE),
        data, reply, option) != ERR_NONE) {
        WLOGFW("GetSupportedColorSpaces: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    if (ret != DMError::DM_OK) {
        return ret;
    }
    MarshallingHelper::UnmarshallingVectorObj<GraphicCM_ColorSpaceType>(reply, colorSpaces,
        [](Parcel& parcel, GraphicCM_ColorSpaceType& color) {
            uint32_t value;
            bool res = parcel.ReadUint32(value);
            color = static_cast<GraphicCM_ColorSpaceType>(value);
            return res;
        }
    );
    return ret;
}

DMError DisplayManagerProxy::GetScreenColorSpace(ScreenId screenId, GraphicCM_ColorSpaceType& colorSpace)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("GetScreenColorSpace: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("GetScreenColorSpace: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId))) {
        WLOGFW("GetScreenColorSpace: WriteUint64 screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_GET_COLOR_SPACE),
        data, reply, option) != ERR_NONE) {
        WLOGFW("GetScreenColorSpace: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    if (ret != DMError::DM_OK) {
        return ret;
    }
    colorSpace = static_cast<GraphicCM_ColorSpaceType>(reply.ReadUint32());
    return ret;
}

DMError DisplayManagerProxy::SetScreenColorSpace(ScreenId screenId, GraphicCM_ColorSpaceType colorSpace)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("SetScreenColorSpace: remote is nullptr");
        return DMError::DM_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFW("SetScreenColorSpace: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUint64(static_cast<uint64_t>(screenId)) || !data.WriteInt32(colorSpace)) {
        WLOGFW("SetScreenColorSpace: Write failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_COLOR_SPACE),
        data, reply, option) != ERR_NONE) {
        WLOGFW("SetScreenColorSpace: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    return static_cast<DMError>(reply.ReadInt32());
}

DMError DisplayManagerProxy::RegisterDisplayManagerAgent(const sptr<IDisplayManagerAgent>& displayManagerAgent,
    DisplayManagerAgentType type)
{
    ErrCode errCode = displayManagerIpcProxy_->RegisterDisplayManagerAgent(displayManagerAgent,
        static_cast<uint32_t>(type), dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::UnregisterDisplayManagerAgent(const sptr<IDisplayManagerAgent>& displayManagerAgent,
    DisplayManagerAgentType type)
{
    ErrCode errCode = displayManagerIpcProxy_->UnregisterDisplayManagerAgent(displayManagerAgent,
        static_cast<uint32_t>(type), dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

bool DisplayManagerProxy::WakeUpBegin(PowerStateChangeReason reason)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("[UL_POWER]WakeUpBegin: remote is nullptr");
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFE("[UL_POWER]WriteInterfaceToken failed");
        return false;
    }
    if (!data.WriteUint32(static_cast<uint32_t>(reason))) {
        WLOGFE("[UL_POWER]Write PowerStateChangeReason failed");
        return false;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_WAKE_UP_BEGIN),
        data, reply, option) != ERR_NONE) {
        WLOGFW("[UL_POWER]SendRequest failed");
        return false;
    }
    return reply.ReadBool();
}

bool DisplayManagerProxy::WakeUpEnd()
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->WakeUpEnd(isSucc);
    return isSucc;
}

bool DisplayManagerProxy::SuspendBegin(PowerStateChangeReason reason)
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SuspendBegin(static_cast<uint32_t>(reason), isSucc);
    return isSucc;
}

bool DisplayManagerProxy::SuspendEnd()
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SuspendEnd(isSucc);
    return isSucc;
}

bool DisplayManagerProxy::SetScreenPowerForAll(ScreenPowerState state, PowerStateChangeReason reason)
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SetScreenPowerForAll(static_cast<uint32_t>(state), static_cast<uint32_t>(reason),
        isSucc);
    return isSucc;
}

bool DisplayManagerProxy::SetSpecifiedScreenPower(ScreenId screenId, ScreenPowerState state, PowerStateChangeReason reason)
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SetSpecifiedScreenPower(screenId, static_cast<uint32_t>(state),
        static_cast<uint32_t>(reason), isSucc);
    return isSucc;
}

ScreenPowerState DisplayManagerProxy::GetScreenPower(ScreenId dmsScreenId)
{
    uint32_t screenPowerState;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenPower(dmsScreenId, screenPowerState);
    if (FAILED(errCode)) {
        return ScreenPowerState::INVALID_STATE;
    }
    return static_cast<ScreenPowerState>(screenPowerState);
}

bool DisplayManagerProxy::SetDisplayState(DisplayState state)
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SetDisplayState(static_cast<uint32_t>(state), isSucc);
    return isSucc;
}

DisplayState DisplayManagerProxy::GetDisplayState(DisplayId displayId)
{
    uint32_t displayState;
    ErrCode errCode = displayManagerIpcProxy_->GetDisplayState(displayId, displayState);
    if (FAILED(errCode)) {
        return DisplayState::UNKNOWN;
    }
    return static_cast<DisplayState>(displayState);
}

bool DisplayManagerProxy::TryToCancelScreenOff()
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->TryToCancelScreenOff(isSucc);
    return isSucc;
}

std::vector<DisplayId> DisplayManagerProxy::GetAllDisplayIds()
{
    std::vector<DisplayId> displayIds;
    (void)displayManagerIpcProxy_->GetAllDisplayIds(displayIds);
    return displayIds;
}

sptr<CutoutInfo> DisplayManagerProxy::GetCutoutInfo(DisplayId displayId)
{
    sptr<CutoutInfo> cutoutInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetCutoutInfo(displayId, cutoutInfo);
    if (FAILED(errCode) || cutoutInfo == nullptr) {
        return nullptr;
    }
    return cutoutInfo;
}

DMError DisplayManagerProxy::AddSurfaceNodeToDisplay(DisplayId displayId,
    std::shared_ptr<class RSSurfaceNode>& surfaceNode, bool onTop)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("AddSurfaceNodeToDisplay: remote is nullptr");
        return DMError::DM_ERROR_IPC_FAILED;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFE("WriteInterfaceToken failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (!data.WriteUint64(displayId)) {
        WLOGFE("write displayId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (surfaceNode == nullptr || !surfaceNode->Marshalling(data)) {
        WLOGFE("Write windowProperty failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_ADD_SURFACE_NODE),
        data, reply, option) != ERR_NONE) {
        WLOGFW("Send request failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadUint32());
    return ret;
}

DMError DisplayManagerProxy::RemoveSurfaceNodeFromDisplay(DisplayId displayId,
    std::shared_ptr<class RSSurfaceNode>& surfaceNode)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("RemoveSurfaceNodeFromDisplay: remote is nullptr");
        return DMError::DM_ERROR_IPC_FAILED;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFE("WriteInterfaceToken failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (!data.WriteUint64(displayId)) {
        WLOGFE("write displayId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (surfaceNode == nullptr || !surfaceNode->Marshalling(data)) {
        WLOGFE("Write windowProperty failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_REMOVE_SURFACE_NODE),
        data, reply, option) != ERR_NONE) {
        WLOGFW("Send request failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadUint32());
    return ret;
}

DMError DisplayManagerProxy::HasPrivateWindow(DisplayId displayId, bool& hasPrivateWindow)
{
    ErrCode errCode = displayManagerIpcProxy_->HasPrivateWindow(displayId, hasPrivateWindow, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

void DisplayManagerProxy::NotifyDisplayEvent(DisplayEvent event)
{
    (void)displayManagerIpcProxy_->NotifyDisplayEvent(static_cast<uint32_t>(event));
}

bool DisplayManagerProxy::SetFreeze(std::vector<DisplayId> displayIds, bool isFreeze)
{
    bool isSucc = false;
    (void)displayManagerIpcProxy_->SetFreeze(displayIds, isFreeze, isSucc);
    return isSucc;
}

DMError DisplayManagerProxy::MakeMirror(ScreenId mainScreenId, std::vector<ScreenId> mirrorScreenId,
                                        ScreenId& screenGroupId)
{
    ErrCode errCode = displayManagerIpcProxy_->MakeMirror(mainScreenId, mirrorScreenId, screenGroupId, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::StopMirror(const std::vector<ScreenId>& mirrorScreenIds)
{
    ErrCode errCode = displayManagerIpcProxy_->StopMirror(mirrorScreenIds, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

sptr<ScreenInfo> DisplayManagerProxy::GetScreenInfoById(ScreenId screenId)
{
    sptr<ScreenInfo> screenInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenInfoById(screenId, screenInfo);
    if (FAILED(errCode) || screenInfo == nullptr) {
        return nullptr;
    }
    return screenInfo;
}

sptr<ScreenGroupInfo> DisplayManagerProxy::GetScreenGroupInfoById(ScreenId screenId)
{
    sptr<ScreenGroupInfo> screenGroupInfo;
    ErrCode errCode = displayManagerIpcProxy_->GetScreenGroupInfoById(screenId, screenGroupInfo);
    if (FAILED(errCode) || screenGroupInfo == nullptr) {
        return nullptr;
    }
    return screenGroupInfo;
}

DMError DisplayManagerProxy::GetAllScreenInfos(std::vector<sptr<ScreenInfo>>& screenInfos)
{
    ErrCode errCode = displayManagerIpcProxy_->GetAllScreenInfos(screenInfos, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::MakeExpand(std::vector<ScreenId> screenId, std::vector<Point> startPoint,
                                        ScreenId& screenGroupId)
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        WLOGFW("MakeExpand: remote is null");
        return DMError::DM_ERROR_IPC_FAILED;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        WLOGFE("MakeExpand: WriteInterfaceToken failed");
        return DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED;
    }
    if (!data.WriteUInt64Vector(screenId)) {
        WLOGFE("MakeExpand: write screenId failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (!MarshallingHelper::MarshallingVectorObj<Point>(data, startPoint, [](Parcel& parcel, const Point& point) {
            return parcel.WriteInt32(point.posX_) && parcel.WriteInt32(point.posY_);
        })) {
        WLOGFE("MakeExpand: write startPoint failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_MAKE_EXPAND),
        data, reply, option) != ERR_NONE) {
        WLOGFE("MakeExpand: SendRequest failed");
        return DMError::DM_ERROR_IPC_FAILED;
    }
    DMError ret = static_cast<DMError>(reply.ReadInt32());
    screenGroupId = static_cast<ScreenId>(reply.ReadUint64());
    return ret;
}

DMError DisplayManagerProxy::StopExpand(const std::vector<ScreenId>& expandScreenIds)
{
    ErrCode errCode = displayManagerIpcProxy_->StopExpand(expandScreenIds, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

void DisplayManagerProxy::RemoveVirtualScreenFromGroup(std::vector<ScreenId> screens)
{
    (void)displayManagerIpcProxy_->RemoveVirtualScreenFromGroup(screens);
}

DMError DisplayManagerProxy::SetScreenActiveMode(ScreenId screenId, uint32_t modeId)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenActiveMode(screenId, modeId, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetVirtualPixelRatio(ScreenId screenId, float virtualPixelRatio)
{
    ErrCode errCode = displayManagerIpcProxy_->SetVirtualPixelRatio(screenId, virtualPixelRatio, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetResolution(ScreenId screenId, uint32_t width, uint32_t height, float virtualPixelRatio)
{
    ErrCode errCode = displayManagerIpcProxy_->SetResolution(screenId, width, height, virtualPixelRatio, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::GetDensityInCurResolution(ScreenId screenId, float& virtualPixelRatio)
{
    ErrCode errCode = displayManagerIpcProxy_->GetDensityInCurResolution(screenId, virtualPixelRatio, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::IsScreenRotationLocked(bool& isLocked)
{
    ErrCode errCode = displayManagerIpcProxy_->IsScreenRotationLocked(isLocked, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetScreenRotationLocked(bool isLocked)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenRotationLocked(isLocked, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::SetScreenRotationLockedFromJs(bool isLocked)
{
    ErrCode errCode = displayManagerIpcProxy_->SetScreenRotationLockedFromJs(isLocked, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::ResizeVirtualScreen(ScreenId screenId, uint32_t width, uint32_t height)
{
    ErrCode errCode = displayManagerIpcProxy_->ResizeVirtualScreen(screenId, width, height, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

DMError DisplayManagerProxy::MakeUniqueScreen(const std::vector<ScreenId>& screenIds,
    std::vector<DisplayId>& displayIds)
{
    ErrCode errCode = displayManagerIpcProxy_->MakeUniqueScreen(screenIds, displayIds, dmError_);
    DISPLAY_MANAGER_PROXY_CHECK_RETURN(errCode, dmError_);
}

std::vector<DisplayPhysicalResolution> DisplayManagerProxy::GetAllDisplayPhysicalResolution()
{
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        TLOGE(WmsLogTag::DMS, "remote is nullptr");
        return std::vector<DisplayPhysicalResolution> {};
    }
    MessageOption option;
    MessageParcel reply;
    MessageParcel data;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        TLOGE(WmsLogTag::DMS, "WriteInterfaceToken failed");
        return std::vector<DisplayPhysicalResolution> {};
    }
    if (remote->SendRequest(static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_GET_ALL_PHYSICAL_DISPLAY_RESOLUTION),
        data, reply, option) != ERR_NONE) {
        TLOGE(WmsLogTag::DMS, "SendRequest failed");
        return std::vector<DisplayPhysicalResolution> {};
    }
    std::vector<DisplayPhysicalResolution> allPhysicalSize;
    int32_t displayInfoSize = 0;
    bool readRet = reply.ReadInt32(displayInfoSize);
    if (!readRet || displayInfoSize <= 0) {
        TLOGE(WmsLogTag::DMS, "read failed");
        return std::vector<DisplayPhysicalResolution> {};
    }
    for (int32_t i = 0; i < displayInfoSize; i++) {
        DisplayPhysicalResolution physicalItem;
        physicalItem.foldDisplayMode_ = static_cast<FoldDisplayMode>(reply.ReadUint32());
        physicalItem.physicalWidth_ = reply.ReadUint32();
        physicalItem.physicalHeight_ = reply.ReadUint32();
        allPhysicalSize.emplace_back(physicalItem);
    }
    return allPhysicalSize;
}
} // namespace OHOS::Rosen
