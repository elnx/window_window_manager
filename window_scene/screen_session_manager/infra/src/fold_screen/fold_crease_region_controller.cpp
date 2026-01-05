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

#include "fold_crease_region_controller.h"
#include <parameters.h>
#include "screen_session_manager.h"
#include "fold_screen_state_internel.h"
#include "rs_adapter.h"
#include "sensor_agent.h"
#include "sensor_agent_type.h"

#include "window_manager_hilog.h"

namespace OHOS::Rosen::DMS {
namespace {
const ScreenId SCREEN_ID_FULL = 0;
const ScreenId SCREEN_ID_MAIN = 5;
constexpr int32_t FOLD_CREASE_RECT_SIZE = 4; //numbers of parameter on the current device is 4
const std::string g_FoldScreenRect = system::GetParameter("const.display.foldscreen.crease_region", "");
const std::string FOLD_CREASE_DELIMITER = ",;";

const int32_t RECT_POS_X_INDEX = 0;
const int32_t RECT_POS_Y_INDEX = 1;
const int32_t RECT_POS_WIDTH_INDEX = 2;
const int32_t RECT_POS_HEIGHT_INDEX = 3;
} // namespace

WM_IMPLEMENT_SINGLE_INSTANCE(FoldCreaseRegionController)

FoldCreaseRegionController::FoldCreaseRegionController() {}

sptr<FoldCreaseRegion> FoldCreaseRegionController::GetCurrentFoldCreaseRegion()
{
    TLOGI(WmsLogTag::DMS, "GetCurrentFoldCreaseRegion");
    if (!isInitModeCreaseRegion.load()) {
        InitModeCreaseRegion();
    }
    if (currentFoldCreaseRegion_ == nullptr) {
        FoldDisplayMode displayMode = FoldDisplayMode::FULL;
        sptr<ScreenSession> screenSession = ScreenSessionManager::GetInstance().GetScreenSession(SCREEN_ID_FULL);
        if (screenSession == nullptr) {
            TLOGE(WmsLogTag::DMS, "screenSession is null");
            return currentFoldCreaseRegion_;
        }
        Rotation deviceRotation = Rotation::ROTATION_90;
        screenSession->AddRotationCorrection(deviceRotation, displayMode);
        std::vector<DMRect> rects = GetCreaseRegionRects(SCREEN_ID_FULL, displayMode, deviceRotation);
        currentFoldCreaseRegion_ = new FoldCreaseRegion(SCREEN_ID_FULL, rects);
    }
    return currentFoldCreaseRegion_;
}

FoldCreaseRegion FoldCreaseRegionController::GetLiveCreaseRegion()
{
    TLOGI(WmsLogTag::DMS, "enter");
    FoldDisplayMode displayMode = ScreenSessionManager::GetInstance().GetFoldDisplayMode();
    if (displayMode == FoldDisplayMode::UNKNOWN || displayMode == FoldDisplayMode::MAIN) {
        return FoldCreaseRegion(0, {});
    }
    if (!isInitModeCreaseRegion.load()) {
        InitModeCreaseRegion();
    }
    sptr<ScreenSession> screenSession = ScreenSessionManager::GetInstance().GetScreenSession(SCREEN_ID_FULL);
    if (screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "screenSession is null");
        return FoldCreaseRegion(0, {});
    }
    Rotation deviceRotation = screenSession->GetScreenProperty().GetDeviceRotation();
    std::vector<DMRect> curRects = GetCreaseRegionRects(SCREEN_ID_FULL, displayMode, deviceRotation);
    return FoldCreaseRegion(0, curRects);
}

std::vector<DMRect> FoldCreaseRegionController::GetCreaseRegionRects(ScreenId screenId,
    FoldDisplayMode displayMode, Rotation deviceRotation)
{
    sptr<ScreenSession> screenSession = ScreenSessionManager::GetInstance().GetScreenSession(screenId);
    if (screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "screenSession is null");
        return {};
    }
    deviceRotation = ScreenSessionManager::GetInstance().RemoveRotationCorrection(deviceRotation);
    auto width = screenSession->GetScreenProperty().GetBounds().rect_.width_;
    auto height = screenSession->GetScreenProperty().GetBounds().rect_.height_;
    if (deviceRotation == Rotation::ROTATION_90 || deviceRotation == Rotation::ROTATION_270) {
        std::swap(width, height);
    }
    std::shared_lock<std::shared_mutex> lock(creaseRegionMutex_);
    return RotateRectArray(displayModeRects_[displayMode], width, height, deviceRotation);
}

void FoldCreaseRegionController::GetAllCreaseRegion(std::vector<FoldCreaseRegionItem>& foldCreaseRegionItems)
{
    if (!isInitModeCreaseRegion.load()) {
        InitModeCreaseRegion();
    }
    GetAllCreaseRegionByDisplayMode(FoldDisplayMode::MAIN, SCREEN_ID_FULL, foldCreaseRegionItems);
    GetAllCreaseRegionByDisplayMode(FoldDisplayMode::FULL, SCREEN_ID_FULL, foldCreaseRegionItems);
}

void FoldCreaseRegionController::GetAllCreaseRegionByDisplayMode(FoldDisplayMode displayMode, ScreenId screenId,
    std::vector<FoldCreaseRegionItem>& foldCreaseRegionItems)
{
    sptr<ScreenSession> screenSession = ScreenSessionManager::GetInstance().GetScreenSession(screenId);
    if (screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "screenSession is null");
        return;
    }
    GetCreaseRegionByOrientation(screenSession, displayMode, DisplayOrientation::PORTRAIT, foldCreaseRegionItems);
    GetCreaseRegionByOrientation(screenSession, displayMode, DisplayOrientation::LANDSCAPE, foldCreaseRegionItems);
    GetCreaseRegionByOrientation(screenSession, displayMode,
        DisplayOrientation::PORTRAIT_INVERTED, foldCreaseRegionItems);
    GetCreaseRegionByOrientation(screenSession, displayMode,
        DisplayOrientation::LANDSCAPE_INVERTED, foldCreaseRegionItems);
}

void FoldCreaseRegionController::GetCreaseRegionByOrientation(const sptr<ScreenSession>& screenSession,
    FoldDisplayMode displayMode, DisplayOrientation orientation,
    std::vector<FoldCreaseRegionItem>& foldCreaseRegionItems)
{
    if (screenSession == nullptr) {
        TLOGE(WmsLogTag::DMS, "screenSession is null");
        return;
    }
    RRect boundsInRotationZero = screenSession->CalcBoundsInRotationZero(displayMode);
    Rotation rotation = screenSession->CalcRotationByDeviceOrientation(
        orientation, displayMode, boundsInRotationZero);
    std::vector<DMRect> curRects = GetCreaseRegionRects(screenSession->GetScreenId(), displayMode, rotation);
    if (curRects.size() > 0) {
        FoldCreaseRegionItem creaseItem{orientation, displayMode,
            FoldCreaseRegion(screenSession->GetDisplayId(), curRects)};
        foldCreaseRegionItems.push_back(creaseItem);
    }
}

void FoldCreaseRegionController::InitModeCreaseRegion()
{
    std::unique_lock<std::shared_mutex> lock(creaseRegionMutex_);
    auto curFoldScreenRect = system::GetParameter("const.display.foldscreen.crease_region", "");
    std::vector<int32_t> foldRect = FoldScreenStateInternel::StringFoldRectSplitToInt(curFoldScreenRect,
        FOLD_CREASE_DELIMITER);
    TLOGI(WmsLogTag::DMS, "FoldScreenRect:%{public}s, ", curFoldScreenRect.c_str());
    if (foldRect.size() != FOLD_CREASE_RECT_SIZE) {
        TLOGE(WmsLogTag::DMS, "foldRect is invalid");
        return;
    }
    std::vector<DMRect> allRect = ConvertToRectList(foldRect);
    std::ostringstream oss;
    printAllRects(allRect, oss);
    TLOGI(WmsLogTag::DMS, "printAllRects:%{public}s, ", oss.str().c_str());
    GetDisplayModeRectMap(allRect);
}
 
void FoldCreaseRegionController::GetDisplayModeRectMap(const std::vector<DMRect>& allRect)
{
    std::vector<DMRect> fullRects;
    DMRect fullModeRect = allRect[0];
    fullRects.emplace_back(fullModeRect);
    displayModeRects_[FoldDisplayMode::FULL] = fullRects;
    displayModeRects_[FoldDisplayMode::COORDINATION] = fullRects;
    std::vector<DMRect> mainRects;
    displayModeRects_[FoldDisplayMode::MAIN] = mainRects;
    isInitModeCreaseRegion.store(true);
}
 
std::vector<DMRect> FoldCreaseRegionController::ConvertToRectList(const std::vector<int32_t>& input)
{
    std::vector<DMRect> result;
    if (input.size() % FOLD_CREASE_RECT_SIZE != 0) {
        TLOGE(WmsLogTag::DMS, "error rect size");
        return result;
    }
    for (size_t i = 0; i < input.size(); i += FOLD_CREASE_RECT_SIZE) {
        DMRect rect;
        rect.posX_ = input[i + RECT_POS_X_INDEX];
        rect.posY_ = input[i + RECT_POS_Y_INDEX];
        if (input[i + RECT_POS_WIDTH_INDEX] < 0 || input[i + RECT_POS_HEIGHT_INDEX] < 0) {
            TLOGE(WmsLogTag::DMS, "error format num");
            return result;
        }
        rect.width_ = static_cast<uint32_t>(input[i + RECT_POS_WIDTH_INDEX]);
        rect.height_ = static_cast<uint32_t>(input[i + RECT_POS_HEIGHT_INDEX]);
        result.emplace_back(rect);
    }
 
    return result;
}
 
/**
 * @brief 单个矩形旋转（基于显示方向，坐标系统随方向重置）
 * @param originalRect 原始矩形（PORTRAIT方向，即0度时的参数）
 * @param portraitWidth 原始竖屏（PORTRAIT）时的父容器宽度（0度父容器宽）
 * @param portraitHeight 原始竖屏（PORTRAIT）时的父容器高度（0度父容器高）
 * @param targetOrientation 目标显示方向（要旋转到的方向）
 * @return 目标方向下的矩形（基于目标方向的左上角0,0坐标系统）
 * @throws std::invalid_argument 输入参数无效时抛出异常
 */
DMRect FoldCreaseRegionController::RotateSingleRect(const DMRect& originalRect, 
    uint32_t portraitWidth, uint32_t portraitHeight, Rotation targetRotation) {
    if (portraitWidth == 0 || portraitHeight == 0) {
        TLOGW(WmsLogTag::DMS, "[RotateRect Error] Portrait width or height cannot be zero.");
        return {};
    }
    if (originalRect.width_ == 0 || originalRect.height_ == 0) {
        TLOGW(WmsLogTag::DMS, "[RotateRect Error] Original rect width or height cannot be zero.");
        return {};
    }
 
    const int32_t originalPosX = originalRect.posX_;
    const int32_t originalPosY = originalRect.posY_;
    const uint32_t originalWidth = originalRect.width_;
    const uint32_t originalHeight = originalRect.height_;
    const uint32_t portraitParentWidth = portraitWidth;
    const uint32_t portraitParentHeight = portraitHeight;
 
    int32_t newPosX = 0;
    int32_t newPosY = 0;
    uint32_t newWidth = 0;
    uint32_t newHeight = 0;
 
    switch (targetRotation) {
        case Rotation::ROTATION_0:
            newPosX = originalPosX;
            newPosY = originalPosY;
            newWidth = originalWidth;
            newHeight = originalHeight;
            break;
 
        case Rotation::ROTATION_90:
            newPosX = static_cast<int32_t>(portraitParentHeight - originalPosY - originalHeight);
            newPosY = originalPosX;
            newWidth = originalHeight;
            newHeight = originalWidth;
            break;
 
        case Rotation::ROTATION_180:
            newPosX = static_cast<int32_t>(portraitParentWidth - originalPosX - originalWidth);
            newPosY = static_cast<int32_t>(portraitParentHeight - originalPosY - originalHeight);
            newWidth = originalWidth;
            newHeight = originalHeight;
            break;
 
        case Rotation::ROTATION_270:
            newPosX = originalPosY;
            newPosY = static_cast<int32_t>(portraitParentWidth - originalPosX - originalWidth);
            newWidth = originalHeight;
            newHeight = originalWidth;
            break;
 
        default:
            TLOGW(WmsLogTag::DMS, "[RotateRect Error] Invalid target orientation."); 
            return {};
    }
    return {newPosX, newPosY, newWidth, newHeight};
}
 
/**
 * @brief 矩形数组批量旋转（基于显示方向）
 * @param originalRects 原始矩形数组（Portrait方向）
 * @param portraitWidth 原始竖屏父容器宽度
 * @param portraitHeight 原始竖屏父容器高度
 * @param targetOrientation 目标显示方向
 * @return 目标方向下的矩形数组：失败的矩形将是空矩形（width_=0且height_=0）
 */
std::vector<DMRect> FoldCreaseRegionController::RotateRectArray(const std::vector<DMRect>& originalRects,
    uint32_t portraitWidth, uint32_t portraitHeight, Rotation targetRotation) {
    std::vector<DMRect> rotatedRects;
    rotatedRects.reserve(originalRects.size());
 
    for (const auto& currentRect : originalRects) {
        rotatedRects.emplace_back(RotateSingleRect(currentRect, portraitWidth, portraitHeight, targetRotation));
    }
 
    return rotatedRects;
}
 
void FoldCreaseRegionController::printAllRects(const std::vector<DMRect>& allRects,
                   std::ostringstream& oss,
                   const std::string& title) {
    oss << "===== " << title << " =====\n";
    oss << "Total Rect Count: " << allRects.size() << "\n\n";
    if (allRects.empty()) {
        oss << "  No rectangles to display\n";
    } else {
        for (size_t i = 0; i < allRects.size(); ++i) {
            const auto& rect = allRects[i];
            oss << "Rect [" << (i + 1) << "]: "
                << "posX=" << rect.posX_ << ", "
                << "posY=" << rect.posY_ << ", "
                << "width=" << rect.width_ << ", "
                << "height=" << rect.height_ << "\n";
        }
    }
    oss << "===============================\n";
}
} // namespace OHOS::Rosen