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

#ifndef OHOS_ROSEN_WINDOW_INPUT_EVENT_LISTEN_MANAGER_H
#define OHOS_ROSEN_WINDOW_INPUT_EVENT_LISTEN_MANAGER_H
#include "wm_single_instance.h"
#include "window.h"

namespace OHOS {
namespace Rosen {
enum class InputEventListenerIdentity : uint32_t {
    INPUT_EVENT_LISTENER_SENSEFLOW = 0,
    INPUT_EVENT_LISTENER_MAX,
};
class IinputEventListenerCallback {
public:
    IinputEventListenerCallback() = default;
    virtual ~IinputEventListenerCallback() = default;
    virtual void OnInputEvent(const std::shared_ptr<MMI::PointerEvent>& pointerEvent) = 0;
};
/**
 * @class WindowInputEventListenManager
 *
 * @brief Used by the listener to receive input events.
 */
class WindowInputEventListenManager : public RefBase {
    WM_DECLARE_SINGLE_INSTANCE_BASE(WindowInputEventListenManager);
public:
    /**
     * Registers the listener of input events.
     * @param listenerIdentity identity identification
     * @param listener listener of the input event
     */
    void RegisterInputEventListener(InputEventListenerIdentity listenerIdentity,
        const std::shared_ptr<IinputEventListenerCallback>& listener);
    /**
     * Unregister the listener of input events
     * @param listenerIdentity identity identification
     */
    void UnRegisterInputEventListener(InputEventListenerIdentity listenerIdentity);
    /**
     * Send pointer event
     * @param pointerEvent PointerEvent of Multi-Model Input.
     */
    void SendInputEventToListener(std::shared_ptr<MMI::PointerEvent>& pointerEvent);

    ~window_input_event_listen_manager() override;
private:
    window_input_event_listen_manager();
    class InputEventListenManagerImpl;
    std::unique_ptr<InputEventListenManagerImpl> pImpl_;
};

}
}
#endif //OHOS_ROSEN_WINDOW_INPUT_EVENT_LISTEN_MANAGER_H
