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

// code/foundation/window/window_manager/interfaces/kits/ani/floating_ball/floating_ball_ani/src/ani_fb_window_listener.cpp

#include "ani_fb_window_listener.h"
#include <hitrace_meter.h>
#include "ani_fb_window_utils.h"
#include "event_handler.h"
#include "event_runner.h"
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;

AniFbWindowListener::~AniFbWindowListener() 
{
    ani_status ret = ANI_OK;
    if (env_ != nullptr && aniCallback_ != nullptr) {
        ret = env_->GlobalReference_Delete(aniCallback_);
    }
    TLOGI(WmsLogTag::DEFAULT, "[ANI]~AniFbWindowListener ret: %{public}u", ret);
}

void AniFbWindowListener::SetMainEventHandler() 
{
    auto mainRunner = AppExecFwk::EventRunner::GetMainEventRunner();
    if (mainRunner == nullptr) {
        return;
    }
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(mainRunner);
}

void AniFbWindowListener::OnClickEvent()
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "called, onClickEvent");
    auto task = [self = weakRef_, eng = env_] () {
        HITRACE_METER_FMT(HITRACE_TAG_WINDOW_MANAGER, "AniFbWindowListener::ClickEvent");
        auto thisListener = self.promote();
        if (thisListener == nullptr || eng == nullptr) {
            TLOGE(WmsLogTag::DEFAULT, "[ANI]this listener or eng is nullptr");
            return;
        }
        CallAniFunctionVoid(eng, "@ohos.window.floatingBall.floatingBall", "runOnClickEvent",nullptr, thisListener->aniCallback_);
    };
    if (!eventHandler_) {
        TLOGE(WmsLogTag::DEFAULT, "get main event handler failed!");
        return;
    }
    eventHandler_->PostTask(task, "AniFbWindowListener::OnClickEvent", 0, AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void AniFbWindowListener::OnFloatingBallStart() {

}

void AniFbWindowListener::OnFloatingBallStop() {

}

} // namespace Rosen
} // namespace OHOS