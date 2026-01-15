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
#include <memory>
#include <unordered_map>

#include "ani_pip_controller.h"
#include "ani_pip_utils.h"
#include "pip_window_manager.h"
#include "window_manager_hilog.h"
#include "graphic_common.h"

namespace OHOS {
namespace Rosen {
namespace {
    static std::unordered_map<ani_object, AniPipController*> localObjs;
    const std::string STATE_CHANGE_CB = "stateChange";
    const std::string CONTROL_PANEL_ACTION_EVENT_CB = "controlPanelActionEvent";
    const std::string CONTROL_EVENT_CB = "controlEvent";
    const std::string SIZE_CHANGE_CB = "pipWindowSizeChange";
}

AniPipController::AniPipController(const sptr<PiPWindowController>& pipController)
    : pipController_(pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "AniPipController");

    listenerCodeMap_ = {
        { STATE_CHANGE_CB, AniListenerType::STATE_CHANGE_CB },
        { CONTROL_PANEL_ACTION_EVENT_CB, AniListenerType::CONTROL_PANEL_ACTION_EVENT_CB },
        { CONTROL_EVENT_CB, AniListenerType::CONTROL_EVENT_CB },
        { SIZE_CHANGE_CB, AniListenerType::SIZE_CHANGE_CB },
    };
}

AniPipController::~AniPipController()
{
    TLOGI(WmsLogTag::WMS_PIP, "~AniPipController");
}

void AniPipController::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "Finalizer");
    std::unique_ptr<AniPipController>(reinterpret_cast<AniPipController*>(nativeObj));
}

sptr<PiPWindowController> AniPipController::GetPiPWindowController() 
{
    if (pipController_ == nullptr) {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]pipController_ is null");
    } else {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]pipController_ is not null");
    }
    return pipController_;
}

ani_ref CreateAniPiPControllerObject(ani_env* env, sptr<PiPWindowController>& pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");

    ani_class cls = nullptr;
    ani_status ret;
    if ((ret = env->FindClass("@ohos.PiPWindow.PiPWindow.PiPControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_PIP, "failed to find class PiPControllerInternal %{public}u", ret);
        return AniGetUndefined(env);
    }
    std::unique_ptr<AniPipController> aniPiPController = std::make_unique<AniPipController>(pipController);

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "get ctor fail %{public}u", ret);
        return AniGetUndefined(env);
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "failed to create ani obj %{public}u", ret);
        return AniGetUndefined(env);
    }
    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "l:", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "get setNativeObj fail %{public}u", ret);
        return AniGetUndefined(env);
    }
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(aniPiPController.get()));
    localObjs.insert(std::pair(obj, aniPiPController.release()));
    TLOGI(WmsLogTag::WMS_PIP, "finish");
    return obj;
}

AniPipController* GetAniPipControllerFromAni(void* aniObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "find aniPipController from localObjs");
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj == localObjs.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "find aniPipController from localObjs failed");
        return nullptr;
    }
    return obj->second;
}

void DropAniPipControllerByAni(ani_object aniObj)
{
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj != localObjs.end()) {
        delete obj->second;
    }
    localObjs.erase(obj);
}

void AniPipController::StartPiPAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "startPiPAni start");
    AniPipController* aniPipController = reinterpret_cast<AniPipController*>(nativeObj);
    if (aniPipController != nullptr) {
        aniPipController->OnstartPiPAni(env);
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "aniPipController is nullptr");
        AniThrowError(env, WMError::WM_ERROR_NULLPTR, "start PiP failed, A null pointer occurs");
    }
}

void AniPipController::OnstartPiPAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "OnstartPiPAni start");
    if (pipController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "pipController is nullptr");
        AniThrowError(env, WMError::WM_ERROR_NULLPTR, "start PiP failed, A null pointer occurs");
        return;
    }
    TLOGI(WmsLogTag::WMS_PIP, "startPiPAni next");
    WMError error = pipController_ -> StartPictureInPicture(AniStartPipType::USER_START);
    if (error != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "pipController is nullptr %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(error)));
        AniThrowError(env, error, "");
    } else {
        TLOGI(WmsLogTag::WMS_PIP, "finish");
    }
}

void AniPipController::StopPiPAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "stopPiPAni start");
    AniPipController* aniPipController = reinterpret_cast<AniPipController*>(nativeObj);
    if (aniPipController != nullptr) {
        aniPipController->OnstopPiPAni(env);
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "aniPipController is nullptr");
        AniThrowError(env, WMError::WM_ERROR_NULLPTR, "stop PiP failed, A null pointer occurs");
    }
}

void AniPipController::OnstopPiPAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");
    if (pipController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "pipController is nullptr");
        AniThrowError(env, WMError::WM_ERROR_NULLPTR, "stop PiP failed, A null pointer occurs");
        return;
    }
    TLOGI(WmsLogTag::WMS_PIP, "next");
    WMError error = pipController_->StopPictureInPictureFromClient();
    if (error != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "pipController is nullptr, errorcode is %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(error)));
        AniThrowError(env, error, "");
    }
}

ani_boolean AniPipController::IsPiPSupportedAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");
    bool isPiPSupported = PiPWindowManager::IsSupportPiP();
    TLOGI(WmsLogTag::WMS_PIP, "isPiPSupported = %{public}u", isPiPSupported);
    return static_cast<ani_boolean>(isPiPSupported);
}

} // namespace Rosen
} // namespace OHOS


ani_status OHOS::Rosen::ANI_Controller_Constructor(ani_vm *vm, uint32_t *result)
{
    TLOGD(WmsLogTag::WMS_PIP, "start");
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("@ohos.PiPWindow.PiPWindow.PiPControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_PIP, "null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function {"startPiPNative", "l:", reinterpret_cast<void*>(AniPipController::StartPiPAni)},
        ani_native_function {"stopPiPNative", "l:", reinterpret_cast<void*>(AniPipController::StopPiPAni)},
        ani_native_function {"isPiPSupportedNative", "l:z",
            reinterpret_cast<void*>(AniPipController::IsPiPSupportedAni)},
        ani_native_function { "setAutoStartEnabledNative", "lz:",
            reinterpret_cast<void*>(AniPipController::SetAutoStartEnabledAni) },
        ani_native_function { "updateContentSizeNative", "lii:",
            reinterpret_cast<void*>(AniPipController::UpdateContentSizeAni) },
        ani_native_function { "updatePiPControlStatusNative", "lii:",
            reinterpret_cast<void*>(AniPipController::UpdatePiPControlStatusAni) },
        ani_native_function { "setPiPControlEnabledNative", "liz:",
            reinterpret_cast<void*>(AniPipController::SetPiPControlEnabledAni) },
        ani_native_function { "updateContentNodeNative", "lo:",
            reinterpret_cast<void*>(AniPipController::UpdateContentNodeAni) },
        ani_native_function { "getPiPSettingSwitchNative", "l:z",
            reinterpret_cast<void*>(AniPipController::GetPiPSettingSwitchAni) },
        ani_native_function { "isPiPActiveNative", "l:z",
            reinterpret_cast<void*>(AniPipController::IsPiPActiveAni) },
        ani_native_function {"onStateChangeNative", nullptr,
            reinterpret_cast<void*>(AniPipController::RegisterOnStateChangeCallback)},
        ani_native_function {"offStateChangeNative", nullptr,
            reinterpret_cast<void*>(AniPipController::UnRegisterOnStateChangeCallback)},
    };

    for (auto method: methods) {
        if ((ret = env->Class_BindNativeMethods(cls, &method, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_PIP, "bind window method fail %{public}u, %{public}s, %{public}s",
                ret, method.name, method.signature);
            return ANI_NOT_FOUND;
        }
    }

    *result = ANI_VERSION_1;
    return ANI_OK;
}