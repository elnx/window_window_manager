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

#ifndef FOUNDATION_DMSERVER_DISPLAY_MANAGER_IPC_SERVICE_H
#define FOUNDATION_DMSERVER_DISPLAY_MANAGER_IPC_SERVICE_H

#include "display_manager_interface.h"
#include "display_manager_service.h"
#include "errors.h"
#include <display_manager_ipc_stub.h>
#include <system_ability.h>

namespace OHOS::Rosen {
class DisplayManagerIpcService : public SystemAbility, public DisplayManagerIpcStub {
DECLARE_SYSTEM_ABILITY(DisplayManagerIpcService);
WM_DECLARE_SINGLE_INSTANCE_BASE(DisplayManagerIpcService);

public:
    ErrCode WakeUpEnd(bool& funcResult) override;
    ErrCode HasPrivateWindow(uint64_t displayId, bool& hasPrivateWindow, int32_t& funcResult) override;
    // ErrCode CreateVirtualScreen(VirtualScreenOption virtualOption, IRemoteObject displayManagerAgent, uint64_t screenId) override;
    // ErrCode 

private:
    sptr<DisplayManagerService> displayManagerService_;
}
}
#endif // FOUNDATION_DMSERVER_DISPLAY_MANAGER_IPC_SERVICE_H