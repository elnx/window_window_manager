/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "screen_setting_helper.h"

#include <cerrno>
#include <parameters.h>

#include "screen_session_manager/include/screen_session_manager.h"
#include "setting_provider.h"
#include "system_ability_definition.h"
#include "window_manager_hilog.h"
#include "fold_screen_state_internel.h"
#include "fold_screen_controller/super_fold_state_manager.h"

namespace OHOS {
namespace Rosen {
sptr<SettingObserver> ScreenSettingHelper::dpiObserver_;
sptr<SettingObserver> ScreenSettingHelper::brightnessObserver_;
sptr<SettingObserver> ScreenSettingHelper::castObserver_;
sptr<SettingObserver> ScreenSettingHelper::rotationObserver_;
sptr<SettingObserver> ScreenSettingHelper::wireCastObserver_;
sptr<SettingObserver> ScreenSettingHelper::extendScreenDpiObserver_;
sptr<SettingObserver> ScreenSettingHelper::duringCallStateObserver_;
sptr<SettingObserver> ScreenSettingHelper::resolutionEffectObserver_;
sptr<SettingObserver> ScreenSettingHelper::correctionExemptionListObserver_;
constexpr int32_t PARAM_NUM_TEN = 10;
constexpr uint32_t EXPECT_ACTIVE_MODE_SIZE = 4;
constexpr uint32_t EXPECT_SCREEN_MODE_SIZE = 2;
constexpr uint32_t EXPECT_RELATIVE_POSITION_SIZE = 3;
constexpr uint32_t VALID_MULTI_SCREEN_INFO_SIZE = 5;
constexpr uint32_t INDEX_SCREEN_INFO = 0;
constexpr uint32_t INDEX_SCREEN_MODE = 1;
constexpr uint32_t INDEX_FIRST_RELATIVE_POSITION = 2;
constexpr uint32_t INDEX_SECOND_RELATIVE_POSITION = 3;
constexpr uint32_t INDEX_THREE_ACTIVE_MODE_ID = 4;
constexpr uint32_t DATA_INDEX_ZERO = 0;
constexpr uint32_t DATA_INDEX_ONE = 1;
constexpr uint32_t DATA_INDEX_TWO = 2;
constexpr uint32_t DATA_INDEX_THERE = 3;
constexpr uint32_t SCREEN_MAIN_IN_DATA = 0;
constexpr uint32_t SCREEN_MIRROR_IN_DATA = 1;
constexpr uint32_t SCREEN_EXTEND_IN_DATA = 2;
constexpr ScreenId RS_ID_INTERNAL = 0;
constexpr uint32_t EXTEND_SCREEN_DPI_LEVEL_NEG_ONE = -1;
constexpr uint32_t EXTEND_SCREEN_DPI_LEVEL_ZERO = 0;
constexpr uint32_t EXTEND_SCREEN_DPI_LEVEL_ONE = 1;
constexpr float EXTEND_SCREEN_DPI_NEG_ONE_PARAMETER = 0.7f;
constexpr float EXTEND_SCREEN_DPI_ZERO_PARAMETER = 0.85f;
constexpr float EXTEND_SCREEN_DPI_ONE_PARAMETER = 1.00f;
const std::string SCREEN_SHAPE = system::GetParameter("const.window.screen_shape", "0:0");
constexpr int32_t INDEX_EXTEND_SCREEN_DPI_POSITION = -1;
const std::string ENABLE_RESOLUTION_EFFECT = "1";
constexpr int32_t EXPECT_SCREEN_RESOLUTION_EFFECT_SIZE = 2;
constexpr int32_t INDEX_SCREEN_RESOLUTION_EFFECT_SN = 0;
constexpr int32_t INDEX_SCREEN_RESOLUTION_EFFECT_EN = 1;

void ScreenSettingHelper::RegisterSettingDpiObserver(SettingObserver::UpdateFunc func)
{
    if (dpiObserver_) {
        TLOGD(WmsLogTag::DMS, "setting dpi observer is registered");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    dpiObserver_ = provider.CreateObserver(SETTING_DPI_KEY, func);
    if (dpiObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
    }
    ErrCode ret = provider.RegisterObserver(dpiObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        dpiObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnregisterSettingDpiObserver()
{
    if (dpiObserver_ == nullptr) {
        TLOGD(WmsLogTag::DMS, "dpiObserver_ is nullptr");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = provider.UnregisterObserver(dpiObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    dpiObserver_ = nullptr;
}

bool ScreenSettingHelper::GetSettingDpi(uint32_t& dpi, const std::string& key)
{
    return GetSettingValue(dpi, key);
}

void ScreenSettingHelper::RegisterSettingBrightnessObserver(SettingObserver::UpdateFunc func)
{
    if (brightnessObserver_) {
        TLOGD(WmsLogTag::WMS_ATTRIBUTE, "setting Brightness observer is registered");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(WINDOW_MANAGER_SERVICE_ID);
    brightnessObserver_ = provider.CreateObserver(SETTING_BRIGHTNESS_KEY, func);
    if (brightnessObserver_ == nullptr) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "create observer failed");
        return;
    }
    ErrCode ret = provider.RegisterObserver(brightnessObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "failed, ret=%{public}d", ret);
        brightnessObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnregisterSettingBrightnessObserver()
{
    if (brightnessObserver_ == nullptr) {
        TLOGD(WmsLogTag::WMS_ATTRIBUTE, "brightnessObserver_ is nullptr");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(WINDOW_MANAGER_SERVICE_ID);
    ErrCode ret = provider.UnregisterObserver(brightnessObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "failed, ret=%{public}d", ret);
        return;
    }
    brightnessObserver_ = nullptr;
}

bool ScreenSettingHelper::GetSettingBrightnessMode(
    std::string& brightnessMode, const std::string& key)
{
    return GetSettingValue(key, brightnessMode);
}

bool ScreenSettingHelper::GetSettingValue(uint32_t& value, const std::string& key)
{
    SettingProvider& settingData = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    int32_t getValue;
    ErrCode ret = settingData.GetIntValue(key, getValue);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    value = static_cast<uint32_t>(getValue);
    return true;
}

// LCOV_EXCL_START
bool ScreenSettingHelper::GetSettingValue(const std::string& key, std::string& value)
{
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    std::string getValue = "";
    ErrCode ret = provider.GetStringValue(key, getValue);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    value = getValue;
    return true;
}

bool ScreenSettingHelper::SetSettingValue(const std::string& key, uint32_t value)
{
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = provider.PutIntValue(key, value, false);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return false;
    }
    return true;
}

bool ScreenSettingHelper::SetSettingValue(const std::string& key, const std::string& value)
{
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = provider.PutStringValue(key, value, false);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return false;
    }
    return true;
}
// LCOV_EXCL_STOP

bool ScreenSettingHelper::SetSettingDefaultDpi(uint32_t& dpi, const std::string& key)
{
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = provider.PutIntValue(key, dpi, false);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "put int value failed, ret=%{public}d", ret);
        return false;
    }
    return true;
}

// LCOV_EXCL_START
void ScreenSettingHelper::RegisterSettingCastObserver(SettingObserver::UpdateFunc func)
{
    if (castObserver_) {
        TLOGD(WmsLogTag::DMS, "setting cast observer is registered");
        return;
    }
    SettingProvider& castProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    castObserver_ = castProvider.CreateObserver(SETTING_CAST_KEY, func);
    if (castObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
    }
    ErrCode ret = castProvider.RegisterObserver(castObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        castObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnregisterSettingCastObserver()
{
    if (castObserver_ == nullptr) {
        TLOGD(WmsLogTag::DMS, "castObserver_ is nullptr");
        return;
    }
    SettingProvider& castProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = castProvider.UnregisterObserver(castObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    castObserver_ = nullptr;
}

bool ScreenSettingHelper::GetSettingCast(bool& enable, const std::string& key)
{
    SettingProvider& castProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = castProvider.GetBoolValue(key, enable);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    return true;
}
// LCOV_EXCL_STOP

void ScreenSettingHelper::RegisterSettingRotationObserver(SettingObserver::UpdateFunc func)
{
    if (rotationObserver_ != nullptr) {
        TLOGI(WmsLogTag::DMS, "setting rotation observer is registered");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    rotationObserver_ = settingProvider.CreateObserver(SETTING_ROTATION_KEY, func);
    if (rotationObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
    }
    ErrCode ret = settingProvider.RegisterObserver(rotationObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        rotationObserver_ = nullptr;
    }
}

// LCOV_EXCL_START
void ScreenSettingHelper::UnregisterSettingRotationObserver()
{
    if (rotationObserver_ == nullptr) {
        TLOGI(WmsLogTag::DMS, "rotationObserver_ is nullptr");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.UnregisterObserver(rotationObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
    }
    rotationObserver_ = nullptr;
}

void ScreenSettingHelper::SetSettingRotation(int32_t rotation)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.PutIntValue(SETTING_ROTATION_KEY, rotation, true);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return;
    }
    TLOGE(WmsLogTag::DMS, "succeed, ret:%{public}d", ret);
}

bool ScreenSettingHelper::GetSettingRotation(int32_t& rotation, const std::string& key)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.GetIntValue(key, rotation);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return false;
    }
    TLOGE(WmsLogTag::DMS, "current rotation:%{public}d", rotation);
    return true;
}

void ScreenSettingHelper::SetSettingRotationScreenId(int32_t screenId)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.PutIntValue(SETTING_ROTATION_SCREEN_ID_KEY, screenId, false);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return;
    }
    TLOGE(WmsLogTag::DMS, "succeed, ret:%{public}d", ret);
}

bool ScreenSettingHelper::GetSettingRotationScreenID(int32_t& screenId, const std::string& key)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.GetIntValue(key, screenId);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        return false;
    }
    TLOGE(WmsLogTag::DMS, "current rotation screen id:%{public}d", screenId);
    return true;
}

std::string ScreenSettingHelper::RemoveInvalidChar(const std::string& input)
{
    TLOGW(WmsLogTag::DMS, "input string: %{public}s", input.c_str());
    std::string resultString = "";
    for (char character : input) {
        if (std::isdigit(character) || character == ' ' || character == ',' ||
            character == '.' || character == ';' || character == '_') {
            resultString += character;
        }
    }
    return resultString;
}

bool ScreenSettingHelper::SplitString(std::vector<std::string>& splitValues, const std::string& input,
    char delimiter)
{
    TLOGI(WmsLogTag::DMS, "input string: %{public}s", input.c_str());
    if (input.size() == 0) {
        TLOGE(WmsLogTag::DMS, "noting in input string");
        return false;
    }
    std::stringstream stream(input);
    std::string token = "";
    while (std::getline(stream, token, delimiter)) {
        splitValues.push_back(token);
    }
    if (splitValues.size() == 0) {
        TLOGE(WmsLogTag::DMS, "failed, noting split");
        return false;
    }
    return true;
}

bool ScreenSettingHelper::IsNumber(const std::string& str)
{
    int32_t length = static_cast<int32_t>(str.size());
    int32_t start = 0;
    while (start < length && isspace(str[start])) {
        start++;
    }
    bool hasDot = false;
    bool hasDigit = false;
    if (start < length && str[start] == '-') {
        start++;
    }
    for (int32_t i = start; i < length; ++i) {
        if (str[i] == '.') {
            if (hasDot) {
                return false;
            }
            hasDot = true;
        } else if (isdigit(str[i])) {
            hasDigit = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

bool ScreenSettingHelper::ConvertStrToUint64(const std::string& str, uint64_t& num)
{
    char *endFlag;
    errno = 0;
    uint64_t tmp = static_cast<uint64_t>(std::strtoull(str.c_str(), &endFlag, BASE_TEN));
    if (errno == ERANGE) {
        return false;
    } else if (endFlag == nullptr || *endFlag != '\0') {
        return false;
    }
    num = tmp;
    return true;
}

std::map<std::string, MultiScreenInfo> ScreenSettingHelper::GetMultiScreenInfo(const std::string& key)
{
    std::map<std::string, MultiScreenInfo> multiScreenInfoMap = {};
    std::string value = "";
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.GetStringValueMultiUser(key, value);
    TLOGW(WmsLogTag::DMS, "value=%{public}s", value.c_str());
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return multiScreenInfoMap;
    }
    std::string validString = RemoveInvalidChar(value);
    std::vector<std::string> restoredScreen = {};
    bool split = SplitString(restoredScreen, validString, ',');
    if (!split) {
        TLOGE(WmsLogTag::DMS, "split screen failed");
        return multiScreenInfoMap;
    }
    for (auto infoString : restoredScreen) {
        std::vector<std::string> infoVector = {};
        split = SplitString(infoVector, infoString, ';');
        if (!split || infoVector.size() != VALID_MULTI_SCREEN_INFO_SIZE) {
            TLOGE(WmsLogTag::DMS, "split info failed");
            continue;
        }
        MultiScreenInfo info = {};
        if (!GetScreenMode(info, infoVector[INDEX_SCREEN_MODE])) {
            continue;
        }
        if (!GetScreenRelativePosition(info, infoVector[INDEX_FIRST_RELATIVE_POSITION])) {
            continue;
        }
        if (!GetScreenRelativePosition(info, infoVector[INDEX_SECOND_RELATIVE_POSITION])) {
            continue;
        }
        if (info.mainScreenOption.screenId_ == info.secondaryScreenOption.screenId_) {
            TLOGE(WmsLogTag::DMS, "invalid screen of relative position!");
            continue;
        }
        multiScreenInfoMap[infoVector[INDEX_SCREEN_INFO]] = info;
    }
    return multiScreenInfoMap;
}

// 函数功能：根据指定的配置键（key）从系统设置中读取并解析屏幕分辨率模式配置
// 参数：key - 用于查询分辨率模式的配置键名（对应系统设置中的配置项）
// 返回值：键为屏幕信息字符串、值为SupportedScreenModes结构体的map，解析失败时返回空map
std::map<std::string, SupportedScreenModes> ScreenSettingHelper::GetResolutionMode(const std::string& key)
{
    // 初始化返回的分辨率模式映射表，默认为空
    std::map<std::string, SupportedScreenModes> resolutionMap = {};
    // 存储从设置提供者读取的原始配置字符串
    std::string value = "";

    // 获取SettingProvider单例实例（传入显示管理器服务的SA ID，定位对应服务）
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    // 从设置提供者中读取多用户场景下key对应的字符串值，结果存入value
    ErrCode ret = settingProvider.GetStringValueMultiUser(key, value);
    
    // 错误处理：配置读取失败时打印错误日志，返回空map
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret); // 打印错误码，%{public}d是安全格式化输出
        return resolutionMap;
    }

    // 清理原始字符串中的无效字符（如特殊符号、空格等），得到可解析的有效字符串
    std::string validString = RemoveInvalidChar(value);
    // 存储按逗号分割后的多个屏幕模式信息字符串
    std::vector<std::string> restoredScreen = {};
    // 一级分割：将有效字符串按逗号分割成独立的屏幕模式信息，split标记分割是否成功
    bool split = SplitString(restoredScreen, validString, ',');
    
    // 错误处理：逗号分割失败（数据格式异常），打印日志并返回空map
    if (!split) {
        TLOGE(WmsLogTag::DMS, "split screen failed");
        return resolutionMap;
    }

    // 遍历每个分割后的屏幕模式信息字符串
    for (auto infoString : restoredScreen) {
        // 存储单条屏幕模式信息按分号分割后的字段列表
        std::vector<std::string> infoVector = {};
        // 二级分割：将单条信息按分号分割成具体字段
        split = SplitString(infoVector, infoString, ';');
        
        // 错误处理：分号分割失败 或 字段数量不符合预期，打印日志并跳过当前数据
        if (!split || infoVector.size() != VALID_MULTI_SCREEN_INFO_SIZE) {
            TLOGE(WmsLogTag::DMS, "split info failed");
            continue; // 跳过无效数据，继续处理下一条
        }

        // 初始化屏幕模式结构体（存储分辨率、刷新率等核心信息）
        SupportedScreenModes info = {};
        // 解析屏幕模式字段（指定索引的字段），填充到info结构体中；解析失败则跳过
        if (!GetScreenActiveMode(info, infoVector[INDEX_SCREEN_MODE])) {
            continue;
        }

        // 将解析成功的屏幕信息（键）和模式结构体（值）存入map
        resolutionMap[infoVector[INDEX_SCREEN_INFO]] = info;
    }

    // 返回最终构建的分辨率模式映射表（可能包含部分有效数据，或为空）
    return resolutionMap;
}

bool ScreenSettingHelper::GetScreenMode(MultiScreenInfo& info, const std::string& inputString)
{
    std::vector<std::string> screenMode = {};
    bool split = SplitString(screenMode, inputString, ' ');
    uint32_t dataSize = screenMode.size();
    if (!split || dataSize != EXPECT_SCREEN_MODE_SIZE) {
        TLOGE(WmsLogTag::DMS, "split failed, data size: %{public}d", dataSize);
        return false;
    }

    uint32_t mode = 0;
    if (!IsNumber(screenMode[DATA_INDEX_ZERO])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        mode = static_cast<uint32_t>(strtoll(screenMode[DATA_INDEX_ZERO].c_str(), nullptr, PARAM_NUM_TEN));
        TLOGW(WmsLogTag::DMS, "internal screen mode: %{public}d", mode);
        if (!UpdateScreenMode(info, mode, false)) {
            return false;
        }
    }
    if (!IsNumber(screenMode[DATA_INDEX_ONE])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        mode = static_cast<uint32_t>(strtoll(screenMode[DATA_INDEX_ONE].c_str(), nullptr, PARAM_NUM_TEN));
        TLOGW(WmsLogTag::DMS, "external screen mode: %{public}d", mode);
        if (!UpdateScreenMode(info, mode, true)) {
            return false;
        }
    }
    return true;
}

bool ScreenSettingHelper::UpdateScreenMode(MultiScreenInfo& info, uint32_t mode, bool isExternal)
{
    if (mode == SCREEN_MAIN_IN_DATA) {
        info.isExtendMain = isExternal;
    } else if (mode == SCREEN_MIRROR_IN_DATA) {
        info.multiScreenMode = MultiScreenMode::SCREEN_MIRROR;
    } else if (mode == SCREEN_EXTEND_IN_DATA) {
        info.multiScreenMode = MultiScreenMode::SCREEN_EXTEND;
    } else {
        TLOGE(WmsLogTag::DMS, "invalid mode!");
        return false;
    }
    return true;
}

bool ScreenSettingHelper::GetScreenRelativePosition(MultiScreenInfo& info, const std::string& inputString)
{
    std::vector<std::string> relativePosition = {};
    bool split = SplitString(relativePosition, inputString, ' ');
    uint32_t dataSize = relativePosition.size();
    if (!split || dataSize != EXPECT_RELATIVE_POSITION_SIZE) {
        TLOGE(WmsLogTag::DMS, "split failed, data size: %{public}d", dataSize);
        return false;
    }

    ScreenId screenId = SCREEN_ID_INVALID;
    uint32_t startX = 0;
    uint32_t startY = 0;
    if (!IsNumber(relativePosition[DATA_INDEX_ZERO])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        screenId = static_cast<ScreenId>(strtoll(relativePosition[DATA_INDEX_ZERO].c_str(), nullptr, PARAM_NUM_TEN));
    }
    if (!IsNumber(relativePosition[DATA_INDEX_ONE])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        startX = static_cast<uint32_t>(strtoll(relativePosition[DATA_INDEX_ONE].c_str(), nullptr, PARAM_NUM_TEN));
    }
    if (!IsNumber(relativePosition[DATA_INDEX_TWO])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        startY = static_cast<uint32_t>(strtoll(relativePosition[DATA_INDEX_TWO].c_str(), nullptr, PARAM_NUM_TEN));
    }
    TLOGW(WmsLogTag::DMS, "screenId: %{public}" PRIu64 ", startX: %{public}d, startY: %{public}d",
        screenId, startX, startY);

    if ((RS_ID_INTERNAL == screenId && !info.isExtendMain) || (RS_ID_INTERNAL != screenId && info.isExtendMain)) {
        TLOGI(WmsLogTag::DMS, "find main screen option");
        info.mainScreenOption.screenId_ = screenId;
        info.mainScreenOption.startX_ = startX;
        info.mainScreenOption.startY_ = startY;
    } else {
        TLOGI(WmsLogTag::DMS, "find secondary screen option");
        info.secondaryScreenOption.screenId_ = screenId;
        info.secondaryScreenOption.startX_ = startX;
        info.secondaryScreenOption.startY_ = startY;
    }
    return true;
}

/**
 * @brief 解析屏幕活跃模式的字符串，提取参数并填充到SupportedScreenModes对象中
 * @param info 输出参数：填充后的屏幕活跃模式信息（包含ID、宽、高、刷新率）
 * @param inputString 输入参数：待解析的字符串（格式应为"activeId width height refreshRate"，空格分隔）
 * @return bool 解析成功返回true，失败返回false
 * @note 输入字符串必须包含4个数字参数，否则解析失败；所有参数均为无符号整数
 */
bool ScreenSettingHelper::GetScreenActiveMode(SupportedScreenModes& info, const std::string& inputString)
{
    // 初始化存储分割后字符串的容器
    std::vector<std::string> modeStr = {};
    // 按空格分割输入字符串，结果存入modeStr；split标记分割是否成功
    bool split = SplitString(modeStr, inputString, ' ');
    // 获取分割后的字符串数量
    uint32_t dataSize =  modeStr.size();

    // 校验分割结果：分割失败 或 分割后的参数数量不等于预期值（EXPECT_ACTIVE_MODE_SIZE应为4），打印错误日志并返回false
    if (!split || dataSize != EXPECT_ACTIVE_MODE_SIZE) {
        TLOGE(WmsLogTag::DMS, "split failed, data size: %{public}d", dataSize);
        return false;
    }

    // 初始化屏幕模式参数（无符号整数）
    uint32_t activeId = 0;    // 活跃模式ID
    uint32_t width = 0;       // 屏幕宽度
    uint32_t height = 0;      // 屏幕高度
    uint32_t refreshRate = 0; // 屏幕刷新率

    // 解析第一个参数（索引0，DATA_INDEX_ZERO=0）：活跃模式ID
    if (!IsNumber(modeStr[DATA_INDEX_ZERO])) {
        TLOGE(WmsLogTag::DMS, "not number"); // 非数字，打印错误日志
        return false;
    } else {
        // 字符串转十进制无符号整数（strtoll处理大数，再强转为uint32_t）
        activeId = static_cast<uint32_t>(strtoll(modeStr[DATA_INDEX_ZERO].c_str(), nullptr, PARAM_NUM_TEN));
    }

    // 解析第二个参数（索引1，DATA_INDEX_ONE=1）：屏幕宽度
    if (!IsNumber(modeStr[DATA_INDEX_ONE])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        width = static_cast<uint32_t>(strtoll(modeStr[DATA_INDEX_ONE].c_str(), nullptr, PARAM_NUM_TEN));
    }

    // 解析第三个参数（索引2，DATA_INDEX_TWO=2）：屏幕高度
    if (!IsNumber(modeStr[DATA_INDEX_TWO])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        height = static_cast<uint32_t>(strtoll(modeStr[DATA_INDEX_TWO].c_str(), nullptr, PARAM_NUM_TEN));
    }

    // 解析第四个参数（索引3，DATA_INDEX_THERE=3）：屏幕刷新率
    if (!IsNumber(modeStr[DATA_INDEX_THERE])) {
        TLOGE(WmsLogTag::DMS, "not number");
        return false;
    } else {
        refreshRate = static_cast<uint32_t>(strtoll(modeStr[DATA_INDEX_THERE].c_str(), nullptr, PARAM_NUM_TEN));
    }

    // 将解析后的参数赋值给输出对象info的成员变量
    info.id_ = activeId;
    info.width_ = width;
    info.height_ = height;
    info.refreshRate_ = refreshRate;

    // 打印解析结果日志（警告级别，实际应为INFO更合理，此处保留原日志级别）
    TLOGW(WmsLogTag::DMS, "activeId: %{public}d, width: %{public}d, height: %{public}d, refreshRate: %{public}d",
        activeId, width, height, refreshRate);

    // 所有参数解析成功，返回true
    return true;
}

ScreenShape ScreenSettingHelper::GetScreenShape(ScreenId screenId)
{
    std::istringstream iss(SCREEN_SHAPE);
    std::string id;
    std::string shape;
    while (std::getline(iss, id, ':')) {
        std::getline(iss, shape, ';');
        if (!IsNumber(id)) {
            TLOGI(WmsLogTag::DMS, "id is invalid");
            continue;
        }
        if (screenId == static_cast<ScreenId>(std::stoi(id))) {
            if (!IsNumber(shape)) {
                TLOGE(WmsLogTag::DMS, "shape is invalid");
                return ScreenShape::RECTANGLE;
            }
            return static_cast<ScreenShape>(std::stoi(shape));
        }
    }
    TLOGI(WmsLogTag::DMS, "Can not find screen shape info. ccm:%{public}s", SCREEN_SHAPE.c_str());
    return ScreenShape::RECTANGLE;
}

void ScreenSettingHelper::RegisterSettingWireCastObserver(SettingObserver::UpdateFunc func)
{
    if (wireCastObserver_) {
        TLOGD(WmsLogTag::DMS, "setting wire cast observer is registered");
        return;
    }
    SettingProvider& wireCastProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    wireCastObserver_ = wireCastProvider.CreateObserver(SETTING_CAST_KEY, func);
    if (wireCastObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
        return;
    }
    ErrCode ret = wireCastProvider.RegisterObserver(wireCastObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        wireCastObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnregisterSettingWireCastObserver()
{
    if (wireCastObserver_ == nullptr) {
        TLOGD(WmsLogTag::DMS, "wireCastObserver_ is nullptr");
        return;
    }
    SettingProvider& wireCastProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = wireCastProvider.UnregisterObserver(wireCastObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    wireCastObserver_ = nullptr;
}
// LCOV_EXCL_STOP

void ScreenSettingHelper::RegisterSettingExtendScreenDpiObserver(SettingObserver::UpdateFunc func)
{
    if (extendScreenDpiObserver_ != nullptr) {
        TLOGD(WmsLogTag::DMS, "setting extend dpi observer is registered");
        return;
    }
    SettingProvider& extendScreenProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    extendScreenDpiObserver_ = extendScreenProvider.CreateObserver(SETTING_EXTEND_DPI_KEY, func);
    if (extendScreenDpiObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
        return;
    }
    ErrCode ret = extendScreenProvider.RegisterObserver(extendScreenDpiObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        extendScreenDpiObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnRegisterSettingExtendScreenDpiObserver()
{
    if (extendScreenDpiObserver_ == nullptr) {
        TLOGD(WmsLogTag::DMS, "extendScreenDpiObserver_ is nullptr");
        return;
    }
    SettingProvider& extendScreenProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = extendScreenProvider.UnregisterObserver(extendScreenDpiObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    extendScreenDpiObserver_ = nullptr;
}

bool ScreenSettingHelper::GetSettingExtendScreenDpi(float& coef, const std::string& key)
{
    SettingProvider& extendScreenProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    int32_t value = INDEX_EXTEND_SCREEN_DPI_POSITION;
    ErrCode ret = extendScreenProvider.GetIntValue(key, value);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    TLOGI(WmsLogTag::DMS, "get setting extend dpi is %{public}d", value);
    switch (value) {
        case EXTEND_SCREEN_DPI_LEVEL_NEG_ONE:
            coef = EXTEND_SCREEN_DPI_NEG_ONE_PARAMETER;
            break;
        case EXTEND_SCREEN_DPI_LEVEL_ZERO:
            coef = EXTEND_SCREEN_DPI_ZERO_PARAMETER;
            break;
        case EXTEND_SCREEN_DPI_LEVEL_ONE:
            coef = EXTEND_SCREEN_DPI_ONE_PARAMETER;
            break;
        default:
            coef = EXTEND_SCREEN_DPI_ONE_PARAMETER;
            break;
    }
    return true;
}

bool ScreenSettingHelper::ConvertStrToInt32(const std::string& str, int32_t& num)
{
    auto res = std::from_chars(str.data(), str.data() + str.size(), num);
    if (res.ec != std::errc()) {
        return false;
    }
    return true;
}

// LCOV_EXCL_START
void ScreenSettingHelper::RegisterSettingDuringCallStateObserver(SettingObserver::UpdateFunc func)
{
    if (duringCallStateObserver_ != nullptr) {
        TLOGW(WmsLogTag::DMS, "during call state observer is registered");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    duringCallStateObserver_ = settingProvider.CreateObserver(SETTING_DURING_CALL_KEY, func);
    if (duringCallStateObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
        return;
    }
    ErrCode ret = settingProvider.RegisterObserver(duringCallStateObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        duringCallStateObserver_ = nullptr;
    }
}

void ScreenSettingHelper::UnregisterSettingDuringCallStateObserver()
{
    if (duringCallStateObserver_ == nullptr) {
        TLOGW(WmsLogTag::DMS, "duringCallStateObserver_ is nullptr");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.UnregisterObserver(duringCallStateObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    duringCallStateObserver_ = nullptr;
}

bool ScreenSettingHelper::GetSettingDuringCallState(bool& enable, const std::string& key)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    bool value = 0;
    ErrCode ret = settingProvider.GetBoolValue(key, value);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    TLOGI(WmsLogTag::DMS, "get during call state is %{public}d", value);
    enable = value;
    return true;
}

bool ScreenSettingHelper::SetSettingDuringCallState(const std::string& key, bool value)
{
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.PutBoolValue(key, value);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    TLOGI(WmsLogTag::DMS, "put during call state is %{public}d", value);
    return true;
}
// LCOV_EXCL_STOP

void ScreenSettingHelper::RegisterSettingResolutionEffectObserver(SettingObserver::UpdateFunc func)
{
    if (resolutionEffectObserver_) {
        TLOGE(WmsLogTag::DMS, "setting observer is registered");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    resolutionEffectObserver_ = provider.CreateObserver(SETTING_RESOLUTION_EFFECT_KEY, func);
    if (resolutionEffectObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
        return;
    }
    ErrCode ret = provider.RegisterObserver(resolutionEffectObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        resolutionEffectObserver_ = nullptr;
    }
}

// LCOV_EXCL_START
void ScreenSettingHelper::UnregisterSettingResolutionEffectObserver()
{
    if (resolutionEffectObserver_ == nullptr) {
        TLOGD(WmsLogTag::DMS, "setting observer is nullptr");
        return;
    }
    SettingProvider& provider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = provider.UnregisterObserver(resolutionEffectObserver_);
    if (ret != ERR_OK) {
        TLOGW(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
    }
    resolutionEffectObserver_ = nullptr;
}

bool ScreenSettingHelper::GetResolutionEffect(bool& enable, const std::string& serialNumber, const std::string& key)
{
    std::string value = "";
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.GetStringValue(key, value);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    std::string validString = RemoveInvalidChar(value);
    std::vector<std::string> screenResolutionEffectSet = {};
    bool split = SplitString(screenResolutionEffectSet, validString, ',');
    uint32_t dataSize = screenResolutionEffectSet.size();
    if (!split || dataSize == 0) {
        TLOGE(WmsLogTag::DMS, "split failed, data size: %{public}d", dataSize);
        return false;
    }
    for (auto& infoString : screenResolutionEffectSet) {
        std::vector<std::string> infoVector = {};
        split = SplitString(infoVector, infoString, ' ');
        dataSize = infoVector.size();
        if (!split || dataSize != EXPECT_SCREEN_RESOLUTION_EFFECT_SIZE) {
            TLOGE(WmsLogTag::DMS, "split failed, screenResolutionEffect size: %{public}d", dataSize);
            return false;
        }
        if (infoVector[INDEX_SCREEN_RESOLUTION_EFFECT_SN] == serialNumber) {
            enable = (infoVector[INDEX_SCREEN_RESOLUTION_EFFECT_EN] == ENABLE_RESOLUTION_EFFECT);
            TLOGI(WmsLogTag::DMS, "screenResolutionEffectEn: %{public}d", enable);
        }
    }
    return true;
}

void ScreenSettingHelper::RegisterRotationCorrectionExemptionListObserver(SettingObserver::UpdateFunc func)
{
    if (correctionExemptionListObserver_ != nullptr) {
        TLOGI(WmsLogTag::DMS, "observer is registered");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    correctionExemptionListObserver_ = settingProvider.CreateObserver(SETTING_COMPATIBLE_APP_STRATEGY_KEY, func);
    if (correctionExemptionListObserver_ == nullptr) {
        TLOGE(WmsLogTag::DMS, "create observer failed");
        return;
    }
    ErrCode ret = settingProvider.RegisterObserver(correctionExemptionListObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
        correctionExemptionListObserver_ = nullptr;
    }
}
 
void ScreenSettingHelper::UnregisterRotationCorrectionExemptionListObserver()
{
    if (correctionExemptionListObserver_ == nullptr) {
        TLOGI(WmsLogTag::DMS, "observer is nullptr");
        return;
    }
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.UnregisterObserver(correctionExemptionListObserver_);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret:%{public}d", ret);
    }
    correctionExemptionListObserver_ = nullptr;
}
 
bool ScreenSettingHelper::GetRotationCorrectionExemptionList(std::vector<std::string>& exemptionApps,
    const std::string& key)
{
    exemptionApps.clear();
    std::string value = "";
    SettingProvider& settingProvider = SettingProvider::GetInstance(DISPLAY_MANAGER_SERVICE_SA_ID);
    ErrCode ret = settingProvider.GetStringValue(key, value);
    if (ret != ERR_OK) {
        TLOGE(WmsLogTag::DMS, "failed, ret=%{public}d", ret);
        return false;
    }
    GetCorrectionExemptionListFromJson(value, exemptionApps);
    return true;
}
 
void ScreenSettingHelper::GetCorrectionExemptionListFromJson(const std::string& exemptionListJsonStr,
    std::vector<std::string>& exemptionApps)
{
    nlohmann::json exemptionListJson = nlohmann::json::parse(exemptionListJsonStr, nullptr, false);
    if (exemptionListJson.is_discarded()) {
        TLOGE(WmsLogTag::DMS, "parse json failed");
        return;
    }
    for (auto it = exemptionListJson.begin(); it != exemptionListJson.end(); ++it) {
        const std::string& key = it.key();
        const nlohmann::json& value = it.value();
        std::string name = "";
        bool exemptNaturalDirectionCorrect = false;
        GetJsonValue(value, "name", name);
        if (name.empty()) {
            continue;
        }
        GetJsonValue(value, "exemptNaturalDirectionCorrect", exemptNaturalDirectionCorrect);
        if (exemptNaturalDirectionCorrect) {
            exemptionApps.emplace_back(name);
        }
    }
}
// LCOV_EXCL_STOP
} // namespace Rosen
} // namespace OHOS
