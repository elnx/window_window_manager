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

#include "window_input_event_listen_manager.h"
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
class WindowInputEventListenManager::InputEventListenManagerImpl {
public:
    InputEventListenManagerImpl() {}
    ~InputEventListenManagerImpl() {}
    void RegisterInputEventListener(InputEventListenerIdentity listenerIdentity,
        const std::shared_ptr<IInputEventListenerCallback>& listener);
    void UnRegisterInputEventListener(InputEventListenerIdentity listenerIdentity);
    void SendInputEventToListener(std::shared_ptr<MMI::PointerEvent>& pointerEvent);
private:
    std::unordered_map<uint32_t, std::shared_ptr<IInputEventListenerCallback>> listeners_;
    std::mutex mutex_;
};

void WindowInputEventListenManager::InputEventListenManagerImpl::RegisterInputEventListener(
    InputEventListenerIdentity listenerIdentity,
    const std::shared_ptr<IInputEventListenerCallback>& listener)
{
    if (listener == nullptr || listenerIdentity >= InputEventListenerIdentity::INPUT_EVENT_LISTENER_MAX) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_[static_cast<uint32_t>(listenerIdentity)] = listener;
    TLOGI(WmsLogTag::WMS_EVENT, "Register inputEvent listener:%{public}d", static_cast<uint32_t>(listenerIdentity));
}
    
void WindowInputEventListenManager::InputEventListenManagerImpl::UnRegisterInputEventListener(
    InputEventListenerIdentity listenerIdentity)
{
    if (listenerIdentity >= InputEventListenerIdentity::INPUT_EVENT_LISTENER_MAX) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    listeners_.erase(static_cast<uint32_t>(listenerIdentity));
    TLOGI(WmsLogTag::WMS_EVENT, "Unregister inputEvent listener:%{public}d", static_cast<uint32_t>(listenerIdentity));
}
    
void WindowInputEventListenManager::InputEventListenManagerImpl::SendInputEventToListener(
    std::shared_ptr<MMI::PointerEvent>& pointerEvent)
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto iter = listeners_.begin(); iter != listeners_.end(); ++iter) {
        std::shared_ptr<IInputEventListenerCallback> listener = iter->second;
        listener->OnInputEvent(pointerEvent);
    }
}

WindowInputEventListenManager::WindowInputEventListenManager()
{
    pImpl_ = std::make_unique<InputEventListenManagerImpl>();
}
WindowInputEventListenManager::~WindowInputEventListenManager()
{

}
WindowInputEventListenManager& WindowInputEventListenManager::GetInstance()
{
    static sptr<WindowInputEventListenManager> instance = new WindowInputEventListenManager();
    return *instance;
}
void WindowInputEventListenManager::RegisterInputEventListener(InputEventListenerIdentity listenerIdentity,
    const std::shared_ptr<IInputEventListenerCallback>& listener)
{
    pImpl_->RegisterInputEventListener(listenerIdentity, listener);
}
void WindowInputEventListenManager::UnRegisterInputEventListener(InputEventListenerIdentity listenerIdentity)
{
    pImpl_->UnRegisterInputEventListener(listenerIdentity);
}
void WindowInputEventListenManager::SendInputEventToListener(std::shared_ptr<MMI::PointerEvent>& pointerEvent)
{
    pImpl_->SendInputEventToListener(pointerEvent);
}

}
}