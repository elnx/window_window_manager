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
#include "scene_board_judgement.h"
#include "singleton_mocker.h"
#include "mock_window_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

namespace {

class WindowMangerPatternTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    int32_t userId_ = 100;
    sptr<WindowManager> instance_ = nullptr;

    // Use mock, make windowAdapter return ok.
    int32_t mockUserId_ = 200;
    sptr<WindowManager> mockInstance_ = nullptr;
};

void WindowMangerPatternTest::SetUpTestCase() {}

void WindowMangerPatternTest::TearDownTestCase() {}

void WindowMangerPatternTest::SetUp()
{
    instance_ = &WindowManager::GetInstance(userId_);
}

void WindowMangerPatternTest::TearDown()
{
    WindowManager::RemoveInstanceByUserId(userId_);
    WindowManager::RemoveInstanceByUserId(mockUserId_);
}

namespace {
}
} // namespace
} // namespace Rosen
} // namespace OHOS