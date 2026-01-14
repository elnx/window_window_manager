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


 /*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 */

#include "ani_pip_listener.h"

#include <hitrace_meter.h>

namespace OHOS {
namespace Rosen {

namespace {
constexpr const char* TAG_PIP = "WMS_PIP";

// 这里的 ns / fn 需要与你 ets 侧分发函数一致（和悬浮球一样：native 只调 runOnXxx）
// 你工程里 controller 用了：@ohos.PiPWindow.PiPWindow.PiPControllerInternal
// 所以这里用：@ohos.PiPWindow.PiPWindow
constexpr const char* ETS_NS = "@ohos.PiPWindow.PiPWindow";

// 这些函数名建议在 ets 里提供（如果你项目里已存在同名函数，保持一致即可）
constexpr const char* FN_RUN_STATE_CHANGE   = "runOnStateChangeEvent";
constexpr const char* FN_RUN_ACTION_EVENT   = "runOnControlPanelActionEvent";
constexpr const char* FN_RUN_CONTROL_EVENT  = "runOnControlEvent";
constexpr const char* FN_RUN_SIZE_CHANGE    = "runOnPipWindowSizeChangeEvent";
constexpr const char* FN_RUN_NODE_UPDATE    = "runOnNodeUpdateEvent";
constexpr const char* FN_RUN_ACTIVE_STATUS  = "runOnActiveStatusChangeEvent";

// PiPState 与 ets 侧 enum 对齐（你 ets 里 PiPState: ABOUT_TO_START=1, STARTED=2, ABOUT_TO_STOP=3, STOPPED=4, ABOUT_TO_RESTORE=5, ERROR=6）
enum PiPStateInt : int32_t {
    ABOUT_TO_START = 1,
    STARTED = 2,
    ABOUT_TO_STOP = 3,
    STOPPED = 4,
    ABOUT_TO_RESTORE = 5,
    ERROR = 6,
};

static ani_string CreateAniString(ani_env* env, const std::string& s)
{
    if (!env) {
        return nullptr;
    }
    ani_string out = nullptr;

    // 常见 ANI API：String_NewUTF8
    // 若你工程使用的是不同名字（例如 String_New），把这里替换成你项目已有的字符串工具函数即可。
    ani_status ret = env->String_NewUTF8(s.c_str(), s.size(), &out);
    if (ret != ANI_OK) {
        return nullptr;
    }
    return out;
}
} // namespace

AniPiPWindowListener::AniPiPWindowListener(ani_env* env, ani_vm* vm, ani_ref callback)
    : env_(env), vm_(vm), aniCallback_(callback), weakRef_(wptr<AniPiPWindowListener>(this))
{
    SetMainEventHandler();
}

void AniPiPWindowListener::SetMainEventHandler()
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (mainRunner == nullptr) {
        TLOGE(WmsLogTag::WMS_PIP, "%{public}s: mainRunner is nullptr", TAG_PIP);
        return;
    }
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(mainRunner);
}

// ---------------- IPiPLifeCycle ----------------

void AniPiPWindowListener::OnPreparePictureInPictureStart()
{
    DispatchStateChange(ABOUT_TO_START, 0);
}

void AniPiPWindowListener::OnPictureInPictureStart()
{
    DispatchStateChange(STARTED, 0);
}

void AniPiPWindowListener::OnPreparePictureInPictureStop()
{
    DispatchStateChange(ABOUT_TO_STOP, 0);
}

void AniPiPWindowListener::OnPictureInPictureStop()
{
    DispatchStateChange(STOPPED, 0);
}

void AniPiPWindowListener::OnPictureInPictureOperationError(int32_t errorCode)
{
    DispatchStateChange(ERROR, errorCode);
}

void AniPiPWindowListener::OnRestoreUserInterface()
{
    DispatchStateChange(ABOUT_TO_RESTORE, 0);
}

// ---------------- IPiPActionObserver ----------------
void AniPiPWindowListener::OnActionEvent(const std::string& actionEvent, int32_t statusCode)
{
    DispatchActionEvent(actionEvent, statusCode);
}

// ---------------- IPiPControlObserver ----------------
void AniPiPWindowListener::OnControlEvent(PiPControlType controlType, PiPControlStatus statusCode)
{
    DispatchControlEvent(static_cast<int32_t>(controlType), static_cast<int32_t>(statusCode));
}

// ---------------- IPiPWindowSize ----------------
void AniPiPWindowListener::OnPipSizeChange(const PiPWindowSize& size)
{
    DispatchSizeChange(static_cast<double>(size.width),
                       static_cast<double>(size.height),
                       static_cast<double>(size.scale));
}

// ---------------- IPiPTypeNodeObserver ----------------
void AniPiPWindowListener::OnPipTypeNodeChange(const ani_ref nodeRef)
{
    DispatchTypeNodeChange(nodeRef);
}

// ---------------- IPiPActiveStatusObserver ----------------
void AniPiPWindowListener::OnActiveStatusChange(bool status)
{
    DispatchActiveStatusChange(status);
}

// ---------------- Dispatch helpers ----------------

void AniPiPWindowListener::DispatchStateChange(int32_t state, int32_t errorCode)
{
    auto task = [self = weakRef_, vm = vm_, state, errorCode]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchStateChange");
        auto listener = self.promote();
        if (!listener || !vm) {
            TLOGE(WmsLogTag::WMS_PIP, "%{public}s: listener/vm is nullptr", TAG_PIP);
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env) {
            TLOGE(WmsLogTag::WMS_PIP, "%{public}s: GetEnv failed ret=%{public}u", TAG_PIP, ret);
            return;
        }
        if (!listener->aniCallback_) {
            return;
        }

        // 统一交给 ets 分发：runOnStateChangeEvent(cb, state, errorCode)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_STATE_CHANGE, nullptr,
                            listener->aniCallback_, state, errorCode);
    };

    if (!eventHandler_) {
        TLOGE(WmsLogTag::WMS_PIP, "%{public}s: eventHandler is nullptr", TAG_PIP);
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchStateChange", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniPiPWindowListener::DispatchActionEvent(const std::string& action, int32_t statusCode)
{
    auto task = [self = weakRef_, vm = vm_, action, statusCode]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchActionEvent");
        auto listener = self.promote();
        if (!listener || !vm) {
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env || !listener->aniCallback_) {
            return;
        }

        ani_string actionStr = CreateAniString(env, action);
        if (!actionStr) {
            return;
        }

        // runOnControlPanelActionEvent(cb, actionName, status)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_ACTION_EVENT, nullptr,
                            listener->aniCallback_, actionStr, statusCode);
    };

    if (!eventHandler_) {
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchActionEvent", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniPiPWindowListener::DispatchControlEvent(int32_t controlType, int32_t statusCode)
{
    auto task = [self = weakRef_, vm = vm_, controlType, statusCode]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchControlEvent");
        auto listener = self.promote();
        if (!listener || !vm) {
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env || !listener->aniCallback_) {
            return;
        }

        // runOnControlEvent(cb, controlType, status)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_CONTROL_EVENT, nullptr,
                            listener->aniCallback_, controlType, statusCode);
    };

    if (!eventHandler_) {
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchControlEvent", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniPiPWindowListener::DispatchSizeChange(double width, double height, double scale)
{
    auto task = [self = weakRef_, vm = vm_, width, height, scale]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchSizeChange");
        auto listener = self.promote();
        if (!listener || !vm) {
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env || !listener->aniCallback_) {
            return;
        }

        // runOnPipWindowSizeChangeEvent(cb, width, height, scale)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_SIZE_CHANGE, nullptr,
                            listener->aniCallback_, width, height, scale);
    };

    if (!eventHandler_) {
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchSizeChange", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniPiPWindowListener::DispatchTypeNodeChange(ani_ref nodeRef)
{
    auto task = [self = weakRef_, vm = vm_, nodeRef]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchTypeNodeChange");
        auto listener = self.promote();
        if (!listener || !vm) {
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env || !listener->aniCallback_) {
            return;
        }

        // runOnNodeUpdateEvent(cb, nodeRef)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_NODE_UPDATE, nullptr,
                            listener->aniCallback_, nodeRef);
    };

    if (!eventHandler_) {
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchTypeNodeChange", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniPiPWindowListener::DispatchActiveStatusChange(bool status)
{
    auto task = [self = weakRef_, vm = vm_, status]() {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniPiPWindowListener::DispatchActiveStatusChange");
        auto listener = self.promote();
        if (!listener || !vm) {
            return;
        }

        ani_env* env = nullptr;
        ani_status ret = vm->GetEnv(ANI_VERSION_1, &env);
        if (ret != ANI_OK || !env || !listener->aniCallback_) {
            return;
        }

        // runOnActiveStatusChangeEvent(cb, status)
        CallAniFunctionVoid(env, ETS_NS, FN_RUN_ACTIVE_STATUS, nullptr,
                            listener->aniCallback_, static_cast<ani_boolean>(status));
    };

    if (!eventHandler_) {
        return;
    }
    eventHandler_->PostTask(task, "AniPiPWindowListener::DispatchActiveStatusChange", 0,
                            AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

} // namespace Rosen
} // namespace OHOS
