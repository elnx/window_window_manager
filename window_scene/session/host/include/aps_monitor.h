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
#ifndef OHOS_ROSEN_WINDOW_SCENE_APS_MONITOR
#define OHOS_ROSEN_WINDOW_SCENE_APS_MONITOR

#include <string>
#include "interfaces/include/ws_common.h"
#include "wm_single_instance.h"

namespace OHOS::Rosen {
using SetSceneFunc = void (*)(std::string pkgName, std::string sceneName, uint32_t state);

class ApsMonitor {
WM_DECLARE_SINGLE_INSTANCE_BASE(ApsMonitor);
public:
    void SetApsScene(const std::string& sceneName, bool onOff);

protected:
    ApsMonitor() = default;
    virtual ~ApsMonitor();

private:
    void LoadApsFuncOnce();
    void* loadfilehandle_ = nullptr;
    SetSceneFunc setFunc_ = nullptr;
    bool isloadapsfunc_ = false;
};

} // namespace OHOS::Rosen
#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_APS_MONITOR