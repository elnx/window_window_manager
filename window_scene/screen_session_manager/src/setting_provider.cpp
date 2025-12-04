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

#include "setting_provider.h"
#include <thread>
#include "datashare_predicates.h"
#include "datashare_result_set.h"
#include "datashare_values_bucket.h"
#include "ipc_skeleton.h"
#include "iservice_registry.h"
#include "window_manager_hilog.h"
#include "rdb_errno.h"
#include "result_set.h"
#include "uri.h"
#include "screen_session_manager/include/screen_session_manager.h"

namespace OHOS {
namespace Rosen {
sptr<SettingProvider> SettingProvider::instance_ = nullptr;
std::mutex SettingProvider::instanceMutex_;
sptr<IRemoteObject> SettingProvider::remoteObj_ = nullptr;
namespace {
const std::string SETTING_COLUMN_KEYWORD = "KEYWORD";
const std::string SETTING_COLUMN_VALUE = "VALUE";
const std::string SETTING_URI_PROXY = "datashare:///com.ohos.settingsdata/entry/settingsdata/SETTINGSDATA?Proxy=true";
const std::string WALL_KEY = "wallpaperAodDisplay";
const std::string SETTING_RESOLUTION_EFFECT_KEY = "user_set_resolution_effect_select";
const std::string DURING_CALL_KEY = "during_call_state";
const std::string SETTING_MULTI_USER_URI = "datashare:///com.ohos.settingsdata/entry/settingsdata/";
const std::string SETTING_MULTI_USER_TABLE = "USER_SETTINGSDATA_";
const std::string SETTING_SECURE_MULTI_USER_TABLE = "USER_SETTINGSDATA_SECURE_";
const std::string SETTING_MULTI_USER_PROXY = "?Proxy=true";
constexpr const char *SETTINGS_DATA_EXT_URI = "datashare:///com.ohos.settingsdata.DataAbility";
constexpr int32_t PARAM_NUM_TEN = 10;
} // namespace

// SettingProvider类的单例获取方法，入参为鸿蒙系统的系统能力ID（systemAbilityId）
// 返回值：SettingProvider类的单例实例的引用（保证全局唯一）
SettingProvider& SettingProvider::GetInstance(int32_t systemAbilityId)
{
    // 第一层检查：实例未创建时才进入加锁逻辑，避免每次调用都加锁的性能损耗
    if (instance_ == nullptr) {
        // RAII风格的互斥锁守卫：作用域内自动加锁，离开作用域自动解锁，防止死锁
        // lock是局部变量，生命周期仅在当前if块内，解锁时机由析构函数保证
        std::lock_guard<std::mutex> lock(instanceMutex_);
        
        // 第二层检查（双重检查锁定/DCL）：防止多线程同时通过第一层检查后重复创建实例
        if (instance_ == nullptr) {
            // 创建SettingProvider的智能指针实例（sptr是鸿蒙系统的共享指针，MakeSptr为自定义创建方法）
            // instance_是SettingProvider类的静态成员变量，存储单例实例的指针
            instance_ = sptr<SettingProvider>::MakeSptr();
            
            // 调用初始化函数，传入系统能力ID完成实例的初始化（如注册系统能力、初始化配置等）
            Initialize(systemAbilityId);
        }
    }
    // 返回单例实例的引用（而非副本），确保全局使用同一个实例
    return *instance_;
}

ErrCode SettingProvider::GetIntValue(const std::string& key, int32_t& value)
{
    int64_t valueLong;
    ErrCode ret = GetLongValue(key, valueLong);
    if (ret != ERR_OK) {
        return ret;
    }
    value = static_cast<int32_t>(valueLong);
    return ERR_OK;
}

ErrCode SettingProvider::GetLongValue(const std::string& key, int64_t& value)
{
    std::string valueStr;
    ErrCode ret = GetStringValue(key, valueStr);
    if (ret != ERR_OK) {
        return ret;
    }
    value = static_cast<int64_t>(strtoll(valueStr.c_str(), nullptr, PARAM_NUM_TEN));
    return ERR_OK;
}

ErrCode SettingProvider::GetBoolValue(const std::string& key, bool& value)
{
    std::string valueStr;
    ErrCode ret = GetStringValue(key, valueStr);
    if (ret != ERR_OK) {
        return ret;
    }
    value = (valueStr == "true");
    return ERR_OK;
}

ErrCode SettingProvider::PutIntValue(const std::string& key, int32_t value, bool needNotify)
{
    return PutStringValue(key, std::to_string(value), needNotify);
}

ErrCode SettingProvider::PutLongValue(const std::string& key, int64_t value, bool needNotify)
{
    return PutStringValue(key, std::to_string(value), needNotify);
}

ErrCode SettingProvider::PutBoolValue(const std::string& key, bool value, bool needNotify)
{
    std::string valueStr = value ? "true" : "false";
    return PutStringValue(key, valueStr, needNotify);
}

bool SettingProvider::IsValidKey(const std::string& key)
{
    std::string value;
    ErrCode ret = GetStringValue(key, value);
    return (ret != ERR_NAME_NOT_FOUND) && (!value.empty());
}

sptr<SettingObserver> SettingProvider::CreateObserver(const std::string& key, SettingObserver::UpdateFunc& func)
{
    sptr<SettingObserver> observer = new SettingObserver();
    observer->SetKey(key);
    observer->SetUpdateFunc(func);
    return observer;
}

void SettingProvider::ExecRegisterCb(const sptr<SettingObserver>& observer)
{
    if (observer == nullptr) {
        TLOGE(WmsLogTag::DMS, "observer is nullptr");
        return;
    }
    observer->OnChange();
}

ErrCode SettingProvider::RegisterObserver(const sptr<SettingObserver>& observer)
{
    if (observer == nullptr) {
        return ERR_NO_INIT;
    }
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    Uri uri = ((observer->GetKey() == DURING_CALL_KEY ||
        observer->GetKey() == SETTING_RESOLUTION_EFFECT_KEY)) ?
        AssembleUriMultiUser(observer->GetKey()) : AssembleUri(observer->GetKey());
    auto helper = CreateDataShareHelper();
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    helper->RegisterObserver(uri, observer);
    helper->NotifyChange(uri);
    std::thread execCb(SettingProvider::ExecRegisterCb, observer);
    execCb.detach();
    ReleaseDataShareHelper(helper);
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    TLOGD(WmsLogTag::DMS, "succeed to register observer of uri=%{public}s", uri.ToString().c_str());
    return ERR_OK;
}

ErrCode SettingProvider::UnregisterObserver(const sptr<SettingObserver>& observer)
{
    if (observer == nullptr) {
        return ERR_NO_INIT;
    }
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto uri = AssembleUri(observer->GetKey());
    auto helper = CreateDataShareHelper();
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    helper->UnregisterObserver(uri, observer);
    ReleaseDataShareHelper(helper);
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    TLOGD(WmsLogTag::DMS, "succeed to unregister observer of uri=%{public}s", uri.ToString().c_str());
    return ERR_OK;
}

void SettingProvider::Initialize(int32_t systemAbilityId)
{
    auto sam = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (sam == nullptr) {
        TLOGE(WmsLogTag::DMS, "GetSystemAbilityManager return nullptr");
        return;
    }
    auto remoteObj = sam->GetSystemAbility(systemAbilityId);
    if (remoteObj == nullptr) {
        TLOGE(WmsLogTag::DMS, "GetSystemAbility return nullptr, systemAbilityId=%{public}d", systemAbilityId);
        return;
    }
    remoteObj_ = remoteObj;
}

ErrCode SettingProvider::GetStringValue(const std::string& key, std::string& value)
{
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto helper = CreateDataShareHelper();
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    std::vector<std::string> columns = {SETTING_COLUMN_VALUE};
    DataShare::DataSharePredicates predicates;
    predicates.EqualTo(SETTING_COLUMN_KEYWORD, key);
    Uri uri = (key == WALL_KEY || key == DURING_CALL_KEY || key == SETTING_RESOLUTION_EFFECT_KEY) ?
        AssembleUriMultiUser(key) : AssembleUri(key);
    auto resultSet = helper->Query(uri, predicates, columns);
    ReleaseDataShareHelper(helper);
    if (resultSet == nullptr) {
        TLOGE(WmsLogTag::DMS, "helper->Query return nullptr");
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_INVALID_OPERATION;
    }
    int32_t count;
    resultSet->GetRowCount(count);
    if (count == 0) {
        TLOGW(WmsLogTag::DMS, "not found value, key=%{public}s, count=%{public}d", key.c_str(), count);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close();
        return ERR_NAME_NOT_FOUND;
    }
    const int32_t INDEX = 0;
    resultSet->GoToRow(INDEX);
    int32_t ret = resultSet->GetString(INDEX, value);
    if (ret != NativeRdb::E_OK) {
        TLOGW(WmsLogTag::DMS, "resultSet->GetString return not ok, ret=%{public}d", ret);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close();
        return ERR_INVALID_VALUE;
    }
    resultSet->Close();
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    return ERR_OK;
}

/**
 * @brief 多用户场景下从设置提供器中获取指定key对应的字符串类型值
 * @param key 要查询的设置项键名（唯一标识）
 * @param value 输出参数：查询到的设置项字符串值（成功时赋值）
 * @return ErrCode 错误码：ERR_OK表示成功，其他值表示对应错误类型
 * @note 核心流程：IPC身份管理→创建DataShare助手→构建查询条件→执行查询→解析结果集→释放资源
 */
ErrCode SettingProvider::GetStringValueMultiUser(const std::string& key, std::string& value)
{                   
    // 1. IPC身份处理：重置调用者身份并保存原始身份（鸿蒙/安卓IPC通信规范，防止权限越界）
    // ResetCallingIdentity会返回当前的调用者身份标识，后续需恢复
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();

    // 2. 创建多用户场景下的DataShare辅助对象（DataShare是鸿蒙系统的跨进程数据共享组件）
    auto helper = CreateDataShareHelperMultiUser();
    // 若辅助对象创建失败，恢复IPC身份并返回"未初始化"错误
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }

    // 3. 构建查询条件：仅查询"value"列（SETTING_COLUMN_VALUE为预定义列名）
    std::vector<std::string> columns = {SETTING_COLUMN_VALUE};
    // 创建DataShare查询谓词（用于筛选数据）
    DataShare::DataSharePredicates predicates;
    // 设置筛选条件：关键字列（SETTING_COLUMN_KEYWORD）等于传入的key
    predicates.EqualTo(SETTING_COLUMN_KEYWORD, key);

    // 4. 组装多用户场景下的查询URI（统一资源标识，定位要查询的设置数据）
    Uri uri(AssembleUriMultiUser(key));
    // 执行查询：通过DataShare助手查询指定URI、筛选条件、列的数据集
    auto resultSet = helper->Query(uri, predicates, columns);
    // 释放DataShare辅助对象（避免资源泄漏）
    ReleaseDataShareHelper(helper);

    // 5. 结果集校验：查询返回空结果集，打印错误日志，恢复IPC身份并返回"无效操作"错误
    if (resultSet == nullptr) {
        TLOGE(WmsLogTag::DMS, "helper->Query return nullptr");
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_INVALID_OPERATION;
    }

    // 6. 检查结果集行数：获取结果集的总行数
    int32_t count;
    resultSet->GetRowCount(count);
    // 行数为0（未找到对应key的配置），打印警告日志，恢复IPC身份，关闭结果集并返回"名称未找到"错误
    if (count == 0) {
        TLOGW(WmsLogTag::DMS, "not found value, key=%{public}s, count=%{public}d", key.c_str(), count);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close(); // 必须关闭结果集，防止资源泄漏
        return ERR_NAME_NOT_FOUND;
    }

    // 7. 解析结果集：取第一行（索引0）的数据
    const int32_t INDEX = 0;
    resultSet->GoToRow(INDEX); // 定位到结果集第一行
    // 从第一行的第0列读取字符串值，赋值给输出参数value
    int32_t ret = resultSet->GetString(INDEX, value);
    // 读取字符串失败，打印警告日志，恢复IPC身份，关闭结果集并返回"无效值"错误
    if (ret != NativeRdb::E_OK) {
        TLOGW(WmsLogTag::DMS, "resultSet->GetString return not ok, ret=%{public}d", ret);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close();
        return ERR_INVALID_VALUE;
    }

    // 8. 资源释放与身份恢复：关闭结果集，恢复原始IPC调用身份
    resultSet->Close();
    IPCSkeleton::SetCallingIdentity(callingIdentity);

    // 9. 执行成功，返回无错误码
    return ERR_OK;
}

ErrCode SettingProvider::PutStringValue(const std::string& key, const std::string& value, bool needNotify)
{
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto helper = CreateDataShareHelper();
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    DataShare::DataShareValueObject keyObj(key);
    DataShare::DataShareValueObject valueObj(value);
    DataShare::DataShareValuesBucket bucket;
    bucket.Put(SETTING_COLUMN_KEYWORD, keyObj);
    bucket.Put(SETTING_COLUMN_VALUE, valueObj);
    DataShare::DataSharePredicates predicates;
    predicates.EqualTo(SETTING_COLUMN_KEYWORD, key);
    Uri uri = (key == DURING_CALL_KEY) ? AssembleUriMultiUser(key) : AssembleUri(key);
    if (helper->Update(uri, predicates, bucket) <= 0) {
        TLOGD(WmsLogTag::DMS, "no data exist, insert one row");
        helper->Insert(uri, bucket);
    }
    if (needNotify) {
        helper->NotifyChange(AssembleUri(key));
    }
    ReleaseDataShareHelper(helper);
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    return ERR_OK;
}

std::shared_ptr<DataShare::DataShareHelper> SettingProvider::CreateDataShareHelper()
{
    auto helper = DataShare::DataShareHelper::Creator(remoteObj_, SETTING_URI_PROXY, SETTINGS_DATA_EXT_URI);
    if (helper == nullptr) {
        TLOGW(WmsLogTag::DMS, "helper is nullptr, uri=%{public}s", SETTING_URI_PROXY.c_str());
        return nullptr;
    }
    return helper;
}

std::shared_ptr<DataShare::DataShareHelper> SettingProvider::CreateDataShareHelperMultiUser()
{
    std::string uriString = "";
    int32_t userId = ScreenSessionManager::GetInstance().GetCurrentUserId();
    if (userId > 0) {
        TLOGI(WmsLogTag::DMS, "current userId: %{public}d", userId);
        std::string userIdString = std::to_string(userId);
        uriString = SETTING_MULTI_USER_URI + SETTING_MULTI_USER_TABLE + userIdString +
            SETTING_MULTI_USER_PROXY;
    } else {
        TLOGE(WmsLogTag::DMS, "invalid userId: %{public}d, use default uri", userId);
        uriString = SETTING_URI_PROXY;
    }
    auto helper = DataShare::DataShareHelper::Creator(remoteObj_, uriString, SETTINGS_DATA_EXT_URI);
    if (helper == nullptr) {
        TLOGW(WmsLogTag::DMS, "helper is nullptr, uri=%{public}s", uriString.c_str());
        return nullptr;
    }
    return helper;
}

bool SettingProvider::ReleaseDataShareHelper(std::shared_ptr<DataShare::DataShareHelper>& helper)
{
    if (!helper->Release()) {
        TLOGW(WmsLogTag::DMS, "release helper fail");
        return false;
    }
    return true;
}

Uri SettingProvider::AssembleUri(const std::string& key)
{
    Uri uri(SETTING_URI_PROXY + "&key=" + key);
    return uri;
}

Uri SettingProvider::AssembleUriMultiUser(const std::string& key)
{
    std::string uriString = "";
    int32_t userId = ScreenSessionManager::GetInstance().GetCurrentUserId();
    if (userId > 0) {
        TLOGI(WmsLogTag::DMS, "current userId: %{public}d", userId);
        std::string userIdString = std::to_string(userId);
        uriString = SETTING_MULTI_USER_URI + SETTING_MULTI_USER_TABLE + userIdString +
            SETTING_MULTI_USER_PROXY + "&key=" + key;
        if (key == WALL_KEY || key == DURING_CALL_KEY) {
            uriString = SETTING_MULTI_USER_URI + SETTING_SECURE_MULTI_USER_TABLE +
                userIdString + SETTING_MULTI_USER_PROXY + "&key=" + key;
        }
    } else {
        TLOGE(WmsLogTag::DMS, "invalid userId: %{public}d, use default uri", userId);
        uriString = SETTING_URI_PROXY + "&key=" + key;
    }
    Uri uri(uriString);
    return uri;
}

ErrCode SettingProvider::RegisterObserverByTable(const sptr<SettingObserver>& observer, std::string tableName)
{
    if (observer == nullptr) {
        return ERR_NO_INIT;
    }
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto uri = AssembleUriMultiUserByTable(observer->GetKey(), tableName);
    auto helper = CreateDataShareHelperMultiUserByTable(tableName);
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    helper->RegisterObserver(uri, observer);
    helper->NotifyChange(uri);
    std::thread execCb(SettingProvider::ExecRegisterCb, observer);
    execCb.detach();
    ReleaseDataShareHelper(helper);
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    TLOGD(WmsLogTag::DMS, "succeed to register observer of uri=%{public}s", uri.ToString().c_str());
    return ERR_OK;
}

ErrCode SettingProvider::UnregisterObserverByTable(const sptr<SettingObserver>& observer, std::string tableName)
{
    if (observer == nullptr) {
        return ERR_NO_INIT;
    }
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto uri = AssembleUriMultiUserByTable(observer->GetKey(), tableName);
    auto helper = CreateDataShareHelperMultiUserByTable(tableName);
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    helper->UnregisterObserver(uri, observer);
    ReleaseDataShareHelper(helper);
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    TLOGD(WmsLogTag::DMS, "succeed to unregister observer of uri=%{public}s", uri.ToString().c_str());
    return ERR_OK;
}

ErrCode SettingProvider::GetIntValueMultiUserByTable(const std::string& key, int32_t& value, std::string tableName)
{
    int64_t result = 0;
    ErrCode ret = GetLongValueMultiUserByTable(key, result, tableName);
    if (ret != ERR_OK) {
        return ret;
    }
    value = static_cast<int32_t>(result);
    return ERR_OK;
}

ErrCode SettingProvider::GetLongValueMultiUserByTable(const std::string& key, int64_t& value, std::string tableName)
{
    std::string result = "";
    ErrCode ret = GetStringValueMultiUserByTable(key, result, tableName);
    if (ret != ERR_OK) {
        return ret;
    }
    value = static_cast<int64_t>(strtoll(result.c_str(), nullptr, PARAM_NUM_TEN));
    return ERR_OK;
}

ErrCode SettingProvider::GetStringValueMultiUserByTable(const std::string& key,
    std::string& value, std::string tableName)
{
    std::string callingIdentity = IPCSkeleton::ResetCallingIdentity();
    auto helper = CreateDataShareHelperMultiUserByTable(tableName);
    if (helper == nullptr) {
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_NO_INIT;
    }
    std::vector<std::string> columns = {SETTING_COLUMN_VALUE};
    DataShare::DataSharePredicates predicates;
    predicates.EqualTo(SETTING_COLUMN_KEYWORD, key);
    Uri uri(AssembleUriMultiUserByTable(key, tableName));
    auto resultSet = helper->Query(uri, predicates, columns);
    ReleaseDataShareHelper(helper);
    if (resultSet == nullptr) {
        TLOGE(WmsLogTag::DMS, "helper->Query return nullptr");
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        return ERR_INVALID_OPERATION;
    }
    int32_t count;
    resultSet->GetRowCount(count);
    if (count == 0) {
        TLOGW(WmsLogTag::DMS, "not found value, key=%{public}s, count=%{public}d", key.c_str(), count);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close();
        return ERR_NAME_NOT_FOUND;
    }
    const int32_t INDEX = 0;
    resultSet->GoToRow(INDEX);
    int32_t ret = resultSet->GetString(INDEX, value);
    if (ret != NativeRdb::E_OK) {
        TLOGW(WmsLogTag::DMS, "resultSet->GetString return not ok, ret=%{public}d", ret);
        IPCSkeleton::SetCallingIdentity(callingIdentity);
        resultSet->Close();
        return ERR_INVALID_VALUE;
    }
    resultSet->Close();
    IPCSkeleton::SetCallingIdentity(callingIdentity);
    return ERR_OK;
}

std::shared_ptr<DataShare::DataShareHelper> SettingProvider::CreateDataShareHelperMultiUserByTable(
    std::string tableName)
{
    std::string address = "";
    int32_t userId = ScreenSessionManager::GetInstance().GetCurrentUserId();
    if (userId > 0) {
        TLOGD(WmsLogTag::DMS, "current userId: %{public}d", userId);
        std::string userIdString = std::to_string(userId);
        address = SETTING_MULTI_USER_URI + tableName + userIdString +
            SETTING_MULTI_USER_PROXY;
    } else {
        TLOGE(WmsLogTag::DMS, "invalid userId: %{public}d, use default uri", userId);
        address = SETTING_URI_PROXY;
    }
    auto helper = DataShare::DataShareHelper::Creator(remoteObj_, address, SETTINGS_DATA_EXT_URI);
    if (helper == nullptr) {
        TLOGW(WmsLogTag::DMS, "helper is nullptr, uri=%{public}s", address.c_str());
        return nullptr;
    }
    return helper;
}

Uri SettingProvider::AssembleUriMultiUserByTable(const std::string& key, std::string tableName)
{
    std::string address = "";
    int32_t userId = ScreenSessionManager::GetInstance().GetCurrentUserId();
    if (userId > 0) {
        TLOGD(WmsLogTag::DMS, "current userId: %{public}d", userId);
        std::string userIdString = std::to_string(userId);
        address = SETTING_MULTI_USER_URI + tableName + userIdString +
            SETTING_MULTI_USER_PROXY + "&key=" + key;
    } else {
        TLOGE(WmsLogTag::DMS, "invalid userId: %{public}d, use default uri", userId);
        address = SETTING_URI_PROXY + "&key=" + key;
    }
    Uri uri(address);
    return uri;
}
} // namespace Rosen
} // namespace OHOS