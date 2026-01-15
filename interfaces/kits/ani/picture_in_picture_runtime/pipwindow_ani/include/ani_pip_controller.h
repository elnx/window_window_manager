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
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include "ani.h"
#include <refbase.h>

#include "wm_common.h"
#include "window_manager_hilog.h"
#include "pip_window_controller.h"
#include "pip_window_manager.h"
#include "ani_pip_listener.h"


namespace OHOS {
namespace Rosen {
ani_status ANI_Controller_Constructor(ani_vm *vm, uint32_t *result);
ani_ref CreateAniPiPControllerObject(ani_env* env, sptr<PiPWindowController>& pipController);

class AniPipController {
public:
    explicit AniPipController(const sptr<PiPWindowController>& pipController);
    ~AniPipController();

    static void Finalizer(ani_env* env, ani_long nativeObj);
    sptr<PiPWindowController> GetPiPWindowController();
    void SetAniRef(const ani_ref& aniRef) { aniRef_ = aniRef; }
    ani_ref GetAniRef() { return aniRef_; }

    static void StartPiPAni(ani_env* env, ani_object obj, ani_long nativeObj);
    static void StopPiPAni(ani_env* env, ani_object obj, ani_long nativeObj);
    static ani_boolean IsPiPSupportedAni(ani_env* env, ani_object obj, ani_long nativeObj);

    static void SetAutoStartEnabledAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_boolean enable);
    static void UpdateContentSizeAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_int width, ani_int height);
    static void UpdatePiPControlStatusAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_int controlType, ani_int status);
    static void SetPiPControlEnabledAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_int controlType, ani_boolean enabled);
    static void UpdateContentNodeAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_object node);
    static ani_boolean GetPiPSettingSwitchAni(ani_env* env, ani_object obj, ani_long nativeObj);
    static ani_boolean IsPiPActiveAni(ani_env* env, ani_object obj, ani_long nativeObj);
    

private:
    enum class AniListenerType : uint32_t {
        STATE_CHANGE_CB,
        CONTROL_PANEL_ACTION_EVENT_CB,
        CONTROL_EVENT_CB,
        SIZE_CHANGE_CB,
    };

    sptr<PiPWindowController> pipController_ = nullptr;
    ani_ref aniRef_ = nullptr;
    static inline std::mutex mtxListener_;
    
    void OnstartPiPAni(ani_env* env);
    void OnstopPiPAni(ani_env* env);
    bool IsCallbackRegistered(ani_env* env, AniListenerType t, ani_ref callback);
    WMError RegisterListenerLocked(AniListenerType t, const sptr<AniPiPWindowListener>& listener);
    WMError UnregisterListenerLocked(AniListenerType t, const sptr<AniPiPWindowListener>& listener);
};

} // namespace Rosen
} // namespace OHOS

#endif // ANI_PIP_CONTROLLER_H