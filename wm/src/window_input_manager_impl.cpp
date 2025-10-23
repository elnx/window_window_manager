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

#include "window_input_manager_impl.h"
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
WM_IMPLEMENT_SINGLE_INSTANCE(WindowInputManagerImpl);

void WindowInputManagerImpl::RegisterInputEventRecipient(
    InputEventRecipientIdentity recipientIdentity,
    InputEventGainTime time,
    const std::shared_ptr<IInputEventRecipientCallback>& recipient)
{
    if (recipient == nullptr || recipientIdentity >= InputEventRecipientIdentity::RECIPIENT_INVALID) {
        TLOGE(WmsLogTag::WMS_EVENT, "Register inputEvent recipient:%{public}d failed",
            static_cast<uint32_t>(recipientIdentity));
        return;
    }
    if (time == InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS) {
        std::lock_guard<std::mutex> lock(mutex_before_system_);
        recipients_before_system_[static_cast<uint32_t>(recipientIdentity)] = recipient;
        TLOGI(WmsLogTag::WMS_EVENT, "Register inputEvent recipient:%{public}d before system",
            static_cast<uint32_t>(recipientIdentity));
    } else if (time == InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS) {
        std::lock_guard<std::mutex> lock(mutex_after_system_);
        recipients_after_system_[static_cast<uint32_t>(recipientIdentity)] = recipient;
        TLOGI(WmsLogTag::WMS_EVENT, "Register inputEvent recipient:%{public}d after system",
            static_cast<uint32_t>(recipientIdentity));
    } else {
        TLOGW(WmsLogTag::WMS_EVENT, "Register inputEvent recipient:%{public}d at invalid time %{public}d failed",
            static_cast<uint32_t>(recipientIdentity), static_cast<uint32_t>(time));
    }
}
void WindowInputManagerImpl::UnRegisterInputEventRecipient(
    InputEventRecipientIdentity recipientIdentity,
    InputEventGainTime time)
{
    if (recipientIdentity >= InputEventRecipientIdentity::RECIPIENT_INVALID) {
        TLOGE(WmsLogTag::WMS_EVENT, "Unregister inputEvent recipient:%{public}d failed",
            static_cast<uint32_t>(recipientIdentity));
        return;
    }
    size_t nums = 0;
    if (time == InputEventGainTime::TIME_BEFORE_SYSTEM_PROCESS) {
        std::lock_guard<std::mutex> lock(mutex_before_system_);
        nums = recipients_before_system_.erase(static_cast<uint32_t>(recipientIdentity));
        TLOGI(WmsLogTag::WMS_EVENT, "Unregister inputEvent recipient:%{public}d before system, deleted %{public}zu",
            static_cast<uint32_t>(recipientIdentity), nums);
    } else if (time == InputEventGainTime::TIME_AFTER_SYSTEM_PROCESS) {
        std::lock_guard<std::mutex> lock(mutex_after_system_);
        nums = recipients_after_system_.erase(static_cast<uint32_t>(recipientIdentity));
        TLOGI(WmsLogTag::WMS_EVENT, "Unregister inputEvent recipient:%{public}d after system, deleted %{public}zu",
            static_cast<uint32_t>(recipientIdentity), nums);
    } else {
        TLOGW(WmsLogTag::WMS_EVENT, "Unregister inputEvent recipient:%{public}d at invalid time %{public}d failed",
            static_cast<uint32_t>(recipientIdentity), static_cast<uint32_t>(time));
    }
}
bool WindowInputManagerImpl::SendInputEventBeforeSystem(std::shared_ptr<MMI::PointerEvent>& pointerEvent)
{
    std::lock_guard<std::mutex> lock(mutex_before_system_);
    for (auto iter = recipients_before_system_.begin(); iter != recipients_before_system_.end(); ++iter) {
        std::shared_ptr<IInputEventRecipientCallback> recipient = iter->second;
        if (recipient == nullptr) {
            continue;
        }
        InputEventWMProcessBehavior ret = recipient->OnInputEvent(pointerEvent);
        if (ret == InputEventWMProcessBehavior::BEHAVIOR_INTERCEPT) {
            TLOGI(WmsLogTag::WMS_EVENT, "event intercept by recipient:%{public}d",
                static_cast<uint32_t>(iter->first));
            return true;
        }
    }
    return false;
}
void WindowInputManagerImpl::SendInputEventAfterSystem(std::shared_ptr<MMI::PointerEvent>& pointerEvent)
{
    std::lock_guard<std::mutex> lock(mutex_after_system_);
    for (auto iter = recipients_after_system_.begin(); iter != recipients_after_system_.end(); ++iter) {
        std::shared_ptr<IInputEventRecipientCallback> recipient = iter->second;
        if (recipient == nullptr) {
            continue;
        }
        (void)recipient->OnInputEvent(pointerEvent);
    }
}

}
}