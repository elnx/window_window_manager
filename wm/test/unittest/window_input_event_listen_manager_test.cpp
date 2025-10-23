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
#include "window_input_event_listen_manager.h"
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

class WindowEventLister : public IInputEventListenerCallback {
public:
    WindowEventLister() noexcept = default;
    ~WindowEventLister() = default;

    void OnInputEvent(const std::shared_ptr<OHOS::MMI::PointerEvent>& pointerEvent) override
    {
        pointerEvent_ = std::make_shared<OHOS::MMI::PointerEvent>(*pointerEvent);

    }
public:
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent_ = OHOS::MMI::PointerEvent::Create();
};

/**
 * @tc.name: SendInputEventToListener01
 * @tc.desc: check SendInputEventToListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, SendInputEventToListener01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputEventListenManager& windowInputManager = WindowInputEventListenManager::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    windowInputManager.RegisterInputEventListener(
        InputEventListenerIdentity::INPUT_EVENT_LISTENER_SENSEFLOW, listener);
    // 发送事件
    windowInputManager.SendInputEventToListener(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid

    // 去注册监听
    windowInputManager.UnRegisterInputEventListener(InputEventListenerIdentity::INPUT_EVENT_LISTENER_SENSEFLOW);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    windowInputManager.SendInputEventToListener(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid
}
/**
 * @tc.name: RegisterInputEventListener01
 * @tc.desc: check RegisterInputEventListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, RegisterInputEventListener01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputEventListenManager& windowInputManager = WindowInputEventListenManager::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    windowInputManager.RegisterInputEventListener(
        InputEventListenerIdentity::INPUT_EVENT_LISTENER_MAX, listener);
    // 发送事件
    windowInputManager.SendInputEventToListener(pointerEvent);
    EXPECT_EQ(0, listener->pointerEvent_->GetPointerId());  // 0 pointerid

}
/**
 * @tc.name: UnRegisterInputEventListener01
 * @tc.desc: check UnRegisterInputEventListener
 * @tc.type: FUNC
 */
HWTEST_F(WindowInputEventListenManagerTest, UnRegisterInputEventListener01, TestSize.Level1)
{
    // 初始化测试数据
    WindowInputEventListenManager& windowInputManager = WindowInputEventListenManager::GetInstance();
    std::shared_ptr<WindowEventLister> listener = std::make_shared<WindowEventLister>();
    std::shared_ptr<OHOS::MMI::PointerEvent> pointerEvent = OHOS::MMI::PointerEvent::Create();
    pointerEvent->SetPointerId(6);  // 6 pointerid
    listener->pointerEvent_->SetPointerId(0); // 0 pointerid
    // 注册事件监听回调
    windowInputManager.RegisterInputEventListener(
        InputEventListenerIdentity::INPUT_EVENT_LISTENER_SENSEFLOW, listener);
    // 发送事件
    windowInputManager.SendInputEventToListener(pointerEvent);
    EXPECT_EQ(6, listener->pointerEvent_->GetPointerId());  // 6 pointerid

    // 去注册监听
    windowInputManager.UnRegisterInputEventListener(InputEventListenerIdentity::INPUT_EVENT_LISTENER_MAX);

    pointerEvent->SetPointerId(7);  // 7 pointerid
    windowInputManager.SendInputEventToListener(pointerEvent);
    EXPECT_EQ(7, listener->pointerEvent_->GetPointerId());  // 7 pointerid

    windowInputManager.UnRegisterInputEventListener(InputEventListenerIdentity::INPUT_EVENT_LISTENER_SENSEFLOW);
}
}
}