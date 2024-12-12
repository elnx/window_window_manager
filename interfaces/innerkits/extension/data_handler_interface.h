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

#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <shared_mutex>
#include <unordered_map>

namespace OHOS::AAFwk {
class Want;
class WantParams;
}  // namespace OHOS::AAFwk

namespace OHOS::Rosen {
namespace Extension {
struct TransferConfig {
    bool isBigData { false };
    bool isSync { false };
};

enum class DataId : uint64_t {
    BASE = 0,
    END,
};

using DataConsumerFunc = std::function<void(DataId id, AAFwk::Want& want)>;
struct DataConsumerInfo {
    DataConsumerFunc func;
    bool needSyncConsume { false };
};

class IDataHandler {
public:
    IDataHandler() = default;
    virtual ~IDataHandler() = default;
    
    virtual bool SendData(DataId dataId, AAFwk::Want& want, const TransferConfig& config) = 0;
    virtual bool RegisterDataConsumer(DataId dataId, DataConsumerInfo&& consumerInfo) = 0;
    virtual void UnregisterDataConsumer(DataId dataId) = 0;
};
}  // namespace Extension
}  // namespace OHOS::Rosen
