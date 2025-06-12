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

#include "../../../../common/include/session_helper.h"

#include <gtest/gtest.h>

#include "dm_common.h"
#include "window_manager_hilog.h"
#include "ws_common.h"

// using namespace FRAME_TRACE;
using namespace testing;
using namespace testing::ext;

namespace {
    std::string logMsg;
    void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char* tag,
        const char* msg)
    {
        logMsg = msg;
    }
}

namespace OHOS {
namespace Rosen {
class SessionHelperTest : public testing::Test {
public:
    SessionHelperTest() {}
    ~SessionHelperTest() {}
};
namespace {

/**
 * @tc.name: ConvertDisplayOrientationToFloat
 * @tc.desc: normal function
 * @tc.type: FUNC
 */
HWTEST_F(SessionHelperTest, ConvertDisplayOrientationToFloat, TestSize.Level1)
{
    EXPECT_EQ(SessionHelper::ConvertDisplayOrientationToFloat(DisplayOrientation::LANDSCAPE), 90.f);
    EXPECT_EQ(SessionHelper::ConvertDisplayOrientationToFloat(DisplayOrientation::PORTRAIT_INVERTED), 180.f);
    EXPECT_EQ(SessionHelper::ConvertDisplayOrientationToFloat(DisplayOrientation::LANDSCAPE_INVERTED), 270.f);
    EXPECT_EQ(SessionHelper::ConvertDisplayOrientationToFloat(DisplayOrientation::UNKNOWN), 0.f);
}

} // namespace
} // namespace Rosen
} // namespace OHOS