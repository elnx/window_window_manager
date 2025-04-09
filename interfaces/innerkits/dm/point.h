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

#ifndef FOUNDATION_ROSEN_POINT_H
#define FOUNDATION_ROSEN_POINT_H

#include <cstdint>
#include <parcel.h>

namespace OHOS::Rosen {
class Point : public Parcelable {
public:
    int32_t posX_{ 0 };
    int32_t posY_{ 0 };

    Point() = default;

    Point(int32_t posX, int32_t posY) : posX_(posX), posY_(posY) {}

    bool Marshalling(Parcel& parcel) const override
    {
        return parcel.WriteInt32(posX_) && parcel.WriteInt32(posY_);
    }

    static Point* Unmarshalling(Parcel& parcel)
    {
        auto* point = new (std::nothrow) Point();
        if (point == nullptr) {
            return nullptr;
        }

        point->posX_ = parcel.ReadInt32();
        point->posY_ = parcel.ReadInt32();
        return point;
    }
};
} // namespace OHOS::Rosen

#endif /* FOUNDATION_ROSEN_POINT_H */
