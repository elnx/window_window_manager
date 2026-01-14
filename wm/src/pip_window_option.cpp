/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#include "js_runtime_utils.h"
#include "pip_window_option.h"
#include "window_manager_hilog.h"
#include "ani.h"

namespace OHOS {
namespace Rosen {
constexpr uint32_t PIP_LOW_PRIORITY = 0;
constexpr uint32_t PIP_HIGH_PRIORITY = 1;
PipWindowOption::PipWindowOption()
{
}

void PipWindowOption::ClearAniRefs(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]ClearAniRefs");
    if (customNodeController_) {
        env->GlobalReference_Delete(customNodeController_);
        customNodeController_ = nullptr;
    }
    if (typeNode_) {
        env->GlobalReference_Delete(typeNode_);
        typeNode_ = nullptr;
    }
    if (storage_) {
        env->GlobalReference_Delete(storage_);
        storage_ = nullptr;
    }
}

void PipWindowOption::SetContext(void* contextPtr)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetContext");
    contextPtr_ = contextPtr;
}

void PipWindowOption::SetNavigationId(const std::string& navigationId)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetNavigationId:%{public}s", navigationId.c_str());
    navigationId_ = navigationId;
}

void PipWindowOption::SetPipTemplate(uint32_t templateType)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetPipTemplate:%{public}u", templateType);
    templateType_ = templateType;
}

void PipWindowOption::SetDefaultWindowSizeType(uint32_t defaultWindowSizeType)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetDefaultWindowSizeType:%{public}u", defaultWindowSizeType);
    defaultWindowSizeType_ = defaultWindowSizeType;
}

void PipWindowOption::SetPiPControlStatus(PiPControlType controlType, PiPControlStatus status)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetPiPControlStatus controlType:%{public}u, status:%{public}d", controlType, status);
    for (auto& controlStatusInfo : pipControlStatusInfoList_) {
        if (controlType == controlStatusInfo.controlType) {
            controlStatusInfo.status = status;
            return;
        }
    }
    PiPControlStatusInfo newPiPControlStatusInfo {controlType, status};
    pipControlStatusInfoList_.push_back(newPiPControlStatusInfo);
}

void PipWindowOption::SetPiPControlEnabled(PiPControlType controlType, PiPControlStatus enabled)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetPiPControlEnabled controlType:%{public}u, enabled:%{public}d", controlType, enabled);
    for (auto& controlEnableInfo : pipControlEnableInfoList_) {
        if (controlType == controlEnableInfo.controlType) {
            controlEnableInfo.enabled = enabled;
            return;
        }
    }
    PiPControlEnableInfo newPiPControlEnableInfo {controlType, enabled};
    pipControlEnableInfoList_.push_back(newPiPControlEnableInfo);
}

void PipWindowOption::SetContentSize(uint32_t width, uint32_t height)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetContentSize width:%{public}u , height:%{public}u", width, height);
    contentWidth_ = width;
    contentHeight_ = height;
}

void PipWindowOption::SetControlGroup(std::vector<std::uint32_t> controlGroup)
{
    for (auto item:controlGroup){
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetControlGroup value:%{public}u", item);
    }
    controlGroup_ = controlGroup;
}

void PipWindowOption::SetNodeControllerRef(ani_ref ref)
{
    if (ref != nullptr) {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetNodeControllerRef");
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]NodeControllerRef is null, not set");
    }
    customNodeController_ = ref;
}

void PipWindowOption::SetStorageRef(ani_ref ref)
{
    if(ref != nullptr) {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetStorageRef");
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]SetStorageRef is null");
    }
    storage_ = ref;
}

ani_ref PipWindowOption::GetNodeControllerRef() const
{
    return customNodeController_;
}

ani_ref PipWindowOption::GetStorageRef() const
{
    return storage_;
}

void PipWindowOption::SetTypeNodeRef(ani_ref ref)
{
    typeNode_ = ref;
}

ani_ref PipWindowOption::GetTypeNodeRef() const
{
    return typeNode_;
}

void PipWindowOption::RegisterPipContentListenerWithType(const std::string& type,
    ani_ref updateNodeCallbackRef)
{
    pipContentlistenerMap_[type] = updateNodeCallbackRef;
}

void PipWindowOption::UnRegisterPipContentListenerWithType(const std::string& type)
{
    pipContentlistenerMap_.erase(type);
}

ani_ref PipWindowOption::GetPipContentCallbackRef(const std::string& type)
{
    auto iter = pipContentlistenerMap_.find(type);
    if (iter == pipContentlistenerMap_.end()) {
        return nullptr;
    }
    return iter->second;
}

void* PipWindowOption::GetContext() const
{
    return contextPtr_;
}

std::string PipWindowOption::GetNavigationId() const
{
    return navigationId_;
}

uint32_t PipWindowOption::GetPipTemplate()
{
    return templateType_;
}

uint32_t PipWindowOption::GetDefaultWindowSizeType() const
{
    return defaultWindowSizeType_;
}

void PipWindowOption::GetContentSize(uint32_t& width, uint32_t& height)
{
    width = contentWidth_;
    height = contentHeight_;
}

std::vector<std::uint32_t> PipWindowOption::GetControlGroup()
{
    return controlGroup_;
}

std::vector<PiPControlStatusInfo> PipWindowOption::GetControlStatus()
{
    return pipControlStatusInfoList_;
}

std::vector<PiPControlEnableInfo> PipWindowOption::GetControlEnable()
{
    return pipControlEnableInfoList_;
}

void PipWindowOption::SetXComponentController(std::shared_ptr<XComponentController> xComponentController)
{
    if(xComponentController != nullptr){
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetXComponentController");
    }else {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]XComponentController is null, not set");
    }
    xComponentController_ = xComponentController;
}

std::shared_ptr<XComponentController> PipWindowOption::GetXComponentController()
{
    return xComponentController_;
}

void PipWindowOption::SetTypeNodeEnabled(bool enable)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]SetTypeNodeEnabled:%{public}d", enable);
    useTypeNode_ = enable;
}

bool PipWindowOption::IsTypeNodeEnabled() const
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]IsTypeNodeEnabled:%{public}d", useTypeNode_);
    return useTypeNode_;
}

uint32_t PipWindowOption::GetPipPriority(uint32_t pipTemplateType) const
{
    if (pipTemplateType >= static_cast<uint32_t>(PiPTemplateType::END)) {
        TLOGE(WmsLogTag::WMS_PIP, "param invalid, pipTemplateType is %{public}d", pipTemplateType);
        return PIP_LOW_PRIORITY;
    }
    if (pipTemplateType == static_cast<uint32_t>(PiPTemplateType::VIDEO_PLAY) ||
        pipTemplateType == static_cast<uint32_t>(PiPTemplateType::VIDEO_LIVE)) {
        return PIP_LOW_PRIORITY;
    } else {
        return PIP_HIGH_PRIORITY;
    }
}

void PipWindowOption::GetPiPTemplateInfo(PiPTemplateInfo& pipTemplateInfo)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]GetPiPTemplateInfo start");
    pipTemplateInfo.pipTemplateType = templateType_;
    pipTemplateInfo.controlGroup = controlGroup_;
    pipTemplateInfo.priority = GetPipPriority(templateType_);
    pipTemplateInfo.defaultWindowSizeType = defaultWindowSizeType_;
    pipTemplateInfo.pipControlStatusInfoList = pipControlStatusInfoList_;
    pipTemplateInfo.pipControlEnableInfoList = pipControlEnableInfoList_;
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][wm]GetPiPTemplateInfo finish");
}
} // namespace Rosen
} // namespace OHOS