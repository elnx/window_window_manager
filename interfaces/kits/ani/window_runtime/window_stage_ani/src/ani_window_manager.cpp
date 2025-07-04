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
#include <transaction/rs_interfaces.h>

#include "ani.h"
#include "ani_window.h"
#include "ani_window_stage.h"
#include "ani_window.h"
#include "ani_window_stage.h"
#include "ani_window_utils.h"
#include "singleton_container.h"
#include "image_ani_utils.h"
#include "permission.h"
#include "pixel_map.h"
#include "pixel_map_ani.h"
#include "window_manager.h"
#include "window_manager_hilog.h"
#include "window_scene.h"

namespace OHOS {
namespace Rosen {
using DisplayId = uint64_t;
namespace {
const std::string PIP_WINDOW = "pip_window";
constexpr int32_t INVALID_COORDINATE = -1;
}
AniWindowManager::AniWindowManager() : registerManager_(std::make_unique<AniWindowRegisterManager>())
{
}

ani_status AniWindowManager::AniWindowManagerInit(ani_env* env)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    ani_namespace ns;
    ani_status ret;
    if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] find ns %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    std::array functions = {
        ani_native_function {"CreateWindowStage", "J:L@ohos/window/window/WindowStageInternal;",
            reinterpret_cast<void *>(AniWindowManager::WindowStageCreate)},
        ani_native_function {"getWindowsByCoordinate",
            "JL@ohos/window/window/GetWindowsByCoordinateParam;:Lescompat/Array;",
            reinterpret_cast<void *>(AniWindowManager::GetWindowsByCoordinate)},
        ani_native_function {"getLastWindowSync",
            "JLapplication/BaseContext/BaseContext;:L@ohos/window/window/Window;",
            reinterpret_cast<void *>(AniWindowManager::GetLastWindow)},
        ani_native_function {"findWindowSync",
            "JLstd/core/String;:L@ohos/window/window/Window;",
            reinterpret_cast<void *>(AniWindowManager::FindWindow)},
        ani_native_function {"minimizeAllSync", "JD:V", reinterpret_cast<void *>(AniWindowManager::MinimizeAll)},
        ani_native_function {"shiftAppWindowFocusSync", "JDD:V",
            reinterpret_cast<void *>(AniWindowManager::ShiftAppWindowFocus)},
        ani_native_function {"onSync", nullptr,
            reinterpret_cast<void *>(AniWindowManager::RegisterWindowManagerCallback)},
        ani_native_function {"offSync", nullptr,
            reinterpret_cast<void *>(AniWindowManager::UnregisterWindowManagerCallback)},
        ani_native_function {"windowDestroyCallback", nullptr, reinterpret_cast<void *>(AniWindow::Finalizer)},
        ani_native_function {"getAllWindowLayoutInfo", "JI:L@ohos/window/window/WindowLayoutInfo;",
            reinterpret_cast<void *>(AniWindowManager::GetAllWindowLayoutInfo)},
        ani_native_function {"getSnapshot", "JI:L@ohos/multimedia/image/image/PixelMap;",
            reinterpret_cast<void *>(AniWindowManager::GetSnapshot)},
        ani_native_function {"getVisibleWindowInfo", "J:L@ohos/window/window/WindowInfo;",
            reinterpret_cast<void *>(AniWindowManager::GetVisibleWindowInfo)},
        ani_native_function {"setGestureNavigationEnabled", "JZ:V",
            reinterpret_cast<void *>(AniWindowManager::SetGestureNavigationEnabled)},
        ani_native_function {"setWaterMarkImage", "JL@ohos/multimedia/image/image/PixelMap;Z:V",
            reinterpret_cast<void *>(AniWindowManager::SetWaterMarkImage)},
    };
    if ((ret = env->Namespace_BindNativeFunctions(ns, functions.data(), functions.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind ns func %{public}u", ret);
        return ANI_NOT_FOUND;
    }

    ani_function setObjFunc = nullptr;
    ret = env->Namespace_FindFunction(ns, "setNativeObj", "J:V", &setObjFunc);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] find setNativeObj func fail %{public}u", ret);
        return ret;
    }
    std::unique_ptr<AniWindowManager> aniWinManager = std::make_unique<AniWindowManager>();
    ret = env->Function_Call_Void(setObjFunc, aniWinManager.release());
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] call setNativeObj func fail %{public}u", ret);
        return ret;
    }
    return ret;
}

ani_object AniWindowManager::WindowStageCreate(ani_env* env, ani_long scene)
{
    std::shared_ptr<WindowScene> scenePtr;
    return CreateAniWindowStage(env, scenePtr);
}

ani_object AniWindowManager::GetWindowsByCoordinate(ani_env* env, ani_long nativeObj, ani_object getWindowsParam)
{
    TLOGI(WmsLogTag::WMS_PC, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetWindowsByCoordinate(env, getWindowsParam) : nullptr;
}

ani_object AniWindowManager::OnGetWindowsByCoordinate(ani_env* env, ani_object getWindowsParam)
{
    uint64_t displayId = static_cast<int64_t>(DISPLAY_ID_INVALID);
    ani_double aniDisplayId;
    if (ANI_OK != env->Object_GetPropertyByName_Double(getWindowsParam, "displayId", &aniDisplayId)) {
        TLOGE(WmsLogTag::WMS_PC, "[ANI] Failed to convert parameter to displayId");
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
    }
    displayId = static_cast<uint64_t>(aniDisplayId);
    if (displayId < 0 ||
        SingletonContainer::Get<DisplayManager>().GetDisplayById(displayId) == nullptr) {
        TLOGE(WmsLogTag::WMS_PC, "[ANI] invalid displayId");
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
    }
    int32_t windowNumber = 0;
    ani_double aniWindowNumber;
    if (ANI_OK == env->Object_GetPropertyByName_Double(getWindowsParam, "windowNumber", &aniWindowNumber)) {
        windowNumber = static_cast<int32_t>(aniWindowNumber);
    }
    int32_t x = INVALID_COORDINATE;
    ani_double aniX;
    if (ANI_OK == env->Object_GetPropertyByName_Double(getWindowsParam, "x", &aniX)) {
        x = static_cast<int32_t>(aniX);
    }
    int32_t y = INVALID_COORDINATE;
    ani_double aniY;
    if (ANI_OK == env->Object_GetPropertyByName_Double(getWindowsParam, "y", &aniY)) {
        y = static_cast<int32_t>(aniY);
    }
    std::vector<int32_t> windowIds;
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(SingletonContainer::Get<WindowManager>().
        GetWindowIdsByCoordinate(displayId, windowNumber, x, y, windowIds));
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::WMS_PC, "[ANI] getWindowsByCoordinate failed");
        return AniWindowUtils::AniThrowError(env, ret);
    }
    std::vector<ani_ref> windows(windowIds.size());
    for (size_t i = 0; i < windowIds.size(); i++) {
        sptr<Window> window = Window::GetWindowWithId(windowIds[i]);
        windows[i] = CreateAniWindowObject(env, window);
    }
    return AniWindowUtils::CreateAniWindowArray(env, windows);
}

ani_ref AniWindowManager::GetLastWindow(ani_env* env, ani_long nativeObj, ani_object context)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetLastWindow(env, context) : nullptr;
}

ani_ref AniWindowManager::OnGetLastWindow(ani_env* env, ani_object aniContext)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    auto contextPtr = AniWindowUtils::GetAbilityContext(env, aniContext);
    auto context = static_cast<std::weak_ptr<AbilityRuntime::Context>*>(contextPtr);
    if (context == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] context is nullptr");
        return AniWindowUtils::AniThrowError(env, WMError::WM_ERROR_NULLPTR, "Stage mode without context");
    }
    auto window = Window::GetTopWindowWithContext(context->lock());
    if (window == nullptr || window->GetWindowState() == WindowState::STATE_DESTROYED) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] window is nullptr or destroyed");
        return AniWindowUtils::AniThrowError(env, WMError::WM_ERROR_NULLPTR, "Get top window failed");
    }
    return CreateAniWindowObject(env, window);
}

ani_ref AniWindowManager::FindWindow(ani_env* env, ani_long nativeObj, ani_string windowName)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnFindWindow(env, windowName) : nullptr;
}

ani_ref AniWindowManager::OnFindWindow(ani_env* env, ani_string windowName)
{
    std::string name;
    AniWindowUtils::GetStdString(env, windowName, name);
    TLOGI(WmsLogTag::DEFAULT, "[ANI]Window name=%{public}s", name.c_str());
    if (name.compare(PIP_WINDOW) == 0) {
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
    }
    ani_ref aniWindowObj = FindAniWindowObject(name);
    if (aniWindowObj != nullptr) {
        TLOGD(WmsLogTag::DEFAULT, "[ANI]Find window: %{public}s, use exist js window", name.c_str());
        return aniWindowObj;
    } else {
        sptr<Window> window = Window::Find(name);
        if (window == nullptr) {
            return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
        } else {
            return CreateAniWindowObject(env, window);
        }
    }
}

void AniWindowManager::MinimizeAll(ani_env* env, ani_long nativeObj, ani_double displayId)
{
    TLOGI(WmsLogTag::WMS_LIFE, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    if (aniWindowManager != nullptr) {
        aniWindowManager->OnMinimizeAll(env, displayId);
    } else {
        TLOGE(WmsLogTag::WMS_LIFE, "[ANI] aniWindowManager is nullptr");
    }
}

void AniWindowManager::OnMinimizeAll(ani_env* env, ani_double displayId)
{
    TLOGI(WmsLogTag::WMS_LIFE, "[ANI]");
    if (static_cast<uint64_t>(displayId) < 0 ||
        SingletonContainer::Get<DisplayManager>().GetDisplayById(static_cast<uint64_t>(displayId)) == nullptr) {
        TLOGE(WmsLogTag::WMS_LIFE, "[ANI] Minimize all failed, Invalidate params.");
        AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
        return;
    }
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(
        SingletonContainer::Get<WindowManager>().MinimizeAllAppWindows(static_cast<uint64_t>(displayId)));
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::WMS_LIFE, "[ANI] Minimize all failed, ret:%{public}d", static_cast<int32_t>(ret));
        AniWindowUtils::AniThrowError(env, ret, "OnMinimizeAll failed");
        return;
    }
}

void AniWindowManager::RegisterWindowManagerCallback(ani_env* env, ani_long nativeObj,
    ani_string type, ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    if (aniWindowManager != nullptr) {
        aniWindowManager->OnRegisterWindowManagerCallback(env, type, callback);
    } else {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] aniWindowManager is nullptr");
    }
}

void AniWindowManager::OnRegisterWindowManagerCallback(ani_env* env, ani_string type, ani_ref callback)
{
    std::string cbType;
    AniWindowUtils::GetStdString(env, type, cbType);
    TLOGI(WmsLogTag::DEFAULT, "[ANI] type:%{public}s", cbType.c_str());
    WmErrorCode ret = registerManager_->RegisterListener(nullptr, cbType, CaseType::CASE_WINDOW_MANAGER,
        env, callback, ani_double(0));
    if (ret != WmErrorCode::WM_OK) {
        AniWindowUtils::AniThrowError(env, ret);
    }
}

void AniWindowManager::UnregisterWindowManagerCallback(ani_env* env, ani_long nativeObj,
    ani_string type, ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    if (aniWindowManager != nullptr) {
        aniWindowManager->OnUnregisterWindowManagerCallback(env, type, callback);
    } else {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] aniWindowManager is nullptr");
    }
}

void AniWindowManager::OnUnregisterWindowManagerCallback(ani_env* env, ani_string type, ani_ref callback)
{
    std::string cbType;
    AniWindowUtils::GetStdString(env, type, cbType);
    TLOGI(WmsLogTag::DEFAULT, "[ANI] type:%{public}s", cbType.c_str());
    WmErrorCode ret = registerManager_->UnregisterListener(nullptr, cbType, CaseType::CASE_WINDOW_MANAGER,
        env, callback);
    if (ret != WmErrorCode::WM_OK) {
        AniWindowUtils::AniThrowError(env, ret);
    }
}

void AniWindowManager::ShiftAppWindowFocus(ani_env* env, ani_object obj, ani_long nativeObj,
    ani_double sourceWindowId, ani_double targetWindowId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    aniWindowManager->OnShiftAppWindowFocus(env, sourceWindowId, targetWindowId);
}

void AniWindowManager::OnShiftAppWindowFocus(ani_env* env, ani_double sourceWindowId, ani_double targetWindowId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(
        SingletonContainer::Get<WindowManager>().ShiftAppWindowFocus(sourceWindowId, targetWindowId));
    if (ret != WmErrorCode::WM_OK) {
        AniWindowUtils::AniThrowError(env, ret, "ShiftAppWindowFocus failed.");
    }
    return ;
}

ani_object AniWindowManager::GetAllWindowLayoutInfo(ani_env* env, ani_long nativeObj, ani_int displayId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetAllWindowLayoutInfo(env, displayId) : nullptr;
}

ani_object AniWindowManager::OnGetAllWindowLayoutInfo(ani_env* env, ani_int displayId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    if (static_cast<int64_t>(displayId) < 0 ||
        SingletonContainer::Get<DisplayManager>().GetDisplayById(static_cast<uint64_t>(displayId)) == nullptr) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "[ANI] GetAllWindowLayoutInfo failed, Invalidate params.");
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
    }
    std::vector<sptr<WindowLayoutInfo>> infos;
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(
        SingletonContainer::Get<WindowManager>().GetAllWindowLayoutInfo(static_cast<uint64_t>(displayId), infos));
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::WMS_LIFE, "[ANI] GetAllWindowLayoutInfo failed, ret:%{public}d", ret);
        return AniWindowUtils::AniThrowError(env, ret, "failed");
    }
    return AniWindowUtils::CreateAniWindowLayoutInfoArray(env, infos);
}

ani_object AniWindowManager::GetSnapshot(ani_env* env, ani_long nativeObj, ani_int windowId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetSnapshot(env, windowId) : nullptr;
}

ani_object AniWindowManager::OnGetSnapshot(ani_env* env, ani_int windowId)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    std::shared_ptr<Media::PixelMap> pixelMap = nullptr;
    WMError result = SingletonContainer::Get<WindowManager>().GetSnapshotByWindowId(windowId, pixelMap);
    if (result != WMError::WM_OK) {
        TLOGW(WmsLogTag::WMS_SYSTEM, "Get snapshot not ok!");
        return AniWindowUtils::AniThrowError(env, WM_JS_TO_ERROR_CODE_MAP.at(result));
    }
    if (pixelMap == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Get snapshot is nullptr!");
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
    }
    auto nativePixelMap = Media::PixelMapAni::CreatePixelMap(env, pixelMap);
    if (nativePixelMap == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "Create native pixelmap is nullptr!");
        return AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY);
    }
    return nativePixelMap;
}

ani_object AniWindowManager::GetVisibleWindowInfo(ani_env* env, ani_long nativeObj)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    return aniWindowManager != nullptr ? aniWindowManager->OnGetVisibleWindowInfo(env) : nullptr;
}

ani_object AniWindowManager::OnGetVisibleWindowInfo(ani_env* env)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    std::vector<sptr<WindowVisibilityInfo>> infos;
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(
        SingletonContainer::Get<WindowManager>().GetVisibilityWindowInfo(infos));
    if (ret == WmErrorCode::WM_OK) {
        TLOGD(WmsLogTag::WMS_ATTRIBUTE, "OnGetVisibleWindowInfo success");
        for (auto it = infos.begin(); it != infos.end();) {
            auto windowType = (*it)->GetWindowType();
            if (windowType >= WindowType::APP_MAIN_WINDOW_BASE && windowType < WindowType::APP_MAIN_WINDOW_END) {
                it++;
            } else {
                it = infos.erase(it);
            }
        }
        return AniWindowUtils::CreateAniWindowInfoArray(env, infos);
    } else {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "OnGetVisibleWindowInfo failed");
        return AniWindowUtils::AniThrowError(env, ret, "OnGetVisibleWindowInfo failed");
    }
}

void AniWindowManager::SetGestureNavigationEnabled(ani_env* env, ani_long nativeObj, ani_boolean enabled)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    if (aniWindowManager != nullptr) {
        aniWindowManager->OnSetGestureNavigationEnabled(env, enabled);
    } else {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] aniWindowManager is nullptr");
    }
}

void AniWindowManager::OnSetGestureNavigationEnabled(ani_env* env, ani_boolean enabled)
{
    TLOGI(WmsLogTag::DEFAULT, "Set gesture navigation enable as %{public}d", enabled);
    WmErrorCode ret = WM_JS_TO_ERROR_CODE_MAP.at(
        SingletonContainer::Get<WindowManager>().SetGestureNavigationEnabled(enabled));
    if (ret != WmErrorCode::WM_OK) {
        AniWindowUtils::AniThrowError(env, ret, "OnGetVisibleWindowInfo failed");
    }
}

void AniWindowManager::SetWaterMarkImage(ani_env* env, ani_long nativeObj, ani_object nativePixelMap, ani_boolean enable)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowManager* aniWindowManager = reinterpret_cast<AniWindowManager*>(nativeObj);
    if (aniWindowManager != nullptr) {
        aniWindowManager->OnSetWaterMarkImage(env, nativePixelMap, enable);
    } else {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] aniWindowManager is nullptr");
    }
}

void AniWindowManager::OnSetWaterMarkImage(ani_env* env, ani_object nativePixelMap, ani_boolean enable)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    auto pixelMap = std::shared_ptr<Media::PixelMap>(Media::ImageAniUtils::GetPixelMapFromEnv(env, nativePixelMap));
    if (pixelMap == nullptr) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "Failed to convert parameter to PixelMap");
        AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM);
        return;
    }
    if (!Permission::IsSystemCalling()) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "set watermark image permission denied!");
        AniWindowUtils::AniThrowError(env, WmErrorCode::WM_ERROR_NOT_SYSTEM_APP);
        return;
    }
    RSInterfaces::GetInstance().ShowWatermark(pixelMap, enable);
}
}  // namespace Rosen
}  // namespace OHOS