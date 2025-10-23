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

#ifndef OHOS_ROSEN_WINDOW_INPUT_MANAGER_CLIENT_H
#define OHOS_ROSEN_WINDOW_INPUT_MANAGER_CLIENT_H
#include "window.h"

namespace OHOS {
namespace Rosen {
/**
 * @enum InputEventRecipientIdentity
 *
 * @brief the identity identifier of the recipient
 */
enum class InputEventRecipientIdentity : uint32_t {
    RECIPIENT_SENSEFLOW = 0,
    RECIPIENT_INVALID,
};
/**
 * @enum InputEventGainTime
 *
 * @brief Timing to retrieve events from the window
 * @details If you want to intercept event, you need to use TIME_BEFORE_SYSTEM_PROCESS
 *          and then return BEHAVIOR_INTERCEPT.
 */
enum class InputEventGainTime : uint32_t {
    TIME_BEFORE_SYSTEM_PROCESS = 0,
    TIME_AFTER_SYSTEM_PROCESS,
    TIME_INVALID,
};
enum class InputEventWMProcessBehavior : uint32_t {
    BEHAVIOR_INTERCEPT = 0,
    BEHAVIOR_NORMAL,
};
class IInputEventRecipientCallback {
public:
    IInputEventRecipientCallback() = default;
    virtual ~IInputEventRecipientCallback() = default;
    virtual InputEventWMProcessBehavior OnInputEvent(const std::shared_ptr<MMI::PointerEvent>& pointerEvent) = 0;
};
/**
 * @class WindowInputManagerClient
 *
 * @brief Used by the recipient to receive input events.
 */
class WindowInputManagerClient {
public:
    /**
     * Registers the recipient of input events.
     * @param recipientIdentity recipient identification
     * @param time The timing for the window to send events to the recipient
     * @param recipient recipient of the input event
     */
    static void RegisterInputEventRecipient(InputEventRecipientIdentity recipientIdentity, InputEventGainTime time,
        const std::shared_ptr<IInputEventRecipientCallback>& recipient);
    /**
     * Unregister the recipient of input events
     * @param recipientIdentity recipient identification
     */
    static void UnRegisterInputEventRecipient(InputEventRecipientIdentity recipientIdentity, InputEventGainTime time);

    /**
     * The receiver recipient the event to the window
     * @param pointerEvent PointerEvent of Multi-Model Input.
     */
    static void SendInputEvent(const std::shared_ptr<MMI::PointerEvent>& pointerEvent);
};

}
}
#endif // OHOS_ROSEN_WINDOW_INPUT_MANAGER_CLIENT_H
