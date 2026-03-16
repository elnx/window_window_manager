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
 
#ifndef OHOS_FLOAT_VIEW_CONTROLLER_H
#define OHOS_FLOAT_VIEW_CONTROLLER_H

#include <refbase.h>
#include "window.h"
#include "wm_common.h"
#include "float_view_option.h"
#include "want.h"

namespace OHOS {
namespace Rosen {
class FloatViewController : public RefBase {
public:
    FloatViewController(const FwOption &option, napi_env env);
    virtual ~FloatViewController();
    void UpdateMainWindow(const sptr<Window>& mainWindow);
    WMError StartFloatView();
    WMError StartFloatViewSingle(bool showWhenCreate = true);
    WMError StopFloatViewFromClient();
    WMError StopFloatViewFromClientSingle();
    WMError StopFloatView();
    WMError RestoreMainWindow(const std::shared_ptr<AAFwk::WantParams>& wantParams);
    WMError SetUIContext(const std::string contextUrl, const std::shared_ptr<NativeReference>& contentStorage);
    WMError SetVisibilityInApp(bool visibleInApp);
    WMError SetWindowSize(const Rect &rect);
    void SyncWindowInfo(uint32_t windowId, const FloatViewWindowInfo& windowInfo);
    void SyncLimits(uint32_t windowId, const FloatViewLimits& limits);
    FloatViewWindowInfo GetWindowInfo() const;
    sptr<Window> GetWindow() const;
    FwWindowState GetCurState();
    void ChangeState(const FwWindowState &newState);
    bool IsStateWithWindow(FwWindowState state);
    void SetBindState(bool isBind);
    bool IsBind();
    void SetBindWindowId(uint32_t windowId);
private:
    WMError StartFloatViewInner();
    WMError CreateFloatViewWindow();
    WMError SetFloatViewContext();
    WMError DestroyFloatViewWindow();
    WMError SetUIContextInner();

    wptr<FloatViewController> weakRef_ = nullptr;
    sptr<Window> window_ = nullptr;
    sptr<Window> mainWindow_ = nullptr;
    uint32_t mainWindowId_ = 0;
    uint32_t templateType_ = 0;
    FwWindowState curState_ = FwWindowState::FW_STATE_UNDEFINED;
    bool stopFromClient_ = false;
    FwOption option_;
    napi_env env_ = nullptr;
    bool bindState_ = false;
    uint32_t bindWindowId_ = INVALID_WINDOW_ID;

    class WindowLifeCycleListener : public IWindowLifeCycle {
    public:
        void AfterDestroyed() override;
    };

    sptr<IWindowLifeCycle> mainWindowLifeCycleListener_ = nullptr;

    std::mutex controllerMutex_;
    std::mutex optionMutex_;
    FloatViewWindowInfo windowInfo_ {};
};
} // namespace Rosen
} // namespace OHOS
#endif