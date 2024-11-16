/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef OHOS_ROSEN_GRL_FOLD_STATE_MANAGER_H
#define OHOS_ROSEN_GRL_FOLD_STATE_MANAGER_H
  
#include <mutex>
#include <refbase.h>
#include <functional>
#include <map>
#include <utility>
#include <atomic>
#include "session/screen/include/screen_session.h"

#include "dm_common.h"
#include "wm_single_instance.h"
#include "transaction/rs_interfaces.h"

namespace OHOS {
namespace Rosen {
class GrlFoldStateManager final {
    WM_DECLARE_SINGLE_INSTANCE_BASE(GrlFoldStateManager)
public:
    GrlFoldStateManager();
    ~GrlFoldStateManager();

    void AddStateManagerMap(GrlFoldStatus curState,
        GrlFoldStatusChangeEvents event,
        GrlFoldStatus nextState,
        std::function<void (GrlFoldStatusChangeEvents)> action);
    void TransferState(GrlFoldStatus nextState);
    void HandleDisPlayModeChange(FoldDisplayMode displayMode);
    void HandleGrlFoldStatusChange(GrlFoldStatusChangeEvents events);
    GrlFoldStatus GetCurrentStatus();
    FoldStatus MatchGrlFoldStatusToFoldStatus(GrlFoldStatus superFoldStatus);
private:
    std::atomic<GrlFoldStatus> curState_ = GrlFoldStatus::HALF_FOLDED;
    struct Transition {
        GrlFoldStatus nextState;
        std::function<void (GrlFoldStatusChangeEvents)> action;
    };
    using TransEvent = std::pair<GrlFoldStatus, GrlFoldStatusChangeEvents>;
    std::map<TransEvent, Transition> stateManagerMap_;
    static void DoAngleChangeFolded(GrlFoldStatusChangeEvents event);
    void SetCurrentStatus(GrlFoldStatus curState);
};
} // Rosen
} // OHOS
#endif // OHOS_ROSEN_GRL_FOLD_STATE_MANAGER_H