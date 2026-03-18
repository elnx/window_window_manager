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
#include "js_float_view_manager.h"

#include "js_float_view_controller.h"
#include "js_float_view_utils.h"
#include "float_view_controller.h"
#include "float_view_manager.h"

#include "window_manager_hilog.h"
#include "window_manager.h"
#include "js_err_utils.h"
#include "singleton_container.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;
JsFloatViewManager::JsFloatViewManager()
{
}

JsFloatViewManager::~JsFloatViewManager()
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewManager release");
}

void JsFloatViewManager::Finalizer(napi_env env, void* data, void* hint)
{
    std::unique_ptr<JsFloatViewManager>(static_cast<JsFloatViewManager*>(data));
}

napi_value JsFloatViewManager::CreateFloatViewController(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewManager create controller");
    JsFloatViewManager* me = CheckParamsAndGetThis<JsFloatViewManager>(env, info);
    return (me != nullptr) ? me->OnCreateFloatViewController(env, info) : nullptr;
}

napi_value JsFloatViewManager::OnCreateFloatViewController(napi_env env, napi_callback_info info)
{
    FwOption option;
    auto errMsg = CheckAndGetParam(env, info, option);
    if (!errMsg.empty()) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM, errMsg);
    }
    return CreateFloatViewControllerTask(env, option);
}

napi_value JsFloatViewManager::CreateFloatViewControllerTask(napi_env env, const FwOption &option)
{
    std::shared_ptr<WmErrorCode> errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    sptr<FloatViewController> floatViewController = sptr<FloatViewController>::MakeSptr(option, env);
    NapiAsyncTask::ExecuteCallback execute = [errCodePtr, floatViewController, option] {
        if (errCodePtr == nullptr) {
            return;
        }
        if (!FloatViewManager::IsSupportFloatView()) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "Device do not support float view");
            *errCodePtr = WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT;
            return;
        }

        if (option.GetTemplate() >= static_cast<uint32_t>(FloatViewTemplate::END)) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "template type is invalid");
            *errCodePtr = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
            return;
        }

        auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(option.GetContext());
        if (context == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        sptr<Window> mainWindow = Window::GetMainWindowWithContext(context->lock());
        if (mainWindow == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        if (floatViewController == nullptr) {
            *errCodePtr = WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
            return;
        }
        floatViewController->UpdateMainWindow(mainWindow);
    };
    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr, floatViewController](napi_env env, NapiAsyncTask& task, int32_t status) {
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, CreateJsFloatViewControllerObject(env, floatViewController));
            } else {
                task.Reject(env, JsErrUtils::CreateJsError(env, *errCodePtr,
                    "JsFloatViewManager::OnCreateFloatViewController failed."));
            }
        };
    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsFloatViewManager::OnCreateFloatViewController",
        env, CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}

std::string JsFloatViewManager::CheckAndGetParam(napi_env env, napi_callback_info info, FwOption& option)
{
    size_t argc = 1;
    napi_value argv[1] = {nullptr};
    // 解析应用传参FloatViewConfiguration对象
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 1) {
        return "Missing args when creating fwController";
    }

    napi_value config = argv[0];
    if (config == nullptr) {
        return "Failed to convert object to fwConfiguration or fwConfiguration is null";
    }
    bool hasContext = false;
    bool hasTemplate = false;
    napi_has_named_property(env, config, "context", &hasContext);
    napi_has_named_property(env, config, "templateType", &hasTemplate);
    if (!hasContext || !hasTemplate) {
        return "Missing context or templateType in configuration.";
    }
    napi_value contextPtrValue = nullptr;
    napi_get_named_property(env, config, "context", &contextPtrValue);
    void* contextPtr = nullptr;
    napi_unwrap(env, contextPtrValue, &contextPtr);
    if (contextPtr == nullptr) {
        return "Context is null.";
    }
    option.SetContext(contextPtr);

    napi_value templateTypeValue = nullptr;
    napi_get_named_property(env, config, "templateType", &templateTypeValue);
    if (templateTypeValue == nullptr) {
        return "Failed to convert object to templateType or templateType is null";
    }
    uint32_t templateType = 0;
    ConvertFromJsValue(env, templateTypeValue, templateType);
    option.SetTemplate(templateType);
    return "";
}

napi_value JsFloatViewManager::IsFloatViewEnabled(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewManager check is enabled");
    JsFloatViewManager* me = CheckParamsAndGetThis<JsFloatViewManager>(env, info);
    return (me != nullptr) ? me->OnIsFloatViewEnabled(env, info) : nullptr;
}

napi_value JsFloatViewManager::OnIsFloatViewEnabled(napi_env env, napi_callback_info info)
{
    bool isSupportFloatView = FloatViewManager::IsSupportFloatView();
    return CreateJsValue(env, isSupportFloatView);
}

napi_value JsFloatViewManager::GetFloatViewLimits(napi_env env, napi_callback_info info)
{
    JsFloatViewManager* me = CheckParamsAndGetThis<JsFloatViewManager>(env, info);
    return (me != nullptr) ? me->OnGetFloatViewLimits(env, info) : nullptr;
}

napi_value JsFloatViewManager::OnGetFloatViewLimits(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "OnGetFloatViewLimits");
    FloatViewLimits limits;
    WMError errCode = SingletonContainer::Get<WindowManager>().GetFloatViewLimits(limits);
    if (errCode == WMError::WM_OK) {
       return NapiThrowError(env, WmErrorCode::WM_ERROR_SYSTEM_ABNORMALLY,
            "Failed to get global float view limits.");
    }
    auto jsObject = CreateJsFloatViewLimitsObject(env, limits);
    if (jsObject == nullptr) {
        return NapiThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
            "Failed to create js object.");
    }
    return jsObject;
}

napi_value JsFloatViewWMInit(napi_env env, napi_value exportObj)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewWMInit");
    if (env == nullptr || exportObj == nullptr) {
        TLOGI(WmsLogTag::WMS_SYSTEM, "JsFloatViewWMInit env or exportObj is nullptr");
        return nullptr;
    }
    std::unique_ptr<JsFloatViewManager> jsFvManager = std::make_unique<JsFloatViewManager>();
    napi_wrap(env, exportObj, jsFvManager.release(), JsFloatViewManager::Finalizer, nullptr, nullptr);
    
    const char* moduleName = "JsFloatViewManager";
    BindNativeFunction(env, exportObj, "create", moduleName, JsFloatViewManager::CreateFloatViewController);
    BindNativeFunction(env, exportObj, "isFloatViewEnabled", moduleName, JsFloatViewManager::IsFloatViewEnabled);
    BindNativeFunction(env, exportObj, "getFloatViewLimits", moduleName, JsFloatViewManager::GetFloatViewLimits);
    InitFwEnums(env, exportObj);
    return NapiGetUndefined(env);
}
} // namespace Rosen
} // namespace OHOS
