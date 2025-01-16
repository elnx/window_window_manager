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
#include "session/host/include/aps_monitor.h"
#include "window_manager_hilog.h"
#include <dlfcn.h>

namespace OHOS::Rosen{
namespace{
    const std::string APS_CLIENT_SO = "libaps_client.z.so";
    const std::string PKG_NAME = "com.ohos.sceneboard";
}

WM_IMPLEMENT_SINGLE_INSTANCE(ApsMonitor);

ApsMonitor::~ApsMonitor() 
{
    if (loadfilehandle_ != nullptr){
        dlclose(loadfilehandle_);
        loadfilehandle_ = nullptr;
    }
}

void ApsMonitor::SetApsScene(const std::string &sceneName, bool onOff)
{
#ifdef APS_ENABLE
    LoadApsFuncOnce();
    if (setFunc_ == nullptr) {
        TLOGE(WmsLogTag::WMS_MAIN, "setFunction failed!");
        return;
    }
    uint32_t state = static_cast<uint32_t>(onOff);
    setFunc_(PKG_NAME, sceneName, state);
#endif
    return;
}

void ApsMonitor::LoadApsFuncOnce()
{
    if (isloadapsfunc_) {
        return;
    }

    loadfilehandle_ = dlopen(APS_CLIENT_SO.c_str(), RTLD_NOW);
    if (loadfilehandle_ == nullptr) {
        TLOGE(WmsLogTag::WMS_MAIN, "handle loaded failed!");
        return;
    }

    setFunc_ = reinterpret_cast<SetSceneFunc>(dlsym(loadfilehandle_, "SetApsScene"));
    if (loadfilehandle_ == nullptr) {
        TLOGE(WmsLogTag::WMS_MAIN, "Function loaded failed!");
        dlclose(loadfilehandle_);
        return;
    }
    isloadapsfunc_ = true;
}
}   // namespace OHOS::Ace