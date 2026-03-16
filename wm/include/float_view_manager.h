/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
#ifndef OHOS_FLOAT_VIEW_MANAGER_H
#define OHOS_FLOAT_VIEW_MANAGER_H

#include "window.h"
#include "float_view_controller.h"
 
namespace OHOS {
namespace Rosen {
class FloatViewManager {
public:
    FloatViewManager() = default;
    virtual ~FloatViewManager() = default;
    static bool isSupportFloatView_;

    static bool HasActiveController();
    static bool IsActiveController(const wptr<FloatViewController>& fwController);
    static void SetActiveController(const sptr<FloatViewController>& fwController);
    static void RemoveActiveController(const wptr<FloatViewController>& fwController);

    static void DoActionEvent(const std::string& actionName);
    static void DoActionClose();
    static void DoActionHide();
    static void DoActionInSidebar();
    static void DoActionInFloatingBall();

    static void SyncFwWindowInfo(uint32_t windowId, const FloatViewWindowInfo& windowInfo);
    static void SyncFwLimits(uint32_t windowId, const FloatViewLimits& limits);
private:
    static sptr<FloatViewController> GetActiveController() { return activeController_; }
    // controller in use
    static sptr<FloatViewController> activeController_;
};
} // namespace Rosen
} // namespace OHOS
#endif