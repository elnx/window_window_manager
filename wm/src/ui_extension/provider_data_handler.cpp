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

#include "extension_data_handler.h"
#include "ui_extension/provider_data_hander.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen::Extension {
ProviderDataHandler::ProviderDataHandler(sptr<SessionProxy>&& proxy) { remoteProxy_ = std::move(proxy); }

bool ProviderDataHandler::SendData(DataId dataId, AAFwk::Want& want, const TransferConfig& config)
{
    if (remoteProxy_ == nullptr) {
        TLOGE(WmsLogTag::WMS_UIEXT, "proxy_ is nullptr, dataId: %{public}llu", dataId);
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option(config.isSync ? MessageOption::TF_SYNC : MessageOption::TF_ASYNC);
    if (!data.WriteInt32(static_cast<uint64_t>(dataId))) {
        TLOGE(WmsLogTag::WMS_UIEXT, "Write dataId failed, dataId: %{public}llu", dataId);
        return false;
    }

    if (!data.WriteParcelable(&want)) {
        TLOGE(WmsLogTag::WMS_UIEXT, "Write want failed, dataId: %{public}llu", dataId);
        return false;
    }

    auto ret = remoteProxy_->SendExtensionData(data, option);
    if (ret != WSError::WS_OK) {
        TLOGE(WmsLogTag::WMS_UIEXT, "SendExtensionData failed, dataId: %{public}llu", dataId);
        return false;
    }

    return false;
}
}  // namespace OHOS::Rosen::Extension
