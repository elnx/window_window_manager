/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
#include "display_group_controller.h"

#include "window_helper.h"
#include "window_inner_manager.h"
#include "window_manager_hilog.h"
#include "window_node_container.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "DisplayGroupController"};
}

void DisplayGroupController::InitNewDisplay(DisplayId displayId)
{
    WLOGFD("DMS");
}

std::vector<sptr<WindowNode>>* DisplayGroupController::GetWindowNodesByDisplayIdAndRootType(DisplayId displayId,
                                                                                            WindowRootNodeType type)
{
    WLOGFD("DMS");
    return nullptr;
}

void DisplayGroupController::AddWindowNodeOnWindowTree(sptr<WindowNode>& node, WindowRootNodeType rootType)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateDisplayGroupWindowTree()
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessCrossNodes(DisplayId defaultDisplayId, DisplayStateChangeType type)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateWindowShowingDisplays(const sptr<WindowNode>& node)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateWindowDisplayIdIfNeeded(const sptr<WindowNode>& node)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ChangeToRectInDisplayGroup(const sptr<WindowNode>& node, DisplayId displayId)
{
    WLOGFD("DMS");
}

void DisplayGroupController::PreProcessWindowNode(const sptr<WindowNode>& node, WindowUpdateType type)
{
    WLOGFD("DMS");
}

void DisplayGroupController::PostProcessWindowNode(const sptr<WindowNode>& node)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateWindowDisplayId(const sptr<WindowNode>& node, DisplayId newDisplayId)
{
    WLOGFD("DMS");
}

void DisplayGroupController::MoveCrossNodeToTargetDisplay(const sptr<WindowNode>& node, DisplayId targetDisplayId)
{
    WLOGFD("DMS");
}

void DisplayGroupController::MoveNotCrossNodeToDefaultDisplay(const sptr<WindowNode>& node, DisplayId displayId)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessNotCrossNodesOnDestroyedDisplay(DisplayId displayId,
                                                                    std::vector<uint32_t>& windowIds)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessDisplayCreate(DisplayId defaultDisplayId, sptr<DisplayInfo> displayInfo,
                                                  const std::map<DisplayId, Rect>& displayRectMap)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessDisplayDestroy(DisplayId defaultDisplayId, sptr<DisplayInfo> displayInfo,
                                                   const std::map<DisplayId, Rect>& displayRectMap,
                                                   std::vector<uint32_t>& windowIds)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessSystemBarRotation(const sptr<WindowNode>& node,
    const std::map<DisplayId, Rect>& displayRectMap)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateNodeSizeChangeReasonWithRotation(DisplayId displayId,
    const std::map<DisplayId, Rect>& displayRectMap)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessDisplayChange(DisplayId defaultDisplayId, sptr<DisplayInfo> displayInfo,
                                                  const std::map<DisplayId, Rect>& displayRectMap,
                                                  DisplayStateChangeType type)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ProcessDisplaySizeChangeOrRotation(DisplayId defaultDisplayId, DisplayId displayId,
    const std::map<DisplayId, Rect>& displayRectMap, DisplayStateChangeType type)
{
    WLOGFD("DMS");
}

void DisplayGroupController::ClearMapOfDestroyedDisplay(DisplayId displayId)
{
    WLOGFD("DMS");
}

sptr<WindowPair> DisplayGroupController::GetWindowPairByDisplayId(DisplayId displayId)
{
    WLOGFD("DMS");
    return nullptr;
}

void DisplayGroupController::ProcessWindowPairWhenDisplayChange(bool rotateDisplay)
{
    WLOGFD("DMS");
}

void DisplayGroupController::SetSplitRatioConfig(const SplitRatioConfig& splitRatioConfig)
{
    WLOGFD("DMS");
}

void DisplayGroupController::UpdateSplitRatioPoints(DisplayId displayId)
{
    WLOGFD("DMS");
}
} // namespace Rosen
} // namespace OHOS
