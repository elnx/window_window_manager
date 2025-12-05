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
#include "pip_window_manager.h"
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
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]start");
    if (env == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]null env");
        return ANI_ERROR;
    }
    ani_function setObjFunc = nullptr;
    ani_status ret = env->Namespace_FindFunction(nsp, "setNativeObj", "l:", &setObjFunc);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]find setNativeObj func fail %{public}u", ret);
        return ret;
    }
    std::unique_ptr<AniPiPWindow> aniPiPWindow = std::make_unique<AniPiPWindow>();
    ret = env->Function_Call_Void(setObjFunc, aniPiPWindow.release());
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]call setNativeObj func failed: %{public}u", ret);
        return ret;
    }
    return ret;
}

static int32_t checkControlsRules(uint32_t pipTemplateType, std::vector<std::uint32_t> controlGroups)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]checkControlsRules");
    auto iter = TEMPLATE_CONTROL_MAP.find(static_cast<PiPTemplateType>(pipTemplateType));
    auto controls = iter->second;
    if (controlGroups.size() > MAX_CONTROL_GROUP_NUM) {
        return -1;
    }
    for (auto control : controlGroups) {
        if (controls.find(static_cast<PiPControlGroup>(control)) == controls.end()) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI]pipOption param error, controlGroup not matches, controlGroup: %{public}u",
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
                "[ANI]ipOption param error, %{public}u conflicts with %{public}u in controlGroups",
                static_cast<uint32_t>(PiPControlGroup::VIDEO_PREVIOUS_NEXT),
                static_cast<uint32_t>(PiPControlGroup::FAST_FORWARD_BACKWARD));
            return -1;
        }
    }
    return 0;
}

static int32_t checkOptionParams(PipWindowOption& option)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]checkOptionParams");
    if (option.GetContext() == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]PipWindowOption param error, context is nullptr.");
        return -1;
    }
    if (option.GetXComponentController() == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]PipWindowOption param error, XComponentController is nullptr.");
        return -1;
    }
    uint32_t pipTemplateType = option.GetPipTemplate();
    if (TEMPLATE_CONTROL_MAP.find(static_cast<PiPTemplateType>(pipTemplateType)) ==
        TEMPLATE_CONTROL_MAP.end()) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]PipWindowOption param error, pipTemplateType not exists.");
        return -1;
    }
    uint32_t defaultWindowSizeType = option.GetDefaultWindowSizeType();
    if (!(defaultWindowSizeType == DefaultWindowSizeType::NOT_SET ||
            defaultWindowSizeType == DefaultWindowSizeType::SMALL ||
            defaultWindowSizeType == DefaultWindowSizeType::LARGE)) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]PipWindowOption param error, invalid defaultWindowSizeType:%{public}u",
            defaultWindowSizeType);
        return -1;
    }
    return checkControlsRules(pipTemplateType, option.GetControlGroup());
}

static bool GetControlGroupFromJs(ani_env* env, ani_ref controlGroup, std::vector<std::uint32_t>& controls)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]GetControlGroupFromJs");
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
            TLOGI(WmsLogTag::WMS_PIP, "[ANI]The controlType already exists. controlType: %{public}u", controlType);
        } else {
            controls.push_back(controlType);
        }
    }
    return true;
}

int32_t GetPiPOption(ani_env* env, ani_object optionObject, PipWindowOption& option)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]GetPiPOption");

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
            TLOGE(WmsLogTag::WMS_PIP, "[ANI]context is nullptr");
            return -1;
        }
    }
    option.SetContext(contextPtr);

    ani_ref navigationIdValue;
    env->Object_GetPropertyByName_Ref(optionObject, "navigationId", &navigationIdValue);
    ani_boolean isNavigationIdValueUndefined = false;
    env->Reference_IsUndefined(navigationIdValue, &isNavigationIdValueUndefined);
    if (!isNavigationIdValueUndefined) {
        ani_string aniNavigationIdValue = reinterpret_cast<ani_string>(navigationIdValue);
        std::string navigationId;
        GetStdString(env, aniNavigationIdValue, navigationId);
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]navigationId: %{public}s", navigationId.c_str());
        option.SetNavigationId(navigationId);
    }

    ani_ref widthRef;
    ani_status rets;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "contentWidth", &widthRef)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidthRef get fail %{public}u", rets);
         return rets;
    };
    ani_int widthValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(widthRef),"toInt", ":i", &widthValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t width = static_cast<uint32_t>(widthValue);

    ani_ref heightRef;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "contentHeight", &heightRef)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidthRef get fail %{public}u", rets);
         return rets;
    };
    ani_int heightValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(heightRef),"toInt", ":i", &heightValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t height = static_cast<uint32_t>(heightValue);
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
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]controls is undefined");
        controls.push_back(static_cast<uint32_t>(PiPControlGroup::VIDEO_PLAY_PAUSE));
    }
    GetControlGroupFromJs(env, controlGroup, controls); 
    option.SetControlGroup(controls);

    ani_ref nodeController = nullptr;
    env->Object_GetPropertyByName_Ref(optionObject, "customUIController", &nodeController);
    ani_ref nodeControllerRef = nullptr;
    env->GlobalReference_Create(nodeController, &nodeControllerRef);
    option.SetNodeControllerRef(nodeControllerRef);

    ani_ref xComponentControllerRef = nullptr;
    env->Object_GetPropertyByName_Ref(optionObject, "componentController", &xComponentControllerRef);
    ani_object xComponentControllerValue = reinterpret_cast<ani_object>(xComponentControllerRef);
    std::shared_ptr<XComponentController> xComponentControllerResult =
        XComponentController::GetXComponentControllerFromAniValue(env, xComponentControllerValue);
    option.SetXComponentController(xComponentControllerResult);

    ani_ref defaultWindowSizeTypeRef;
    if ((rets = env->Object_GetPropertyByName_Ref(optionObject, "defaultWindowSizeType", &defaultWindowSizeTypeRef)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidthRef get fail %{public}u", rets);
         return rets;
    };
    ani_int defaultWindowSizeTypeValue;
    if ((rets = env->Object_CallMethodByName_Int(static_cast<ani_object>(defaultWindowSizeTypeRef),"toInt", ":i", &defaultWindowSizeTypeValue)) != ANI_OK) {
         TLOGE(WmsLogTag::WMS_PIP, "[ANI]contentWidth get fail %{public}u", rets);
         return rets;
    }
    uint32_t defaultWindowSizeType = static_cast<uint32_t>(defaultWindowSizeTypeValue);
    option.SetDefaultWindowSizeType(defaultWindowSizeType);

    ani_ref storage = nullptr;
    if (ANI_OK != env->Object_GetPropertyByName_Ref(optionObject, "localStorage", &storage)) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]fail to convert parameter to localStorage");
        option.SetStorageRef(nullptr);
    } else {
        ani_ref storageRef;
        env->GlobalReference_Create(storage, &storageRef);
        option.SetStorageRef(storageRef);
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]localStorage is set");
    }

    return checkOptionParams(option);
}

ani_ref AniPiPWindow::CreatePiPController(ani_env* env, PipWindowOption pipOption)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]CreatePiPController");
    if (!PiPWindowManager::IsSupportPiP()) {
        return AniThrowError(env, WMError::WM_ERROR_DEVICE_NOT_SUPPORT, "[ANI]device not support pip");
    }
    sptr<PipWindowOption> pipOptionPtr = new PipWindowOption(pipOption);
    auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(pipOptionPtr->GetContext());
    if (context == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "[ANI]Invalid context");
    }
    sptr<Window> mainWindow = Window::GetMainWindowWithContext(context->lock());
    if (mainWindow == nullptr) {
        return AniThrowError(env, WMError::WM_ERROR_PIP_INTERNAL_ERROR, "[ANI]Invalid mainWindow");
    }
    sptr<PiPWindowController> pipController =
            new PiPWindowController(pipOptionPtr, mainWindow, mainWindow->GetWindowId(), env);

    PiPTemplateInfo pipTemplateInfo;
    pipOption.GetPiPTemplateInfo(pipTemplateInfo);
    mainWindow->UpdatePiPTemplateInfo(pipTemplateInfo);

    return CreateAniPiPControllerObject(env, pipController);
}

AniPiPWindow::AniPiPWindow(){TLOGI(WmsLogTag::WMS_PIP, "[ANI]AniPiPWindow");}
AniPiPWindow::~AniPiPWindow(){TLOGI(WmsLogTag::WMS_PIP, "[ANI]~AniPiPWindow");}

ani_ref AniPiPWindow::Create(ani_env* env, ani_long nativeObj, ani_object configuration, ani_object nativeXCompoent)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]Create");
    AniPiPWindow* pipWindowAni = reinterpret_cast<AniPiPWindow*>(nativeObj);
    return pipWindowAni != nullptr ? pipWindowAni->OnCreate(env, configuration, nativeXCompoent) : nullptr;
}

ani_ref AniPiPWindow::OnCreate(ani_env* env, ani_object configuration, ani_object nativeXCompoent)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]OnCreate");
    if (configuration == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]config is null");
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM,
            "[ANI]Failed to convert object to pipConfiguration or pipConfiguration is null");
    }
    PipWindowOption pipOption;
    if (GetPiPOption(env, configuration, pipOption) == -1) {
        std::string errMsg = "[ANI]nvalid parameters in config, please check if context/xComponentController is null,"
            " or controlGroup mismatch the corresponding pipTemplateType, or defaultWindowSizeType is invalid";
        TLOGE(WmsLogTag::WMS_PIP, "%{public}s", errMsg.c_str());
        return AniThrowError(env, WMError::WM_ERROR_INVALID_PARAM, errMsg);
    }

    ani_type type;
    ani_ref nativeTypeNodeRef = nullptr;
    ani_ref xcompoentRef = reinterpret_cast<ani_ref>(nativeXCompoent);
    ani_boolean isXcompoentUndefined = false;
    env->Reference_IsUndefined(xcompoentRef, &isXcompoentUndefined);
    if (xcompoentRef != nullptr && !isXcompoentUndefined && ANI_OK == env->Object_GetType(nativeXCompoent, &type)) {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]nativeXCompoent enabled");
        pipOption.SetTypeNodeEnabled(true);
        env->GlobalReference_Create(nativeXCompoent, &nativeTypeNodeRef);
        pipOption.SetTypeNodeRef(nativeTypeNodeRef);
    } else {
        TLOGI(WmsLogTag::WMS_PIP, "[ANI]nativeXCompoent is nullptr or undefined");
        pipOption.SetTypeNodeEnabled(false);
        pipOption.SetTypeNodeRef(nullptr);
    }

    return AniPiPWindow::CreatePiPController(env, pipOption);
}

ani_boolean AniPiPWindow::IsPiPEnabledAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]start");
    bool isPiPEnabled = PiPWindowManager::IsSupportPiP();
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]isPiPEnabled = %{public}u", isPiPEnabled);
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
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]start");
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]GetEnv failed");
        return ANI_NOT_FOUND;
    }
    ani_namespace nsp;
    if ((ret = env->FindNamespace("@ohos.PiPWindow.PiPWindow", &nsp)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]FindNamespace failed,ani_status ret is %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    std::array funcs = {
        ani_native_function{"isPiPEnabled", ":z", reinterpret_cast<void*>(AniPiPWindow::IsPiPEnabledAni)},
        ani_native_function{"createSync", nullptr, reinterpret_cast<void*>(AniPiPWindow::Create)},
        ani_native_function{"pipControllerFinalizerCallback", nullptr,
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