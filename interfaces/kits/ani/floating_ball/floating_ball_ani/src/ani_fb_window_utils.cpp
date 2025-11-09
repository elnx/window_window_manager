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
// kits\ani\floating_ball\floating_ball_ani\src\ani_fb_window_utils.cpp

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
ani_ref AniGetUndefined(ani_env* env)
{
    ani_ref res;
    env -> GetUndefined(&res);
    return res;
}

ani_status CreateBusinessError(ani_env* env, int32_t error, std::string message, ani_object* err)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    ani_class aniClass;
    ani_status status = env->FindClass("@ohos.base.BusinessError", &aniClass);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] class not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_method aniCtor;
    status = env->Class_FindMethod(aniClass, "<ctor>", "C{std.core.String}C{escompat.ErrorOptions}:", &aniCtor);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] ctor not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_string aniMsg;
    env->String_NewUTF8(message.c_str(), static_cast<ani_size>(message.size()), &aniMsg);
    status = env->Object_New(aniClass, aniCtor, err, aniMsg, AniGetUndefined(env));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] fail to new err, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    status = env->Object_SetFieldByName_Int(*err, "code", static_cast<ani_int>(error));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] fail to set code, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return ANI_OK;
}

ani_ref AniThrowError(ani_env* env, WMError errorCode, std::string msg)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    ani_object aniError;
    CreateBusinessError(env, static_cast<int32_t>(errorCode), msg, &aniError);
    env->ThrowError(static_cast<ani_error>(aniError));
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return AniGetUndefined(env);
}

ani_status GetStdString(ani_env *env, ani_string ani_str, std::string &result)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    ani_size strSize;
    ani_status ret = env->String_GetUTF8Size(ani_str, &strSize);
    if (ret != ANI_OK) {
        return ret;
    }
    std::vector<char> buffer(strSize + 1);
    char* utf8_buffer = buffer.data();
    ani_size bytes_written = 0;
    ret = env->String_GetUTF8(ani_str, utf8_buffer, strSize + 1, &bytes_written);
    if (ret != ANI_OK) {
        return ret;
    }
    utf8_buffer[bytes_written] = '\0';
    result = std::string(utf8_buffer);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return ret;
}

void* GetAbilityContext(ani_env *env, ani_object aniObj)
{
    ani_long nativeContextLong;
    ani_class cls = nullptr;
    ani_field contextField = nullptr;
    ani_status status = ANI_ERROR;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    if ((status = env->FindClass("application.UIAbilityContext.UIAbilityContext", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI] find class fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Class_FindField(cls, "nativeContext", &contextField)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI] find field fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Object_GetField_Long(aniObj, contextField, &nativeContextLong)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM,  "[ANI] get field fail, status : %{public}d", status);
        return nullptr;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
    return (void*)nativeContextLong;
}

int32_t GetContextPtr(ani_env* env, ani_object floatingBallConfigurations, void*& contextPtr)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] start");
    ani_ref ContextPtrValue;
    env->Object_GetPropertyByName_Ref(floatingBallConfigurations, "context", &ContextPtrValue);
    ani_boolean isContextUndefined = false;
    env->Reference_IsUndefined(ContextPtrValue, &isContextUndefined);
    if (!isContextUndefined) {
        ani_object anicontextPtr = reinterpret_cast<ani_object>(ContextPtrValue);
        contextPtr = GetAbilityContext(env, anicontextPtr);
        auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(contextPtr);
        if (context == nullptr) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI] context is nullptr");
            return -1;
        }
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI] finish");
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
              "[ANI] Failed to find class %{public}s, ret: %{public}d",
              className, static_cast<int32_t>(ret));
        return false;
    }

    ani_boolean isInstance = ANI_FALSE;
    ret = env->Object_InstanceOf(obj, cls, &isInstance);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,
              "[ANI] Failed to check instance of %{public}s, ret: %{public}d",
              className, static_cast<int32_t>(ret));
        return false;
    }
    return static_cast<bool>(isInstance);
}

} // Rosen
} // OHOS