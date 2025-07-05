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

#ifndef OHOS_ROSEN_WINDOW_COORDINATE_HELPER_H
#define OHOS_ROSEN_WINDOW_COORDINATE_HELPER_H

#include "wm_common.h"

namespace OHOS {
namespace Rosen {
/**
 * @class WindowCoordinateHelper
 *
 * @brief Utility class for coordinate transformations between window-relative and global coordinate system.
 */
class WindowCoordinateHelper {
public:
    /**
     * Convert a position from client (window-relative) coordinates to global coordinates.
     *
     * The windowRect represents the window's original (unscaled) rectangle in global coordinates.
     * Since the actual displayed window may be scaled, the conversion applies the given transform
     * to windowRect before computing the global position.
     *
     * @param windowRect The unscaled window rectangle in global coordinates.
     * @param transform The transform applied to the window, including scaling factors and the pivot (scaling center).
     * @param relativePos The position in window-relative coordinates.
     * @return The position in global coordinates.
     */
    static Position ClientToGlobalDisplay(
        const Rect& windowRect, const Transform& transform, const Position& relativePos);

    /**
     * Convert a position from global coordinates to client (window-relative) coordinates.
     *
     * The windowRect represents the window's original (unscaled) rectangle in global coordinates.
     * Since the actual displayed window may be scaled, the conversion applies the given transform
     * to windowRect before computing the relative position.
     *
     * @param windowRect The unscaled window rectangle in global coordinates.
     * @param transform The transform applied to the window, including scaling factors and the pivot (scaling center).
     * @param globalPos The position in global coordinates.
     * @return The position in window-relative coordinates.
     */
    static Position GlobalDisplayToClient(
        const Rect& windowRect, const Transform& transform, const Position& globalPos);

private:
    static bool IsZero(float value);

    /**
     * Compute the scaled rectangle after applying the Transform.
     *
     * @param rect The original rectangle.
     * @param transform The transform applied to the rect, including scaling factors and pivot (scaling center).
     * @return The scaled rectangle.
     */
    static Rect ComputeScaledRect(const Rect& rect, const Transform& transform);
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_WINDOW_COORDINATE_HELPER_H
