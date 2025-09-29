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
#include <memory>

#include "ani.h"
#include "ani_window.h"
#include "ani_window_manager.h"
#include "ani_window_stage.h"
#include "ani_window_utils.h"
#include "permission.h"
#include "window_manager_hilog.h"
#include "window_scene.h"

using namespace OHOS::Rosen;

static ani_object WindowStageCreate(ani_env* env, ani_long scene)
{
    std::shared_ptr<WindowScene> scenePtr;
    return CreateAniWindowStage(env, scenePtr);
}

static ani_ref WindowGetMainWindow(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGD(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowStage* windowStage = reinterpret_cast<AniWindowStage*>(nativeObj);
    if (windowStage == nullptr || windowStage->GetWindowScene().lock() == nullptr) {
        TLOGD(WmsLogTag::DEFAULT, "[ANI] windowStage is nullptr");
        return AniWindowUtils::CreateAniUndefined(env);
    }
    return windowStage->GetMainWindow(env);
}

static ani_ref CreateSubWindow(ani_env* env, ani_object obj, ani_long nativeObj, ani_string name)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    AniWindowStage* windowStage = reinterpret_cast<AniWindowStage*>(nativeObj);
    if (windowStage == nullptr || windowStage->GetWindowScene().lock() == nullptr) {
        TLOGD(WmsLogTag::DEFAULT, "[ANI] windowStage is nullptr");
        return AniWindowUtils::CreateAniUndefined(env);
    }
    return windowStage->OnCreateSubWindow(env, name);
}

extern "C" {
std::array g_methods = {
    ani_native_function {"loadContentSync",
        "JLstd/core/String;Larkui/stateManagement/storage/localStorage/LocalStorage;:V",
        reinterpret_cast<void *>(AniWindowStage::LoadContent)},
    ani_native_function {"disableWindowDecorSync", nullptr,
        reinterpret_cast<void *>(AniWindowStage::DisableWindowDecor)},
    ani_native_function {"setShowOnLockScreenSync",
        nullptr, reinterpret_cast<void *>(AniWindowStage::SetShowOnLockScreen)},
    ani_native_function {"getMainWindowSync", "J:L@ohos/window/window/Window;",
        reinterpret_cast<void *>(WindowGetMainWindow)},
    ani_native_function {"createSubWindowSync", "lC{std.core.String}:C{@ohos.window.window.Window}",
        reinterpret_cast<void *>(CreateSubWindow)},
    ani_native_function {"onSync", nullptr,
        reinterpret_cast<void *>(AniWindowStage::RegisterWindowCallback)},
    ani_native_function {"offSync", nullptr,
        reinterpret_cast<void *>(AniWindowStage::UnregisterWindowCallback)},
    ani_native_function {"nativeTransferStatic", "Lstd/interop/ESValue;:Lstd/core/Object;",
        reinterpret_cast<void *>(AniWindowStage::NativeTransferStatic)},
    ani_native_function {"nativeTransferDynamic", "J:Lstd/interop/ESValue;",
        reinterpret_cast<void *>(AniWindowStage::NativeTransferDynamic)},
};

std::array g_functions = {
    ani_native_function {"CreateWindowStage", "J:L@ohos/window/window/WindowStageInternal;",
        reinterpret_cast<void *>(WindowStageCreate)},
    ani_native_function {"getLastWindowSync", nullptr, reinterpret_cast<void *>(AniWindowManager::GetLastWindow)},
    ani_native_function {"shiftAppWindowFocusSync", "JII:V",
        reinterpret_cast<void *>(AniWindowManager::ShiftAppWindowFocus)},
    ani_native_function {"getAllMainWindowInfo", "J:Lescompat/Array;",
        reinterpret_cast<void *>(AniWindowManager::GetAllMainWindowInfo)},
    ani_native_function {"getMainWindowSnapshot",
        "JLescompat/Array;L@ohos/window/window/WindowSnapshotConfiguration;:Lescompat/Array;",
        reinterpret_cast<void *>(AniWindowManager::GetMainWindowSnapshot)},
    ani_native_function {"createWindowSync",
        "lC{@ohos.window.window.Configuration}:C{@ohos.window.window.Window}",
        reinterpret_cast<void *>(AniWindowManager::CreateWindow)},
    ani_native_function {"findWindowSync",
        "JLstd/core/String;:L@ohos/window/window/Window;",
        reinterpret_cast<void *>(AniWindowManager::FindWindow)},
    ani_native_function {"minimizeAllSync", "JJ:V", reinterpret_cast<void *>(AniWindowManager::MinimizeAll)},
};

ANI_EXPORT ani_status ANI_Constructor(ani_vm *vm, uint32_t *result)
{
    ani_status ret;
    ani_env* env;
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] null env");
        return ANI_NOT_FOUND;
    }

    ani_class cls = nullptr;
    if ((ret = env->FindClass("L@ohos/window/window/WindowStageInternal;", &cls)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] can't find class %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    if ((ret = env->Class_BindNativeMethods(cls, g_methods.data(), g_methods.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind fail %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    *result = ANI_VERSION_1;

    ani_namespace ns;
    if ((ret = env->FindNamespace("L@ohos/window/window;", &ns)) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] find ns %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    if ((ret = env->Namespace_BindNativeFunctions(ns, g_functions.data(), g_functions.size())) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] bind ns func %{public}u", ret);
        return ANI_NOT_FOUND;
    }
    AniWindowManager::AniWindowManagerInit(env, ns);

    OHOS::Rosen::ANI_Window_Constructor(vm, result);
    return ANI_OK;
}
}