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

// code/foundation/window/window_manager/interfaces/kits/ani/floating_ball/floating_ball_ani/include/ani_fb_window_controller.h

#ifndef ANI_FB_WINDOW_CONTROLLER_H
#define ANI_FB_WINDOW_CONTROLLER_H

#include <map>
#include <refbase.h>
#include "floating_ball_controller.h"
#include "floating_ball_manager.h"
#include "wm_common.h"
#include "window_manager_hilog.h"
#include "ani.h"
#include "pixel_map_taihe_ani.h"
#include "pixel_map.h"
#include "ani_fb_window_utils.h"
#include "ani_common_want.h"
#include <mutex>
#include "ani_fb_window_listener.h"
#include "window.h"

namespace OHOS {
namespace Rosen {
ani_ref CreateAniFbControllerObject(ani_env* env, const sptr<FloatingBallController>& fbController);
class AniFbController {
    public:
        explicit AniFbController(const sptr<FloatingBallController>& fbController);
        ~AniFbController();

        static void Finalizer(ani_env* env, ani_long nativeObj);

        // no usage → annotation
        // sptr<FloatingBallController> GetFloatingBallController() { 
        //     if(fbController_ == nullptr) {
        //         TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] fbController_ is null");
        //     }else {
        //         TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] fbController_ is not null");
        //     }
        //     return fbController_;
        // }
        ani_ref GetAniRef() { return aniRef_; }
        void SetAniRef(const ani_ref& aniRef) { aniRef_ = aniRef; }
        static void startFloatingBallAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_object paramsInterface);
        static void updateFloatingBallAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_object paramsInterface);
        static void stopFloatingBallAni(ani_env* env, ani_object obj, ani_long nativeObj);
        static ani_object getFloatingBallWindowInfoAni(ani_env* env, ani_object obj, ani_long nativeObj);
        static void restoreMainWindowAni(ani_env* env, ani_object, ani_long nativeObj, ani_object want);
        static void registerFbOnClickCallback(ani_env* env, ani_object, ani_long nativeObj, ani_ref callback);
        WmErrorCode RegisterListener(sptr<Window> window, ani_env* env, ani_ref callback, ani_long timeout);

    private:
        enum class AniListenerType : uint32_t {
            STATE_CHANGE_CB,
            CLICK_CB,
        };
        sptr<FloatingBallController> fbController_ = nullptr;
        ani_ref aniRef_ = nullptr;
        std::map<std::string, AniListenerType> listenerCodeMap_;
        // std::unique_ptr<AniFbWindowRegister> registerController_ = nullptr;
        std::map<ani_ref, sptr<AniFbWindowListener>> jsCbMap_;
        std::mutex mtx_;
        void OnstartFloatingBallAni(ani_env* env, ani_object paramsInterface);
        void OnupdateFloatingBallAni(ani_env* env, ani_object paramsInterface);
        void OnstopFloatingBallAni();
        ani_object OngetFloatingBallWindowInfoAni(ani_env* env);
        ani_object CreateFloatingBallWindowInfoObject(ani_env* env, uint32_t& windowId);
        void OnrestoreMainWindowAni(ani_env* env, ani_object want);
        void OnRegisterFbOnClickCallback(ani_env* env, ani_ref callback, AniFbController*& aniFbController);
        WmErrorCode ProcessOnClickListener(sptr<AniFbWindowListener>& listener, sptr<Window> window, bool isRegister, ani_env* env, ani_long timeout);

};  // class AniFbController 

ani_status ANI_Controller_Constructor(ani_vm* vm, uint32_t* result);

} // namespace Rosen
} // namespace OHOS

#endif // ANI_FB_WINDOW_CONTROLLER_H