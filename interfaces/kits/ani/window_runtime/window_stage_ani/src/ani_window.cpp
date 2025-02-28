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


#include "ani.h"
#include "window_scene.h"
#include "window_manager_hilog.h"

#include "ani_window.h"
#include "ani_common_utils.h"

using OHOS::Rosen::WindowScene;

namespace OHOS {
namespace Rosen {

namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "AniWindow"};
/* used for free, ani has no destructor right now, only free when aniObj freed */
static std::map<ani_object, AniWindow*> localObjs;
} // namespace

AniWindow::AniWindow(const sptr<Window>& window)
    : windowToken_(window), registerManager_(std::make_unique<AniWindowRegisterManager>())
{
}

AniWindow* AniWindow::GetWindowObjectFromEnv(ani_env* env, ani_class cls, ani_object obj)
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
    return reinterpret_cast<AniWindow*>(nativeObj);
}

void DropWindowObjectByAni(ani_object aniObj) {
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj != localObjs.end()) {
        delete obj->second;
    }
    localObjs.erase(obj);
}

AniWindow* GetWindowObjectFromAni(void* aniObj) {
    auto obj = localObjs.find(reinterpret_cast<ani_object>(aniObj));
    if (obj == localObjs.end()) {
        return nullptr;
    }
    return obj->second;
}

ani_object CreateAniWindowObject(ani_env* env, sptr<Window>& window)
__attribute__((no_sanitize("cfi")))
{
    if (env == nullptr) {
        WLOGFE("[ANI] null env");
        return nullptr;
    }
    WLOGFD("[ANI] create window obj");

    ani_status ret;
    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/WindowInternal;", &cls)) != ANI_OK) {
        WLOGFE("[ANI] null env %{public}u", ret);
        return nullptr;
    }
    std::array methods = {
        ani_native_function {"getWindowAvoidArea", "L@ohos/window/window/AvoidAreaType;:L@ohos/window/window/AvoidArea", reinterpret_cast<void *>(AniWindow::GetWindowAvoidArea)},
        ani_native_function {"setWindowColorSpace", "L@ohos/window/window/ColorSpace;:V", reinterpret_cast<void *>(AniWindow::SetWindowColorSpace)},
        ani_native_function {"on", "Lstd/core/String;L@ohos/window/Callback:V", reinterpret_cast<void *>(AniWindow::RegisterWindowCallback)},
        ani_native_function {"off", "Lstd/core/String;L@ohos/window/Callback:V", reinterpret_cast<void *>(AniWindow::UnregisterWindowCallback)},
    };
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        WLOGFE("[ANI] bind fail %{public}u", ret);
        return nullptr;
    }
    std::unique_ptr<AniWindow> aniWindow = std::make_unique<AniWindow>(window);
    WLOGFI("[ANI] native obj %{public}p", aniWindow.get());

    ani_method initFunc = nullptr;
    if ((ret = env->Class_GetMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK) {
        WLOGFE("[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        WLOGFE("[ANI] obj new fail %{public}u", ret);
        return nullptr;
    }
    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_GetMethod(cls, "setNativeObj", "J:V", &setObjFunc)) != ANI_OK) {
        WLOGFE("[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, setObjFunc, aniWindow.get());
    localObjs.insert(std::pair(obj, aniWindow.release()));
    return obj;
}

ani_object AniWindow::GetWindowAvoidArea(ani_env* env, ani_class cls, ani_object obj, ani_int type)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow != nullptr ? aniWindow->OnGetWindowAvoidArea(env, type) : nullptr;
}

ani_object AniWindow::OnGetWindowAvoidArea(ani_env* env, ani_int type)
{
    auto window = GetWindow();
    if (window == nullptr) {
        return AniCommonUtils::AniThrowError(env, "window is nullptr");
    }
    AvoidArea avoidArea;
    window->GetAvoidAreaByType(static_cast<AvoidAreaType>(type), avoidArea);
    return AniCommonUtils::CreateAniAvoidArea(env, avoidArea, static_cast<AvoidAreaType>(type));
}

ani_object AniWindow::SetWindowColorSpace(ani_env* env, ani_class cls, ani_object obj, ani_int colorSpace)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow != nullptr ? aniWindow->OnSetWindowColorSpace(env, colorSpace) : nullptr;
}

ani_object AniWindow::OnSetWindowColorSpace(ani_env* env, ani_int colorSpace)
{
    auto window = GetWindow();
    if (window == nullptr) {
        return AniCommonUtils::AniThrowError(env, "window is nullptr");
    }
    window->SetColorSpace(static_cast<ColorSpace>(colorSpace));
    return AniCommonUtils::CreateAniUndefined(env);
}

ani_object AniWindow::RegisterWindowCallback(ani_env* env, ani_class cls, ani_object obj, ani_string type, ani_ref callback)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow != nullptr ? aniWindow->OnRegisterWindowCallback(env, type, callback) : nullptr;
}

ani_object AniWindow::OnRegisterWindowCallback(ani_env* env, ani_string type, ani_ref callback)
{
    auto window = GetWindow();
    if (window == nullptr) {
        return AniCommonUtils::AniThrowError(env, "window is nullptr");
    }
    std::string typeString;
    AniCommonUtils::GetStdString(env, type, typeString);
    registerManager_->RegisterListener(window, typeString, CaseType::CASE_WINDOW, env, callback);
    return AniCommonUtils::CreateAniUndefined(env);
}

ani_object AniWindow::UnregisterWindowCallback(ani_env* env, ani_class cls, ani_object obj, ani_string type, ani_ref callback)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow != nullptr ? aniWindow->OnUnregisterWindowCallback(env, type, callback) : nullptr;
}

ani_object AniWindow::OnUnregisterWindowCallback(ani_env* env, ani_string type, ani_ref callback)
{
    auto window = GetWindow();
    if (window == nullptr) {
        return AniCommonUtils::AniThrowError(env, "window is nullptr");
    }
    std::string typeString;
    AniCommonUtils::GetStdString(env, type, typeString);
    registerManager_->UnregisterListener(window, typeString, CaseType::CASE_WINDOW, env, callback);
    return AniCommonUtils::CreateAniUndefined(env);
}
}  // namespace Rosen
}  // namespace OHOS
