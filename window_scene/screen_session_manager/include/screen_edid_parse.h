/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef SCREEN_EDID_PARSE_H
#define SCREEN_EDID_PARSE_H

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

#include <dlfcn.h>
#include <unistd.h>

#include "window_manager_hilog.h"
#include "dm_common.h"
#include "transaction/rs_interfaces.h"

namespace OHOS {
namespace Rosen {
#if (defined(__aarch64__) || defined(__x86_64__))
const std::string EDID_PARSE_SO_PATH = "/vendor/lib64/chipsetsdk/libedid_parse.z.so";
#else
const std::string EDID_PARSE_SO_PATH = "/vendor/lib/chipsetsdk/libedid_parse.z.so";
#endif

class RSInterfaces;

typedef struct MultiScreenInfo {
    bool isExtendMain;
    MultiScreenMode multiScreenMode;
    MultiScreenPositionOptions mainScreenOption;
    MultiScreenPositionOptions secondaryScreenOption;
} MultiScreenInfo;

typedef struct baseEdid {
    std::string modelName;
    std::string manufacturerName;
    std::string displayProductName;
    std::string asciiText;
    std::string displayProductSerialNumber;
    uint8_t edid_minor;
    uint8_t weekOfManufactureOrModelYearFlag;
    uint16_t yearOfManufactureOrModelYear;
    uint16_t productCode;
    uint32_t serialNumber;
    int32_t hScreenSize;  // Horizontal Screen Size in cm.
    int32_t vScreenSize;
    uint8_t bitsPerPrimaryColor;
    uint8_t videoInputType;
    uint8_t gamma;
    uint8_t feature;
    uint8_t colorCharacteristics[10];
    uint8_t extensionFlag;
    uint8_t checkSum;
} baseEdid;

using ParseEdidFunc = int32_t (*)(const uint8_t*, const uint32_t, struct baseEdid*);

bool LoadEdidPlugin(void);
void UnloadEdidPlugin(void);
bool GetEdid(ScreenId screenId, baseEdid &edid);
int32_t GetEdidCheckCode(const std::vector<uint8_t>& edidData);
}
}
#endif /* SCREEN_EDID_PARSE_H */