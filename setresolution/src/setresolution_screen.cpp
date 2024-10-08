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

#include <iostream>

#include "dm_common.h"
#include "parameters.h"
#include "screen_manager.h"
#include "setresolution_utils.h"

using namespace OHOS;
using namespace OHOS::Rosen;
using OHOS::system::GetIntParameter;

// ENG mode
constexpr int32_t DEBUG_ON_DEFAULT = 0;
static const std::string ENG_PARAMETER = "const.debuggable";
static const bool IS_ENG_MODE = static_cast<bool>(GetIntParameter(ENG_PARAMETER, DEBUG_ON_DEFAULT));

int main(int argc, char *argv[])
{

    std::vector<sptr<Rosen::Screen>> screens;
    Rosen::ScreenManager::GetInstance().GetAllScreens(screens);
    if (screens.size() == 0) {
        return 0;
    }
    Rotation r =screens[0]->GetRotation();
    if(r == Rotation::ROTATION_0 || r==Rotation::ROTATION_180){
        screens[0]->SetOrientation(Orientation::HORIZONTAL);
    }else{
        screens[0]->SetOrientation(Orientation::VERTICAL);
    }

    std::cout<< "SetResolution successful!" << std::endl;
    return 0;
}