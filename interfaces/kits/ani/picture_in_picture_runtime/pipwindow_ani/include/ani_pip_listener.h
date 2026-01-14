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

#ifndef ANI_PIP_LISTENER_H
#define ANI_PIP_LISTENER_H

#include <string>
#include <memory>

#include "refbase.h"
#include "picture_in_picture_interface.h"

#include "event_handler.h"
#include "event_runner.h"

#include "ani.h"
#include "wm_common.h"
#include "window_manager_hilog.h"

// 你工程里 PiP 这块通常已经有这些工具/通用调用封装（悬浮球也是这样）
// 如果你工程里 CallAniFunctionVoid 放在 js_runtime_utils.h 里，就 include 它；
// 否则你可以把 CallAniFunctionVoid 的声明挪到你已有的公共 utils 头里。
#include "js_runtime_utils.h"

namespace OHOS {
namespace Rosen {

class AniPiPWindowListener : public IPiPLifeCycle,
                             public IPiPActionObserver,
                             public IPiPControlObserver,
                             public IPiPWindowSize,
                             public IPiPTypeNodeObserver,
                             public IPiPActiveStatusObserver {
public:
    AniPiPWindowListener(ani_env* env, ani_vm* vm, ani_ref callback);
    ~AniPiPWindowListener() override = default;

    ani_ref GetAniCallback() const { return aniCallback_; }
    void SetAniCallback(ani_ref cb) { aniCallback_ = cb; }

    // IPiPLifeCycle
    void OnPreparePictureInPictureStart() override;
    void OnPictureInPictureStart() override;
    void OnPreparePictureInPictureStop() override;
    void OnPictureInPictureStop() override;
    void OnPictureInPictureOperationError(int32_t errorCode) override;
    void OnRestoreUserInterface() override;

    // IPiPActionObserver
    void OnActionEvent(const std::string& actionEvent, int32_t statusCode) override;

    // IPiPControlObserver
    void OnControlEvent(PiPControlType controlType, PiPControlStatus statusCode) override;

    // IPiPWindowSize
    void OnPipSizeChange(const PiPWindowSize& size) override;

    // IPiPTypeNodeObserver
    void OnPipTypeNodeChange(const ani_ref nodeRef) override;

    // IPiPActiveStatusObserver
    void OnActiveStatusChange(bool status) override;

private:
    void SetMainEventHandler();

    // 统一分发（最终调用 ArkTS 分发函数 runOnXxx）
    void DispatchStateChange(int32_t state, int32_t errorCode);
    void DispatchActionEvent(const std::string& action, int32_t statusCode);
    void DispatchControlEvent(int32_t controlType, int32_t statusCode);
    void DispatchSizeChange(double width, double height, double scale);
    void DispatchTypeNodeChange(ani_ref nodeRef);
    void DispatchActiveStatusChange(bool status);

private:
    ani_env* env_ = nullptr;
    ani_vm* vm_ = nullptr;

    // RegisterCallback 时创建的 GlobalReference（由 manager 管理生命周期）
    ani_ref aniCallback_ = nullptr;

    wptr<AniPiPWindowListener> weakRef_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> eventHandler_ = nullptr;
};

} // namespace Rosen
} // namespace OHOS

#endif // ANI_PIP_LISTENER_H
