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
#include "ani_pip_utils.h"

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
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]CreateBusinessError");
    ani_class aniClass;
    ani_status status = env->FindClass("@ohos.base.BusinessError", &aniClass);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]class not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_method aniCtor;
    status = env->Class_FindMethod(aniClass, "<ctor>", "C{std.core.String}C{escompat.ErrorOptions}:", &aniCtor);
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]ctor not found, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    ani_string aniMsg;
    env->String_NewUTF8(message.c_str(), static_cast<ani_size>(message.size()), &aniMsg);
    status = env->Object_New(aniClass, aniCtor, err, aniMsg, AniGetUndefined(env));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]fail to new err, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    status = env->Object_SetFieldByName_Int(*err, "code", static_cast<ani_int>(error));
    if (status != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI]fail to set code, status:%{public}d", static_cast<int32_t>(status));
        return status;
    }
    return ANI_OK;
}

ani_ref AniThrowError(ani_env* env, WMError errorCode, std::string msg)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]AniThrowError");
    ani_object aniError;
    CreateBusinessError(env, static_cast<int32_t>(errorCode), msg, &aniError);
    env->ThrowError(static_cast<ani_error>(aniError));
    return AniGetUndefined(env);
}

ani_status GetStdString(ani_env *env, ani_string ani_str, std::string &result)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI]GetStdString");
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
    return ret;
}

void* GetAbilityContext(ani_env *env, ani_object aniObj)
{
    ani_long nativeContextLong;
    ani_class cls = nullptr;
    ani_field contextField = nullptr;
    ani_status status = ANI_ERROR;
    if ((status = env->FindClass("application.UIAbilityContext.UIAbilityContext", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,  "[ANI]find class fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Class_FindField(cls, "nativeContext", &contextField)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,  "[ANI]find field fail, status : %{public}d", status);
        return nullptr;
    }
    if ((status = env->Object_GetField_Long(aniObj, contextField, &nativeContextLong)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT,  "[ANI]get field fail, status : %{public}d", status);
        return nullptr;
    }
    return (void*)nativeContextLong;
}
} // Rosen
} // OHOS