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
#include "uea_list_config.h"
#include <fstream>
#include <sstream>
#include <optional>
#include "config_policy_utils.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen {
constexpr int32_t MAX_FILE_SIZE = 2 * 1024 * 1024;
const std::string DEFAULT_UEA_CONFIG_FILE_PATH = "etc/window/uea_whitelist.json";

std::optional<std::string> UeaListConfig::GenUeaWhiteListConfigPath()
{
    char buf[MAX_PATH_LEN + 1] = {0};
    char* configPath = GetOneCfgFile(DEFAULT_UEA_CONFIG_FILE_PATH.c_str(), buf, MAX_PATH_LEN);
    if (configPath == nullptr || configPath[0] == '\0' || strlen(configPath) > MAX_PATH_LEN) {
        TLOGE(WmsLogTag::WMS_UIEXT, "Failed to get UEA whitelist configuration file path");
        return std::nullopt;
    }
    TLOGI(WmsLogTag::WMS_UIEXT, "Read the UEA whitelist configuration file path succeeded.");
    return std::string(configPath);
}

std::optional<std::string> UeaListConfig::ReadUeaWhiteListConfigFile(std::string& path)
{
    std::error_code ec;
    bool exists = std::filesystem::exists(path, ec);
    // check file permission
    if (ec) {
        TLOGE(WmsLogTag::WMS_UIEXT, "No permission to read the UEA whitelist configuration file.");
        return std::nullopt;
    }
    if (!exists) {
        TLOGE(WmsLogTag::WMS_UIEXT, "The UEA whitelist configuration file does not exists.");
        return std::nullopt;
    }
    // check file size
    auto file_size = std::filesystem::file_size(path, ec);
    if (ec) {
        TLOGE(WmsLogTag::WMS_UIEXT, "No permission to read the UEA whitelist configuration file size.");
        return std::nullopt;
    }
    if (file_size > MAX_FILE_SIZE) {
        TLOGE(WmsLogTag::WMS_UIEXT, "UEA whitelist configuration file is too large.");
        return std::nullopt;
    }
    // read the file content into a string
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        TLOGE(WmsLogTag::WMS_UIEXT, "Failed to open the UEA whitelist configuration file.");
        return std::nullopt;
    }
    std::string content(file_size, '\0');
    if (!file.read(content.data(), file_size)) {
        // check if file read completely
        if (file.gcount() != file_size) {
            TLOGE(WmsLogTag::WMS_UIEXT, "Imcomplete read: expected %{public}d, got %{public}d.",
                static_cast<int>(file_size), static_cast<int>(file.gcount()));
            return std::nullopt;
        }
    }
    TLOGI(WmsLogTag::WMS_UIEXT, "Read the UEA whitelist configuration file succeeded.");
    return content;
}

std::optional<nlohmann::json> UeaListConfig::ParseUeaWhiteListConfig(std::string& jsonStr)
{
    nlohmann::json jsonArr = nlohmann::json::parse(jsonStr, nullptr, false);
    if (jsonArr.is_discarded() || !jsonArr.is_array()) {
        TLOGE(WmsLogTag::WMS_UIEXT, "Failed to parse the UEA whitelist configuration file. error: %{public}s",
            jsonArr.dump().c_str());
        return std::nullopt;
    }
    TLOGI(WmsLogTag::WMS_UIEXT, "Parse the UEA whitelist configuration file succeeded. with %{public}d elements",
        static_cast<int>(jsonArr.size()));
    return jsonArr;
}

std::vector<std::tuple<std::string, std::string, std::string>> UeaListConfig::GetUeaWhitelistFromCcm()
{
    std::vector<std::tuple<std::string, std::string, std::string>> whitelist;
    auto path = GenUeaWhiteListConfigPath();
    if (!path.has_value()) {
        return whitelist;
    }
    auto jsonStr = ReadUeaWhiteListConfigFile(path.value());
    if (!jsonStr.has_value()) {
        return whitelist;
    }
    auto jsonArr = ParseUeaWhiteListConfig(jsonStr.value());
    if (!jsonArr.has_value()) {
        return whitelist;
    }
    for (const auto& item : jsonArr.value()) {
        // check field necessary
        if (!item.contains("bundleName") || !item.contains("abilityName") || !item.contains("moduleName")) {
            continue;
        }
        whitelist.push_back({item["bundleName"].get<std::string>(),
            item["abilityName"].get<std::string>(),
            item["moduleName"].get<std::string>()});
    }
    TLOGI(WmsLogTag::WMS_UIEXT, "Load the UEA whitelist configuration file succeeded. with %{public}d elements",
        static_cast<int>(whitelist.size()));
    return whitelist;
}

}