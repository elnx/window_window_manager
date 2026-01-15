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

#ifndef ANI_PIP_LISTENER_H
#define ANI_PIP_LISTENER_H

#include <memory>
#include <string>

#include "ani.h"
#include "event_handler.h"
#include "event_runner.h"

#include "picture_in_picture_controller.h" // PiPState / PiPControlType / PiPControlStatus / PiPWindowSize
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {

class AniPiPWindowListener : public IPiPLifeCycle,
                             public IPiPActionObserver,
                             public IPiPControlObserver,
                             public IPiPWindowSize,
                             public IPiPActiveStatusObserver {
public:
    AniPiPWindowListener(ani_env* env, ani_vm* vm, ani_ref callback)
        : env_(env), vm_(vm), aniCallback_(callback), weakRef_(wptr<AniPiPWindowListener>(this))
    {
        SetMainEventHandler();
    }

    ~AniPiPWindowListener();

    ani_ref GetAniCallback() const { return aniCallback_; }
    void SetAniCallback(ani_ref cb) { aniCallback_ = cb; }

    void SetMainEventHandler();

    // IPiPLifeCycle
    void OnPreparePictureInPictureStart() override;
    void OnPictureInPictureStart() override;
    void OnPreparePictureInPictureStop() override;
    void OnPictureInPictureStop() override;
    void OnPictureInPictureOperationError(int32_t errorCode) override;

    // IPiPActionObserver
    void OnActionEvent(const std::string& actionEvent, int32_t statusCode) override;

    // IPiPControlObserver
    void OnControlEvent(PiPControlType controlType, PiPControlStatus statusCode) override;

    // IPiPWindowSize
    void OnPipSizeChange(const PiPWindowSize& size) override;

    // IPiPActiveStatusObserver
    void OnActiveStatusChange(bool status) override;

private:
    void OnStateChangeInternal(PiPState state, int32_t errorCode);

    ani_env* env_ = nullptr;               // 仅用于 GlobalReference_Delete（对齐“悬浮球”实现）
    [[maybe_unused]] ani_vm* vm_ = nullptr;
    ani_ref aniCallback_ = nullptr;

    wptr<AniPiPWindowListener> weakRef_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> eventHandler_ = nullptr;
};

} // namespace Rosen
} // namespace OHOS

#endif // ANI_PIP_LISTENER_H
