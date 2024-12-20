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

#include "data_handler_interface.h"
#include "extension_data_handler.h"
#include "message_parcel.h"
#include "ui_extension/provider_data_hander.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen::Extension {
ProviderDataHandler::ProviderDataHandler(sptr<SessionProxy>&& proxy,
    const std::shared_ptr<AppExecFwk::EventHandler>& eventHandler)
    : DataHandler(eventHandler)
{
    remoteProxy_ = std::move(proxy);
}

DataHandlerErr ProviderDataHandler::SendData(AAFwk::Want& input, AAFwk::Want& reply, const DataTransferConfig& config)
{
    if (remoteProxy_ == nullptr) {
        TLOGE(WmsLogTag::WMS_UIEXT, "failed, %{public}s", config.ToString().c_str());
        return DataHandlerErr::NULL_PTR;
    }

    MessageParcel sendParcel;
    MessageOption option(config.needSyncSend ? MessageOption::TF_SYNC : MessageOption::TF_ASYNC);
    auto err = PrepareData(sendParcel, input, config);
    if (err != DataHandlerErr::OK) {
        return err;
    }

    MessageParcel replyParcel;
    auto ret = remoteProxy_->SendExtensionData(sendParcel, option, replyParcel);
    if (ret != WSError::WS_OK) {
        TLOGE(WmsLogTag::WMS_UIEXT, "failed, %{public}s", config.ToString().c_str());
        return DataHandlerErr::IPC_SEND_FAILED;
    }

    return ParseReply(replyParcel, reply, config);
}
}  // namespace OHOS::Rosen::Extension
