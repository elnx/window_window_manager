/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#include "ani_pip_listener.h"

#include <cstdarg>

#include "wm_common.h"
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
namespace {

constexpr const char* PIP_ANI_NS = "@ohos.PiPWindow.PiPWindow";

// 跟“悬浮球”一致：native 侧调用 ArkTS 包装函数，由 ArkTS 再调用用户 callback
ani_status CallAniFunctionVoid(ani_env* env, const char* ns, const char* fn, const char* signature, ...)
{
    if (env == nullptr || ns == nullptr || fn == nullptr) {
        return ANI_ERROR;
    }
    ani_status ret = ANI_OK;

    ani_namespace aniNamespace {};
    if ((ret = env->FindNamespace(ns, &aniNamespace)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]FindNamespace fail: %{public}s ret=%{public}u", ns, ret);
        return ret;
    }

    ani_function func {};
    if ((ret = env->Namespace_FindFunction(aniNamespace, fn, signature, &func)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]Namespace_FindFunction fail: %{public}s ret=%{public}u", fn, ret);
        return ret;
    }

    va_list args;
    va_start(args, signature);
    ret = env->Function_Call_Void_V(func, args);
    va_end(args);

    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]Function_Call_Void_V fail: %{public}s ret=%{public}u", fn, ret);
    }
    return ret;
}

ani_string ToAniString(ani_env* env, const std::string& s)
{
    if (env == nullptr) {
        return nullptr;
    }
    ani_string out {};
    env->String_NewUTF8(s.c_str(), s.size(), &out);
    return out;
}

} // namespace

AniPiPWindowListener::~AniPiPWindowListener()
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]~AniPiPWindowListener");
    if (env_ == nullptr || aniCallback_ == nullptr) {
        return;
    }
    ani_status ret = env_->GlobalReference_Delete(aniCallback_);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GlobalReference_Delete callback fail ret=%{public}u", ret);
    }
    aniCallback_ = nullptr;
}

void AniPiPWindowListener::SetMainEventHandler()
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (mainRunner == nullptr) {
        return;
    }
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(mainRunner);
}

void AniPiPWindowListener::OnStateChangeInternal(PiPState state, int32_t errorCode)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]OnStateChangeInternal state=%{public}d err=%{public}d",
        static_cast<int32_t>(state), errorCode);

    auto task = [self = weakRef_, vm = vm_, state, errorCode]() {
        auto thisListener = self.promote();
        if (thisListener == nullptr || vm == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]listener/vm nullptr");
            return;
        }
        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || env == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GetEnv fail ret=%{public}u", ret);
            return;
        }
        // ArkTS: runOnStateChangeEvent(cb, state:int, err:int)
        CallAniFunctionVoid(env, PIP_ANI_NS, "runOnStateChangeEvent", nullptr,
            thisListener->aniCallback_,
            static_cast<ani_int>(state),
            static_cast<ani_int>(errorCode));
    };

    if (eventHandler_) {
        eventHandler_->PostTask(task, "AniPiPWindowListener::OnStateChangeInternal",
            AppExecFwk::EventQueue::Priority::IMMEDIATE);
    } else {
        task();
    }
}

// IPiPLifeCycle
void AniPiPWindowListener::OnPreparePictureInPictureStart()
{
    OnStateChangeInternal(PiPState::ABOUT_TO_START, 0);
}

void AniPiPWindowListener::OnPictureInPictureStart()
{
    OnStateChangeInternal(PiPState::STARTED, 0);
}

void AniPiPWindowListener::OnPreparePictureInPictureStop()
{
    OnStateChangeInternal(PiPState::ABOUT_TO_STOP, 0);
}

void AniPiPWindowListener::OnPictureInPictureStop()
{
    OnStateChangeInternal(PiPState::STOPPED, 0);
}

void AniPiPWindowListener::OnPictureInPictureOperationError(int32_t errorCode)
{
    OnStateChangeInternal(PiPState::ERROR, errorCode);
}

// IPiPActionObserver
void AniPiPWindowListener::OnActionEvent(const std::string& actionEvent, int32_t statusCode)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]OnActionEvent %{public}s %{public}d", actionEvent.c_str(), statusCode);

    auto task = [self = weakRef_, vm = vm_, actionEvent, statusCode]() {
        auto thisListener = self.promote();
        if (thisListener == nullptr || vm == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]listener/vm nullptr");
            return;
        }
        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || env == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GetEnv fail ret=%{public}u", ret);
            return;
        }

        ani_string ev = ToAniString(env, actionEvent);
        // ArkTS: runOnActionEvent(cb, action:string, status:int)
        CallAniFunctionVoid(env, PIP_ANI_NS, "runOnActionEvent", nullptr,
            thisListener->aniCallback_, ev, static_cast<ani_int>(statusCode));
    };

    if (eventHandler_) {
        eventHandler_->PostTask(task, "AniPiPWindowListener::OnActionEvent",
            AppExecFwk::EventQueue::Priority::IMMEDIATE);
    } else {
        task();
    }
}

// IPiPControlObserver
void AniPiPWindowListener::OnControlEvent(PiPControlType controlType, PiPControlStatus statusCode)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]OnControlEvent type=%{public}u status=%{public}d",
        controlType, statusCode);

    auto task = [self = weakRef_, vm = vm_, controlType, statusCode]() {
        auto thisListener = self.promote();
        if (thisListener == nullptr || vm == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]listener/vm nullptr");
            return;
        }
        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || env == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GetEnv fail ret=%{public}u", ret);
            return;
        }

        // ArkTS: runOnControlEvent(cb, controlType:int, status:int) -> ArkTS 里组装对象再回调
        CallAniFunctionVoid(env, PIP_ANI_NS, "runOnControlEvent", nullptr,
            thisListener->aniCallback_,
            static_cast<ani_int>(controlType),
            static_cast<ani_int>(statusCode));
    };

    if (eventHandler_) {
        eventHandler_->PostTask(task, "AniPiPWindowListener::OnControlEvent",
            AppExecFwk::EventQueue::Priority::IMMEDIATE);
    } else {
        task();
    }
}

// IPiPWindowSize
void AniPiPWindowListener::OnPipSizeChange(const PiPWindowSize& size)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]OnPipSizeChange w=%{public}u h=%{public}u s=%{public}f",
        size.width, size.height, size.scale);

    auto task = [self = weakRef_, vm = vm_, size]() {
        auto thisListener = self.promote();
        if (thisListener == nullptr || vm == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]listener/vm nullptr");
            return;
        }
        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || env == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GetEnv fail ret=%{public}u", ret);
            return;
        }

        // ArkTS: runOnPipWindowSizeChange(cb, width:int, height:int, scale:double)
        CallAniFunctionVoid(env, PIP_ANI_NS, "runOnPipWindowSizeChange", nullptr,
            thisListener->aniCallback_,
            static_cast<ani_int>(size.width),
            static_cast<ani_int>(size.height),
            static_cast<ani_double>(size.scale));
    };

    if (eventHandler_) {
        eventHandler_->PostTask(task, "AniPiPWindowListener::OnPipSizeChange",
            AppExecFwk::EventQueue::Priority::IMMEDIATE);
    } else {
        task();
    }
}

// IPiPActiveStatusObserver
void AniPiPWindowListener::OnActiveStatusChange(bool status)
{
    TLOGI(WmsLogTag::WMS_PIP, "[ANI][PIP]OnActiveStatusChange %{public}u", status);

    auto task = [self = weakRef_, vm = vm_, status]() {
        auto thisListener = self.promote();
        if (thisListener == nullptr || vm == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]listener/vm nullptr");
            return;
        }
        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || env == nullptr) {
            TLOGE(WmsLogTag::WMS_PIP, "[ANI][PIP]GetEnv fail ret=%{public}u", ret);
            return;
        }

        // ArkTS: runOnActiveStatusChange(cb, status:boolean)
        CallAniFunctionVoid(env, PIP_ANI_NS, "runOnActiveStatusChange", nullptr,
            thisListener->aniCallback_,
            static_cast<ani_boolean>(status));
    };

    if (eventHandler_) {
        eventHandler_->PostTask(task, "AniPiPWindowListener::OnActiveStatusChange",
            AppExecFwk::EventQueue::Priority::IMMEDIATE);
    } else {
        task();
    }
}

} // namespace Rosen
} // namespace OHOS
