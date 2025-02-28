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

#include "ani_window_manager.h"

#include "ani.h"
#include "window_scene.h"
#include "window_manager_hilog.h"
#include "ani_common_utils.h"

namespace OHOS {
namespace Rosen {
namespace {
    constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "AniWindowManager"};
}

AniWindowManager* AniWindowManager::GetWindowManagerFromEnv(ani_env* env, ani_class cls, ani_object obj)
{
    ani_field nativeObjName {};
    ani_status ret;
    if ((ret = env->Class_GetField(cls, "nativeObj", &nativeObjName)) != ANI_OK) {
        WLOGFE("[ANI] obj fetch field %{public}u", ret);
        return nullptr;
    }
    ani_long nativeObj {};
    if ((ret = env->Object_GetField_Long(obj, nativeObjName, &nativeObj)) != ANI_OK) {
        WLOGFE("[ANI] obj fetch long %{public}u", ret);
        return nullptr;
    }
    return reinterpret_cast<AniWindowManager*>(nativeObj);
}

ani_object AniWindowManager::GetLastWindow(ani_env* env, ani_class cls, ani_object obj, ani_object context)
{
    auto aniWindowManager = GetWindowManagerFromEnv(env, cls, obj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetLastWindow(env, context) : nullptr;
}

ani_object AniWindowManager::OnGetLastWindow(ani_env* env, ani_object context)
{
    void* contextPtr = nullptr;
    WMError errCode = WMError::WM_OK;
    AniCommonUtils::GetNativeContext(env, context, contextPtr, errCode);
    if (errCode != WMError::WM_OK) {
        return AniCommonUtils::AniThrowError(env, ""); // TODO
    }
    return nullptr;
}
}  // namespace Rosen
}  // namespace OHOS
