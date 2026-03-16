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

#include "float_view_option.h"

namespace OHOS {
namespace Rosen {
FwOption::FwOption()
{
}

void FwOption::SetTemplate(const uint32_t& type)
{
    template_ = type;
}

void FwOption::SetUIPath(const std::string& uiPath)
{
    uiPath_ = uiPath;
}

void FwOption::SetStorage(const std::shared_ptr<NativeReference> &storageRef)
{
    storageRef_ = storageRef;
}

void FwOption::SetRect(const Rect& rect)
{
    rect_ = rect;
}

void FwOption::SetVisibilityInApp(bool visible)
{
    visibleInApp_ = visible;
}

void FwOption::SetContext(const std::shared_ptr<AbilityRuntime::Context>& context)
{
    context_ = context;
}

// LCOV_EXCL_START
uint32_t FwOption::GetTemplate() const
{
    return template_;
}

std::string FwOption::GetUIPath() const
{
    return uiPath_;
}

std::shared_ptr<NativeReference> FwOption::GetStorage() const
{
    return storageRef_;
}

Rect FwOption::GetRect() const
{
    return rect_;
}

bool FwOption::GetVisibilityInApp() const
{
    return visibleInApp_;
}

std::weak_ptr<AbilityRuntime::Context> FwOption::GetContext() const
{
    return context_;
}

bool FwOption::IsRectValid() const  
{
    if (rect_.width <= 0 || rect_.height <= 0) {
        return false;
    }
    return true;
}

bool FwOption::IsUIPathValid() const
{
    return !uiPath_.empty();
}

void FwOption::GetFwTemplateInfo(FloatingViewTemplateInfo& fwTemplateInfo) const
{
    fwTemplateInfo.template_ = template_;
    fwTemplateInfo.visibleInApp_ = visibleInApp_;
    fwTemplateInfo.rect_ = rect_;
}

// LCOV_EXCL_STOP

} // namespace Rosen
} // namespace OHOS