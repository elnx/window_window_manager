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
 
#include <hitrace_meter.h>
#include "ani_pip_window.h"
#include "ani.h"
#include "window_manager_hilog.h"
#include "ani_pip_controller.h"
#include "ani_pip_utils.h"
#include "pip_window_option.h"
#include "ani_pip_manager.h"

namespace OHOS {
namespace Rosen {
namespace {
    static std::map<ani_ref, AniPiPWindow*> localObjs;
    constexpr uint32_t MAX_CONTROL_GROUP_NUM = 3;
    const std::set<PiPControlGroup> VIDEO_PLAY_CONTROLS {
        PiPControlGroup::VIDEO_PREVIOUS_NEXT,
        PiPControlGroup::FAST_FORWARD_BACKWARD,
    };
    const std::set<PiPControlGroup> VIDEO_CALL_CONTROLS {
        PiPControlGroup::VIDEO_CALL_MICROPHONE_SWITCH,
        PiPControlGroup::VIDEO_CALL_HANG_UP_BUTTON,
        PiPControlGroup::VIDEO_CALL_CAMERA_SWITCH,
        PiPControlGroup::VIDEO_CALL_MUTE_SWITCH,
    };
    const std::set<PiPControlGroup> VIDEO_MEETING_CONTROLS {
        PiPControlGroup::VIDEO_MEETING_HANG_UP_BUTTON,
        PiPControlGroup::VIDEO_MEETING_CAMERA_SWITCH,
        PiPControlGroup::VIDEO_MEETING_MUTE_SWITCH,
        PiPControlGroup::VIDEO_MEETING_MICROPHONE_SWITCH,
    };
    const std::set<PiPControlGroup> VIDEO_LIVE_CONTROLS {
        PiPControlGroup::VIDEO_PLAY_PAUSE,
        PiPControlGroup::VIDEO_LIVE_MUTE_SWITCH,
    };
    const std::map<PiPTemplateType, std::set<PiPControlGroup>> TEMPLATE_CONTROL_MAP {
        {PiPTemplateType::VIDEO_PLAY, VIDEO_PLAY_CONTROLS},
        {PiPTemplateType::VIDEO_CALL, VIDEO_CALL_CONTROLS},
        {PiPTemplateType::VIDEO_MEETING, VIDEO_MEETING_CONTROLS},
        {PiPTemplateType::VIDEO_LIVE, VIDEO_LIVE_CONTROLS},
    };
}

ani_status AniPiPWindow::Init(ani_env* env, ani_namespace nsp)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "null env");
        return ANI_ERROR;
    }
    ani_function setObjFunc = nullptr;
    ani_status ret = env->Namespace_FindFunction(nsp, "setNativeObj", "l:", &setObjFunc);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "find setNativeObj func fail %{public}u", ret);
        return ret;
    }
    std::unique_ptr<AniPiPWindow> aniPiPWindow = std::make_unique<AniPiPWindow>();
    ret = env->Function_Call_Void(setObjFunc, aniPiPWindow.release());
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "call setNativeObj func failed: %{public}u", ret);
        return ret;
    }
    return ret;
}

void AniPiPWindow::AddAniPiPControllerObj(AniPipController* pipController, ani_object obj)
{
    std::lock_guard<std::mutex> lock(mtxLocalObjs_);
    localObjs.insert(std::pair(pipController, obj));
}

static int32_t checkControlsRules(uint32_t pipTemplateType, std::vector<std::uint32_t> controlGroups)
{
    TLOGI(WmsLogTag::WMS_PIP, "checkControlsRules");
    auto iter = TEMPLATE_CONTROL_MAP.find(static_cast<PiPTemplateType>(pipTemplateType));
    auto controls = iter->second;
    if (controlGroups.size() > MAX_CONTROL_GROUP_NUM) {
        return -1;
    }
    for (auto control : controlGroups) {
        if (controls.find(static_cast<PiPControlGroup>(control)) == controls.end()) {
            TLOGE(WmsLogTag::WMS_PIP, "pipOption param error, controlGroup not matches, controlGroup: %{public}u",
                control);
            return -1;
        }
    }
    if (pipTemplateType == static_cast<uint32_t>(PiPTemplateType::VIDEO_PLAY)) {
        auto iterFirst = std::find(controlGroups.begin(), controlGroups.end(),
            static_cast<uint32_t>(PiPControlGroup::VIDEO_PREVIOUS_NEXT));
        auto iterSecond = std::find(controlGroups.begin(), controlGroups.end(),
            static_cast<uint32_t>(PiPControlGroup::FAST_FORWARD_BACKWARD));
        if (iterFirst != controlGroups.end() && iterSecond != controlGroups.end()) {
            TLOGE(WmsLogTag::WMS_PIP, 
                "ipOption param error, %{public}u conflicts with %{public}u in controlGroups",
                static_cast<uint32_t>(PiPControlGroup::VIDEO_PREVIOUS_NEXT),
                static_cast<uint32_t>(PiPControlGroup::FAST_FORWARD_BACKWARD));
            return -1;
        }
    }
    return 0;
}

static int32_t checkOptionParams(PipOptionAni& option)
{
    TLOGI(WmsLogTag::WMS_PIP, "checkOptionParams");
    if (option.GetContext() == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "PipOptionAni param error, context is nullptr.");
        return -1;
    }
    if (option.GetXComponentController() == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "PipOptionAni param error, XComponentController is nullptr.");
        return -1;
    }
    uint32_t pipTemplateType = option.GetPipTemplate();
    if (TEMPLATE_CONTROL_MAP.find(static_cast<PiPTemplateType>(pipTemplateType)) ==
        TEMPLATE_CONTROL_MAP.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "PipOptionAni param error, pipTemplateType not exists.");
        return -1;
    }
    uint32_t defaultWindowSizeType = option.GetDefaultWindowSizeType();
    if (!(defaultWindowSizeType == DefaultWindowSizeType::NOT_SET ||
            defaultWindowSizeType == DefaultWindowSizeType::SMALL ||
            defaultWindowSizeType == DefaultWindowSizeType::LARGE)) {
        TLOGE(WmsLogTag::WMS_PIP, "PipOptionAni param error, invalid defaultWindowSizeType:%{public}u",
            defaultWindowSizeType);
        return -1;
    }
    return checkControlsRules(pipTemplateType, option.GetControlGroup());
}

static bool GetControlGroupFromJs(ani_env* env, ani_ref controlGroup, std::vector<std::uint32_t>& controls)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");
    if (controlGroup == nullptr) {
        return false;
    }

    ani_size length = 0;
    auto array = static_cast<ani_array>(controlGroup);
    env->Array_GetLength(array, &length);

    for (size_t i = 0; i < length; i++) {
        ani_ref getElementValue = nullptr;
        env->Array_Get(array, i, &getElementValue);
        ani_int ret;
        env->EnumItem_GetValue_Int(static_cast<ani_enum_item>(getElementValue), &ret);
        uint32_t controlType = static_cast<uint32_t>(ret);

        auto iter = std::find(controls.begin(), controls.end(), controlType);
        if (iter != controls.end()) {
            TLOGI(WmsLogTag::WMS_PIP, "The controlType already exists. controlType: %{public}u", controlType);
        } else {
            controls.push_back(controlType);
        }
    }
    return true;
}

int32_t GetPiPOption(ani_env* env, ani_object optionObject, PipOptionAni& option)
{
    TLOGI(WmsLogTag::WMS_PIP, "GetPiPOption start");
    ani_status result;

    ani_ref contextPtrValue;
    env->Object_GetPropertyByName_Ref(optionObject, "context", &contextPtrValue);
    ani_boolean isContextUndefined = false;
    env->Reference_IsUndefined(contextPtrValue, &isContextUndefined);
    void* contextPtr = nullptr;
    if (!isContextUndefined) {
        ani_object aniContextPtr = reinterpret_cast<ani_object>(contextPtrValue);
        contextPtr = GetAbilityContext(env, aniContextPtr);
        auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(contextPtr);
        if (context == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "context is nullptr");
            return -1;
        }
    }
    option.SetContext(contextPtr);

    ani_ref navigationIdValue;
    env->Object_GetPropertyByName_Ref(optionObject, "navigationId", &navigationIdValue);
    ani_boolean isNavigationIdValueUndefined = false;
    env->Reference_IsUndefined(navigationIdValue, &isNavigationIdValueUndefined);
    if (!isNavigationIdValueUndefined) {
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]SetNavigationId begin");
        ani_string aniNavigationIdValue = reinterpret_cast<ani_string>(navigationIdValue);
        std::string navigationId;
        GetStdString(env, aniNavigationIdValue, navigationId);
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]navigationId: %{public}s", navigationId.c_str());
        option.SetNavigationId(navigationId);
    }

    ani_ref widthRef;
    ani_status rets;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "contentWidth", &widthRef)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "contentWidthRef get fail %{public}u", rets);
         return rets;
    };
    TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]get widthRef result %{public}u", rets);
    ani_int widthValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(widthRef),"toInt", ":i", &widthValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t width = static_cast<uint32_t>(widthValue);
    TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]get width result %{public}d", width);

    ani_ref heightRef;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "contentHeight", &heightRef)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "contentWidthRef get fail %{public}u", rets);
         return rets;
    };
    TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]get heightRef result %{public}u", rets);
    ani_int heightValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(heightRef),"toInt", ":i", &heightValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t height = static_cast<uint32_t>(heightValue);
    TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]get height result %{public}d", height);

    option.SetContentSize(width, height);

    ani_ref templateTypeValue;
    env->Object_GetPropertyByName_Ref(optionObject, "templateType", &templateTypeValue);
    ani_int ret;
    env->EnumItem_GetValue_Int(static_cast<ani_enum_item>(templateTypeValue), &ret);
    uint32_t templateType = static_cast<uint32_t>(ret);
    option.SetPipTemplate(templateType);

    ani_ref controlGroup;
    std::vector<std::uint32_t> controls;
    if (ANI_OK != env->Object_GetPropertyByName_Ref(optionObject, "controlGroups", &controlGroup) && 
        templateType == static_cast<uint32_t>(PiPTemplateType::VIDEO_LIVE)) {
        TLOGI(WmsLogTag::WMS_PIP, "controls is undefined");
        controls.push_back(static_cast<uint32_t>(PiPControlGroup::VIDEO_PLAY_PAUSE));
    }

    GetControlGroupFromJs(env, controlGroup, controls); 
    option.SetControlGroup(controls);

    ani_ref nodeController = nullptr;
    result = env->Object_GetPropertyByName_Ref(optionObject, "customUIController", &nodeController);
    ani_boolean isNodeControllerUndefined = false;
    env->Reference_IsUndefined(nodeController, &isNodeControllerUndefined);
    if (!isNodeControllerUndefined && result == ANI_OK) {
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]set customUIController begin");
        ani_ref nodeControllerRef = nullptr;
        env->GlobalReference_Create(nodeController, &nodeControllerRef);
        option.SetNodeControllerRef(nodeControllerRef);
    }

    ani_ref xComponentControllerRef = nullptr;
    result = env->Object_GetPropertyByName_Ref(optionObject, "componentController", &xComponentControllerRef);
    ani_boolean isComponentControllerUndefined = false;
    env->Reference_IsUndefined(xComponentControllerRef, &isComponentControllerUndefined);
    if (!isComponentControllerUndefined && result == ANI_OK) {
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]set xComponentControllerResult begin");
        ani_object xComponentControllerValue = reinterpret_cast<ani_object>(xComponentControllerRef);
        std::shared_ptr<XComponentController> xComponentControllerResult =
            XComponentController::GetXComponentControllerFromAniValue(env, xComponentControllerValue);
        option.SetXComponentController(xComponentControllerResult);
    }

    ani_ref defaultWindowSizeTypeRef;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "defaultWindowSizeType", &defaultWindowSizeTypeRef)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "contentWidthRef get fail %{public}u", rets);
        return rets;
    };
    ani_int defaultWindowSizeTypeValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(defaultWindowSizeTypeRef),"toInt", ":i", &defaultWindowSizeTypeValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t defaultWindowSizeType = static_cast<uint32_t>(defaultWindowSizeTypeValue);
    option.SetDefaultWindowSizeType(defaultWindowSizeType);

    ani_ref storageValue;
    result = env->Object_GetPropertyByName_Ref(optionObject, "localStorage", &storageValue);
    if (result == ANI_OK) {TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]Object_GetPropertyByName_Ref localStorage ok");}
    TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]get localStorage result: %{public}u", result);

    ani_boolean isStorageValueUndefined = false;
    env->Reference_IsUndefined(storageValue, &isStorageValueUndefined);
    if (!isStorageValueUndefined && result == ANI_OK) {
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]set storageRef begin");
        ani_ref storageRef;
        env->GlobalReference_Create(storageValue, &storageRef);
        option.SetStorageRef(storageRef);
        TLOGI(WmsLogTag::WMS_PIP, "[GetPiPOption]localStorage is set");

        if (storageRef == nullptr) { TLOGE(WmsLogTag::WMS_PIP, "[GetPiPOption]storageRef is nullptr"); }
        ani_boolean isStorageRefUndefined = false;
        env->Reference_IsUndefined(storageRef, &isStorageRefUndefined);
        if (isStorageRefUndefined) { TLOGE(WmsLogTag::WMS_PIP, "[GetPiPOption]storageRef is undefined"); }
    }

    return checkOptionParams(option);
}

ani_ref AniPiPWindow::CreatePiPController(ani_env* env, PipOptionAni pipOption)
{
    TLOGI(WmsLogTag::WMS_PIP, "CreatePiPController");
    if (!PictureInPictureManager::IsSupportPiP()) {
        return AniThrowError(env, WMError::WM_ERROR_DEVICE_NOT_SUPPORT, "device not support pip");
    }
    sptr<PipOptionAni> pipOptionPtr = new PipOptionAni(pipOption);
    auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(pipOptionPtr->GetContext());
    if (context == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "Invalid context");
    }
    sptr<Window> mainWindow = Window::GetMainWindowWithContext(context->lock());
    if (mainWindow == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "Invalid mainWindow");
    }
    sptr<PiPController> pipController =
            new PiPController(pipOptionPtr, mainWindow, mainWindow->GetWindowId(), env);

    PiPTemplateInfo pipTemplateInfo;
    pipOption.GetPiPTemplateInfo(pipTemplateInfo);
    mainWindow->UpdatePiPTemplateInfo(pipTemplateInfo);

    return CreateAniPiPControllerObject(env, pipController);
}

AniPiPWindow::AniPiPWindow() {TLOGI(WmsLogTag::WMS_PIP, "AniPiPWindow");}
AniPiPWindow::~AniPiPWindow() {TLOGI(WmsLogTag::WMS_PIP, "~AniPiPWindow");}

ani_ref AniPiPWindow::Create(ani_env* env, ani_long nativeObj, ani_object configuration, ani_object nativeXCompoent)
{
    TLOGI(WmsLogTag::WMS_PIP, "Create");
    AniPiPWindow* pipWindowAni = reinterpret_cast<AniPiPWindow*>(nativeObj);
    return pipWindowAni != nullptr ? pipWindowAni->OnCreate(env, configuration, nativeXCompoent) : nullptr;
}

ani_ref AniPiPWindow::OnCreate(ani_env* env, ani_object configuration, ani_object nativeXCompoent)
{
    TLOGI(WmsLogTag::WMS_PIP, "OnCreate");
    if (configuration == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "config is null");
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM,
            "Failed to convert object to pipConfiguration or pipConfiguration is null");
    }
    PipOptionAni pipOption;
    if (GetPiPOption(env, configuration, pipOption) == -1) {
        std::string errMsg = "nvalid parameters in config, please check if context/xComponentController is null,"
            "or controlGroup mismatch the corresponding pipTemplateType, or defaultWindowSizeType is invalid";
        TLOGE(WmsLogTag::WMS_PIP, "%{public}s", errMsg.c_str());
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM, errMsg);
    }

    ani_ref nativeTypeNodeRef = nullptr;
    ani_boolean isNativeXCompoentUndefined = false;
    env->Reference_IsUndefined(nativeXCompoent, &isNativeXCompoentUndefined);
    if (nativeXCompoent && !isNativeXCompoentUndefined) {
        TLOGI(WmsLogTag::WMS_PIP, "nativeXCompoent enabled");
        pipOption.SetTypeNodeEnabled(true);
        env->GlobalReference_Create(nativeXCompoent, &nativeTypeNodeRef);
        pipOption.SetTypeNodeRef(nativeTypeNodeRef);
    } else {
        TLOGW(WmsLogTag::WMS_PIP, "nativeXCompoent is nullptr or undefined");
        pipOption.SetTypeNodeEnabled(false);
        pipOption.SetTypeNodeRef(nullptr);
    }

    return AniPiPWindow::CreatePiPController(env, pipOption);
}

ani_boolean AniPiPWindow::IsPiPEnabledAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "start");
    bool isPiPEnabled = PictureInPictureManager::GetPipEnabled();
    TLOGI(WmsLogTag::WMS_PIP, "isPiPEnabled = %{public}u", isPiPEnabled);
    return static_cast<ani_boolean>(isPiPEnabled);
}

}  // namespace Rosen
}  // namespace OHOS


// total entrance
extern "C" {
ANI_EXPORT ani_status OHOS::Rosen::ANI_Constructor(ani_vm *vm, uint32_t *result)
{
    using namespace OHOS::Rosen;
    ani_status ret;
    ani_env* env;
    TLOGI(WmsLogTag::WMS_PIP, "start");
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "GetEnv failed");
        return ANI_NOT_FOUND;
    }
    ani_namespace nsp;
    if ((ret = env->FindNamespace("@ohos.PiPWindow.PiPWindow", &nsp)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "FindNamespace failed,ani_status ret is %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array funcs = {
        ani_native_function{"isPiPEnabled", ":z", reinterpret_cast<void*>(AniPiPWindow::IsPiPEnabledAni)},
        ani_native_function{"createSync", nullptr, reinterpret_cast<void*>(AniPiPWindow::Create)},
        ani_native_function{"pipControllerFinalizerCallback", "l:",
                            reinterpret_cast<void*>(AniPipController::Finalizer)},
    };

    for (auto func : funcs) {
        if ((ret = env->Namespace_BindNativeFunctions(nsp, &func, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI]bind namespace fail %{public}u, %{public}s, %{public}s",
                ret, func.name, func.signature);
            return ANI_NOT_FOUND;
        }
    }

    ANI_Controller_Constructor(vm, result);
    ANI_Manager_Constructor(vm, result);

    AniPiPWindow::Init(env, nsp);
    *result = ANI_VERSION_1;
    return ANI_OK;
}  // ANI_Constructor
}  // extern