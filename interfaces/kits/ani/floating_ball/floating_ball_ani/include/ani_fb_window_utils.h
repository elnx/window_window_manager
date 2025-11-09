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
// kits\ani\floating_ball\floating_ball_ani\include\ani_fb_window_utils.h

#ifndef ANI_FB_WINDOW_UTILS_H
#define ANI_FB_WINDOW_UTILS_H

#include "js_runtime_utils.h"
#include "window.h"
#include "ani.h"

namespace OHOS {
namespace Rosen {
    ani_ref AniGetUndefined(ani_env* env);
    ani_ref AniThrowError(ani_env* env, WMError errorCode, std::string msg = "");
    ani_status GetStdString(ani_env *env, ani_string ani_str, std::string &result);
    void* GetAbilityContext(ani_env *env, ani_object aniObj);
    int32_t GetContextPtr(ani_env* env, ani_object floatingBallConfigurations, void*& contextPtr);
    bool IsInstanceOf(ani_env* env, ani_object obj, const char* className);
    }
}
#endif //ANI_FB_WINDOW_UTILS_H