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

#include <gtest/gtest.h>

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowCoordinateHelperTest : public Test {
public:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: TestComputeScaledRect
 * @tc.desc: Test scaling with pivot (centered) and uniform scale
 * @tc.type: FUNC
 */
HWTEST_F(WindowCoordinateHelperTest, TestComputeScaledRect, TestSize.Level1)
{
    Rect rect { 100, 100, 100, 100 };

    // case 1: center point scaling
    {
        Transform transform;
        transform.pivotX_ = 0.5f;
        transform.pivotY_ = 0.5f;
        transform.scaleX_ = 0.5f;
        transform.scaleY_ = 0.5f;
        Rect expected { 125, 125, 50, 50 };
        Rect result = WindowCoordinateHelper::ComputeScaledRect(rect, transform);
        ASSERT_EQ(result, expected);
    }

    // case 2: top-left corner scaling
    {
        Transform transform;
        transform.pivotX_ = 0.0f;
        transform.pivotY_ = 0.0f;
        transform.scaleX_ = 0.5f;
        transform.scaleY_ = 0.5f;
        Rect expected { 100, 100, 50, 50 };
        Rect result = WindowCoordinateHelper::ComputeScaledRect(rect, transform);
        ASSERT_EQ(result, expected);
    }
}

/**
 * @tc.name: TestClientToGlobalDisplay
 * @tc.desc: Verify conversion from client (window-relative) to global coordinates
 * @tc.type: FUNC
 */
HWTEST_F(WindowCoordinateHelperTest, TestClientToGlobalDisplay, TestSize.Level1)
{
    Position relativePos { 10, 20 };
    Rect windowRect { 100, 100, 100, 100 };
    // center point scaling
    Transform transform;
    transform.pivotX_ = 0.5f;
    transform.pivotY_ = 0.5f;
    transform.scaleX_ = 0.5f;
    transform.scaleY_ = 0.5f;


    Position result = WindowCoordinateHelper::ClientToGlobalDisplay(windowRect, transform, relativePos);
    // scaled rect = (125, 125, 50, 50)
    // scaled position = (5, 10)
    ASSERT_EQ(result.x, 130);
    ASSERT_EQ(result.y, 135);
}

/**
 * @tc.name: TestGlobalToRelative
 * @tc.desc: Verify conversion from global to client (window-relative) coordinates
 * @tc.type: FUNC
 */
HWTEST_F(WindowCoordinateHelperTest, TestGlobalToRelative, TestSize.Level1)
{
    Position globalPos { 130, 135 };
    Rect windowRect { 100, 100, 100, 100 };
    // center point scaling
    Transform transform;
    transform.pivotX_ = 0.5f;
    transform.pivotY_ = 0.5f;
    transform.scaleX_ = 0.5f;
    transform.scaleY_ = 0.5f;

    Position result = WindowCoordinateHelper::GlobalDisplayToClient(windowRect, transform, globalPos);
    // scaled rect = (125, 125, 50, 50)
    ASSERT_EQ(result.x, 10);
    ASSERT_EQ(result.y, 20);
}

/**
 * @tc.name: TestGlobalDisplayToClientWithZeroScale
 * @tc.desc: Verify conversion from global to client (window-relative) coordinates with zero scale
 * @tc.type: FUNC
 */
HWTEST_F(WindowCoordinateHelperTest, TestGlobalDisplayToClientWithZeroScale, TestSize.Level1)
{
    Position globalPos { 130, 135 };
    Rect windowRect { 100, 100, 100, 100 };
    Transform transform;
    transform.pivotX_ = 0.5f;
    transform.pivotY_ = 0.5f;
    transform.scaleX_ = 0.0f;
    transform.scaleY_ = 0.0f;

    Position result = WindowCoordinateHelper::GlobalDisplayToClient(windowRect, transform, globalPos);
    ASSERT_EQ(result.x, 0);
    ASSERT_EQ(result.y, 0);
}
} // namespace Rosen
} // namespace OHOS