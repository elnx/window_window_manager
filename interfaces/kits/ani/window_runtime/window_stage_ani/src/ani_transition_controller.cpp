/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "window.h"
#include "window_helper.h"
#include "window_manager_hilog.h"
#include "window_option.h"
#include "permission.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "JsTransitionController"};
}

static int g_aniTransCxtCtorCnt = 0;
static int g_aniTransCxtDtorCnt = 0;
static int g_aniTransCtrlCtorCnt = 0;
static int g_aniTransCtrlDtorCnt = 0;

AniTransitionContext::AniTransitionContext(sptr<Window> window, bool isShownTransContext)
    : windowToken_(window), isShownTransContext_(isShownTransContext)
{
    WLOGFI("constructorCnt: %{public}d", ++g_aniTransCxtCtorCnt);
}

AniTransitionContext::~AniTransitionContext()
{
    WLOGFI("deConstructorCnt: %{public}d", ++g_aniTransCxtDtorCnt);
}

void AniTransitionContext::Finalizer(ani_env* env, ani_long nativeObj)
{
    WLOGFI("[NAPI]");
    AniTransitionContext* aniTransitionContext = reinterpret_cast<AniTransitionContext*>(nativeObj);
    env->GlobalReference_Delete(aniTransitionContext->GetAniRef());
}

void AniTransitionContext::CompleteTransition(ani_env* env, ani_object obj, ani_long nativeObj,
    ani_boolean isCompleted)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] start");
    AniTransitionContext* context = reinterpret_cast<AniTransitionContext*>(nativeObj);
    if (context == nullptr) {
        TLOGE(WmsLogTag::WMS_DECOR, "[ANI] transition context is null");
        return;
    }
    context->CompleteTransition();
}

void AniTransitionContext::OnCompleteTransition(ani_env* env, ani_boolean isCompleted)
{
    if (!Permission::IsSystemCalling()) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "not system app, permission denied!");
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
            WLOGI("Window [%{public}u, %{public}s] Hidden context called but window is not hidden: %{public}u",
                window->GetWindowId(), window->GetWindowName().c_str(), static_cast<uint32_t>(state));
            return;
        }
        window->UpdateSurfaceNodeAfterCustomAnimation(false); // remove from rs tree after animation
        if (!transitionCompleted) {
            ret = window->Show(); // hide aborted
        }
    } else {
        if (state != WindowState::STATE_SHOWN) {
            WLOGI("Window [%{public}u, %{public}s] shown context called but window is not shown: %{public}u",
                window->GetWindowId(), window->GetWindowName().c_str(), static_cast<uint32_t>(state));
            return;
        }
        if (!transitionCompleted) {
            ret = window->Hide(); // show aborted
        }
    }
    if (ret != WMError::WM_OK) {
        AniWindowUtils::AniThrowError(env, WM_JS_TO_ERROR_CODE_MAP.at(ret));
        return;
    }
    WLOGI("Window [%{public}u, %{public}s] CompleteTransition %{public}d end",
        window->GetWindowId(), window->GetWindowName().c_str(), transitionCompleted);
    return;
}

static napi_value AniTransitionContext::CreateAniObj(ani_env* env, std::shared_ptr<AniWindow> aniWin,
    sptr<Window> window, ani_boolean isShownTransContext)
{
    WLOGFI("[ANI]");
    if (env == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env");
        return nullptr;
    }
    TLOGD(WmsLogTag::DEFAULT, "[ANI] create ani transition context object");

    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionContextInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env %{public}u", ret);
        return cls;
    }
    std::unique_ptr<AniTransitionContext> transContext = std::make_unique<AniTransitionContext>(window,
        isShownTransContext);

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] obj new fail %{public}u", ret);
        return nullptr;
    }
    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] call setNativeObj fail %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(transContext.get()));

    if (aniWin != nullptr) {
        AniWindowUtils::CallAniMethodVoid(env, obj, "L@ohos/window/window/TransitionContextInternal;",
            "<set>toWindow", nullptr, aniWin->aniRef_);
    }

    TLOGD(WmsLogTag::DEFAULT, "[ANI] window stage created  %{public}p", reinterpret_cast<void*>(obj));
    return obj;
}

ani_status AniTransitionContext::AniTransitionContextInit(ani_env* env, uint32_t *result)
{
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionContextInternal;", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::DEFAULT, "[ANI] null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    AniWindowUtils::
    std::array methods = {
        ani_native_function { "completeTransitionSync", "JZ:V",
            reinterpret_cast<void *>(CompleteTransition) },
        ani_native_function { "transContextFinalizerCallback", nullptr,
            reinterpret_cast<void *>(Finalizer) },
    };
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind window method fail %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;
    return ANI_OK;
}

AniTransitionController::AniTransitionController(ani_env* env, ani_obj aniWin,
    sptr<Window> window)
    : env_(env), AniWin_(aniWin), windowToken_(window), weakRef_(wptr<AniTransitionController> (this))
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (mainRunner == nullptr) {
        return;
    }
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(mainRunner);
    WLOGFI("constructorCnt: %{public}d", ++g_aniTransCtrlCtorCnt);
}

AniTransitionController::~AniTransitionController()
{
    WLOGFI("deConstructorCnt: %{public}d", ++g_aniTransCtrlDtorCnt);
}

void AniTransitionController::AnimationForShown()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[NAPI]");
    auto asyncTask = [self = weakRef_, env = thisController->env_]() {
        auto thisController = self.promote();
        if (thisController == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "this transition Controller is null!");
            return;
        }
        auto aniWin = thisController->AniWin_.promote();
        auto window = thisController->windowToken_.promote();
        if (aniWin == nullptr || window == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "native window or jsWindow is null!");
            return;
        }
        auto state = window->GetWindowState();
        if (state != WindowState::STATE_SHOWN) {
            TLOGE(WmsLogTag::WMS_ANIMATION,
                "animation shown configuration for state %{public}u not support!",
                static_cast<uint32_t>(state));
            return;
        }
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWin, window, true);
        if (transContextObj == nullptr || aniTransControllerObj_ == nullptr) {
            return;
        }
        env->Object_CallMethod_Void(aniTransControllerObj_, "animationForShown", nullptr, &transContextObj);
        // add to rs tree before animation
        window->UpdateSurfaceNodeAfterCustomAnimation(true);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::DEFAULT, "get main event handler failed!");
        return;
    }
    eventHandler_->PostTask(asyncTask, __func__, 0, AppExecFwk::EventQueue::Priority::HIGH);
}

void AniTransitionController::AnimationForHidden()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[NAPI]");
    auto asyncTask = [self = weakRef_, env = thisController->env_]() {
        auto thisController = self.promote();
        if (thisController == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "this transition Controller is null!");
            return;
        }
        auto aniWin = thisController->AniWin_.promote();
        auto window = thisController->windowToken_.promote();
        if (aniWin == nullptr || window == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "native window or aniWindow is null!");
            return;
        }
        auto state = window->GetWindowState();
        if (state != WindowState::STATE_HIDDEN) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "animation hidden configuration for state %{public}u not support!",
                static_cast<uint32_t>(state));
            return;
        }
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWin, window, true);
        if (transContextObj == nullptr || aniTransControllerObj_ == nullptr) {
            return;
        }
        env->Object_CallMethod_Void(aniTransControllerObj_, "animationForHidden", nullptr, &transContextObj);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::DEFAULT, "get main event handler failed!");
        return;
    }
    eventHandler_->PostTask(asyncTask, __func__, 0, AppExecFwk::EventQueue::Priority::HIGH);
}

void AniTransitionController::SetAniController(const ani_object aniObj)
{
    aniTransControllerObj_ = aniObj;
}

void AniTransitionController::Finalizer(ani_env* env, ani_long nativeObj)
{
    AniTransitionController* aniTransitionContext = reinterpret_cast<AniTransitionController*>(nativeObj);
    env->GlobalReference_Delete(aniTransitionContext->GetAniRef());
}

ani_status AniTransitionController::AniTransitionControllerInit(ani_env* env, uint32_t *result)
{
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionControllerInternal;", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::DEFAULT, "[ANI] null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array methods = {
        ani_native_function {"animationForShownAsync", "JL@ohos/window/window/TransitionContext:V",
            reinterpret_cast<void *>(AnimationForShown)},
        ani_native_function {"animationForHiddenAsync", "JL@ohos/window/window/TransitionContext:V",
            reinterpret_cast<void *>(AnimationForHidden)},
        ani_native_function { "transControllerFinalizerCallback", nullptr,
            reinterpret_cast<void *>(Finalizer) },
        
    };
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind window method fail %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;

    ani_namespace ns;
    if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] find ns %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array functions = {};
    if ((ret = env->Namespace_BindNativeFunctions(ns, functions.data(), functions.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind ns window func %{public}u", ret);
    }
    return ANI_OK;
}

sptr<AniTransitionController> AniTransitionController::CreateAniTransitionController(napi_env env,
    std::shared_ptr<AniWindow> aniWin, sptr<Window> window)
{
    WLOGFI("[ANI]");
    if (env == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env");
        return nullptr;
    }
    TLOGD(WmsLogTag::DEFAULT, "[ANI] create ani transition context object");
    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionControllerInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env %{public}u", ret);
        return cls;
    }
    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    auto controller = sptr<AniTransitionController>::MakeSptr(env, aniWin, window);
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj, reinterpret_cast<ani_long>(controller))) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] obj new fail %{public}u", ret);
        return nullptr;
    }

    controller->SetAniObj(obj);

    TLOGD(WmsLogTag::DEFAULT, "[ANI] window stage created  %{public}p", reinterpret_cast<void*>(obj));
    return controller;
}

ani_status ANI_Transition_Controller_Constructor(ani_vm *vm, uint32_t *result)
{
    ani_status contextInitRet = AniTransitionContext::AniTransitionContextInit(vm, result);
    ani_status ControllerInitRet = AniTransitionController::AniTransitionControllerInit(vm, result);
    if (contextInitRet != ANI_OK || ControllerInitRet != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] construct transition context or controller failed with reason: %{public}u",
            ret);
        return ANI_ERROR;
    }
    return ANI_OK;
}
} // Rosen
} // OHOS