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

#ifndef OHOS_ROSEN_WINDOW_SCENE_ABILITY_INFO_MANAGER_H
#define OHOS_ROSEN_WINDOW_SCENE_ABILITY_INFO_MANAGER_H

#include <bitset>
#include <cstdint>
#include <unordered_map>
#include <string>
#include <shared_mutex>
#include <vector>
#include <refbase.h>
#include "common/include/task_scheduler.h"
#include "session/host/include/scene_session.h"
#include "wm_common.h"

namespace OHOS::AppExecFwk {
class IBundleMgr;
} // namespace OHOS::AppExecFwk

namespace OHOS::Rosen {
class AbilityInfoManager {
public:
    static AbilityInfoManager& GetInstance();
    void Init(const sptr<AppExecFwk::IBundleMgr>& bundleMgr, const std::shared_ptr<TaskScheduler>& taskScheduler);
    void SetCurrentUserId(int32_t userId);
    bool IsAnco(const std::string& bundleName, const std::string& abilityName, const std::string& moduleName);

private:
    sptr<AppExecFwk::IBundleMgr> bundleMgr_;
    std::shared_ptr<TaskScheduler> taskScheduler_;
    int32_t userId_ = 0;
};
} // namespace OHOS::Rosen

#endif // OHOS_ROSEN_WINDOW_SCENE_ABILITY_INFO_MANAGER_H