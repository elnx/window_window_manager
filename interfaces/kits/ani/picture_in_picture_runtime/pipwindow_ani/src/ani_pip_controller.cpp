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


#include "ani_pip_controller.h"
#include "ani_pip_utils.h"
#include "pip_window_manager.h"
#include "window_manager_hilog.h"
#include "graphic_common.h"

namespace OHOS {
namespace Rosen {
namespace {
    static std::map<ani_object, AniPipController*> localObjs;
    const std::string STATE_CHANGE_CB = "stateChange";
    const std::string CONTROL_PANEL_ACTION_EVENT_CB = "controlPanelActionEvent";
    const std::string CONTROL_EVENT_CB = "controlEvent";
    const std::string SIZE_CHANGE_CB = "pipWindowSizeChange";
}


AniPipController::AniPipController(const sptr<PiPWindowController>& pipController)
    : pipController_(pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]AniPipController");

    listenerCodeMap_ = {
        { STATE_CHANGE_CB, AniListenerType::STATE_CHANGE_CB },
        { CONTROL_PANEL_ACTION_EVENT_CB, AniListenerType::CONTROL_PANEL_ACTION_EVENT_CB },
        { CONTROL_EVENT_CB, AniListenerType::CONTROL_EVENT_CB },
        { SIZE_CHANGE_CB, AniListenerType::SIZE_CHANGE_CB },
    };
}

AniPipController::~AniPipController()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]~AniPipController");
}

void AniPipController::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]Finalizer");
    std::unique_ptr<AniPipController>(reinterpret_cast<AniPipController*>(nativeObj));
}

ani_ref CreateAniPiPControllerObject(ani_env* env, sptr<PiPWindowController>& pipController)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]CreateAniPiPControllerObject");

    ani_class cls = nullptr;
    ani_status ret;
    if ((ret = env->FindClass("@ohos.PiPWindow.PiPWindow.PiPControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_PIP, "[ANI]failed to find class PiPControllerInternal %{public}u", ret);
        return AniGetUndefined(env);
    }
    std::unique_ptr<AniPipController> aniPiPController = std::make_unique<AniPipController>(pipController);

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]get ctor fail %{public}u", ret);
        return AniGetUndefined(env);
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]failed to create ani obj %{public}u", ret);
        return AniGetUndefined(env);
    }
    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "l:", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]get setNativeObj fail %{public}u", ret);
        return AniGetUndefined(env);
    }
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(aniPiPController.get()));
    localObjs.insert(std::pair(obj, aniPiPController.release()));
    return obj;
}

void DropAniPipControllerByAni(ani_object aniObj)
{
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj != localObjs.end()) {
        delete obj->second;
    }
    localObjs.erase(obj);
}

AniPipController* GetAniPipControllerFromAni(void* aniObj)
{
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj == localObjs.end()) {
        return nullptr;
    }
    return obj->second;
}

void AniPipController::StartPiPAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]startPiPAni start");
    AniPipController* aniPipController = reinterpret_cast<AniPipController*>(nativeObj);
    if (aniPipController != nullptr) {
        aniPipController->OnstartPiPAni(env);
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]aniPipController is nullptr");
    }
}

void AniPipController::OnstartPiPAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]OnstartPiPAni start");
    if (pipController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]pipController is nullptr");
        return;
    }
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]startPiPAni next %{public}u", AniStartPipType::USER_START);
    WMError errCode = pipController_ -> StartPictureInPicture(AniStartPipType::USER_START);
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]pipController is nullptr %{public}u", 
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        return;
    }
}

void AniPipController::StopPiPAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]stopPiPAni start");
    AniPipController* aniPipController = reinterpret_cast<AniPipController*>(nativeObj);
    if (aniPipController != nullptr) {
        aniPipController->OnstopPiPAni(env);
    } else {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]aniPipController is nullptr");
    }
}

void AniPipController::OnstopPiPAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]OnstopPiPAni start");
    if (pipController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]pipController is nullptr");
        return;
    }
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]stopPiPAni next");
    WMError errCode = pipController_->StopPictureInPictureFromClient();
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]pipController is nullptr %{public}u", 
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        return;
    }
}
} // namespace Rosen
} // namespace OHOS


ani_status OHOS::Rosen::ANI_Controller_Constructor(ani_vm *vm, uint32_t *result)
{
    TLOGD(WmsLogTag::WMS_PIP, "[ANI]start");
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("@ohos.PiPWindow.PiPWindow.PiPControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_PIP, "[ANI]null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function {"startPiPNative", "l:", reinterpret_cast<void*>(AniPipController::StartPiPAni)},
        ani_native_function {"stopPiPNative", "l:", reinterpret_cast<void*>(AniPipController::StopPiPAni)},
    };

    for (auto method: methods) {
        if ((ret = env->Class_BindNativeMethods(cls, &method, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI]bind window method fail %{public}u, %{public}s, %{public}s",
                ret, method.name, method.signature);
            return ANI_NOT_FOUND;
        }
    }

    *result = ANI_VERSION_1;
    return ANI_OK;
}