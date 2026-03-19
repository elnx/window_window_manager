/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "bundle_info_helper.h"
#include "window_manager_hilog.h"

#include <ipc_skeleton.h>

namespace OHOS {
namespace Rosen {
const static uint32_t MAX_INTERVAL_US = 1800000000; // 30min
const int32_t MAP_SIZE = 300;
const std::string NO_EXIST_BUNDLE_NAME = "null";
ScreenCache<int32_t, std::string> g_uidVersionMap(MAP_SIZE, NO_EXIST_BUNDLE_NAME);

std::string BundleInfoHelper::GetCurBundleName()
{
    static std::chrono::steady_clock::time_point lastRequestTime = std::chrono::steady_clock::now();
    auto currentTime = std::chrono::steady_clock::now();
    auto interval = std::chrono::duration_cast<std::chrono::microseconds>(currentTime - lastRequestTime).count();
    std::string bundleName = NO_EXIST_BUNDLE_NAME;
    int32_t currentPid = IPCSkeleton::GetCallingPid();
    if (interval < MAX_INTERVAL_US) {
        bundleName = g_uidVersionMap.Get(currentPid);
    }
    if (bundleName == NO_EXIST_BUNDLE_NAME) {
        bundleName = SysCapUtil::GetBundleName();
        TLOGNFI(
            WmsLogTag::DMS, "Get BundleName from IPC pid: %{public}d name: %{public}s", currentPid, bundleName.c_str());
        g_uidVersionMap.Set(currentPid, bundleName);
    }
    lastRequestTime = currentTime;
    TLOGD(WmsLogTag::DMS, "bundleName: %{public}s", bundleName.c_str());
    return bundleName;
}

std::string BundleInfoHelper::GetBundleNameByPid(const int32_t agentPid)
{
    std::string bundleName = NO_EXIST_BUNDLE_NAME;
    auto bundleInfo = SysCapUtil::GetBundleInfo(agentPid);
    if (bundleInfo != nullptr) {
        bundleName = bundleInfo->name_;
    } else {
        TLOGD(WmsLogTag::DMS, "bundleInfo null");
        bundleName = SysCapUtil::GetBundleName();
    }
    return bundleName;
}
} // namespace Rosen
} // namespace OHOS