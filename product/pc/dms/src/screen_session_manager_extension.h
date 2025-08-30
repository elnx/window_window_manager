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

#ifndef SCREEN_SESSION_MANAGER_EXTENSION_H
#define SCREEN_SESSION_MANAGER_EXTENSION_H

#include "fold_screen_state_internel.h"
#include "screen_property.h"
#include "screen_session.h"
#include "screen_session_manager.h"

namespace OHOS {
namespace Rosen {

class ScreenSessionManager;

class PcScreenBehavior : public ScreenSessionManager {
    WM_DECLARE_SINGLE_INSTANCE(PcScreenBehavior)
private:
    bool isFoldDevice = system::GetParameter("const.window.foldscreen.type", "") != "";

public:
    sptr<ScreenSession> GetPhysicalScreenSession(ScreenId screenId, ScreenId defScreenId, ScreenProperty property);
    sptr<ScreenSession> GetPhysicalScreenSession(ScreenId screenId) const;
    sptr<ScreenSession> GetOrCreateScreenSession(ScreenId screenId);

    void FreeDisplayMirrorNodeInner(const sptr<ScreenSession> mirrorSession);
    void OnScreenChange(ScreenId screenId, ScreenEvent screenEvent, ScreenChangeReason reason);
    void GetAndMergeEdidInfo(sptr<ScreenSession> screenSession);
    void HandleScreenConnectEvent(sptr<ScreenSession> screenSession, ScreenId screenId, ScreenEvent screenEvent);
    DMError GetDisplayCapability(std::string& capabilitInfo);
};
} // namespace Rosen
} // namespace OHOS
#endif