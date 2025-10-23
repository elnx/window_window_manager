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

#ifndef OHOS_ROSEN_WINDOW_INPUT_MANAGER_IMPL_H
#define OHOS_ROSEN_WINDOW_INPUT_MANAGER_IMPL_H
#include "wm_single_instance.h"
#include "window.h"
#include "window_input_manager_client.h"

namespace OHOS {
namespace Rosen {

/**
 * @class WindowInputManagerImpl
 *
 * @brief Used by the recipient to receive input events.
 */
class WindowInputManagerImpl : public RefBase {
    WM_DECLARE_SINGLE_INSTANCE(WindowInputManagerImpl);
public:
    /**
     * Registers the recipient of input events.
     * @param recipientIdentity recipient identification
     * @param time The timing for the window to send events to the recipient
     * @param recipient recipient of the input event
     */
    void RegisterInputEventRecipient(InputEventRecipientIdentity recipientIdentity, InputEventGainTime time,
        const std::shared_ptr<IInputEventRecipientCallback>& recipient);
    /**
     * Unregister the recipient of input events
     * @param recipientIdentity recipient identification
     */
    void UnRegisterInputEventRecipient(InputEventRecipientIdentity recipientIdentity, InputEventGainTime time);

    bool SendInputEventBeforeSystem(std::shared_ptr<MMI::PointerEvent>& pointerEvent);

    void SendInputEventAfterSystem(std::shared_ptr<MMI::PointerEvent>& pointerEvent);

private:
    std::unordered_map<uint32_t, std::shared_ptr<IInputEventRecipientCallback>> recipients_before_system_;
    std::mutex mutex_before_system_;
    std::unordered_map<uint32_t, std::shared_ptr<IInputEventRecipientCallback>> recipients_after_system_;
    std::mutex mutex_after_system_;
};

}
}
#endif // OHOS_ROSEN_WINDOW_INPUT_MANAGER_IMPL_H
