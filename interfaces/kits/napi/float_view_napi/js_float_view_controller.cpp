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

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;

namespace {
const std::string FLOATING_BALL_PERMISSION = "ohos.permission.FLOAT_VIEW";
}

void BindFunctions(napi_env env, napi_value object, const char* moduleName)
{
    BindNativeFunction(env, object, "start", moduleName, JsFloatViewController::Start);
    BindNativeFunction(env, object, "stop", moduleName, JsFloatViewController::Stop);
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
    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr] {
        if (errCodePtr == nullptr) {
            return;
        }
        // todo: permission
        // if (!Permission::CheckCallingPermission(FLOATING_BALL_PERMISSION)) {
        //     *errCodePtr = WmErrorCode::WM_ERROR_NO_PERMISSION;
        //     return;
        // }
        auto fwController = weakController.promote();
        if (fwController == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        *errCodePtr = ConvertErrorToCode(fwController->StartFloatView());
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
                    "JsFloatViewController::OnStartFloatView failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewController::OnStartFloatView",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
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

} // namespace Rosen
} // namespace OHOS
