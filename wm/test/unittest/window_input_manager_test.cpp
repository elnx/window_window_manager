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
#include "pointer_event.h"
#include "window_input_manager_client.h"
#include "window_input_manager_impl.h"
#include "singleton_mocker.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class WindowEventLister : public IInputEventRecipientCallback {
public:
    WindowEventLister() noexcept = default;
    ~WindowEventLister() = default;

    InputEventWMProcessBehavior OnInputEvent(const std::shared_ptr<OHOS::MMI::PointerEvent>& pointerEvent) override
    {
        recipientPointerEvent_ = std::make_shared<OHOS::MMI::PointerEvent>(*pointerEvent);
        return InputEventWMProcessBehavior::BEHAVIOR_INTERCEPT;

    }
public:
    std::shared_ptr<OHOS::MMI::PointerEvent> recipientPointerEvent_ = OHOS::MMI::PointerEvent::Create();
};

class WindowInputEventListenManagerTest : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
    WindowInputManagerImpl& windowInputManager_ = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener_;
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent_ = OHOS::MMI::PointerEvent::Create();
};

void WindowInputEventListenManagerTest::SetUp()
{
    listener_ = std::make_shared<WindowEventLister>();
}

void WindowInputEventListenManagerTest::TearDown() {}

/**
 * @tc.name: SendInputEventBeforeSystemNormal01
 * @tc.desc: check SendInputEventBeforeSystem
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, SendInputEventBeforeSystemNormal01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener_);
    // 发送事件
    bool ret = windowInputManager_.SendInputEventBeforeSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 pointerid
    EXPECT_EQ(ret, true);

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW,
        InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS);

    pointerEvent_->SetPointerId(7);  // 7 pointerid
    ret = windowInputManager_.SendInputEventBeforeSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 pointerid
    EXPECT_EQ(ret, false);
}
/**
 * @tc.name: SendInputEventAfterSystemNormal01
 * @tc.desc: check SendInputEventAfterSystem
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, SendInputEventAfterSystemNormal01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener_);
    // 发送事件
    windowInputManager_.SendInputEventAfterSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 pointerid

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW,
        InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS);

    pointerEvent_->SetPointerId(7);  // 7 pointerid
    windowInputManager_.SendInputEventAfterSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 pointerid
}
/**
 * @tc.name: RegisterInputEventRecipientInvalidIdentityBefore01
 * @tc.desc: check RegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, RegisterInputEventRecipientInvalidIdentityBefore01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_INVALID, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener_);
    // 发送事件
    windowInputManager_.SendInputEventBeforeSystem(pointerEvent_);
    EXPECT_EQ(0, listener_->recipientPointerEvent_->GetPointerId());  // 0 pointerid
}
/**
 * @tc.name: RegisterInputEventRecipientInvalidIdentityAfter01
 * @tc.desc: check RegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, RegisterInputEventRecipientInvalidIdentityAfter01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_INVALID, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener_);
    // 发送事件
    windowInputManager_.SendInputEventAfterSystem(pointerEvent_);
    EXPECT_EQ(0, listener_->recipientPointerEvent_->GetPointerId());  // 0 pointerid
}
/**
 * @tc.name: UnRegisterInputEventRecipientInvalidIdentityBefore01
 * @tc.desc: check UnRegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, UnRegisterInputEventRecipientInvalidIdentityBefore01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener_);
    // 发送事件
    windowInputManager_.SendInputEventBeforeSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_INVALID,
        InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS);

    pointerEvent_->SetPointerId(7);  // 7 pointerid
    windowInputManager_.SendInputEventBeforeSystem(pointerEvent_);
    EXPECT_EQ(7, listener_->recipientPointerEvent_->GetPointerId());  // 7 pointerid

    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW,
        InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS);
}
/**
 * @tc.name: UnRegisterInputEventRecipientInvalidIdentityAfter01
 * @tc.desc: check UnRegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, UnRegisterInputEventRecipientInvalidIdentityAfter01, TestSize.Level1)
{
    // 初始化测试数据
    pointerEvent_->SetPointerId(6);  // 6 pointerid
    listener_->recipientPointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener_);
    // 发送事件
    windowInputManager_.SendInputEventAfterSystem(pointerEvent_);
    EXPECT_EQ(6, listener_->recipientPointerEvent_->GetPointerId());  // 6 

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_INVALID,
        InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS);

    pointerEvent_->SetPointerId(7);  // 7 pointerid
    windowInputManager_.SendInputEventAfterSystem(pointerEvent_);
    EXPECT_EQ(7, listener_->recipientPointerEvent_->GetPointerId());  // 7 pointerid

    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW,
        InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS);
}
}
}