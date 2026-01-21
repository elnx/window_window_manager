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
#ifndef OHOS_ROSEN_UEA_LIST_CONFIG_H
#define OHOS_ROSEN_UEA_LIST_CONFIG_H
#include <tuple>

#include "ui_effect_controller.h"
#include "ui_effect_controller_client_interface.h"
#include "ui_effect_controller_common.h"
#include "wm_common.h"
#include "wm_single_instance.h"

namespace OHOS::Rosen {
class UeaListConfig {
public:
    virtual ~UeaListConfig() = default;
    virtual std::vector<std::tuple<std::string, std::string, std::string>> GetUeaWhitelistFromCcm();
protected:
    virtual std::optional<std::string> GenUeaWhiteListConfigPath();
    virtual std::optional<std::string> ReadUeaWhiteListConfigFile(std::string& path);
    virtual std::optional<nlohmann::json> ParseUeaWhiteListConfig(std::string& jsonStr)
};
}
#endif