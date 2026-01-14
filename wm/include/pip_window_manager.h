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
 
#ifndef OHOS_PIP_WINDOW_MANAGER_H
#define OHOS_PIP_WINDOW_MANAGER_H

#include "pip_window_controller.h"
#include "window.h"
#include "wm_common.h"

namespace OHOS {
namespace Rosen {
class PiPWindowManager {
public:
    PiPWindowManager();
    ~PiPWindowManager();
    static bool ShouldAbortPipStart();
    static bool IsSupportPiP();
    static void PutPipControllerInfo(int32_t windowId, sptr<PiPControllerBase> pipController);
    static void RemovePipControllerInfo(int32_t windowId);
    static void AttachActivePipController(sptr<PiPControllerBase> pipController);
    static void DetachActivePipController(sptr<PiPControllerBase> pipController);
    static sptr<PiPControllerBase> GetPipControllerInfo(int32_t windowId);

    static bool HasActiveController();
    static bool IsActiveController(wptr<PiPControllerBase> pipController);
    static void SetActiveController(sptr<PiPControllerBase> pipController);
    static void RemoveActiveController(wptr<PiPControllerBase> pipController);
    static void AttachAutoStartController(int32_t handleId, wptr<PiPWindowController> pipController);
    static void DetachAutoStartController(int32_t handleId, wptr<PiPWindowController> pipController);
    static bool IsAttachedToSameWindow(uint32_t windowId);
    static sptr<Window> GetCurrentWindow();

    static void DoPreRestore();
    static void DoRestore();
    static void DoClose(bool destroyWindow, bool needAnim);
    static void DoActionClose();
    static void DoPrepareSource();
    static void DoLocateSource();
    static void DoActionEvent(const std::string& actionName, int32_t status);
    static void DoControlEvent(PiPControlType controlType, PiPControlStatus status);
    static void PipSizeChange(double width, double height, double scale);
    static void AutoStartPipWindow();
    static void DoDestroy();
    static bool GetPipEnabled();
    static ani_ref innerCallbackRef_;

private:
    static sptr<PiPControllerBase> GetActiveController() { return activeController_; }

    // controller in use
    static sptr<PiPControllerBase> activeController_;
    static wptr<PiPWindowController> autoStartController_;
    // controllers enable auto start
    static std::map<int32_t, wptr<PiPWindowController>> autoStartControllerMap_;

    static std::map<int32_t, sptr<PiPControllerBase>> windowToControllerMap_;
};
} // namespace Rosen
} // namespace OHOS
#endif // OHOS_PIP_WINDOW_MANAGER_H