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

#ifndef OHOS_ANI_TRANSITION_CONTROLLER_H
#define OHOS_ANI_TRANSITION_CONTROLLER_H

#include "native_engine/native_engine.h"
#include "native_engine/native_value.h"
#include "window.h"

namespace OHOS {
namespace Rosen {
class AniTransitionContext {
public:
    static ani_status AniTransitionContextInit(ani_env* env, uint32_t *result);
    static ani_object CreateAniObj(ani_env* env, std::shared_ptr<AniWindow> aniWin,
        sptr<Window> window, ani_boolean isShownTransContext);
    static void Finalizer(ani_env* env, ani_long nativeObj);
    static void CompleteTransition(ani_env* env, ani_object obj, ani_long nativeObj, ani_boolean isCompleted);
private:
    AniTransitionContext(sptr<Window> window, bool isShownTransContext) ;
    ~AniTransitionContext();
    void OnCompleteTransition(ani_env* env, ani_boolean isCompleted);
    wptr<Window> windowToken_;
    bool isShownTransContext_ = false;
};

class AniTransitionController : public IAnimationTransitionController {
public:
    ani_ref GetAniObj() { return aniTransControllerObj_; }
    void SetAniObj(const ani_object& aniObj) { aniTransControllerObj_ = aniObj; }

    static sptr<AniTransitionController> CreateAniTransitionController(napi_env env,
        std::shared_ptr<AniWindow> aniWin, sptr<Window> window);
    static ani_status AniTransitionControllerInit(ani_env* env, uint32_t *result);
    static void Finalizer(ani_env* env, ani_long nativeObj);
    void AnimationForShown() override;
    void AnimationForHidden() override;
    void SetAniController(const ani_object aniObj);
private:
    AniTransitionController(napi_env env, std::shared_ptr<AniWindow> aniWin, sptr<Window> window);
    ~AniTransitionController();
    void CallAniMethod(const std::string& methodName, napi_value const * argv, size_t argc);
    ani_env env_;
    ani_object aniTransControllerObj_;
    std::weak_ptr<AniWindow> AniWin_;
    wptr<Window> windowToken_;
    std::shared_ptr<AppExecFwk::EventHandler> eventHandler_ = nullptr;
};


ani_status ANI_Transition_Controller_Constructor(ani_vm *vm, uint32_t *result);
} // Rosen
} // OHOS
#endif // OHOS_ANI_TRANSITION_CONTROLLER_H