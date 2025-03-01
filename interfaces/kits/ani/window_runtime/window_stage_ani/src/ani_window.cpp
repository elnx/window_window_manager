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


#include "ani_window.h"

#include <cstdint>

#include "ani.h"
#include "ani_window.h"
#include "ani_common_utils.h"
#include "window_scene.h"
#include "window_manager.h"
#include "window_manager_hilog.h"

using OHOS::Rosen::WindowScene;

namespace OHOS {
namespace Rosen {
constexpr int32_t MIN_DECOR_HEIGHT = 37;
constexpr int32_t MAX_DECOR_HEIGHT = 112;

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
    if ((ret = env->Class_FindField(cls, "nativeObj", &nativeObjName)) != ANI_OK) {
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
    std::unique_ptr<AniWindow> aniWindow = std::make_unique<AniWindow>(window);
    WLOGFI("[ANI] native obj %{public}p", aniWindow.get());

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":V", &initFunc)) != ANI_OK) {
        WLOGFE("[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        WLOGFE("[ANI] obj new fail %{public}u", ret);
        return nullptr;
    }
    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "J:V", &setObjFunc)) != ANI_OK) {
        WLOGFE("[ANI] get ctor fail %{public}u", ret);
        return nullptr;
    }
    env->Object_CallMethod_Void(obj, setObjFunc, aniWindow.get());
    localObjs.insert(std::pair(obj, aniWindow.release()));
    return obj;
}

ani_object AniWindow::GetWindowAvoidArea(ani_env* env, ani_class cls, ani_object obj, ani_int type)
{
    auto aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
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

void AniWindow::SetPreferredOrientation(ani_env* env, ani_class cls, ani_object obj, ani_int orientation)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    if (aniWindow != nullptr) {
        aniWindow->OnSetPreferredOrientation(env, orientation);
    }
}

void AniWindow::OnSetPreferredOrientation(ani_env* env, ani_int orientation)
{
    auto window = GetWindow();
    if (window == nullptr) {
        AniCommonUtils::AniThrowError(env, "window is nullptr");
        return;
    }
    window->SetRequestedOrientation(static_cast<Orientation>(orientation));
}

void AniWindow::SetWindowPrivacyMode(ani_env* env, ani_class cls, ani_object obj, ani_boolean isPrivacyMode)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    if (aniWindow != nullptr) {
        aniWindow->OnSetWindowPrivacyMode(env, isPrivacyMode);
    }
}

void AniWindow::OnSetWindowPrivacyMode(ani_env* env, ani_boolean isPrivacyMode)
{
    auto window = GetWindow();
    if (window == nullptr) {
        AniCommonUtils::AniThrowError(env, "window is nullptr");
        return;
    }
    window->SetPrivacyMode(static_cast<bool>(isPrivacyMode));
}

void AniWindow::Recover(ani_env* env, ani_class cls, ani_object obj)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    if (aniWindow != nullptr) {
        aniWindow->OnRecover(env);
    }
}

void AniWindow::OnRecover(ani_env* env)
{
    auto window = GetWindow();
    if (window == nullptr) {
        AniCommonUtils::AniThrowError(env, "window is nullptr");
        return;
    }
    window->Recover(1);
}

void AniWindow::SetWindowKeepScreenOn(ani_env* env, ani_class cls, ani_object obj, ani_boolean isKeepScreenOn)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    if (aniWindow != nullptr) {
        aniWindow->OnSetWindowKeepScreenOn(env, isKeepScreenOn);
    }
}

void AniWindow::OnSetWindowKeepScreenOn(ani_env* env, ani_boolean isKeepScreenOn)
{
    auto window = GetWindow();
    if (window == nullptr) {
        AniCommonUtils::AniThrowError(env, "window is nullptr");
        return;
    }
    window->SetKeepScreenOn(static_cast<bool>(isKeepScreenOn));
}

void AniWindow::SetWaterMarkFlag(ani_env* env, ani_class cls, ani_object obj, ani_boolean enable)
{
    auto aniWindow = GetWindowObjectFromEnv(env, cls, obj);
    if (aniWindow != nullptr) {
        aniWindow->OnSetWaterMarkFlag(env, enable);
    }
}

void AniWindow::OnSetWaterMarkFlag(ani_env* env, ani_boolean enable)
{
    auto window = GetWindow();
    if (window == nullptr) {
        AniCommonUtils::AniThrowError(env, "window is nullptr");
        return;
    }
    if (enable) {
        window->AddWindowFlag(WindowFlag::WINDOW_FLAG_WATER_MARK);
    } else {
        window->RemoveWindowFlag(WindowFlag::WINDOW_FLAG_WATER_MARK);
    }
}

ani_object AniWindow::RegisterWindowCallback(ani_env* env, ani_class cls, ani_object obj, ani_string type, ani_ref callback)
{
    auto aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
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
    auto aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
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

ani_int AniWindow::GetWindowDecorHeight(ani_env* env)
{
    int32_t height {0};
    WMError ret = windowToken_->GetDecorHeight(height);
    if (ret != WMError::WM_OK) {
        if (ret == WMError::WM_ERROR_DEVICE_NOT_SUPPORT) {
            // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT);
            return 0;
        }
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
        return 0;
    }
    WLOGI("Window [%{public}u, %{public}s] OnGetDecorHeight end, height = %{public}d",
        windowToken_->GetWindowId(), windowToken_->GetWindowName().c_str(), height);
    return static_cast<ani_int>(height);
}

ani_object AniWindow::SetWindowBackgroundColorSync(ani_env* env, const std::string& color)
{
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(windowToken_->SetBackgroundColor(color));
    if (ret == WmErrorCode::WM_OK) {
        WLOGI("Window [%{public}u, %{public}s] set background color end",
            windowToken_->GetWindowId(), windowToken_->GetWindowName().c_str());
        return AniCommonUtils::CreateAniUndefined(env);
    } else {
        // return AniCommonUtils::AniThrowError(env, ret);
        return 0;
    }
}

ani_object AniWindow::SetImmersiveModeEnabledState(ani_env* env, bool enable)
{
    if (!WindowHelper::IsMainWindow(windowToken_->GetType()) &&
        !WindowHelper::IsSubWindow(windowToken_->GetType())) {
        TLOGE(WmsLogTag::WMS_IMMS, "[NAPI]OnSetImmersiveModeEnabledState is not allowed since invalid window type");
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_CALLING);
        return 0;
    }
    if (windowToken_->IsPcOrPadFreeMultiWindowMode()) {
        TLOGE(WmsLogTag::WMS_IMMS, "device not support");
        return AniCommonUtils::CreateAniUndefined(env);
    }

    TLOGI(WmsLogTag::WMS_IMMS, "[NAPI]OnSetImmersiveModeEnabledState to %{public}d", static_cast<int32_t>(enable));
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(windowToken_->SetImmersiveModeEnabledState(static_cast<bool>(enable)));
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::WMS_IMMS, "Window immersive mode set enabled failed, ret = %{public}d", ret);
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_SYSTEM_ABNORMALLY);
        return 0;
    }

    TLOGI(WmsLogTag::WMS_IMMS, "window [%{public}u, %{public}s] OnSetImmersiveModeEnabledState end",
        windowToken_->GetWindowId(), windowToken_->GetWindowName().c_str());
    return AniCommonUtils::CreateAniUndefined(env);
}

ani_object AniWindow::SetWindowDecorVisible(ani_env* env, bool isVisible)
{
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(windowToken_->SetDecorVisible(static_cast<bool>(isVisible)));
    if (ret != WmErrorCode::WM_OK) {
        WLOGFE("Window decor set visible failed");
        // return AniCommonUtils::AniThrowError(env, ret);
        return 0;
    }
    WLOGI("Window [%{public}u, %{public}s] OnSetWindowDecorVisible end",
        windowToken_->GetWindowId(), windowToken_->GetWindowName().c_str());
    return AniCommonUtils::CreateAniUndefined(env);
}

ani_object AniWindow::SetWindowDecorHeight(ani_env* env, ani_int height)
{
    WLOGI("[ANI]SetWindowDecorHeight");

    if (height < MIN_DECOR_HEIGHT || height > MAX_DECOR_HEIGHT) {
        WLOGFE("height should greater than 37 or smaller than 112");
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
        return 0;
    }

    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(windowToken_->SetDecorHeight(static_cast<int32_t>(height)));
    if (ret != WmErrorCode::WM_OK) {
        WLOGFE("Set window decor height failed");
        // return AniCommonUtils::AniThrowError(env, ret);
        return 0;
    }
    WLOGI("Window [%{public}u, %{public}s] OnSetDecorHeight end, height = %{public}d",
        windowToken_->GetWindowId(), windowToken_->GetWindowName().c_str(), height);
    return AniCommonUtils::CreateAniUndefined(env);
}

ani_object AniWindow::GetWindowPropertiesSync(ani_env* env)
{
    WLOGD("GetProperties");
    return AniCommonUtils::CreateWindowsProperties(env, windowToken_);
}

ani_boolean AniWindow::IsWindowSupportWideGamut(ani_env* env) {
    WLOGI("IsSupportWideGamut");
    return static_cast<ani_boolean>(windowToken_->IsSupportWideGamut());
}

ani_object AniWindow::SetWindowLayoutFullScreen(ani_env* env, ani_boolean isLayoutFullScreen) {
    TLOGD(WmsLogTag::WMS_IMMS, "SetWindowLayoutFullScreen");
    if (windowToken_ == nullptr) {
        TLOGE(WmsLogTag::WMS_IMMS, "windowToken_ is nullptr");
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
        return 0;
    }

    if (windowToken_->IsPcOrPadFreeMultiWindowMode()) {
        TLOGE(WmsLogTag::WMS_IMMS, "device not support");
        return AniCommonUtils::CreateAniUndefined(env);
    }

    WMError ret = windowToken_->SetLayoutFullScreen(static_cast<bool>(isLayoutFullScreen));
    if (ret != WMError::WM_OK) {
        // what need to print?
        // TLOGE(WmsLogTag::WMS_IMMS, "fullscreen set error");
        return AniCommonUtils::CreateAniUndefined(env);
    }
    return 0;
}

ani_object AniWindow::SetSystemBarProperties(ani_env* env, ani_object aniSystemBarProperties) {
    TLOGD(WmsLogTag::WMS_IMMS, "SetSystemBarProperties");
    if (windowToken_ == nullptr) {
        TLOGE(WmsLogTag::WMS_IMMS, "windowToken_ is nullptr");
        return AniCommonUtils::CreateAniUndefined(env);
    }
    std::map<WindowType, SystemBarProperty> properties;
    std::map<WindowType, SystemBarPropertyFlag> jsSystemBarPropertyFlags;

    if (!AniCommonUtils::SetSystemBarPropertiesFromAni(env, properties, jsSystemBarPropertyFlags,
        aniSystemBarProperties, windowToken_)) {
        TLOGE(WmsLogTag::WMS_IMMS, "Failed to convert parameter to systemBarProperties");
        // errCode = WMError::WM_ERROR_INVALID_PARAM;
    }
    // todo: callback
    return 0;
}

ani_object AniWindow::SetSpecificSystemBarEnabled(ani_env* env, ani_string name, ani_boolean enable,
    ani_boolean enableAnimation) {
    WLOGI("SetSystemBarEnable");
    std::map<WindowType, SystemBarProperty> systemBarProperties;
    if (!AniCommonUtils::SetSpecificSystemBarEnabled(env, systemBarProperties, name, enable, enableAnimation)) {
        // TLOGE(WmsLogTag::WMS_IMMS, "invalid param or argc:%{public}zu", argc);
        // return AniCommonUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
        return 0;
    }

    // todo: callback
    return 0;
}
}  // namespace Rosen
}  // namespace OHOS

static ani_int WindowGetWindowDecorHeight(ani_env* env, ani_class cls, ani_object obj)
{
    using namespace OHOS::Rosen;
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow->GetWindowDecorHeight(env);
}

static ani_status WindowSetWindowBackgroundColorSync(ani_env* env, ani_class cls, ani_object obj, ani_string* color)
{
    using namespace OHOS::Rosen;
    std::string colorStr;
    OHOS::Rosen::AniCommonUtils::GetStdString(env, *color, colorStr);
    WLOGFI("[ANI] SetWindowBackgroundColorSync %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetWindowBackgroundColorSync(env, colorStr);
    return ANI_OK;
}

static ani_status WindowSetImmersiveModeEnabledState(ani_env* env, ani_class cls, ani_object obj, ani_boolean enable)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetImmersiveModeEnabledState(env, static_cast<bool>(enable));
    return ANI_OK;
}

static ani_status WindowSetWindowDecorVisible(ani_env* env, ani_class cls, ani_object obj, ani_boolean isVisible)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetImmersiveModeEnabledState(env, static_cast<bool>(isVisible));
    return ANI_OK;
}

static ani_status WindowSetWindowDecorHeight(ani_env* env, ani_class cls, ani_object obj, ani_int height)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetWindowDecorHeight(env, height);
    return ANI_OK;
}

static ani_object WindowGetWindowProperties(ani_env* env, ani_class cls, ani_object obj)
{
    using namespace OHOS::Rosen;
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow->GetWindowPropertiesSync(env);
}

static ani_boolean WindowIsWindowSupportWideGamut(ani_env* env, ani_class cls, ani_object obj)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    return aniWindow->IsWindowSupportWideGamut(env);
}

static ani_status WindowSetWindowLayoutFullScreen(ani_env* env, ani_class cls, ani_object obj,
    ani_boolean isLayoutFullScreen)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetWindowLayoutFullScreen(env, isLayoutFullScreen);
    return ANI_OK;
}

static ani_status WindowSetSystemBarProperties(ani_env* env, ani_class cls, ani_object obj,
    ani_object aniSystemBarProperties)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetSystemBarProperties(env, aniSystemBarProperties);
    return ANI_OK;
}

static ani_status WindowSetSpecificSystemBarEnabled(ani_env* env, ani_class cls, ani_object obj,
    ani_string name, ani_boolean enable, ani_boolean enableAnimation)
{
    using namespace OHOS::Rosen;
    // WLOGFI("[ANI] loadcontent %{public}s", colorStr.c_str());
    AniWindow* aniWindow = OHOS::Rosen::AniWindow::GetWindowObjectFromEnv(env, cls, obj);
    aniWindow->SetSpecificSystemBarEnabled(env, name, enable, enableAnimation);
    return ANI_OK;
}

ani_status OHOS::Rosen::ANI_Window_Constructor(ani_vm *vm, uint32_t *result)
{
    using namespace OHOS::Rosen;
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, OHOS::Rosen::HILOG_DOMAIN_WINDOW, "JsWindowStage"};
    ani_status ret;
    ani_env *env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        WLOGFE("[ANI] null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/Window;", &cls)) != ANI_OK) {
        WLOGFE("[ANI] null env %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array methods = {
        ani_native_function {"getWindowDecorHeight", "V;:I", reinterpret_cast<void *>(WindowGetWindowDecorHeight)},
        ani_native_function {"setWindowBackgroundColorSync", "Lstd/core/String;:V", reinterpret_cast<void *>(WindowSetWindowBackgroundColorSync)},
        ani_native_function {"setImmersiveModeEnabledState", "Lstd/core/Boolean;:V", reinterpret_cast<void *>(WindowSetImmersiveModeEnabledState)},
        ani_native_function {"setWindowDecorVisible", "Lstd/core/Boolean;:V", reinterpret_cast<void *>(WindowSetWindowDecorVisible)},
        ani_native_function {"setWindowDecorHeight", "Lstd/core/Int;:V", reinterpret_cast<void *>(WindowSetWindowDecorHeight)},
        ani_native_function {"getWindowProperties", "V;:", reinterpret_cast<void *>(WindowGetWindowProperties)},
        ani_native_function {"isWindowSupportWideGamut", "Lstd/core/Int;:J", reinterpret_cast<void *>(WindowIsWindowSupportWideGamut)},
        ani_native_function {"setWindowLayoutFullScreen", "Lstd/core/Boolean;:J", reinterpret_cast<void *>(WindowSetWindowLayoutFullScreen)},
        ani_native_function {"setSystemBarProperties", "Lstd/core/Boolean;:J", reinterpret_cast<void *>(WindowSetSystemBarProperties)},
        ani_native_function {"setSpecificSystemBarEnabled", "Lstd/core/Boolean;:J", reinterpret_cast<void *>(WindowSetSpecificSystemBarEnabled)},
        ani_native_function {"getWindowAvoidArea", "L@ohos/window/window/AvoidAreaType;:L@ohos/window/window/AvoidArea", reinterpret_cast<void *>(AniWindow::GetWindowAvoidArea)},
        ani_native_function {"setWindowColorSpace", "L@ohos/window/window/ColorSpace;:V", reinterpret_cast<void *>(AniWindow::SetWindowColorSpace)},
        ani_native_function {"setPreferredOrientation", "L@ohos/window/window/Orientation;:V", reinterpret_cast<void *>(AniWindow::SetPreferredOrientation)},
        ani_native_function {"setWindowPrivacyMode", "Z:V", reinterpret_cast<void *>(AniWindow::SetWindowPrivacyMode)},
        ani_native_function {"recover", "V:V", reinterpret_cast<void *>(AniWindow::Recover)},
        ani_native_function {"setWindowKeepScreenOn", "Z:V", reinterpret_cast<void *>(AniWindow::SetWindowKeepScreenOn)},
        ani_native_function {"setWaterMarkFlag", "Z:V", reinterpret_cast<void *>(AniWindow::SetWaterMarkFlag)},
        ani_native_function {"on", "Lstd/core/String;L@ohos/window/Callback:V", reinterpret_cast<void *>(AniWindow::RegisterWindowCallback)},
        ani_native_function {"off", "Lstd/core/String;L@ohos/window/Callback:V", reinterpret_cast<void *>(AniWindow::UnregisterWindowCallback)},
    };
    if ((ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size())) != ANI_OK) {
        WLOGFE("[ANI] bind fail %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;

    // just for test
    // ani_namespace ns;
    // if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
    //     WLOGFE("[ANI] find ns %{public}u", ret);
    //     return ANI_NOT_FOUND;
    // }
    // std::array functions = {
    //     ani_native_function {"CreateWindowStage", "J:L@ohos/window/window/WindowStage;",
    //         reinterpret_cast<void *>(WindowStageCreate)},
    // };
    // if ((ret = env->Namespace_BindNativeFunctions(ns, functions.data(), functions.size())) != ANI_OK) {
    //     WLOGFE("[ANI] bind ns func %{public}u", ret);
    // }
    return ANI_OK;
}