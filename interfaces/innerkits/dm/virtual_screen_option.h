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

#ifndef FOUNDATION_DM_VIRTUAL_SCREEN_OPTION_H
#define FOUNDATION_DM_VIRTUAL_SCREEN_OPTION_H

#include <cstdint>
#include <string>
#include <surface.h>
#include <vector>
#include "dm_common.h"

namespace OHOS::Rosen {
class VirtualScreenOption : public Parcelable {
public:
    std::string name_;
    uint32_t width_{0};
    uint32_t height_{0};
    float density_{0.0};
    sptr<Surface> surface_;
    int32_t flags_{0};
    bool isForShot_{true};
    std::vector<uint64_t> missionIds_;
    VirtualScreenType virtualScreenType_{VirtualScreenType::UNKNOWN};

    VirtualScreenOption() = default;

    explicit VirtualScreenOption(const std::string &name) : name_(name) {}

    VirtualScreenOption(const std::string &name, uint32_t width, uint32_t height, float density, sptr<Surface> surface,
        int32_t flags)
        : name_(name), width_(width), height_(height), density_(density), surface_(surface), flags_(flags)
    {}

    VirtualScreenOption(const std::string &name, uint32_t width, uint32_t height, float density, sptr<Surface> surface,
        int32_t flags, bool isForShot)
        : name_(name), width_(width), height_(height), density_(density), surface_(surface), flags_(flags),
          isForShot_(isForShot)
    {}

    VirtualScreenOption(const std::string &name, uint32_t width, uint32_t height, float density, sptr<Surface> surface,
        int32_t flags, bool isForShot, std::vector<uint64_t> missionIds, VirtualScreenType virtualScreenType)
        : name_(name), width_(width), height_(height), density_(density), surface_(surface), flags_(flags),
          isForShot_(isForShot), missionIds_(missionIds), virtualScreenType_(virtualScreenType)
    {}

    bool Marshalling(Parcel& parcel) const override
    {
        return parcel.WriteString(name_) && parcel.WriteUint32(width_) && parcel.WriteUint32(height_) &&
               parcel.WriteFloat(density_) && parcel.WriteInt32(flags_) && parcel.WriteBool(isForShot_) &&
               parcel.WriteUInt64Vector(missionIds_);
    }

    static VirtualScreenOption* Unmarshalling(Parcel& parcel)
    {
        std::string name = parcel.ReadString();
        uint32_t width = parcel.ReadUint32();
        uint32_t height = parcel.ReadUint32();
        float density = parcel.ReadFloat();
        int32_t flags = parcel.ReadInt32();
        bool isForShot = parcel.ReadBool();
        std::vector<uint64_t> missionIds;
        parcel.ReadUInt64Vector(&missionIds);

        auto* virScrOption = new (std::nothrow) VirtualScreenOption();
        if (virScrOption == nullptr) {
            return nullptr;
        }

        virScrOption->name_ = name;
        virScrOption->width_ = width;
        virScrOption->height_ = height;
        virScrOption->density_ = density;
        virScrOption->flags_ = flags;
        virScrOption->isForShot_ = isForShot;
        virScrOption->missionIds_ = missionIds;
        return virScrOption;
    }
};
} // namespace OHOS::Rosen

#endif /* FOUNDATION_DM_VIRTUAL_SCREEN_OPTION_H */
