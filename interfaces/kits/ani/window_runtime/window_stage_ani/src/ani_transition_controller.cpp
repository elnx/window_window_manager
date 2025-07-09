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

#include "ani_transition_controller.h"
#include "ani_window_utils.h"
#include "window_helper.h"
#include "window_manager_hilog.h"
#include "window_option.h"
#include "permission.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "aniTransitionController"};
}

static int g_aniTransCxtCtorCnt = 0;
static int g_aniTransCxtDtorCnt = 0;
static int g_aniTransCtrlCtorCnt = 0;
static int g_aniTransCtrlDtorCnt = 0;

AniTransitionContext::AniTransitionContext(sptr<Window> window, bool isShownTransContext)
    : windowToken_(window), isShownTransContext_(isShowTransContext)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "constructorCnt: %{public}d", ++g_aniTransCxtCtorCnt);
}

AniTransitionContext::~AniTransitionContext()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "deContructorCnt: %{public}d", ++g_aniTransCxtDtorCnt);
}

void AniTransitionContext::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI]");
    AniTransitionContext* aniTransitionContext = reinterpret_cast<AniTransitionContext*>(nativeObj);
    env->GlobalReference_Delete(aniTransitionContext->GetAniTransContextObj());
}

void AniTransitionContext::CompleteTransition(ani_env* env, ani_object obj, ani_long nativeObj
    ani_boolean isCompleted)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Start");
    AniTransitionContext* context = reinterpret_cast<AniTransitionContext*>(nativeObj);
    if (context == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Transition context is null");
        return;
    }
    context->OnCompleteTransition(env, isCompleted);
}

void AniTransitionContext::OnCompleteTransition(ani_env* env, ani_boolean isCompleted)
{
    if (!Permission::IsSystemCalling()) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "Not system app, permission denied");
        AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_NOT_SYSTEM_APP);
        return;
    }

    WMError ret = WMError::WM_OK;
    auto window = windowToken_.promote();
    if (window == nullptr) {
        AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
        return;
    }
    auto state = window->GetWindowState();
    if (!isShownTransContext_) {
        if (state != WindowState::STATE_HIDDEN) {
            TLOGI(WmsLogTag::WMS_ANIMATION, "Window [%{public}u, %{public}s] is not hidden with state %{public}d",
                window->GetWindowId(), window->GetWindowName().c_str(), static_cast<uint32_t>(state));
                return;
        }
        window->UpdateSurfaceNodeAfterCustomAnimation(false); // remove from rs tree after animation
        if (!isCompleted) {
            ret = window->Show();
        }
    } else {
        if (state != WindowState::STATE_SHOWN) {
            TLOGI(WmsLogTag::WMS_ANIMATION, "Window [%{public}u, %{public}s] is not shown with state %{public}d",
                window->GetWindowId(), window->GetWindowName().c_str(), static_cast<uint32_t>(state));
                return;
        }
        window->UpdateSurfaceNodeAfterCustomAnimation(false); // remove from rs tree after animation
        if (!isCompleted) {
            ret = window->Hide();
        }
    }
    if (ret != WMError::WM_OK) {
        AniWindowUtils::AniThrowError(env, WM_JS_TO_ERROR_CODE_MAP.at(ret));
        return;
    }
    TLOGI(WmsLogTag::WMS_ANIMATION, "Window [%{public}u, %{public}s] completeTransition %{public}d end",
                window->GetWindowId(), window->GetWindowName().c_str(), isCompleted);
}

ani_object AniTransitionContext::CreateAniObj(ani_env* env, ani_ref aniWindowObj,
    sptr<Window> window, ani_boolean isShownTransContext)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return;
    }
    TLOGD(WmsLogTag::WMS_ANIMATION, "[ANI] Create ani transition context object");

    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionContextInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionContextInternal failed %{public}u", ret);
        return nullptr;
    }
    std::unique_ptr<AniTransitionContext> transContext = std::make_unique<AniTransitionContext>(window,
        isShownTransContext);
    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK){
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get ctor failed %{public}u", ret);
        return nullptr;
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Obj new failed %{public}u", ret);
        return nullptr;
    }
    ani_method setObjFunc = nullpr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find setNativeObj failed %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(transContext.get()));
    transContext->aniTransContextObj_ = obj;
    if (aniWindowObj != nullptr) {
        AniWindowUtils::CallAniMethodVoid(env, obj, "L@ohos/window/window/TransitionContextInternal;",
            "<set>toWindow", nullptr, &aniWindowObj);
    }
    TLOGD(WmsLogTag::WMS_ANIMATION, "[ANI] Window stage created %{public}p", reinterpret_cast<void*>(obj));
}

ani_status AniTransitionContext::AniTransitionContextInit(ani_vm* vm, uint32_t* result)
{
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionContextInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionContextInternal failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "completeTransitionSync", "JZ:V",
            reinterpret_cast<void *>(AniTransitionContext::CompleteTransition) },
        ani_native_function { "transContextFinalizerCallback", nullptr,
            reinterpret_cast<void *>(AniTransitionContext::Finalizer) },
    }
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Bind methd failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;
    return ANI_OK;
}

AniTransitionController::AniTransitionController(ani_env* env, ani_ref aniWindowObj, sptr<Window> window)
    : env_(env), aniWindowObj_(aniWindowObj). windowToken_(window), weakRef_(wptr<AniTransitionController>(this))
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (mainRunner) {
        return;
    }
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(mainRunner);
    TLOGI(WmsLogTag::WMS_ANIMATION, "constructorCnt: %{public}d", ++g_aniTransCtrlCtorCnt);
}

AniTransitionController::~AniTransitionController()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "deConstructorCnt: %{public}d", ++g_aniTransCtrlDtorCnt);
}

void AniTransitionController::AnimationForShown()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]");
    auto asyncTask = [self = weakRef_, env = env_, this]() {
        auto thisController = self.promote();
        if (thisController == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "This transition controller is null");
            return;
        }
        auto aniWindowObj = thisController->aniWindowObj_;
        auto window = thisController->windowToken_.promote();
        if (aniWindowObj == nullptr || window == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Native window or aniWindow is null");
            return;
        }
        auto state = window->GetWindowState();
        if (state != WindowState::STATE_SHOWN) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Animation shown configuration for state %{public}u not support",
                static_cast<uint32_t>(state));
            return;
        }
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWindowObj, window, true);
        if (transContextObj == nullptr || aniTransControllerObj_ == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Create tansContext failed or aniTransControllerObj_ is null");
            return;
        }
        static const char* clsName = "L@ohos/window/window/TransitionControllerInternal;";
        AniWindowUtils::CallAniMethodVoid(env, aniTransControllerObj_, clsName, "animationForShown", nullptr,
            &transContextObj);
        // add to rs tree before animation
        window->UpdateSurfaceNodeAfterCustomAnimation(true);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get main event handler failed");
        return;
    }
    eventHandler_->PostTask(asyncTask, __func__, 0, AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniTransitionController::AnimationForHidden()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]");
    auto asyncTask = [self = weakRef_, env = env_, this]() {
        auto thisController = self.promote();
        if (thisController == nullptr) {
            TLOGI(WmsLogTag::WMS_ANIMATION, "This transition controller is null");
            return;
        }
        auto aniWindowObj = thisController->aniWindowObj_;
        auto window = thisController->windowToken_.promote();
        if (aniWindowObj == nullptr || window == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Native window or aniWindow is null");
            return;
        }
        auto state = window->GetWindowState();
        if (state != WindowState::STATE_HIDDEN) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Animation hidden configuration for state %{public}u not support",
                static_cast<uint32_t>(state));
            return;
        }
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWindowObj, window, true);
        if (transContextObj == nullptr || aniTransControllerObj_ == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Create tansContext failed or aniTransControllerObj_ is null");
            return;
        }
        static const char* clsName = "L@ohos/window/window/TransitionControllerInternal;";
        AniWindowUtils::CallAniMethodVoid(env, aniTransControllerObj_, clsName, "animationForHidden", nullptr,
            &transContextObj);
        // add to rs tree before animation
        window->UpdateSurfaceNodeAfterCustomAnimation(true);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get main event handler failed");
        return;
    }
    eventHandler_->PostTask(asyncTask, __func__, 0, AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniTransitionController::Finalizer(ani_env* env, ani_long nativeObj)
{
    AniTransitionController* aniTransitionCtrl = reinterpret_cast<AniTransitionController*>(nativeObj);
    env->GlobalReference_Delete(aniTransitionCtrl->GetAniControllerObj());
}

ani_status AniTransitionController::AniTransitionControllerInit(ani_vm* vm, uint32_t *result)
{
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionControllerInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionControllerInternal failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "transControllerFinalizerCallback", nullptr,
            reinterpret_cast<void *>(AniTransitionController::Finalizer) },
    }
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionControllerInternal failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;
    return ANI_OK;
}

sptr<AniTransitionController> AniTransitionController::CreateAniTransitionController(ani_env* env,
    ani_ref aniWindowObj, sptr<Window> window)
{
    TLOGI("[ANI]In");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return nullptr;
    }
    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionControllerInternal;")) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionControllerInternal failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK){
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get ctor failed %{public}u", ret);
        return nullptr;
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Obj new failed %{public}u", ret);
        return nullptr;
    }
    ani_method setObjFunc = nullpr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find setNativeObj failed %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(transContext.get()));
    auto controller = sptr<AniTransitionController>::MakeSptr(env, aniWindowObj, window);
    controller->SetAniTransControllerObj(obj);
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Transition controller create success %{public}p",
        reinterpret_cast<void*>(obj));
    return controller;
}

ani_status ANI_Transition_Controller_Constructor(ani_vm* vm, uint32_t *result)
{
    ani_status contextInitRet = AniTransitionContext::AniTransitionContextInit(vm, result);
    ani_status controllerInitRet = AniTransitionController::AniTransitionControllerInit(vm, result);
    if (contextInitRet != ANI_OK || controllerInitRet != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] transition context or controller init failed with \
            result [%{public}u, %{public}u]", contextInitRet, controllerInitRet);
        return ANI_ERROR;
    }
    return ANI_OK;
}
} // Rosen
} // OHOS