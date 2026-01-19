/*
 * Copyright (c) 2023-2023 Huawei Device Co., Ltd.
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

#ifndef OHOS_PICTURE_IN_PICTURE_MANAGER_H
#define OHOS_PICTURE_IN_PICTURE_MANAGER_H

#include <mutex>

#include "picture_in_picture_controller.h"
#include "window.h"
#include "wm_common.h"

namespace OHOS {
namespace Rosen {
class PictureInPictureManager {
public:
    PictureInPictureManager();
    ~PictureInPictureManager();
    static bool IsSupportPiP();
    static void PutPipControllerInfo(uint32_t windowId, sptr<PictureInPictureControllerBase> pipController);
    static void RemovePipControllerInfo(uint32_t windowId);
    static void AttachActivePipController(sptr<PictureInPictureControllerBase> pipController);
    static void DetachActivePipController(sptr<PictureInPictureControllerBase> pipController);
    static sptr<PictureInPictureControllerBase> GetPipControllerInfo(uint32_t windowId);

    static bool HasActiveController();
    static bool IsActiveController(wptr<PictureInPictureControllerBase> pipController);
    static void AddActiveController(sptr<PictureInPictureControllerBase> pipController);
    static void RemoveActiveController(wptr<PictureInPictureControllerBase> pipController);
    static void AttachAutoStartController(int32_t handleId, wptr<PictureInPictureController> pipController,
        uint32_t windowId);
    static void DetachAutoStartController(int32_t handleId, wptr<PictureInPictureController> pipController,
        uint32_t windowId);
    static bool IsAttachedToSameWindow(uint32_t windowId);
    static sptr<Window> GetFirstWindow(uint32_t type);
    static uint32_t GetSameGroupCreateCount(uint32_t type);

    static bool IsAutoStartControllerEmplty();

    static void DoPreRestore(uint32_t windowId);
    static void DoRestore(uint32_t windowId);
    static void DoClose(bool destroyWindow, bool needAnim, uint32_t windowId, bool closeAll = false);
    static void DoCloseInner(const sptr<PictureInPictureControllerBase> &controller, bool destroyWindow,
        bool byPriority, PiPStateChangeReason reason);
    static void DoCloseWithReason(bool destroyWindow, bool needAnim,
        uint32_t windowId, PiPStateChangeReason reason);
    static void DoActionCloseByRequest(uint32_t windowId);
    static void DoActionCloseByPanel(uint32_t windowId);
    static void DoActionCloseByDumpster(uint32_t windowId);
    static void DoActionClose(uint32_t windowId);
    static void DoPrepareSource(uint32_t windowId);
    static void DoLocateSource(uint32_t windowId);
    static void DoActionEvent(const std::string& actionName, int32_t status, uint32_t windowId);
    static void DoControlEvent(PiPControlType controlType, PiPControlStatus status, uint32_t windowId);
    static void PipSizeChange(double width, double height, double scale, uint32_t windowId);
    static void DoActiveStatusChangeEvent(bool status, uint32_t windowId);
    static void AutoStartPipWindow(uint32_t mainWindowId);
    static void DoDestroy(uint32_t windowId);
    static bool GetPipEnabled();
    static std::shared_ptr<NativeReference> innerCallbackRef_;

    static void SetPipConfig(const PipConfig &pipConfig);
    static PipConfig GetPipConfig();

    static bool isTypeSupported(uint32_t type);
    static bool isExceedLimitCount(uint32_t type);

private:
    static sptr<PictureInPictureControllerBase> GetActiveController(uint32_t windowId);
    static void AutoStartSinglePipWindow(const sptr<PictureInPictureController> &autoStartController);
    static bool IsActiveControllerInner(wptr<PictureInPictureControllerBase> pipController);

    // controller in use
    static inline std::mutex controllerMutex_ {};
    static sptr<PictureInPictureControllerBase> activeController_;
    static std::list<wptr<PictureInPictureControllerBase>> activeControllerList_;
    static wptr<PictureInPictureController> autoStartController_;
    // controllers enable auto start
    static std::map<int32_t, wptr<PictureInPictureController>> autoStartControllerMap_;

    static std::map<uint32_t, sptr<PictureInPictureControllerBase>> windowToControllerMap_;

    static inline PipConfig pipConfig_ = PipConfig(true);
    static std::map<uint32_t, std::vector<wptr<PictureInPictureController>>> mainWindowToAutoStartControllerMap_;
    static std::map<std::string, uint32_t> windowNameToControllerIdMap_;
    static std::map<std::string, uint32_t> pipWindowCountMap_;
};
} // namespace Rosen
} // namespace OHOS
#endif // OHOS_PICTURE_IN_PICTURE_MANAGER_H