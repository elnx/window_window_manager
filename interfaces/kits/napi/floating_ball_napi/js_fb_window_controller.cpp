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

#include "js_fb_window_controller.h"
#include "window_manager_hilog.h"
#include "floating_ball_manager.h"
#include "js_fb_utils.h"
#include "pixel_map_napi.h"
#include "napi_common_want.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;
namespace {
    const std::string STATE_CHANGE_CB = "stateChange";
    const std::string CLICK_EVENT = "clickEvent";
}

void BindFunctions(napi_env env, napi_value object, const char* moduleName)
{
    BindNativeFunction(env, object, "startFloatingBall", moduleName, JsFbController::StartFloatingBall);
    BindNativeFunction(env, object, "updateFloatingBall", moduleName, JsFbController::UpdateFloatingBall);
    BindNativeFunction(env, object, "stopFloatingBall", moduleName, JsFbController::StopFloatingBall);
    BindNativeFunction(env, object, "restoreAbility", moduleName, JsFbController::RestoreAbility);
    BindNativeFunction(env, object, "on", moduleName, JsFbController::RegisterCallback);
    BindNativeFunction(env, object, "off", moduleName, JsFbController::UnregisterCallback);
    BindNativeFunction(env, object, "getFloatingBallWindowInfo", moduleName, JsFbController::GetFloatingBallWindowInfo);
}

napi_value CreateJsFbControllerObject(napi_env env, sptr<FloatingBallController>& fbController)
{
    napi_value objValue = nullptr;
    napi_status status = napi_create_object(env, &objValue);
    if (status != napi_ok || objValue == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "failed to create js obj, error:%{public}d", status);
        return NapiGetUndefined(env);
    }

    TLOGI(WmsLogTag::DEFAULT, "CreateJsFbController");
    std::unique_ptr<JsFbController> jsFbController = std::make_unique<JsFbController>(fbController);
    napi_wrap(env, objValue, jsFbController.release(), JsFbController::Finalizer, nullptr, nullptr);

    BindFunctions(env, objValue, "JsFbController");
    return objValue;
}

JsFbController::JsFbController(const sptr<FloatingBallController>& fbController)
    : fbController_(fbController)
{
}

JsFbController::~JsFbController()
{
}

void JsFbController::Finalizer(napi_env env, void* data, void* hint)
{
    TLOGD(WmsLogTag::DEFAULT, "Finalizer is called");
    std::unique_ptr<JsFbController>(static_cast<JsFbController*>(data));
}

napi_value JsFbController::StartFloatingBall(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnStartFloatingBall(env, info) : nullptr;
}

napi_value JsFbController::OnStartFloatingBall(napi_env env, napi_callback_info info)
{
    TLOGD(WmsLogTag::DEFAULT, "OnStartFloatingBall [NAPI]");
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        return NapiThrowInvalidParam(env, "Missing args when start floating ball");
    }

    napi_value config = argv[0];
    if (config == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "config is null");
        return NapiThrowInvalidParam(env, "Failed to convert object to FloatingBallOption or FloatingBallOption is null");
    }

    FbOption option;
    if (GetFloatingBallOptionFromJs(env, config, option) < 0) {
        return NapiThrowInvalidParam(env, "Invalid args when start floating ball");
    }

    TLOGI(WmsLogTag::DEFAULT, "OnStartFloatingBall is called");
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [this, env, option, task = napiAsyncTask,
        weak = wptr<FloatingBallController>(fbController_)]() {
        auto fbController = weak.promote();
        if (fbController == nullptr) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WmErrorCode::WM_ERROR_FB_STATE_ABNORMALLY),
                "JsFbController::OnStartFloatingBall failed."));
            return;
        }
        sptr<FbOption> optionPtr = new FbOption(option);
        WMError errCode = fbController->StartFloatingBall(optionPtr);
        if (errCode != WMError::WM_OK) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)),
                "JsFbController::OnStartFloatingBall failed."));
            return;
        }
        task->Resolve(env, NapiGetUndefined(env));
    };
    if (napi_status::napi_ok != napi_send_event(env, asyncTask, napi_eprio_immediate)) {
        napiAsyncTask->Reject(env, CreateJsError(env,
            static_cast<int32_t>(WMError::WM_ERROR_FB_INTERNAL_ERROR), "Send event failed"));
    }
    return result;
}

napi_value JsFbController::UpdateFloatingBall(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnUpdateFloatingBall(env, info) : nullptr;
}

napi_value JsFbController::OnUpdateFloatingBall(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::DEFAULT, "OnUpdateFloatingBall");
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        return NapiThrowInvalidParam(env, "Missing args when update floating ball");
    }

    napi_value config = argv[0];
    if (config == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "config is null");
        return NapiThrowInvalidParam(env, "Failed to convert object to FloatingBallOption or FloatingBallOption is null");
    }

    FbOption option;
    if (GetFloatingBallOptionFromJs(env, config, option) < 0) {
        return NapiThrowInvalidParam(env, "Invalid args when update floating ball");
    }

    TLOGI(WmsLogTag::DEFAULT, "OnUpdateFloatingBall is called");
    if (fbController_ == nullptr) {
        return NapiThrowInvalidParam(env, "Invalid args when update floating ball");
    }

    sptr<FbOption> optionPtr = new FbOption(option);
    fbController_->UpdateFloatingBall(optionPtr);
    return NapiGetUndefined(env);
}

napi_value JsFbController::StopFloatingBall(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnStopFloatingBall(env, info) : nullptr;
}

napi_value JsFbController::OnStopFloatingBall(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::DEFAULT, "OnStopFloatingBall");
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [this, env, task = napiAsyncTask,
        weak = wptr<FloatingBallController>(fbController_)]() {
        auto fbController = weak.promote();
        if (fbController == nullptr) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WmErrorCode::WM_ERROR_STATE_ABNORMALLY),
                "JsFBController::OnStopFloatingBall failed."));
            return;
        }
        WMError errCode = fbController->StopFloatingBallFromClient();
        if (errCode != WMError::WM_OK) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)),
                "JsFBController::OnStopFloatingBall failed."));
            return;
        }
        task->Resolve(env, NapiGetUndefined(env));
    };
    if (napi_status::napi_ok != napi_send_event(env, asyncTask, napi_eprio_immediate)) {
        napiAsyncTask->Reject(env, CreateJsError(env,
            static_cast<int32_t>(WMError::WM_ERROR_PIP_INTERNAL_ERROR), "Send event failed"));
    }
    return result;
}

napi_value JsFbController::RestoreAbility(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnRestoreAbility(env, info) : nullptr;
}

napi_value JsFbController::OnRestoreAbility(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::DEFAULT, "OnRestoreAbility");
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        return NapiThrowInvalidParam(env, "Missing args when start ui ability");
    }

    napi_value wantValue = argv[0];
    if (wantValue == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "want is null");
        return NapiThrowInvalidParam(env, "want is null");
    }

    AAFwk::Want want;
    if (!AppExecFwk::UnwrapWant(env, wantValue, want)) {
        TLOGE(WmsLogTag::DEFAULT, "unWrap want failed.");
        return NapiThrowInvalidParam(env, "Incorrect parameter, parameter must be want.");
    }

    std::shared_ptr<AAFwk::Want> abilityWant = std::make_shared<AAFwk::Want>(want);

    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [this, env, abilityWant, task = napiAsyncTask,
        weak = wptr<FloatingBallController>(fbController_)]() {
        auto fbController = weak.promote();
        if (fbController == nullptr) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WmErrorCode::WM_ERROR_FB_STATE_ABNORMALLY),
                "JsFBController::OnRestoreAbility failed."));
            return;
        }
        WMError errCode = fbController->RestoreAbility(abilityWant);
        if (errCode != WMError::WM_OK) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)),
                "JsFBController::OnRestoreAbility failed."));
            return;
        }
        task->Resolve(env, NapiGetUndefined(env));
    };
    if (napi_status::napi_ok != napi_send_event(env, asyncTask, napi_eprio_immediate)) {
        napiAsyncTask->Reject(env, CreateJsError(env,
            static_cast<int32_t>(WMError::WM_ERROR_PIP_INTERNAL_ERROR), "Send event failed"));
    }
    return result;
}

int32_t JsFbController::GetFloatingBallOptionFromJs(napi_env env, napi_value optionObject, FbOption& option)
{
    napi_value templateValue = nullptr;
    napi_value titleValue = nullptr;
    napi_value titleContentValue = nullptr;

    uint32_t templateType = 0;
    std::string title = "";
    std::string titleContent = "";

    napi_get_named_property(env, optionObject, "template", &templateValue);
    napi_get_named_property(env, optionObject, "title", &titleValue);
    napi_get_named_property(env, optionObject, "titleContent", &titleContentValue);
    ConvertFromJsValue(env, templateValue, templateType);
    ConvertFromJsValue(env, titleValue, title);
    ConvertFromJsValue(env, titleContentValue, titleContent);
    option.SetTemplate(templateType);
    option.SetTitle(title);
    option.SetTitleContent(titleContent);
    if (GetIcon(env, optionObject, option) == nullptr) {
        return -1;
    }
    return checkOptionParams(option);
}

napi_value JsFbController::GetIcon(const napi_env &env, const napi_value &value, FbOption& option)
{
    napi_valuetype valuetype = napi_undefined;
    napi_value result = nullptr;
    bool hasProperty = false;

    NAPI_CALL(env, napi_has_named_property(env, value, "icon", &hasProperty));
    if (hasProperty) {
        napi_get_named_property(env, value, "icon", &result);
        NAPI_CALL(env, napi_typeof(env, result, &valuetype));
        if (valuetype != napi_object) {
            TLOGE(WmsLogTag::DEFAULT, "Wrong argument type. Object expected.");
            return nullptr;
        }
        std::shared_ptr<Media::PixelMap> pixelMap = nullptr;
        pixelMap = Media::PixelMapNapi::GetPixelMap(env, result);
        if (pixelMap == nullptr) {
            TLOGE(WmsLogTag::DEFAULT, "Invalid object pixelMap");
            return nullptr;
        }
        option.SetIcon(pixelMap);
    }
    napi_get_null(env, &result);
    return result;
}

int32_t JsFbController::checkOptionParams(FbOption& option)
{
    return 0;
}

napi_value JsFbController::RegisterCallback(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnRegisterCallback(env, info) : nullptr;
}

napi_value JsFbController::OnRegisterCallback(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::DEFAULT, "OnRegisterCallback is called");
    size_t argc = 2;
    napi_value argv[2] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 2) {
        TLOGE(WmsLogTag::DEFAULT, "OnRegisterCallback Params not match: %{public}zu", argc);
        return NapiThrowInvalidParam(env);
    }
    std::string cbType = "";
    if (!ConvertFromJsValue(env, argv[0], cbType)) {
        TLOGE(WmsLogTag::DEFAULT, "Failed to convert parameter to callbackType");
        return NapiThrowInvalidParam(env);
    }
    napi_value value = argv[1];
    if (value == nullptr || !NapiIsCallable(env, value)) {
        TLOGE(WmsLogTag::DEFAULT, "Callback is nullptr or not callable");
        return NapiThrowInvalidParam(env);
    }
    WmErrorCode ret = RegisterListenerWithType(env, cbType, value);
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::DEFAULT, "OnRegisterCallback failed");
        return NapiThrowInvalidParam(env);
    }
    return NapiGetUndefined(env);
}

WmErrorCode JsFbController::RegisterListenerWithType(napi_env env, const std::string& type, napi_value value)
{
    if (IfCallbackRegistered(env, type, value)) {
        TLOGE(WmsLogTag::DEFAULT, "Callback already registered!");
        return WmErrorCode::WM_ERROR_INVALID_CALLING;
    }
    std::shared_ptr<NativeReference> callbackRef;
    napi_ref result = nullptr;
    napi_create_reference(env, value, 1, &result);
    callbackRef.reset(reinterpret_cast<NativeReference*>(result));
    auto fbWindowListener = sptr<JsFbWindowListener>::MakeSptr(env, callbackRef);
    if (fbWindowListener == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "New JsFbWindowListener failed");
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    }
    jsCbMap_[type].insert(fbWindowListener);
    
    if (type == STATE_CHANGE_CB) {
        ProcessStateChangeRegister(fbWindowListener);
    }
    if (type == CLICK_EVENT) {
        ProcessClickEventRegister(fbWindowListener);
    }
    TLOGI(WmsLogTag::DEFAULT, "Register type %{public}s success! callback map size: %{public}zu",
        type.c_str(), jsCbMap_[type].size());
    return WmErrorCode::WM_OK;
}

bool JsFbController::IfCallbackRegistered(napi_env env, const std::string& type, napi_value jsListenerObject)
{
    if (jsCbMap_.empty() || jsCbMap_.find(type) == jsCbMap_.end()) {
        TLOGI(WmsLogTag::DEFAULT, "methodName %{public}s not registered!", type.c_str());
        return false;
    }
    for (auto& listener : jsCbMap_[type]) {
        bool isEquals = false;
        napi_strict_equals(env, jsListenerObject, listener->GetCallbackRef()->GetNapiValue(), &isEquals);
        if (isEquals) {
            TLOGE(WmsLogTag::DEFAULT, "Callback already registered!");
            return true;
        }
    }
    return false;
}

void JsFbController::ProcessStateChangeRegister(const sptr<JsFbWindowListener>& listener)
{
    if (fbController_ == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "controller is nullptr");
        return;
    }
    sptr<IFbLifeCycle> thisListener(listener);
    fbController_->RegisterFbLifecycle(thisListener);
}

void JsFbController::ProcessClickEventRegister(const sptr<JsFbWindowListener>& listener)
{
    if (fbController_ == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "controller is nullptr");
        return;
    }
    sptr<IFbClickObserver> thisListener(listener);
    fbController_->RegisterFbClickObserver(thisListener);
}

napi_value JsFbController::UnregisterCallback(napi_env env, napi_callback_info info)
{
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnUnregisterCallback(env, info) : nullptr;
}

napi_value JsFbController::OnUnregisterCallback(napi_env env, napi_callback_info info)
{
    size_t argc = 2;
    napi_value argv[2] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc == 0 || argc > 2) {
        TLOGE(WmsLogTag::DEFAULT, "JsFbController Params not match: %{public}zu", argc);
        return NapiThrowInvalidParam(env);
    }
    std::string cbType = "";
    if (!ConvertFromJsValue(env, argv[0], cbType)) {
        TLOGE(WmsLogTag::DEFAULT, "Failed to convert parameter to string");
        return NapiThrowInvalidParam(env);
    }
    if (argc == 1) {
        UnRegisterListenerWithType(env, cbType, nullptr);
        return NapiGetUndefined(env);
    }
    napi_value value = argv[1];
    if (value != nullptr && NapiIsCallable(env, value)) {
        UnRegisterListenerWithType(env, cbType, value);
    }
    return NapiGetUndefined(env);
}

WmErrorCode JsFbController::UnRegisterListenerWithType(napi_env env, const std::string& type, napi_value value)
{
    if (jsCbMap_.empty() || jsCbMap_.find(type) == jsCbMap_.end()) {
        TLOGI(WmsLogTag::DEFAULT, "methodName %{public}s not registered!", type.c_str());
        return WmErrorCode::WM_ERROR_INVALID_CALLING;
    }

    if (value == nullptr) {
        TLOGI(WmsLogTag::DEFAULT, "methodName %{public}s start unregister all callback!", type.c_str());
        for (auto& listener : jsCbMap_[type]) {
            WmErrorCode ret = UnRegisterListener(type, listener);
            if (ret != WmErrorCode::WM_OK) {
                TLOGE(WmsLogTag::DEFAULT, "Unregister type %{public}s failed, no value", type.c_str());
                return ret;
            }
        }
        jsCbMap_.erase(type);
    } else {
        TLOGI(WmsLogTag::DEFAULT, "methodName %{public}s start unregister one callback!", type.c_str());
        bool foundCallbackValue = false;
        for (auto& listener : jsCbMap_[type]) {
            bool isEquals = false;
            napi_strict_equals(env, value, listener->GetCallbackRef()->GetNapiValue(), &isEquals);
            if (!isEquals) {
                continue;
            }
            foundCallbackValue = true;
            WmErrorCode ret = UnRegisterListener(type, listener);
            if (ret != WmErrorCode::WM_OK) {
                TLOGE(WmsLogTag::DEFAULT, "Unregister type %{public}s failed", type.c_str());
                return ret;
            }
            jsCbMap_[type].erase(listener);
            break;
        }
        if (!foundCallbackValue) {
            TLOGW(WmsLogTag::DEFAULT, "Unregister type %{public}s failed because not found callback!", type.c_str());
            return WmErrorCode::WM_OK;
        }
        if (jsCbMap_[type].empty()) {
            jsCbMap_.erase(type);
        }
    }
    TLOGI(WmsLogTag::DEFAULT, "Unregister type %{public}s success!", type.c_str());
    return WmErrorCode::WM_OK;
}

WmErrorCode JsFbController::UnRegisterListener(const std::string& type,
    const sptr<JsFbWindowListener>& fbWindowListener)
{
    if (type == STATE_CHANGE_CB) {
        ProcessStateChangeUnRegister(fbWindowListener);
    }
    if (type == CLICK_EVENT) {
        ProcessClickEventUnRegister(fbWindowListener);
    }
    return WmErrorCode::WM_OK;
}

void JsFbController::ProcessStateChangeUnRegister(const sptr<JsFbWindowListener>& listener)
{
    if (fbController_ == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "controller is nullptr");
        return;
    }
    sptr<IFbLifeCycle> thisListener(listener);
    fbController_->UnRegisterFbLifecycle(thisListener);
}

void JsFbController::ProcessClickEventUnRegister(const sptr<JsFbWindowListener>& listener)
{
    if (fbController_ == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "controller is nullptr");
        return;
    }
    sptr<IFbClickObserver> thisListener(listener);
    fbController_->UnRegisterFbClickObserver(thisListener);
}

napi_value JsFbController::GetFloatingBallWindowInfo(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::DEFAULT, "GetFloatingBallWindowInfo start!");
    JsFbController* me = CheckParamsAndGetThis<JsFbController>(env, info);
    return (me != nullptr) ? me->OnGetFloatingBallWindowInfo(env, info) : nullptr;
}

napi_value CreateJsFbWindowInfoObject(napi_env env, uint32_t windowId)
{
    napi_value objValue = nullptr;
    napi_status status = napi_create_object(env, &objValue);
    if (status != napi_ok || objValue == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "failed to create js obj, error:%{public}d", status);
        return NapiGetUndefined(env);
    }
    TLOGI(WmsLogTag::DEFAULT, "CreateJsFbWindowInfo");
    std::unique_ptr<FbWindowInfo> fbWindowInfo = std::make_unique<FbWindowInfo>(windowId);
    napi_wrap(env, objValue, fbWindowInfo.release(), FbWindowInfo::Finalizer, nullptr, nullptr);
    return objValue;
}

napi_value JsFbController::OnGetFloatingBallWindowInfo(napi_env env, napi_callback_info info)
{
    TLOGD(WmsLogTag::DEFAULT, "NAPI OnGetFloatingBallWindowInfo");
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [this, env, task = napiAsyncTask,
        weak = wptr<FloatingBallController>(fbController_)]() {
        auto fbController = weak.promote();
        if (fbController == nullptr) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR),
                "JsFBController::OnGetFloatingBallWindowInfo failed."));
            return;
        }
        uint32_t windowId = 0;
        auto ret = fbController->GetFloatingBallWindowInfo(windowId);
        if (ret != WMError::WM_OK) {
            task->Reject(env, CreateJsError(env, static_cast<int32_t>(WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR),
                "JsFBController::OnGetFloatingBallWindowInfo failed."));
            return;
        }
        task->Resolve(env, CreateJsFbWindowInfoObject(env, windowId));
    };
    if (napi_status::napi_ok != napi_send_event(env, asyncTask, napi_eprio_immediate)) {
        napiAsyncTask->Reject(env, CreateJsError(env,
            static_cast<int32_t>(WMError::WM_ERROR_FB_INTERNAL_ERROR), "Send event failed"));
    }
    return result;
}

} // namespace Rosen
} // namespace OHOS
