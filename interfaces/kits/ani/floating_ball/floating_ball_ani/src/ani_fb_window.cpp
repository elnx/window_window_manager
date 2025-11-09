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
// kits\ani\floating_ball\floating_ball_ani\src\ani_fb_window.cpp

#include <hitrace_meter.h>
#include "ani.h"
#include "window_manager_hilog.h"
#include "floating_ball_manager.h"
#include "floating_ball_option.h"
#include "ani_fb_window.h"
#include "ani_fb_window_controller.h"
#include "ani_fb_window_utils.h"
#include "ani_fb_window_manager.h"

// code/foundation/window/window_manager/interfaces/kits/ani/floating_ball/floating_ball_ani/src/ani_fb_window.cpp

namespace OHOS {
namespace Rosen {

AniFbWindow::AniFbWindow() {TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start and finish");}
AniFbWindow::~AniFbWindow() {TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start and finish");}

ani_status AniFbWindow::Init(ani_env* env, ani_namespace nsp)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] null env");
        return ANI_ERROR;
    }
    ani_function setObjFunc = nullptr;
    ani_status ret = env->Namespace_FindFunction(nsp, "setNativeObj", "l:", &setObjFunc);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] find setNativeObj func failed %{public}u", ret);
        return ret;
    }
    std::unique_ptr<AniFbWindow> aniFbWindow = std::make_unique<AniFbWindow>();
    ret = env->Function_Call_Void(setObjFunc, aniFbWindow.release());
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] find setNativeObj func failed %{public}u", ret);
        return ret;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return ret;
}

ani_ref AniFbWindow::Create(ani_env* env, ani_long nativeObj, ani_object floatingBallConfigurations)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    AniFbWindow* fbWindowAni = reinterpret_cast<AniFbWindow*>(nativeObj);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return fbWindowAni != nullptr ? fbWindowAni->OnCreate(env, floatingBallConfigurations) : nullptr;
}

ani_ref AniFbWindow::OnCreate(ani_env* env, ani_object floatingBallConfigurations)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    if (floatingBallConfigurations == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] floatingBallConfigurations is null");
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM, "[ANI] floatingBallConfigurations is null");
    }
    void* contextPtr = nullptr;
    if (GetContextPtr(env, floatingBallConfigurations, contextPtr) == -1) {
        std::string errMsg = "[ANI] Invalid parameters in config, please check if context is null";
        TLOGE(WmsLogTag::WMS_SYSTEM, "%{public}s", errMsg.c_str());
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM, errMsg);
    }

    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return AniFbWindow::CreateFbController(env, contextPtr);
}

ani_ref AniFbWindow::CreateFbController(ani_env* env, void* contextPtr)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");

    if (!AniFbWindow::IsFloatingBallEnabledAni(env)) {
        return AniThrowError(env, WMError::WM_ERROR_DEVICE_NOT_SUPPORT, "[ANI] device not support floatingBall");
    }

    auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(contextPtr);
    if (context == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "[ANI] Invalid context");
    }

    sptr<Window> mainWindow = Window::GetMainWindowWithContext(context->lock());
    if (mainWindow == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "[ANI] Invalid mainWindow");
    }
    sptr<FloatingBallController> fbController = new FloatingBallController(mainWindow, mainWindow->GetWindowId(), contextPtr);

    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return CreateAniFbControllerObject(env, fbController);
}

ani_boolean AniFbWindow::IsFloatingBallEnabledAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    bool isSupportFloatingBall = FloatingBallManager::IsSupportFloatingBall();
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] IsFloatingBallEnabledAni = %{public}u", isSupportFloatingBall);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return static_cast<ani_boolean>(isSupportFloatingBall);
}

}  // namespace Rosen
}  // namespace OHOS


// 这个就是总的入口
extern "C" {
ANI_EXPORT ani_status ANI_Constructor(ani_vm *vm, uint32_t *result)  // == OHOS::Rosen::ANI_Constructor
{
    // js ANI Construct
    using namespace OHOS::Rosen;
    ani_status ret;
    ani_env* env;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] ANI_Constructor start");
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] null env");
        return ANI_NOT_FOUND;
    }

    // find js namespace from @ohos.window.floatingBall.ets
    ani_namespace nsp;
    if ((ret = env->FindNamespace("@ohos.window.floatingBall.floatingBall", &nsp)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }
 
    // Bind js and cpp
    std::array funcs = {
        ani_native_function{"isFloatingBallEnabled", ":z", reinterpret_cast<void* >(AniFbWindow::IsFloatingBallEnabledAni)},
        ani_native_function{"createSync", nullptr, reinterpret_cast<void* >(AniFbWindow::Create)},
        ani_native_function{"fbControllerFinalizerCallback", nullptr, reinterpret_cast<void* >(AniFbController::Finalizer)},  // Optional method
    };
 
    // Bind each function in the array
    for (auto func : funcs) {
        if ((ret = env->Namespace_BindNativeFunctions(nsp, &func, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] bind namespace fail %{public}u, %{public}s, %{public}s", ret, func.name, func.signature);
            return ANI_NOT_FOUND;
        }
    }
 
    // 这里注册OHOS::Rosen 的 manager和controller里面的 ani接口
    ANI_Controller_Constructor(vm, result);
    // ANI_Manager_Constructor(vm, result);
 
    AniFbWindow::Init(env, nsp);
    *result = ANI_VERSION_1;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] ANI_Constructor finish");
    return ANI_OK;
    }
}