/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
#include "js_float_view_controller.h"

#include "js_float_view_utils.h"

#include "js_err_utils.h"
#include "window_manager_hilog.h"
#include "napi_common_want.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;

namespace {
const std::string FLOATING_BALL_PERMISSION = "ohos.permission.FLOAT_VIEW";
constexpr size_t ARG_COUNT_ZERO = 0;
constexpr size_t ARG_COUNT_ONE = 1;
constexpr size_t INDEX_ZERO = 0;
constexpr size_t ONE_PARAMS_SIZE = 1;
}

void BindFunctions(napi_env env, napi_value object, const char* moduleName)
{
    BindNativeFunction(env, object, "start", moduleName, JsFloatViewController::Start);
    BindNativeFunction(env, object, "stop", moduleName, JsFloatViewController::Stop);
    BindNativeFunction(env, object, "setUIContext", moduleName, JsFloatViewController::SetUIContext);
    BindNativeFunction(env, object, "setFloatViewVisibilityInApp", moduleName,
        JsFloatViewController::SetFloatViewVisibilityInApp);
    BindNativeFunction(env, object, "setWindowSize", moduleName, JsFloatViewController::SetWindowSize);
    BindNativeFunction(env, object, "getWindowProperties", moduleName, JsFloatViewController::GetWindowProperties);
    BindNativeFunction(env, object, "restoreMainWindow", moduleName, JsFloatViewController::RestoreMainWindow);
}

napi_value CreateJsFloatViewControllerObject(napi_env env, const sptr<FloatViewController>& floatViewController)
{
    napi_value objValue = nullptr;
    napi_status status = napi_create_object(env, &objValue);
    if (status != napi_ok || objValue == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "failed to create js obj, error:%{public}d", status);
        return NapiGetUndefined(env);
    }

    TLOGI(WmsLogTag::WMS_SYSTEM, "CreateJsFloatViewControllerObject");
    std::unique_ptr<JsFloatViewController> jsFloatViewController =
        std::make_unique<JsFloatViewController>(floatViewController);
    napi_wrap(env, objValue, jsFloatViewController.release(), JsFloatViewController::Finalizer, nullptr, nullptr);

    BindFunctions(env, objValue, "JsFloatViewController");
    return objValue;
}

JsFloatViewController::JsFloatViewController(const sptr<FloatViewController>& floatViewController)
    : fwController_(floatViewController)
{
}

JsFloatViewController::~JsFloatViewController()
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewController release");
}

void JsFloatViewController::Finalizer(napi_env env, void* data, void* hint)
{
    TLOGD(WmsLogTag::WMS_SYSTEM, "Finalizer is called");
    std::unique_ptr<JsFloatViewController>(static_cast<JsFloatViewController*>(data));
}

napi_value JsFloatViewController::Start(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnStartFloatView(env, info) : nullptr;
}

napi_value JsFloatViewController::OnStartFloatView(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnStartFloatView is called");
    wptr<FloatViewController> weakController(fwController_);
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [weakController, env, task = napiAsyncTask] {
        auto fbController = weakController.promote();
        if (fbController == nullptr) {
            TLOGNE(WmsLogTag::WMS_SYSTEM, "Controller is nullptr");
            task->Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
                "The controller is nullptr."));
            return;
        }
        auto errCode = ConvertErrorToCode(fbController->StartFloatView());
        if (errCode != WmErrorCode::WM_OK) {
            task->Reject(env, JsErrUtils::CreateJsError(env, errCode,
                "JsFloatViewController::StartFloatView failed."));
            return;
        }
        task->Resolve(env, NapiGetUndefined(env));
    };
    if (napi_send_event(env, asyncTask, napi_eprio_high, "StartFloatViewTask") != napi_status::napi_ok) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "napi send event failed, window state is abnormal");
    }
    return result;
}

napi_value JsFloatViewController::Stop(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnStopFloatView(env, info) : nullptr;
}

napi_value JsFloatViewController::OnStopFloatView(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnStopFloatView");
    wptr<FloatViewController> weakController(fwController_);
    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr] {
        if (errCodePtr == nullptr) {
            return;
        }
        auto fbController = weakController.promote();
        if (fbController == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        *errCodePtr = ConvertErrorToCode(fbController->StopFloatViewFromClient());
    };
    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr](napi_env env, NapiAsyncTask& task, int32_t status) {
            if (errCodePtr == nullptr) {
                task.Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY));
                return;
            }
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, NapiGetUndefined(env));
            } else {
                task.Reject(env, JsErrUtils::CreateJsError(env, *errCodePtr,
                    "JsFloatViewController::OnStopFloatView failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewController::OnStopFloatView",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}

napi_value JsFloatViewController::SetUIContext(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnSetUIContext(env, info) : nullptr;
}

napi_value JsFloatViewController::OnSetUIContext(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnSetUIContext");
    size_t argc = 2;
    napi_value argv[2] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Argc is invalid: %{public}zu", argc);
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "param num verification failed.");
    }
    std::string contextUrl;
    if (!ConvertFromJsValue(env, argv[0], contextUrl)) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Failed to convert parameter to context url");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "Failed to convert parameter to context url");
    }
    napi_value storage = nullptr;
    if (argc == 2) { // 2: num of params
        storage = argv[1];
    }
    std::shared_ptr<NativeReference> contentStorage = nullptr;
    if (storage != nullptr) {
        napi_ref result = nullptr;
        napi_create_reference(env, storage, 1, &result);
        contentStorage = std::shared_ptr<NativeReference>(reinterpret_cast<NativeReference*>(result));
    }
    return SetUIContextTask(env, contextUrl, contentStorage);
}

napi_value JsFloatViewController::SetUIContextTask(napi_env env, const std::string contextUrl,
    const std::shared_ptr<NativeReference>& contentStorage)
{
    wptr<FloatViewController> weakController(fwController_);
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, nullptr, &result);
    auto asyncTask = [weakController, contentStorage, contextUrl, env, task = napiAsyncTask] {
        if (contextUrl.empty()) {
            TLOGNE(WmsLogTag::WMS_SYSTEM, "The ui path is empty");
            task->Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_ILLEGAL_PARAM,
                "The ui path is empty."));
            return;
        }
        auto fbController = weakController.promote();
        if (fbController == nullptr) {
            TLOGNE(WmsLogTag::WMS_SYSTEM, "Controller is nullptr");
            task->Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
                "The controller is nullptr."));
            return;
        }
        auto errCode = ConvertErrorToCode(fbController->SetUIContext(contextUrl, contentStorage));
        if (errCode != WmErrorCode::WM_OK) {
            task->Reject(env, JsErrUtils::CreateJsError(env, errCode,
                "JsFloatViewController::SetUIContext failed."));
            return;
        }
        task->Resolve(env, NapiGetUndefined(env));
    };
    if (napi_send_event(env, asyncTask, napi_eprio_immediate, "SetUIContextTask") != napi_status::napi_ok) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "napi send event failed, window state is abnormal");
    }
    return result;
}

napi_value JsFloatViewController::SetFloatViewVisibilityInApp(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnSetFloatViewVisibilityInApp(env, info) : nullptr;
}

napi_value JsFloatViewController::OnSetFloatViewVisibilityInApp(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnSetFloatViewVisibilityInApp");
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Argc is invalid: %{public}zu", argc);
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "param num verification failed.");
    }
    bool visibleInApp = true;
    if (!ConvertFromJsValue(env, argv[0], visibleInApp)) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Failed to convert parameter to visibility");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "Failed to convert parameter to visibility");
    }
    wptr<FloatViewController> weakController(fwController_);
    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr, visibleInApp] {
        if (errCodePtr == nullptr) {
            return;
        }
        auto fbController = weakController.promote();
        if (fbController == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        *errCodePtr = ConvertErrorToCode(fbController->SetVisibilityInApp(visibleInApp));
    };
    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr](napi_env env, NapiAsyncTask& task, int32_t status) {
            if (errCodePtr == nullptr) {
                task.Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY));
                return;
            }
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, NapiGetUndefined(env));
            } else {
                task.Reject(env, JsErrUtils::CreateJsError(env, *errCodePtr,
                    "JsFloatViewController::OnSetFloatViewVisibilityInApp failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewController::OnSetFloatViewVisibilityInApp",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}

napi_value JsFloatViewController::SetWindowSize(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnSetWindowSize(env, info) : nullptr;
}

napi_value JsFloatViewController::OnSetWindowSize(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnSetWindowSize");
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Argc is invalid: %{public}zu", argc);
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "param num verification failed.");
    }
    napi_value jsSize = argv[0];
    if (jsSize == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "jsSize is null");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "Failed to convert object to Size or size is null");
    }
    napi_value jsWidth = nullptr;
    napi_value jsHeight = nullptr;

    uint32_t width = 0;
    uint32_t height = 0;
    bool hasProperty = false;
    napi_has_named_property(env, jsSize, "width", &hasProperty);
    if (hasProperty) {
        napi_get_named_property(env, jsSize, "width", &jsWidth);
        ConvertFromJsValue(env, jsWidth, width);
    }
    napi_has_named_property(env, jsSize, "height", &hasProperty);
    if (hasProperty) {
        napi_get_named_property(env, jsSize, "height", &jsHeight);
        ConvertFromJsValue(env, jsHeight, height);
    }
    Rect rect = {0, 0, width, height};
    return OnSetWindowSizeTask(env, rect);
}

napi_value JsFloatViewController::OnSetWindowSizeTask(napi_env env, const Rect &rect)
{
    wptr<FloatViewController> weakController(fwController_);
    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr, rect] {
        if (errCodePtr == nullptr) {
            return;
        }
        auto fwbController = weakController.promote();
        if (fwbController == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        *errCodePtr = ConvertErrorToCode(fwbController->SetWindowSize(rect));
    };
    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr](napi_env env, NapiAsyncTask& task, int32_t status) {
            if (errCodePtr == nullptr) {
                task.Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY));
                return;
            }
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, NapiGetUndefined(env));
            } else {
                task.Reject(env, JsErrUtils::CreateJsError(env, *errCodePtr,
                    "JsFloatViewController::OnSetWindowSizeTask failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewController::OnSetWindowSizeTask",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}

napi_value JsFloatViewController::GetWindowProperties(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnGetWindowProperties(env, info) : nullptr;
}

napi_value JsFloatViewController::OnGetWindowProperties(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnGetWindowProperties");
    wptr<FloatViewController> weakController(fwController_);
    auto fwbController = weakController.promote();
    if (fwbController == nullptr) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
            "controller is null.");
    }
    auto state = fwbController->GetCurState();
    if (!fwbController->IsStateWithWindow(state)) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_FW_INVALID_STATE,
            "current state do not support get window properties.");
    }
    auto fwWindow = fwbController->GetWindow();
    if (fwWindow == nullptr) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
            "window is null.");
    }
    auto windowInfo = fwbController->GetWindowInfo();
    auto jsObject = CreateJsFwWindowInfoObject(env, fwWindow, windowInfo, state);
    if (jsObject == nullptr) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
            "Failed to create js object.");
    }
    return jsObject;
}

napi_value JsFloatViewController::RestoreMainWindow(napi_env env, napi_callback_info info)
{
    JsFloatViewController* me = CheckParamsAndGetThis<JsFloatViewController>(env, info);
    return (me != nullptr) ? me->OnRestoreMainWindow(env, info) : nullptr;
}

napi_value JsFloatViewController::OnRestoreMainWindow(napi_env env, napi_callback_info info)
{
    size_t argc = ARG_COUNT_ONE;
    napi_value argv[ONE_PARAMS_SIZE] = { nullptr };
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);

    AAFwk::WantParams wantParams;
    if (argc > ARG_COUNT_ZERO) {
        napi_value wantValue = argv[INDEX_ZERO];
        if (wantValue != nullptr && !AppExecFwk::UnwrapWantParams(env, wantValue, wantParams)) {
            TLOGE(WmsLogTag::WMS_LIFE, "Failed to convert parameters to wantParameters");
            return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
                "Failed to convert parameters to wantParameters.");
        }
    }

    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    wptr<FloatViewController> weakController(fwController_);
    std::shared_ptr<AAFwk::WantParams> parameters = std::make_shared<AAFwk::WantParams>(wantParams);
    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr, parameters] {
        if (errCodePtr == nullptr || parameters == nullptr) {
            return;
        }
        auto controller = weakController.promote();
        if (controller == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        *errCodePtr = WM_JS_TO_ERROR_CODE_MAP.at(controller->RestoreMainWindow(parameters));
    };
    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr, parameters](napi_env env, NapiAsyncTask& task, int32_t status) {
            if (errCodePtr == nullptr || parameters == nullptr) {
                task.Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY));
                return;
            }
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, NapiGetUndefined(env));
            } else {
                task.Reject(env, JsErrUtils::CreateJsError(env, *errCodePtr, "restore main window failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewController::OnRestoreMainWindow",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}
sptr<FloatViewController> JsFloatViewController::GetController() const
{
    return fwController_;
}

} // namespace Rosen
} // namespace OHOS
