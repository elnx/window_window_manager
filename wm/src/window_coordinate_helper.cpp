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

#include "window_coordinate_helper.h"

#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
bool WindowCoordinateHelper::IsZero(float value)
{
    constexpr float EPSILON = 0.001f;
    return std::fabs(value) < EPSILON;
}

Rect WindowCoordinateHelper::ComputeScaledRect(const Rect& rect, const Transform& transform)
{
    // Compute the absolute position of the scaling center (pivot)
    double pivotAbsX = static_cast<double>(rect.posX_) + rect.width_ * transform.pivotX_;
    double pivotAbsY = static_cast<double>(rect.posY_) + rect.height_ * transform.pivotY_;
    // Apply scaling to width and height
    double scaledWidth = rect.width_ * transform.scaleX_;
    double scaledHeight = rect.height_ * transform.scaleY_;
    // Recalculate the top-left corner after scaling
    double scaledPosX = pivotAbsX - scaledWidth * transform.pivotX_;
    double scaledPosY = pivotAbsY - scaledHeight * transform.pivotY_;
    return {
        static_cast<int32_t>(std::round(scaledPosX)),
        static_cast<int32_t>(std::round(scaledPosY)),
        static_cast<uint32_t>(std::round(scaledWidth)),
        static_cast<uint32_t>(std::round(scaledHeight))
    };
}

Position WindowCoordinateHelper::ClientToGlobalDisplay(
    const Rect& windowRect, const Transform& transform, const Position& relativePos)
{
    Rect scaledWindow = ComputeScaledRect(windowRect, transform);
    int32_t globalX = scaledWindow.posX_ + static_cast<int32_t>(std::round(relativePos.x * transform.scaleX_));
    int32_t globalY = scaledWindow.posY_ + static_cast<int32_t>(std::round(relativePos.y * transform.scaleY_));
    return { globalX, globalY };
}

Position WindowCoordinateHelper::GlobalDisplayToClient(
    const Rect& windowRect, const Transform& transform, const Position& globalPos)
{
    if (IsZero(transform.scaleX_) || IsZero(transform.scaleY_)) {
        TLOGE(WmsLogTag::WMS_LAYOUT,
            "The scaleX (%{public}.3f) or scaleY (%{public}.3f) is near zero, cannot convert position.",
            transform.scaleX_, transform.scaleY_);
        return { 0, 0 };
    }
    Rect scaledWindow = ComputeScaledRect(windowRect, transform);
    int32_t relativeX = static_cast<int32_t>((globalPos.x - scaledWindow.posX_) / transform.scaleX_);
    int32_t relativeY = static_cast<int32_t>((globalPos.y - scaledWindow.posY_) / transform.scaleY_);
    return { relativeX, relativeY };
}
} // namespace Rosen
} // namespace OHOS
