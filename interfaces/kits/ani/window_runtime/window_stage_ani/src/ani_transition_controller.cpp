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
    : windowToken_(window), isShownTransContext_(isShownTransContext)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] constructorCnt: %{public}d", ++g_aniTransCxtCtorCnt);
}

AniTransitionContext::~AniTransitionContext()
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] deContructorCnt: %{public}d", ++g_aniTransCxtDtorCnt);
}

void AniTransitionContext::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI]");
    std::unique_ptr<AniTransitionContext>(reinterpret_cast<AniTransitionContext*>(nativeObj));
}

ani_boolean AniTransitionContext::NativeTransferStatic(ani_env* env, ani_object obj,
    ani_object input, ani_object aniContextObj)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] IN");
    return false;
}

ani_object AniTransitionContext::NativeTransferDynamic(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] IN");
    return nullptr;
}

void AniTransitionContext::CompleteTransition(ani_env* env, ani_object obj, ani_long nativeObj,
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
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Not system app, permission denied");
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
            TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Window [%{public}u, %{public}s] is not hidden with state %{public}d",
                window->GetWindowId(), window->GetWindowName().c_str(), static_cast<uint32_t>(state));
                return;
        }
        window->UpdateSurfaceNodeAfterCustomAnimation(false); // remove from rs tree after animation
        if (!isCompleted) {
            ret = window->Show();
        }
    } else {
        if (state != WindowState::STATE_SHOWN) {
            TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Window [%{public}u, %{public}s] is not shown with state %{public}d",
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
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Window [%{public}u, %{public}s] completeTransition %{public}d end",
                window->GetWindowId(), window->GetWindowName().c_str(), isCompleted);
}

ani_object AniTransitionContext::CreateAniObj(ani_env* env, ani_ref aniWindowObj,
    sptr<Window> window, ani_boolean isShownTransContext)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return nullptr;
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
    ani_method objFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &objFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find setNativeObj failed %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, objFunc, reinterpret_cast<ani_long>(transContext.release()));
    if (aniWindowObj != nullptr) {
        AniWindowUtils::CallAniMethodVoid(env, obj, cls, "<set>toWindow", nullptr, aniWindowObj);
    }
    TLOGD(WmsLogTag::WMS_ANIMATION, "[ANI] Window stage created %{public}p", reinterpret_cast<void*>(obj));
    return obj;
}

ani_status AniTransitionContext::AniTransitionContextInit(ani_env* env)
{
    ani_status ret;
    ani_namespace ns;
    if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find ns failed. ret: %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array functions = {
        ani_native_function { "transContextFinalizerCallback", nullptr,
            reinterpret_cast<void *>(AniTransitionContext::Finalizer) },
    };
    if ((ret = env->Namespace_BindNativeFunctions(ns, functions.data(), functions.size())) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Bind ns functions failed. ret: %{public}u", ret);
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
        ani_native_function { "nativeTransferStatic", "Lstd/interop/ESValue;:Lstd/core/Object;",
            reinterpret_cast<void *>(AniTransitionContext::NativeTransferStatic) },
        ani_native_function { "nativeTransferDynamic", "J:Lstd/interop/ESValue",
            reinterpret_cast<void *>(AniTransitionContext::NativeTransferDynamic) },
    };
    for (auto method: methods) {
        if ((ret = env->Class_BindNativeMethods(cls, &method, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Bind methd failed. %{public}u, %{public}s, %{public}s",
                ret, method.name, method.signature);
            return ANI_NOT_FOUND;
        }
    }
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Transition context init success");
    return ANI_OK;
}

AniTransitionController::AniTransitionController(ani_env* env, ani_ref aniWindowObj, sptr<Window> window)
    : env_(env), aniWindowObj_(aniWindowObj), windowToken_(window), weakRef_(wptr<AniTransitionController>(this))
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (!mainRunner) {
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
        ani_object transitionControllerObj = thisController->GetAniTransControllerObj();
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWindowObj, window, true);
        if (transContextObj == nullptr || transitionControllerObj == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Create tansContext failed or aniTransControllerObj_ is null");
            return;
        }
        ani_ref fnRef{};
        auto ret = env->Object_GetPropertyByName_Ref(transitionControllerObj, "animationForShown", &fnRef);
        if (ret != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find animationForShown failed. ret: %{public}u", ret);
            return;
        }
        std::array<ani_ref, 1> args = { transContextObj };
        ani_ref fnReturnVal{};
        ret = env->FunctionalObject_Call(static_cast<ani_fn_object>(fnRef), args.size(), args.data(), &fnReturnVal);
        if (ret != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Call animationForShown failed. ret: %{public}u", ret);
        }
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
        if (state != WindowState::STATE_HIDDEN) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Animation shown configuration for state %{public}u not support",
                static_cast<uint32_t>(state));
            return;
        }
        ani_object transitionControllerObj = thisController->GetAniTransControllerObj();
        ani_object transContextObj = AniTransitionContext::CreateAniObj(env, aniWindowObj, window, true);
        if (transContextObj == nullptr || transitionControllerObj == nullptr) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Create tansContext failed or aniTransControllerObj_ is null");
            return;
        }
        ani_ref fnRef{};
        auto ret = env->Object_GetPropertyByName_Ref(transitionControllerObj, "animationForHidden", &fnRef);
        if (ret != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find animationForHidden failed. ret: %{public}u", ret);
            return;
        }
        std::array<ani_ref, 1> args = { transContextObj };
        ani_ref fnReturnVal{};
        ret = env->FunctionalObject_Call(static_cast<ani_fn_object>(fnRef), args.size(), args.data(), &fnReturnVal);
        if (ret != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Call animationForHidden failed. ret: %{public}u", ret);
        }
        // add to rs tree before animation
        window->UpdateSurfaceNodeAfterCustomAnimation(true);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get main event handler failed");
        return;
    }
    eventHandler_->PostTask(asyncTask, __func__, 0, AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniTransitionController::SetAniTransControllerObj(const ani_object& aniObj)
{
    if (aniObj == nullptr) {
        aniTransControllerObj_ = nullptr;
        return;
    }
    ani_ref g_obj;
    auto ret = env_->GlobalReference_Create(aniObj, &g_obj);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Set global AniTransControllerObj failed. ret: %{public}u", ret);
    }
    aniTransControllerObj_ = reinterpret_cast<ani_object>(g_obj);
}

ani_object AniTransitionController::GetAniTransControllerObj()
{
    return aniTransControllerObj_;
}

void AniTransitionController::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]In");
    wptr<AniTransitionController> weakController(reinterpret_cast<AniTransitionController *>(nativeObj));
    env->GlobalReference_Delete(weakController->aniTransControllerObj_);
    weakController->SetAniTransControllerObj(nullptr);
}

ani_boolean AniTransitionController::NativeTransferStatic(ani_env* env, ani_object obj,
    ani_object input, ani_object aniContextObj)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] IN");
    return false;
}

ani_object AniTransitionController::NativeTransferDynamic(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] IN");
    return nullptr;
}

sptr<AniTransitionController> AniTransitionController::CreateAniTransitionController(ani_env* env,
    ani_ref aniWindowObj, sptr<Window> window)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI]In");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Null env");
        return nullptr;
    }
    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("@ohos.window.window.TransitionControllerInternal", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionControllerInternal failed %{public}u", ret);
        return nullptr;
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

    auto controller = sptr<AniTransitionController>::MakeSptr(env, aniWindowObj, window);
    ani_method objFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &objFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find setNativeObj failed %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, objFunc, reinterpret_cast<ani_long>(controller.GetRefPtr()));
    controller->SetAniTransControllerObj(obj);
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Transition controller create success %{public}p",
        reinterpret_cast<void*>(obj));
    return controller;
}

ani_status AniTransitionController::AniTransitionControllerInit(ani_env* env)
{
    ani_status ret;
    ani_namespace ns;
    if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find ns failed. ret: %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array functions = {
        ani_native_function { "transControllerFinalizerCallback", nullptr,
            reinterpret_cast<void *>(AniTransitionController::Finalizer) },
    };
    if ((ret = env->Namespace_BindNativeFunctions(ns, functions.data(), functions.size())) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Bind ns functions failed. ret: %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/TransitionControllerInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Find class TransitionControllerInternal failed %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "nativeTransferStatic", "Lstd/interop/ESValue;:Lstd/core/Object;",
            reinterpret_cast<void *>(AniTransitionController::NativeTransferStatic) },
        ani_native_function { "nativeTransferDynamic", "J:Lstd/interop/ESValue",
            reinterpret_cast<void *>(AniTransitionController::NativeTransferDynamic) },
    };
    for (auto method: methods) {
        if ((ret = env->Class_BindNativeMethods(cls, &method, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Bind methd failed. %{public}u, %{public}s, %{public}s",
                ret, method.name, method.signature);
            return ANI_NOT_FOUND;
        }
    }
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] Transition context init success");
    return ANI_OK;
}

ani_status ANI_Transition_Controller_Constructor(ani_vm* vm, uint32_t *result)
{
    TLOGI(WmsLogTag::WMS_ANIMATION, "[ANI] In");
    ani_env* env;
    ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] Get env failed. ret: %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    ani_status contextInitRet = AniTransitionContext::AniTransitionContextInit(env);
    ani_status controllerInitRet = AniTransitionController::AniTransitionControllerInit(env);
    if (contextInitRet != ANI_OK || controllerInitRet != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ANIMATION, "[ANI] transition context or controller init failed with \
            result [%{public}u, %{public}u]", contextInitRet, controllerInitRet);
        return ANI_ERROR;
    }
    *result = ANI_VERSION_1;
    return ANI_OK;
}
} // Rosen
} // OHOS