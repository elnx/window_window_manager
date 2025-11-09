/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "string_util.h"

namespace OHOS {
namespace Rosen {
std::string StringUtil::Trim(std::string s)
{
    if (!s.empty()) {
        s.erase(0, s.find_first_not_of(" "));
        s.erase(s.find_last_not_of(" ") + 1);
    }
    return s;
}

template<typename T>
constexpr bool StringUtil::CanToString()
{
    if (std::is_same<T, uint64_t>::value ||
        std::is_same<T, int64_t>::value ||
        std::is_same<T, uint32_t>::value ||
        std::is_same<T, int32_t>::value || 
        std::is_same<T, bool>::value) {
        return true;
    }
    return false;
}

template<typename T>
std::string StringUtil::VectorToString(const std::vector<T>& vec)
{
    std::string str = "[ ";
    if (!CanToString<T>()) {
        return NOT_TOSTRING_SUPPORTED;
    }
    for (auto item : vec) {
        str = str + std::to_string(item) + " ";
    }
    str += "]";
    return str;
}

} // namespace Rosen
} // namespace OHOS