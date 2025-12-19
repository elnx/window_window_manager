/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "display_manager.h"
#include "display_manager_config.h"
#include "future.h"
#include "wm_math.h"
#include "window_node.h"
#include "window_node_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowNodeEventTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};

void WindowNodeEventTest::SetUpTestCase()
{
}

void WindowNodeEventTest::TearDownTestCase()
{
}

void WindowNodeEventTest::SetUp()
{
}

void WindowNodeEventTest::TearDown()
{
}

namespace {
/**
 * @tc.name: GetTouchable01
 * @tc.desc: SetTouchable & GetTouchable
 * @tc.type: FUNC
 */
HWTEST_F(WindowNodeEventTest, GetTouchable01, TestSize.Level1)
{
    std::string windowName = "WindowNode33";
    auto property = CreateWindowProperty(33, windowName);
    ASSERT_NE(nullptr, property);
    sptr<WindowNode> windowNode = new WindowNode(property);
    ASSERT_NE(nullptr, windowNode);

    windowNode->SetTouchable(false);
    ASSERT_EQ(false, windowNode->GetTouchable());
    windowNode->SetTouchable(true);
    ASSERT_EQ(true, windowNode->GetTouchable());
}
}
}
}