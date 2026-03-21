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

#ifndef OHOS_FLOAT_VIEW_TEMPLATE_INFO_H
#define OHOS_FLOAT_VIEW_TEMPLATE_INFO_H

#include "wm_common.h"

namespace OHOS::Rosen {
class FloatViewTemplateInfo : public Parcelable {
public:
    FloatViewTemplateInfo() = default;
    ~FloatViewTemplateInfo() override = default;

    uint32_t template_ {};
    bool visibleInApp_ {false};
    bool bindWithFloatingBall_ {false};
    uint32_t bindWindowId_ {0};
    Rect rect_ {};

    // LCOV_EXCL_START
    bool Marshalling(Parcel& parcel) const override
    {
        if (!parcel.WriteUint32(template_) || !parcel.WriteBool(visibleInApp_) ||
            !parcel.WriteBool(bindWithFloatingBall_) || !parcel.WriteUint32(bindWindowId_)) {
            return false;
        }
        if (!parcel.WriteInt32(rect_.posX_) || !parcel.WriteInt32(rect_.posY_) ||
            !parcel.WriteUint32(rect_.width_) || !parcel.WriteUint32(rect_.height_)) {
            return false;
        }
        return true;
    }
    // LCOV_EXCL_STOP

    static FloatViewTemplateInfo* Unmarshalling(Parcel& parcel)
    {
        std::unique_ptr<FloatViewTemplateInfo> fwTemplateInfo = std::make_unique<FloatViewTemplateInfo>();
        if (!parcel.ReadUint32(fwTemplateInfo->template_) || !parcel.ReadBool(fwTemplateInfo->visibleInApp_) ||
            !parcel.ReadBool(fwTemplateInfo->bindWithFloatingBall_) ||
            !parcel.ReadUint32(fwTemplateInfo->bindWindowId_)) {
            return nullptr;
        }
        if (!parcel.ReadInt32(fwTemplateInfo->rect_.posX_) || !parcel.ReadInt32(fwTemplateInfo->rect_.posY_) ||
            !parcel.ReadUint32(fwTemplateInfo->rect_.width_) || !parcel.ReadUint32(fwTemplateInfo->rect_.height_)) {
            return nullptr;
        }
        return fwTemplateInfo.release();
    }
};
} // namespace OHOS::Rosen
#endif // OHOS_FLOAT_VIEW_TEMPLATE_INFO_H