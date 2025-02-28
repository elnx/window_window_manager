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

#ifndef OHOS_ANI_WINDOW_H
#define OHOS_ANI_WINDOW_H

#include "ani.h"
#include "window.h"
#include "ani_window_register_manager.h"

namespace OHOS {
namespace Rosen {
#ifdef _WIN32
#define WINDOW_EXPORT __attribute__((dllexport))
#else
#define WINDOW_EXPORT __attribute__((visibility("default")))
#endif

class AniWindow {
public:
    explicit AniWindow(const sptr<Window>& window);
    sptr<Window> GetWindow() { return windowToken_; }

    /* window obj stored in ANI */
    static AniWindow* GetWindowObjectFromEnv(ani_env* env, ani_class cls, ani_object obj);

    static ani_object GetWindowAvoidArea(ani_env* env, ani_class cls, ani_object obj, ani_int type);
    static ani_object SetWindowColorSpace(ani_env* env, ani_class cls, ani_object obj, ani_int colorSpace);
    static ani_object RegisterWindowCallback(ani_env* env, ani_class cls, ani_object obj, ani_string type, ani_ref callback);
    static ani_object UnregisterWindowCallback(ani_env* env, ani_class cls, ani_object obj, ani_string type, ani_ref callback);

private:
    ani_object OnGetWindowAvoidArea(ani_env* env, ani_int type);
    ani_object OnSetWindowColorSpace(ani_env* env, ani_int colorSpace);
    ani_object OnRegisterWindowCallback(ani_env* env, ani_string type, ani_ref callback);
    ani_object OnUnregisterWindowCallback(ani_env* env, ani_string type, ani_ref callback);

    sptr<Window> windowToken_ = nullptr;
    std::unique_ptr<AniWindowRegisterManager> registerManager_ = nullptr;
};

ani_object CreateAniWindowObject(ani_env* env, sptr<Window>& window);
void DropWindowObjectByAni(ani_object obj);

}  // namespace Rosen
}  // namespace OHOS
#endif  // OHOS_ANI_WINDOW_H
