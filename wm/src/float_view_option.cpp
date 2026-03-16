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
    storage_ = storageRef;
}

void FwOption::SetRect(const Rect& rect)
{
    rect_ = rect;
}

void FwOption::SetVisibilityInApp(bool visible)
{
    visibleInApp_ = visible;
}

void FwOption::SetContext(void* contextPtr)
{
    contextPtr_ = contextPtr;
}

void FwOption::SetShowWhenCreate(bool showWhenCreate)
{
    showWhenCreate_ = showWhenCreate;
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
    return storage_;
}

Rect FwOption::GetRect() const
{
    return rect_;
}

bool FwOption::GetVisibilityInApp() const
{
    return visibleInApp_;
}

void* FwOption::GetContext() const
{
    return contextPtr_;
}

bool FwOption::GetShowWhenCreate() const
{
    return showWhenCreate_;
}

bool FwOption::IsRectValid() const  
{
    if (rect_.width_ == 0 || rect_.height_ == 0) {
        return false;
    }
    return true;
}

bool FwOption::IsUIPathValid() const
{
    return !uiPath_.empty();
}

void FwOption::GetFwTemplateInfo(FloatViewTemplateInfo& fwTemplateInfo) const
{
    fwTemplateInfo.template_ = template_;
    fwTemplateInfo.visibleInApp_ = visibleInApp_;
    fwTemplateInfo.rect_ = rect_;
    fwTemplateInfo.showWhenCreate_ = showWhenCreate_;
}

// LCOV_EXCL_STOP

} // namespace Rosen
} // namespace OHOS