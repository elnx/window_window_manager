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

class WindowInputEventListenManagerTest : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
};

void WindowInputEventListenManagerTest::SetUp() {}

void WindowInputEventListenManagerTest::TearDown() {}

class WindowEventLister : public IInputEventRecipientCallback {
public:
    WindowEventLister() noexcept = default;
    ~WindowEventLister() = default;

    InputEventWMProcessBehavior OnInputEvent(const std::shared_ptr<OHOS::MMI::PointerEvent>& pointerEvent) override
    {
        pointerEvent_ = std::make_shared<OHOS::MMI::PointerEvent>(*pointerEvent);
        return InputEventWMProcessBehavior::BEHAVIOR_INTERCEPT;

    }
public:
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent_ = OHOS::MMI::PointerEvent::Create();
};

/**
 * @tc.name: SendInputEventBeforeSystem01
 * @tc.desc: check SendInputEventBeforeSystem
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, SendInputEventBeforeSystem01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener);
    // 发送事件
    bool ret = windowInputManager.SendInputEventBeforeSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid
    EXPECT_EQ(ret, true); 

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    ret = windowInputManager.SendInputEventBeforeSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid
    EXPECT_EQ(ret, false); 
}
/**
 * @tc.name: SendInputEventAfterSystem01
 * @tc.desc: check SendInputEventAfterSystem
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, SendInputEventAfterSystem01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener);
    // 发送事件
    windowInputManager.SendInputEventAfterSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    windowInputManager.SendInputEventAfterSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid
}
/**
 * @tc.name: RegisterInputEventRecipient01
 * @tc.desc: check RegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, RegisterInputEventRecipient01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_MAX, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener);
    // 发送事件
    windowInputManager.SendInputEventBeforeSystem(pointerEvent);
    EXPECT_EQ(0, listener->pointerEvent_->GetPointerId());  // 0 pointerid
}
/**
 * @tc.name: RegisterInputEventRecipient02
 * @tc.desc: check RegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, RegisterInputEventRecipient02, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_MAX, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener);
    // 发送事件
    windowInputManager.SendInputEventAfterSystem(pointerEvent);
    EXPECT_EQ(0, listener->pointerEvent_->GetPointerId());  // 0 pointerid
}
/**
 * @tc.name: UnRegisterInputEventRecipient01
 * @tc.desc: check UnRegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, UnRegisterInputEventRecipient01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS, listener);
    // 发送事件
    windowInputManager.SendInputEventBeforeSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_MAX);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    windowInputManager.SendInputEventBeforeSystem(pointerEvent);
    EXPECT_EQ(7, listener->pointerEvent_->GetPointerId());  // 7 pointerid

    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW);
}
/**
 * @tc.name: UnRegisterInputEventRecipient02
 * @tc.desc: check UnRegisterInputEventRecipient
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, UnRegisterInputEventRecipient02, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputManagerImpl& windowInputManager = WindowInputManagerImpl::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    WindowInputManagerClient::RegisterInputEventRecipient(
        InputEventRecipientIdentity::RECIPIENT_SENSEFLOW, InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS, listener);
    // 发送事件
    windowInputManager.SendInputEventAfterSystem(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 

    // 去注册监听
    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_MAX);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    windowInputManager.SendInputEventAfterSystem(pointerEvent);
    EXPECT_EQ(7, listener->pointerEvent_->GetPointerId());  // 7 pointerid

    WindowInputManagerClient::UnRegisterInputEventRecipient(InputEventRecipientIdentity::RECIPIENT_SENSEFLOW);
}
}
}