/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "window_focus.h"
// #include "window_helper.h"
#include "wm_common.h"

namespace OHOS {
namespace Rosen {
namespace {
// constexpr uint32_t SYSTEM_BAR_PROPERTY_MAX_NUM = 2;
// constexpr uint32_t TOUCH_HOT_AREA_MAX_NUM = 50;
}

#define CHECK_DISPLAY_ID_RETURN(displayId)                              \
    do {                                                                \
        if (displayId == DISPLAY_ID_INVALID) {                          \
            TLOGE(WmsLogTag::WMS_FOCUS, "display id is invalid.");      \
            return WSError::WS_ERROR_INVALID_PARAM;                     \
        }                                                               \
    } while (false)                                                     \

#define CHECK_DISPLAY_ID_RETURN(displayId, ret)                         \
    do {                                                                \
        if (displayId == DISPLAY_ID_INVALID) {                          \
            TLOGE(WmsLogTag::WMS_FOCUS, "display id is invalid.");      \
            return ret;                                                 \
        }                                                               \
    } while (false)                                                     \

WSError WindowFocus::AddWindowFocus(DisplayId displayId) const
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d", displayId);

    CHECK_DISPLAY_ID_RETURN(displayId);
    std::shared_lock<std::shared_mutex> lock(windowFocusMutex_);
    windowFocusMap_.insert(std::make_pair(displayId, WindowFocusState{}));
    return  WSError::WS_OK;;
}

int32_t WindowFocus::GetFocusedSessionId(DisplayId displayId) const
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d", displayId);

    CHECK_DISPLAY_ID_RETURN(displayId, INVALID_SESSION_ID);
    std::shared_lock<std::shared_mutex> lock(windowFocusMutex_);
    WindowFocusState windowFocusState = GetWindowFocusStateInner(displayId);
    if(windowFocusState == nullptr) {
        TLOGE("Not found focus state with displayId: %{public}d", displayId);
        return WSError::WS_ERROR_NULLPTR;
    }
    return windowFocusState.focusedSessionId_;
}

WindowFocusState WindowFocus::GetWindowFocusState(DisplayId displayId) const
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d", displayId);

    CHECK_DISPLAY_ID_RETURN(displayId, nullptr);
    std::shared_lock<std::shared_mutex> lock(windowFocusMutex_);
    WindowFocusState windowFocusState = GetWindowFocusStateInner(displayId);
    return windowFocusState;
}

WindowFocusState WindowFocus::GetWindowFocusStateInner(DisplayId displayId)
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d", displayId);

    std::shared_lock<std::shared_mutex> lock(windowFocusMutex_);
    // 优化, 主屏幕直接返回
    if(displayId == DEFAULT_DISPLAY_ID) {
        return windowFocusMap_[DEFAULT_DISPLAY_ID];
    }
    auto iter = windowFocusMap_.find(displayId);
    if (iter == windowFocusMap_.end() || iter->second == nullptr) {
        TLOGE("Not found focus state with displayId: %{public}d", displayId);
        return nullptr;
    }
    return iter->second;
}

std::vector<std::pair<DisplayId, int32_t>> WindowFocus::GetAllFocusedSessionList() const
{
    TLOGI(WmsLogTag::WMS_FOCUS, "in");

    unordered_map<DisplayId, WindowFocusState> windowFocusMapCopy;
    {
        std::shared_lock<std::shared_mutex> lock(windowFocusMutex_);
        sceneSessionMapCopy = windowFocusMap_;
    }

    std::vector<std::pair<DisplayId, int32_t>> allWindowFocus;
    for (const auto& elem : windowFocusMapCopy) {
        auto curWindowFocusState = elem.second;
        if (curWindowFocusState == nullptr) {
            TLOGE("Not found focus state");
            continue;
        }
        allWindowFocus.emplace_pack(std::make_pair(elem.first, curWindowFocusState.focusedSessionId_));
    }

    TLOGI(WmsLogTag::WMS_SUB, "success, list size: %{public}d", allWindowFocus.size());
    return allWindowFocus;
}

WSError WindowFocus::UpdateFocusedSessionId(DisplayId displayId, int32_t persistentId)
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d, persistentId: %{public}d", displayId, persistentId);

    CHECK_DISPLAY_ID_RETURN(displayId);
    std::unique_lock<std::shared_mutex> lock(windowFocusMutex_);
    WindowFocusState windowFocusState = GetWindowFocusStateInner(displayId);
    if(windowFocusState == nullptr) {
        TLOGE("Not found focus state with displayId: %{public}d", displayId);
        return WSError::WS_ERROR_NULLPTR;
    }
    return windowFocusState.UpdateFocusedSession(persistentId);
}

WSError WindowFocus::UpdateFocusedAppSessionId(DisplayId displayId, int32_t persistentId)
{
    TLOGI(WmsLogTag::WMS_FOCUS, "displayId: %{public}d", displayId);

    CHECK_DISPLAY_ID_RETURN(displayId);
    std::unique_lock<std::shared_mutex> lock(windowFocusMutex_);
    WindowFocusState windowFocusState = GetWindowFocusStateInner(displayId);
    if(windowFocusState == nullptr) {
        TLOGE("Not found focus state with displayId: %{public}d", displayId);
        return WSError::WS_ERROR_NULLPTR;
    }
    return windowFocusState.UpdateFocusedAppSessionId(persistentId);
}
}
}
