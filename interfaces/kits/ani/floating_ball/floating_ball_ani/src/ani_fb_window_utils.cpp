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

#include <string>

#include "ani.h"
#include "window.h"

#include "wm_common.h"
#include "window_manager_hilog.h"
#include "ani_fb_window_utils.h"

#define RETURN_IF_NULL(param, ...)                                          \
    do {                                                                    \
        if (!param) {                                                       \
            TLOGE(WmsLogTag::WMS_LAYOUT, "The %{public}s is null", #param); \
            return __VA_ARGS__;                                             \
        }                                                                   \
    } while (false)

namespace OHOS {
namespace Rosen {
constexpr const char* WM_ERROR_MSG_OK = "ok";
constexpr const char* WM_ERROR_MSG_DO_NOTHING = "do nothing";
constexpr const char* WM_ERROR_MSG_NO_MEM = "no mem";
constexpr const char* WM_ERROR_MSG_DESTROYED_OBJECT = "destroyed object";
constexpr const char* WM_ERROR_MSG_INVALID_PERMISSION = "invalid permission";
constexpr const char* WM_ERROR_MSG_NOT_SYSTEM_APP = "not system app";
constexpr const char* WM_ERROR_MSG_REPEAT_OPERATION = "repeat operation";
constexpr const char* WM_ERROR_MSG_INVALID_SESSION = "invalid session";
constexpr const char* WM_ERROR_MSG_INVALID_CALLING = "Unauthorized operation";
constexpr const char* WM_ERROR_MSG_DEVICE_NOT_SUPPORT = "device not support";
constexpr const char* WM_ERROR_MSG_NEED_REPORT_BASE = "need report base";
constexpr const char* WM_ERROR_MSG_NULLPTR = "nullptr";
constexpr const char* WM_ERROR_MSG_INVALID_TYPE = "invalid type";
constexpr const char* WM_ERROR_MSG_INVALID_PARAM = "invalid param";
constexpr const char* WM_ERROR_MSG_SAMGR = "samgr";
constexpr const char* WM_ERROR_MSG_IPC_FAILED = "ipc failed";
constexpr const char* WM_ERROR_MSG_NEED_REPORT_END = "need report end";
constexpr const char* WM_ERROR_MSG_START_ABILITY_FAILED = "start ability failed";
constexpr const char* WM_ERROR_MSG_TIMEOUT = "API call timed out";
constexpr const char* WM_ERROR_MSG_FB_PARAM_INVALID = "wrong parameters for operating floating ball";
constexpr const char* WM_ERROR_MSG_FB_CREATE_FAILED = "failed to create the floating ball window";
constexpr const char* WM_ERROR_MSG_FB_REPEAT_CONTROLLER = "failed to start multiple floating ball windows";
constexpr const char* WM_ERROR_MSG_FB_REPEAT_OPERATION = "repeated floating ball operation";
constexpr const char* WM_ERROR_MSG_FB_INTERNAL_ERROR = "floating ball internal error";
constexpr const char* WM_ERROR_MSG_FB_STATE_ABNORMALLY = "the floating ball window state is abnormal";
constexpr const char* WM_ERROR_MSG_FB_INVALID_STATE = "the floating ball state does not support this operation";
constexpr const char* WM_ERROR_MSG_FB_RESTORE_MAIN_WINDOW_FAILED = "failed to restore the main window";
constexpr const char* WM_ERROR_MSG_FB_UPDATE_TEMPLATE_TYPE_DENIED =
                                    "when updating the floating ball, the template type cannot be changed";
constexpr const char* WM_ERROR_MSG_FB_UPDATE_STATIC_TEMPLATE_DENIED =
                                    "updating static template-based floating ball is not supported";

static std::map<WMError, const char*> WM_ERROR_TO_ERROR_MSG_MAP {
    {WMError::WM_OK,                                      WM_ERROR_MSG_OK                                },
    {WMError::WM_DO_NOTHING,                              WM_ERROR_MSG_DO_NOTHING                        },
    {WMError::WM_ERROR_NO_MEM,                            WM_ERROR_MSG_NO_MEM                            },
    {WMError::WM_ERROR_DESTROYED_OBJECT,                  WM_ERROR_MSG_DESTROYED_OBJECT                  },
    {WMError::WM_ERROR_INVALID_PERMISSION,                WM_ERROR_MSG_INVALID_PERMISSION                },
    {WMError::WM_ERROR_NOT_SYSTEM_APP,                    WM_ERROR_MSG_NOT_SYSTEM_APP                    },
    {WMError::WM_ERROR_REPEAT_OPERATION,                  WM_ERROR_MSG_REPEAT_OPERATION                  },
    {WMError::WM_ERROR_INVALID_SESSION,                   WM_ERROR_MSG_INVALID_SESSION                   },
    {WMError::WM_ERROR_INVALID_CALLING,                   WM_ERROR_MSG_INVALID_CALLING                   },
    {WMError::WM_ERROR_DEVICE_NOT_SUPPORT,                WM_ERROR_MSG_DEVICE_NOT_SUPPORT                },
    {WMError::WM_ERROR_NEED_REPORT_BASE,                  WM_ERROR_MSG_NEED_REPORT_BASE                  },
    {WMError::WM_ERROR_NULLPTR,                           WM_ERROR_MSG_NULLPTR                           },
    {WMError::WM_ERROR_INVALID_TYPE,                      WM_ERROR_MSG_INVALID_TYPE                      },
    {WMError::WM_ERROR_INVALID_PARAM,                     WM_ERROR_MSG_INVALID_PARAM                     },
    {WMError::WM_ERROR_SAMGR,                             WM_ERROR_MSG_SAMGR                             },
    {WMError::WM_ERROR_IPC_FAILED,                        WM_ERROR_MSG_IPC_FAILED                        },
    {WMError::WM_ERROR_NEED_REPORT_END,                   WM_ERROR_MSG_NEED_REPORT_END                   },
    {WMError::WM_ERROR_START_ABILITY_FAILED,              WM_ERROR_MSG_START_ABILITY_FAILED              },
    {WMError::WM_ERROR_TIMEOUT,                           WM_ERROR_MSG_TIMEOUT                           },
    {WMError::WM_ERROR_FB_PARAM_INVALID,                  WM_ERROR_MSG_FB_PARAM_INVALID                  },
    {WMError::WM_ERROR_FB_CREATE_FAILED,                  WM_ERROR_MSG_FB_CREATE_FAILED                  },
    {WMError::WM_ERROR_FB_REPEAT_CONTROLLER,              WM_ERROR_MSG_FB_REPEAT_CONTROLLER              },
    {WMError::WM_ERROR_FB_REPEAT_OPERATION,               WM_ERROR_MSG_FB_REPEAT_OPERATION               },
    {WMError::WM_ERROR_FB_INTERNAL_ERROR,                 WM_ERROR_MSG_FB_INTERNAL_ERROR                 },
    {WMError::WM_ERROR_FB_STATE_ABNORMALLY,               WM_ERROR_MSG_FB_STATE_ABNORMALLY               },
    {WMError::WM_ERROR_FB_INVALID_STATE,                  WM_ERROR_MSG_FB_INVALID_STATE                  },
    {WMError::WM_ERROR_FB_RESTORE_MAIN_WINDOW_FAILED,     WM_ERROR_MSG_FB_RESTORE_MAIN_WINDOW_FAILED     },
    {WMError::WM_ERROR_FB_UPDATE_TEMPLATE_TYPE_DENIED,    WM_ERROR_MSG_FB_UPDATE_TEMPLATE_TYPE_DENIED    },
    {WMError::WM_ERROR_FB_UPDATE_STATIC_TEMPLATE_DENIED,  WM_ERROR_MSG_FB_UPDATE_STATIC_TEMPLATE_DENIED  },
};

constexpr const char* WM_ERROR_CODE_MSG_OK = "ok";
constexpr const char* WM_ERROR_CODE_MSG_NO_PERMISSION = "Permission verification failed. "
    "The application does not have the permission required to call the API.";
constexpr const char* WM_ERROR_CODE_MSG_NOT_SYSTEM_APP = "Permission verification failed. "
    "A non-system application calls a system API.";
constexpr const char* WM_ERROR_CODE_MSG_INVALID_PARAM = "Parameter error. Possible causes: "
    "1. Mandatory parameters are left unspecified; "
    "2. Incorrect parameter types; "
    "3. Parameter verification failed.";
constexpr const char* WM_ERROR_CODE_MSG_DEVICE_NOT_SUPPORT = "device not support";
constexpr const char* WM_ERROR_CODE_MSG_REPEAT_OPERATION = "Repeated operation.";
constexpr const char* WM_ERROR_CODE_MSG_INVALID_CALLING = "Unauthorized operation.";
constexpr const char* WM_ERROR_CODE_MSG_START_ABILITY_FAILED = "Failed to start the ability.";
constexpr const char* WM_ERROR_CODE_MSG_SYSTEM_ABNORMALLY = "the window manager service works abnormally";
constexpr const char* WM_ERROR_CODE_MSG_CONTEXT_ABNORMALLY = "this Window context is abnormal";
constexpr const char* WM_ERROR_CODE_MSG_ILLEGAL_PARAM = "Parameter validation error";
constexpr const char* WM_ERROR_CODE_MSG_TIMEOUT = "API call timed out";
constexpr const char* WM_ERROR_CODE_MSG_FB_PARAM_INVALID = "wrong parameters for operating floating ball";
constexpr const char* WM_ERROR_CODE_MSG_FB_CREATE_FAILED = "failed to create the floating ball window";
constexpr const char* WM_ERROR_CODE_MSG_FB_REPEAT_CONTROLLER = "failed to start multiple floating ball windows";
constexpr const char* WM_ERROR_CODE_MSG_FB_REPEAT_OPERATION = "repeated floating ball operation";
constexpr const char* WM_ERROR_CODE_MSG_FB_INTERNAL_ERROR = "floating ball internal error";
constexpr const char* WM_ERROR_CODE_MSG_FB_STATE_ABNORMALLY = "the floating ball window state is abnormal";
constexpr const char* WM_ERROR_CODE_MSG_FB_INVALID_STATE =
                                        "the floating ball state does not support this operation";
constexpr const char* WM_ERROR_CODE_MSG_FB_RESTORE_MAIN_WINDOW_FAILED =
                                        "failed to restore the main window";
constexpr const char* WM_ERROR_CODE_MSG_FB_UPDATE_TEMPLATE_TYPE_DENIED =
                                        "when updating the floating ball, the template type cannot be changed";
constexpr const char* WM_ERROR_CODE_MSG_FB_UPDATE_STATIC_TEMPLATE_DENIED =
                                        "updating static template-based floating ball is not supported";

static std::map<WmErrorCode, const char*> WM_ERROR_CODE_TO_ERROR_MSG_MAP {
    {WmErrorCode::WM_OK,                                      WM_ERROR_CODE_MSG_OK                                },
    {WmErrorCode::WM_ERROR_NO_PERMISSION,                     WM_ERROR_CODE_MSG_NO_PERMISSION                     },
    {WmErrorCode::WM_ERROR_NOT_SYSTEM_APP,                    WM_ERROR_CODE_MSG_NOT_SYSTEM_APP                    },
    {WmErrorCode::WM_ERROR_INVALID_PARAM,                     WM_ERROR_CODE_MSG_INVALID_PARAM                     },
    {WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT,                WM_ERROR_CODE_MSG_DEVICE_NOT_SUPPORT                },
    {WmErrorCode::WM_ERROR_REPEAT_OPERATION,                  WM_ERROR_CODE_MSG_REPEAT_OPERATION                  },
    {WmErrorCode::WM_ERROR_INVALID_CALLING,                   WM_ERROR_CODE_MSG_INVALID_CALLING                   },
    {WmErrorCode::WM_ERROR_START_ABILITY_FAILED,              WM_ERROR_CODE_MSG_START_ABILITY_FAILED              },
    {WmErrorCode::WM_ERROR_SYSTEM_ABNORMALLY,                 WM_ERROR_CODE_MSG_SYSTEM_ABNORMALLY                 },
    {WmErrorCode::WM_ERROR_CONTEXT_ABNORMALLY,                WM_ERROR_CODE_MSG_CONTEXT_ABNORMALLY                },
    {WmErrorCode::WM_ERROR_ILLEGAL_PARAM,                     WM_ERROR_CODE_MSG_ILLEGAL_PARAM                     },
    {WmErrorCode::WM_ERROR_TIMEOUT,                           WM_ERROR_CODE_MSG_TIMEOUT                           },
    {WmErrorCode::WM_ERROR_FB_PARAM_INVALID,                  WM_ERROR_CODE_MSG_FB_PARAM_INVALID                  },
    {WmErrorCode::WM_ERROR_FB_CREATE_FAILED,                  WM_ERROR_CODE_MSG_FB_CREATE_FAILED                  },
    {WmErrorCode::WM_ERROR_FB_REPEAT_CONTROLLER,              WM_ERROR_CODE_MSG_FB_REPEAT_CONTROLLER              },
    {WmErrorCode::WM_ERROR_FB_REPEAT_OPERATION,               WM_ERROR_CODE_MSG_FB_REPEAT_OPERATION               },
    {WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR,                 WM_ERROR_CODE_MSG_FB_INTERNAL_ERROR                 },
    {WmErrorCode::WM_ERROR_FB_STATE_ABNORMALLY,               WM_ERROR_CODE_MSG_FB_STATE_ABNORMALLY               },
    {WmErrorCode::WM_ERROR_FB_INVALID_STATE,                  WM_ERROR_CODE_MSG_FB_INVALID_STATE                  },
    {WmErrorCode::WM_ERROR_FB_RESTORE_MAIN_WINDOW_FAILED,     WM_ERROR_CODE_MSG_FB_RESTORE_MAIN_WINDOW_FAILED     },
    {WmErrorCode::WM_ERROR_FB_UPDATE_TEMPLATE_TYPE_DENIED,    WM_ERROR_CODE_MSG_FB_UPDATE_TEMPLATE_TYPE_DENIED    },
    {WmErrorCode::WM_ERROR_FB_UPDATE_STATIC_TEMPLATE_DENIED,  WM_ERROR_CODE_MSG_FB_UPDATE_STATIC_TEMPLATE_DENIED  },
};

ani_ref AniGetUndefined(ani_env* env)
{
    ani_ref res;
    env->GetUndefined(&res);
    return res;
}

ani_status CreateBusinessError(ani_env* env, int32_t error, std::string message, ani_object* err)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]in");
    ani_class aniClass;
    ani_status status = env->FindClass("@ohos.base.BusinessError", &aniClass);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]class not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_method aniCtor;
    status = env->Class_FindMethod(aniClass, "<ctor>", "C{std.core.String}C{escompat.ErrorOptions}:", &aniCtor);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]ctor not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_string aniMsg;
    GetAniString(env, message, &aniMsg);
    status = env->Object_New(aniClass, aniCtor, err, aniMsg, CreateAniUndefined(env));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]fail to new err, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    status = env->Object_SetFieldByName_Int(*err, "code_", static_cast<ani_int>(error));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]fail to set code, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    return ANI_OK;
}

ani_status GetAniString(ani_env* env, const std::string& str, ani_string* result)
{
    return env->String_NewUTF8(str.c_str(), static_cast<ani_size>(str.size()), result);
}

std::string GetErrorMsg(WMError error)
{
    auto it = WM_ERROR_TO_ERROR_MSG_MAP.find(error);
    if (it == WM_ERROR_TO_ERROR_MSG_MAP.end()) {
        TLOGW(WmsLogTag::DEFAULT, "[ANI]Undefined error code : %{public}d", static_cast<int32_t>(error));
        return "";
    }
    return it->second;
}

std::string GetErrorMsg(WmErrorCode error)
{
    auto it = WM_ERROR_CODE_TO_ERROR_MSG_MAP.find(error);
    if (it == WM_ERROR_CODE_TO_ERROR_MSG_MAP.end()) {
        TLOGW(WmsLogTag::DEFAULT, "[ANI]Undefined error code : %{public}d", static_cast<int32_t>(error));
        return "";
    }
    return it->second;
}

ani_status ThrowBusinessError(ani_env* env, WmErrorCode error, std::string message)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]ThrowBusinessError start");
    ani_object aniError;
    CreateBusinessError(env, static_cast<int32_t>(error), message == "" ? GetErrorMsg(error) : message, &aniError);
    ani_status status = env->ThrowError(static_cast<ani_error>(aniError));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]fail to throw err, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    return ANI_OK;
}

ani_status ThrowBusinessError(ani_env* env, WMError error, std::string message)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]ThrowBusinessError start");
    ani_object aniError;
    CreateBusinessError(env, static_cast<int32_t>(error), message == "" ? GetErrorMsg(error) : message, &aniError);
    ani_status status = env->ThrowError(static_cast<ani_error>(aniError));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]fail to throw err, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    return ANI_OK;
}

ani_object CreateAniUndefined(ani_env* env)
{
    ani_ref aniRef;
    env->GetUndefined(&aniRef);
    return static_cast<ani_object>(aniRef);
}

ani_object AniThrowError(ani_env* env, WMError errorCode, std::string msg)
{
    ThrowBusinessError(env, errorCode, msg);
    return CreateAniUndefined(env);
}

ani_object AniThrowError(ani_env* env, WmErrorCode errorCode, std::string msg)
{
    TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]AniThrowError msg: %{public}s", msg.c_str());
    ThrowBusinessError(env, errorCode, msg);
    return CreateAniUndefined(env);
}

ani_status GetStdString(ani_env *env, ani_string ani_str, std::string &result)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    ani_size strSize;
    ani_status ret = env->String_GetUTF8Size(ani_str, &strSize);
    if (ret != ANI_OK) {
        return ret;
    }
    std::vector<char> buffer(strSize + 1);
    char* utf8Buffer = buffer.data();
    ani_size bytes_written = 0;
    ret = env->String_GetUTF8(ani_str, utf8Buffer, strSize + 1, &bytes_written);
    if (ret != ANI_OK) {
        return ret;
    }
    utf8Buffer[bytes_written] = '\0';
    result = std::string(utf8Buffer);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return ret;
}

void* GetAbilityContext(ani_env *env, ani_object aniObj)
{
    ani_long nativeContextLong;
    ani_class cls = nullptr;
    ani_field contextField = nullptr;
    ani_status status = ANI_ERROR;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    if ((status = env->FindClass("application.UIAbilityContext.UIAbilityContext", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI]find class fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Class_FindField(cls, "nativeContext", &contextField)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI]find field fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Object_GetField_Long(aniObj, contextField, &nativeContextLong)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI]get field fail, status : %{public}d", status);
        return nullptr;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return (void*)nativeContextLong;
}

int32_t GetContextPtr(ani_env* env, ani_object floatingBallConfigurations, void*& contextPtr)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    ani_ref ContextPtrValue;
    env->Object_GetPropertyByName_Ref(floatingBallConfigurations, "context", &ContextPtrValue);
    ani_boolean isContextUndefined = false;
    env->Reference_IsUndefined(ContextPtrValue, &isContextUndefined);
    if (!isContextUndefined) {
        ani_object anicontextPtr = reinterpret_cast<ani_object>(ContextPtrValue);
        contextPtr = GetAbilityContext(env, anicontextPtr);
        auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(contextPtr);
        if (context == nullptr) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]context is nullptr");
            return -1;
        }
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return 0;
}

bool IsInstanceOf(ani_env* env, ani_object obj, const char* className)
{
    RETURN_IF_NULL(env, false);
    RETURN_IF_NULL(obj, false);
    RETURN_IF_NULL(className, false);

    ani_class cls;
    ani_status ret = env->FindClass(className, &cls);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,
              "[ANI]Failed to find class %{public}s, ret: %{public}d",
              className, static_cast<int32_t>(ret));
        return false;
    }

    ani_boolean isInstance = ANI_FALSE;
    ret = env->Object_InstanceOf(obj, cls, &isInstance);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,
              "[ANI]Failed to check instance of %{public}s, ret: %{public}d",
              className, static_cast<int32_t>(ret));
        return false;
    }
    return static_cast<bool>(isInstance);
}

ani_status CallAniFunctionVoid(ani_env *env, const char* ns, const char* fn, const char* signature, ...)
{
    if (env) {TLOGI(WmsLogTag::DEFAULT, "[ANI]env is not null");}
    ani_status ret = ANI_OK;
    ani_namespace aniNamespace{};
    if ((ret = env->FindNamespace(ns, &aniNamespace)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]canot find ns %{public}d", ret);
        return ret;
    }
    ani_function func{};
    if ((ret = env->Namespace_FindFunction(aniNamespace, fn, signature, &func)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]canot find callback %{public}d", ret);
        return ret;
    }
    va_list args;
    va_start(args, signature);
    ret = env->Function_Call_Void_V(func, args);
    va_end(args);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]canot run callback %{public}d", ret);
        return ret;
    }
    return ret;
}
} // Rosen
} // OHOS