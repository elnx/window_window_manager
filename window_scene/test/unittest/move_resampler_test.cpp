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
#include "move_resampler.h"

#include <gtest/gtest.h>

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class MoveResamplerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    MoveResampler moveResampler;
};
void MoveResamplerTest::SetUpTestCase() {}
void MoveResamplerTest::TearDownTestCase() {}
void MoveResamplerTest::SetUp() {}
void MoveResamplerTest::TearDown() {}

/**
 * @tc.name: TestOneEuroFilterInitialBehavior
 * @tc.desc: Verify OneEuroFilter reset, first input, and time reversal behavior
 * @tc.type: FUNC
 */
HWTEST_F(MoveResamplerTest, TestOneEuroFilterInitialBehavior, TestSize::Level1)
{
    OneEuroFilter filter;

    // Case 1: First input => return raw value
    double v1 = filter.Filter(1000, 10.0);
    EXPECT_EQ(v1, 10.0);

    // Case 2: Time goes backwards => reset and return raw value
    double v2 = filter.Filter(900, 20.0);
    EXPECT_EQ(v2, 20.0);

    // Case 3: Large jump (>50ms) => reset
    double v3 = filter.Filter(200000, 30.0);
    EXPECT_EQ(v3, 30.0);
}

/**
 * @tc.name: TestOneEuroFilterLowpassSmoothing
 * @tc.desc: Verify OneEuroFilter smooths values
 * @tc.type: FUNC
 */
HWTEST_F(MoveResamplerTest, TestOneEuroFilterLowpassSmoothing, TestSize::Level1)
{
    OneEuroFilter filter;

    filter.Filter(0, 0.0);  // Init

    // small change → smoothed result should be closer to previous
    double r = filter.Filter(10000, 1.0);
    EXPECT_LT(r, 1.0);
    EXPECT_GT(r, 0.0);
}

/**
 * @tc.name: TestMoveResamplerPushEventCleanup
 * @tc.desc: Verify PushEvent removes old events outside max interval
 * @tc.type: FUNC
 */
HWTEST_F(MoveResamplerTest, TestMoveResamplerPushEventCleanup, TestSize::Level1)
{
    MoveResampler r(10000); // 10ms window

    r.PushEvent(1000, 0, 0);
    r.PushEvent(5000, 1, 1);
    r.PushEvent(20000, 2, 2); // should remove 1000 & 5000

    EXPECT_EQ(r.events_.size(), 1);
    EXPECT_EQ(r.events_.front().posX, 2);
}

} // namespace Rosen
} // namespace OHOS
