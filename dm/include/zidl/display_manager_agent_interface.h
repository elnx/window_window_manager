/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef OHOS_ROSEN_DISPLAY_MANAGER_AGENT_INTERFACE_H
#define OHOS_ROSEN_DISPLAY_MANAGER_AGENT_INTERFACE_H

#include <iremote_broker.h>
#include "idisplay_manager_agent.h"

namespace OHOS {
namespace Rosen {
enum class DisplayManagerAgentType : uint32_t {
    DISPLAY_POWER_EVENT_LISTENER,
    DISPLAY_STATE_LISTENER,
    SCREEN_EVENT_LISTENER,
    DISPLAY_EVENT_LISTENER,
    SCREENSHOT_EVENT_LISTENER,
    PRIVATE_WINDOW_LISTENER,
    FOLD_STATUS_CHANGED_LISTENER,
    DISPLAY_UPDATE_LISTENER,
    AVAILABLE_AREA_CHANGED_LISTENER,
    DISPLAY_MODE_CHANGED_LISTENER,
    FOLD_ANGLE_CHANGED_LISTENER,
    CAPTURE_STATUS_CHANGED_LISTENER,
    PRIVATE_WINDOW_LIST_LISTENER,
    SCREEN_MAGNETIC_STATE_CHANGED_LISTENER,
    SCREEN_MODE_CHANGE_EVENT_LISTENER,
    ABNORMAL_SCREEN_CONNECT_CHANGE_LISTENER,
    // add listener before
    DISPLAY_MANAGER_MAX_AGENT_TYPE,
};

} // namespace Rosen
} // namespace OHOS
#endif // OHOS_ROSEN_DISPLAY_MANAGER_AGENT_INTERFACE_H
