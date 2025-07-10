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

#ifndef ATOMICSERVICE_BASIC_ENGINE_PLUGIN
#define ATOMICSERVICE_BASIC_ENGINE_PLUGIN

#include <string>
#include <dlfcn.h>
#include <mutex>

#include "parcel.h"

namespace OHOS::Rosen {
#ifdef WINDOW_ATOMIC_SERVICE_ATTRIBUTION_ENABLE
class AtomicServiceIconInfo : public virtual Parcelable {
public:
    AtomicServiceIconInfo() {}
    virtual ~AtomicServiceIconInfo() = default;

    // The following functions are used to get data
    std::string GetBundleName() const;
    std::string GetModuleName() const;
    std::string GetAbilityName() const;
    std::string GetCircleIcon() const;
    std::string GetEyelashRingIcon() const;
    std::string GetAppName() const;
    std::vector<std::string> GetDeviceTypes() const;
    std::vector<std::string> GetSupportWindowMode() const;
    bool GetResizable() const;

    // The following functions are used to set data
    void SetBundleName(const std::string& val);
    void SetModuleName(const std::string& val);
    void SetAbilityName(const std::string& val);
    void SetCircleIcon(const std::string& val);
    void SetEyelashRingIcon(const std::string& val);
    void SetAppName(const std::string& val);
    void SetDeviceTypes(const std::vector<std::string>& val);
    void SetSupportWindowMode(const std::vector<std::string>& val);
    void SetResizable(bool val);

    // The following functions are used for serialization and deserialization
    bool Marshalling(Parcel& parcel) const override;
    static AtomicServiceIconInfo *Unmarshalling(Parcel& parcel);

private:
    // Member variable
    std::string bundleName_;
    std::string moduleName_;
    std::string abilityName_;
    std::string circleIcon_;
    std::string eyelashRingIcon_;
    std::string appName_;
    std::vector<std::string> supportWindowMode_;
    std::vector<std::string> deviceTypes_;
    bool resizable_;
};

class AtomicServiceBasicEnginePlugin {
private:
    AtomicServiceBasicEnginePlugin();
    ~AtomicServiceBasicEnginePlugin();

    typedef int32_t GetAtomicserviceIconInfoPlugin(
        std::string bundleName, AtomicServiceIconInfo** atomicserviceIconInfo);
    typedef void FreeData(AtomicServiceIconInfo* data);
    
    std::mutex mutex_;
    void* atomicServiceBasicEngine_ = nullptr;
    AtomicServiceIconInfo* atomicserviceIconInfo_ = nullptr;
    GetAtomicserviceIconInfoPlugin* getAtomicserviceIconInfoPlugin = nullptr;
    FreeData* freeData = nullptr;
    
public:
    static AtomicServiceBasicEnginePlugin& GetInstance();
    int32_t releaseData();
    std::vector<std::string> getParamsFromAtomicServiceBasicEngine(const std::string& bundleName);
}; // AtomicServiceBasicEnginePlugin
#endif // ATOMIC_SERVICE_ATTRIBUTION_ENABLE
} // namespace OHOS::Rosen
#endif // ATOMICSERVICE_BASIC_ENGINE_PLUGIN
