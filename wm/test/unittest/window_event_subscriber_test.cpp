/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "window_event_subscriber.h"
#include "common_event_manager.h"
#include "sys_cap_util.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
class WindowEventSubscriberTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};
void WindowEventSubscriberTest::SetUpTestCase() {}

void WindowEventSubscriberTest::TearDownTestCase() {}

void WindowEventSubscriberTest::SetUp() {}

void WindowEventSubscriberTest::TearDown() {}

sptr<OHOS::EventFwk::CommonEventData> CreateCommonEventData(const std::string& action)
{
    sptr<OHOS::EventFwk::CommonEventData> data = new OHOS::EventFwk::CommonEventData();
    sptr<OHOS::AAFwk::Want> want = new OHOS::AAFwk::Want();
    sptr<OHOS::AppExecFwk::ElementName> elementName = new OHOS::AppExecFwk::ElementName();
    if (want != nullptr && data != nullptr && elementName != nullptr) {
        elementName->SetBundleName(SysCapUtil::GetBundleName());
        want->SetAction(action);
        want->SetElement(*elementName);
        data->SetWant(*want);
    }
    return data;
}

namespace {

const std::string TOUCH_PREDICT_ENABLE = "touch.events.touchpredict";
/**
 * @tc.name: WindowEventSubscriber::OnReceiveEvent
 * @tc.desc: Test OnReceiveEvent function, enable touch predict.
 * @tc.type: FUNC
 */
HWTEST_F(WindowEventSubscriberTest, OnReceiveEvent, TestSize.Level1)
{
    auto data = CreateCommonEventData(TOUCH_PREDICT_ENABLE);
    CommonEventSubscribeInfo subscribeInfo;
    auto subscriber = std::make_shared<WindowEventSubscriber>(subscribeInfo);
    ASSERT_NE(subscriber, nullptr);
    subscriber->OnReceiveEvent(*data);
}

} // namespace
}
} // namespace Rosen
} // namespace OHOS
