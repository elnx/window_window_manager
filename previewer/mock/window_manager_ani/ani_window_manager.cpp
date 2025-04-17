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

#include <ability.h>

#include "ani.h"
#include "window_scene.h"
#include "window_manager_hilog.h"
#include "ani_window_utils.h"
#include "ani_window.h"

namespace OHOS {
namespace Rosen {
ani_status AniWindowManager::AniWindowManagerInit(ani_env* env, ani_namespace windowNameSpace)
{
    return ANI_OK;
}

ani_object AniWindowManager::GetLastWindow(ani_env* env, ani_object obj, ani_long nativeObj, ani_object context)
{
    return nullptr;
}

ani_object AniWindowManager::OnGetLastWindow(ani_env* env, ani_object aniContext)
{
    return nullptr;
}
}  // namespace Rosen
}  // namespace OHOS