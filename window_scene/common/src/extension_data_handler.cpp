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

#include "common/include/extension_data_handler.h"

#include <iremote_proxy.h>
#include "interfaces/include/ws_common.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen::Extension {
bool DataHandler::RegisterDataConsumer(DataId dataId, DataConsumerInfo&& consumerInfo)
{
    std::shared_lock lock(mutex_);
    auto it = consumers_.find(dataId);
    if (it != consumers_.end()) {
        // A consumer already exists for this dataId
        TLOGE(WmsLogTag::WMS_UIEXT, "Consumer already exists for dataId: %{public}llu", dataId);
        return false;
    }

    consumers_[dataId] = std::move(consumerInfo);
    return true;
}

void DataHandler::UnregisterDataConsumer(DataId dataId)
{
    std::unique_lock lock(mutex_);
    consumers_.erase(dataId);
    TLOGI(WmsLogTag::WMS_UIEXT, "Unregister consumer for dataId: %{public}llu", dataId);
}
}  // namespace OHOS::Rosen::Extension