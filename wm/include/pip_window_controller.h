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
 
#ifndef OHOS_PIP_WINDOW_CONTROLLER_H
#define OHOS_PIP_WINDOW_CONTROLLER_H

#include "pip_window_controller_base.h"
#include "ani.h"

namespace OHOS {
namespace Rosen {

using namespace Ace;
class PiPWindowController : public PiPControllerBase {
public:
    PiPWindowController(sptr<PipWindowOption> pipOption, sptr<Window> mainWindow, uint32_t mainWindowId, ani_env* env);
    ~PiPWindowController();
    WMError StartPictureInPicture(AniStartPipType startType) override;
    void SetAutoStartEnabled(bool enable) override;
    void IsAutoStartEnabled(bool& enable) const override;
    void UpdateContentSize(int32_t width, int32_t height) override;
    void UpdateContentNodeRef(ani_ref nodeRef) override;
    void PrepareSource() override;
    void RestorePictureInPictureWindow() override;
    WMError RegisterPipContentListenerWithType(const std::string&,
        ani_ref updateNodeCallbackRef) override;
    WMError UnRegisterPipContentListenerWithType(const std::string&) override;
    ani_ref GetPipContentCallbackRef(const std::string&) override;
    WMError SetXComponentController(std::shared_ptr<XComponentController> xComponentController) override;
    ani_ref GetCustomNodeController() override;
    ani_ref GetTypeNode() const override;
    bool IsTypeNodeEnabled() const override;
    bool IsPullPiPAndHandleNavigation();
    std::string GetPiPNavigationId();

protected:
    WMError CreatePictureInPictureWindow(AniStartPipType startType) override;
    void UpdateWinRectByComponent() override;
    void UpdatePiPSourceRect() const override;
    void SetUIContent() const override;
    void ResetExtController() override;
    void NotifyNodeUpdate(ani_ref nodeRef) override;
    void NotifyStateChangeInner(ani_env* env, PiPState state) override;

    wptr<PiPWindowController> weakRef_ = nullptr;
    std::shared_ptr<XComponentController> mainWindowXComponentController_ = nullptr;
    int32_t firstHandleId_ = -1;
};
} // namespace Rosen
} // namespace OHOS
#endif // OHOS_PIP_WINDOW_CONTROLLER_H