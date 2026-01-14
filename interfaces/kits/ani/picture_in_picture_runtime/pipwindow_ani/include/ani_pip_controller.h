/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#ifndef ANI_PIP_CONTROLLER_H
#define ANI_PIP_CONTROLLER_H

#include <map>
#include <unordered_map>

#include <refbase.h>
#include "pip_window_controller.h"
#include "pip_window_manager.h"
#include "wm_common.h"
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
ani_ref CreateAniPiPControllerObject(ani_env* env, sptr<PiPWindowController>& pipController);
class AniPipController {
public:
    explicit AniPipController(const sptr<PiPWindowController>& pipController);
    ~AniPipController();
    static void Finalizer(ani_env* env, ani_long nativeObj);
    sptr<PiPWindowController> GetPiPWindowController() {
        if (pipController_ == nullptr) {
            TLOGI(WmsLogTag::WMS_PIP, "[ANI]pipController_ is null");
        } else {
            TLOGI(WmsLogTag::WMS_PIP, "[ANI]pipController_ is not null");
        }
        return pipController_;
    }
    ani_ref GetAniRef() { return aniRef_; }
    void SetAniRef(const ani_ref& aniRef) { aniRef_ = aniRef; }
    static void StartPiPAni(ani_env* env, ani_object obj, ani_long nativeObj);
    static void StopPiPAni(ani_env* env, ani_object obj, ani_long nativeObj);
    static ani_boolean IsPiPSupportedAni(ani_env* env, ani_object obj, ani_long nativeObj);

private:
    enum class AniListenerType : uint32_t {
        STATE_CHANGE_CB,
        CONTROL_PANEL_ACTION_EVENT_CB,
        CONTROL_EVENT_CB,
        SIZE_CHANGE_CB,
    };

    void OnstartPiPAni(ani_env* env);
    void OnstopPiPAni(ani_env* env);

    sptr<PiPWindowController> pipController_ = nullptr;
    ani_ref aniRef_ = nullptr;
    std::map<std::string, AniListenerType> listenerCodeMap_;
};

ani_status ANI_Controller_Constructor(ani_vm *vm, uint32_t *result);
} // namespace Rosen
} // namespace OHOS

#endif // ANI_PIP_CONTROLLER_H