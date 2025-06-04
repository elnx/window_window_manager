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

#include <gtest/gtest.h>

#include "session/host/include/session_coordinate_helper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class SessionCoordinateHelperTest : public Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

// /**
//  * @tc.name: RelativeToGlobalDisplayRect01
//  * @tc.desc: Convert relative rect to global rect with valid screen session
//  * @tc.type: FUNC
//  */
// HWTEST_F(SessionCoordinateHelperTest, RelativeToGlobalDisplayRect, TestSize.Level1)
// {
//     DisplayId displayId = 1001;
//     WSRect relativeRect {10, 20, 100, 200};

//     auto mockScreenSession = sptr<MockScreenSession>::MakeSptr();
//     EXPECT_CALL(*mockScreenSession, GetScreenProperty())
//         .WillOnce(Return(ScreenProperty().SetXY(100, 200)));

//     EXPECT_CALL(MockScreenSessionManagerClient::GetInstance(), GetScreenSession(displayId))
//         .WillOnce(Return(mockScreenSession));

//     WSRect result = SessionCoordinateHelper::RelativeToGlobalDisplayRect(displayId, relativeRect);
//     ASSERT_EQ(result.posX_, 110);
//     ASSERT_EQ(result.posY_, 220);
//     ASSERT_EQ(result.width_, 100);
//     ASSERT_EQ(result.height_, 200);
// }


} // namespace Rosen
} // namespace OHOS