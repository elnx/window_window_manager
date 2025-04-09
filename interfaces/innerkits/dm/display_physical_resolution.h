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

#ifndef FOUNDATION_ROSEN_DISPLAY_PHYSICAL_RESOLUTION_H
#define FOUNDATION_ROSEN_DISPLAY_PHYSICAL_RESOLUTION_H

#include <cstdint>
#include "dm_common.h"

namespace OHOS::Rosen {

/**
 * @brief fold display physical resolution
 */
class DisplayPhysicalResolution : public Parcelable {
public:
    FoldDisplayMode foldDisplayMode_{FoldDisplayMode::UNKNOWN};
    uint32_t physicalWidth_{0};
    uint32_t physicalHeight_{0};

    DisplayPhysicalResolution() = default;

    DisplayPhysicalResolution(FoldDisplayMode foldDisplayMode, uint32_t physicalWidth, uint32_t physicalHeight)
        : foldDisplayMode_(foldDisplayMode), physicalWidth_(physicalWidth), physicalHeight_(physicalHeight)
    {}

    bool Marshalling(Parcel& parcel) const override
    {
        return parcel.WriteUint32(static_cast<uint32_t>(foldDisplayMode_)) &&
               parcel.WriteUint32(physicalWidth_) && parcel.WriteUint32(physicalHeight_);
    }

    static DisplayPhysicalResolution* Unmarshalling(Parcel& parcel)
    {
        auto* displayPhysicalResolution = new (std::nothrow) DisplayPhysicalResolution();
        if (displayPhysicalResolution == nullptr) {
            return nullptr;
        }

        displayPhysicalResolution->foldDisplayMode_ = static_cast<FoldDisplayMode>(parcel.ReadUint32());
        displayPhysicalResolution->physicalWidth_ = parcel.ReadUint32();
        displayPhysicalResolution->physicalHeight_ = parcel.ReadUint32();
        return displayPhysicalResolution;
    }
};

} // namespace OHOS::Rosen

#endif /* FOUNDATION_ROSEN_DISPLAY_PHYSICAL_RESOLUTION_H */
