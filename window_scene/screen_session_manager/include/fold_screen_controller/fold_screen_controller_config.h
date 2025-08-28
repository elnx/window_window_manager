/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

 #include "screen_scene_config.h"

namespace OHOS::Rosen {
namespace {
const float ANGLE_MIN_VALUE = float(system::GetIntParameter<int32_t>("const.dms.angle_min_value", 0));

const float HALF_FOLDED_MAX_THRESHOLD = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("halfFoldMaxThreshold", 140));
const float CLOSE_HALF_FOLDED_MIN_THRESHOLD = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("closeHalfFoldMinThreshold", 70));
const float OPEN_HALF_FOLDED_MIN_THRESHOLD = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("openHalfFoldMinThreshold", 25));
const float HALF_FOLDED_BUFFER = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("halfFoldThreshold", 10));
const float LARGER_BOUNDARY_FOR_THRESHOLD = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("largerBoundaryForThreshold", 90));

const float POSTURE_SIZE = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("postureSize", 3));
const float HALL_SIZE = static_cast<float>(ScreenSceneConfig::GetNumberConfigValue("hallSize", 2));
}
}