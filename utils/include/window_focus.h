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

#ifndef OHOS_ROSEN_WINDOW_FOCUS_H
#define OHOS_ROSEN_WINDOW_FOCUS_H

#include <string>
#include <unordered_map>

#include "dm_common.h"
#include "wm_common_inner.h"

namespace OHOS {
namespace Rosen {
constexpr DisplayId DEFAULT_DISPLAY_ID = 0;


/**
 * @struct FocusState
 *
 * @brief  Window focus state of a screen
 */
struct WindowFocusState
{
    int32_t focusedSessionId_ = INVALID_SESSION_ID;
    int32_t lastFocusedSessionId_ = INVALID_SESSION_ID;
    int32_t lastFocusedAppSessionId_ = INVALID_SESSION_ID;

    WSError UpdateFocusedSessionId(int32_t persistentId)
    {
        TLOGI(WmsLogTag::WMS_FOCUS, "focusedId change: %{public}d -> %{public}d", focusedSessionId_, persistentId);
        if (focusedSessionId_ == persistentId) {
            TLOGI(WmsLogTag::WMS_FOCUS, "Focus scene not change, id: %{public}d", focusedSessionId_);
            return WSError::WS_DO_NOTHING;
        }
        lastFocusedSessionId_ = focusedSessionId_;
        focusedSessionId_ = persistentId;
        return WSError::WS_OK;
    }

    WSError UpdateFocusedAppSessionId(int32_t persistentId)
    {
        lastFocusedAppSessionId_ = persistentId;
        return WSError::WS_OK;
    }
};

class WindowFocus {
public:
    WindowFocus() = default;
    ~WindowFocus() = default;

    WSError AddWindowFocus(DisplayId displayId);
    int32_t GetFocusedSessionId(DisplayId displayId) const;
    WindowFocusState GetWindowFocusState(DisplayId displayId = DEFAULT_DISPLAY_ID) const;
    WindowFocusState GetWindowFocusStateInner(DisplayId displayId);
    std::vector<std::pair<DisplayId, int32_t>> GetAllFocusedSessionList() const;
    WSError UpdateFocusedSessionId(DisplayId displayId, int32_t persistentId);
    WSError UpdateFocusedAppSessionId(DisplayId displayId, int32_t persistentId);
    
private:
    static std::shared_mutex windowFocusMutex_;
    unordered_map<DisplayId, WindowFocusState> windowFocusMap_ {
        std::make_pair(DEFAULT_DISPLAY_ID, WindowFocusState{})
    };

    // todo: 存储扩展屏 display 关系？？？
};
}
}
#endif // OHOS_ROSEN_WINDOW_FOCUS_H
