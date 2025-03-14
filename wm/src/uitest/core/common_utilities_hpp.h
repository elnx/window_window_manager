/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef COMMON_UTILITIES_HPP
#define COMMON_UTILITIES_HPP

#include <array>
#include <chrono>
#include <string_view>

#ifdef __OHOS__
#include "hilog/log.h"
#endif

#define FORCE_INLINE __attribute__((always_inline)) inline

namespace OHOS::uitest {
    using CStr = const char *;
    constexpr size_t INDEX_ZERO = 0;
    constexpr size_t INDEX_ONE = 1;
    constexpr size_t INDEX_TWO = 2;
    constexpr size_t INDEX_THREE = 3;
    constexpr size_t INDEX_FOUR = 4;
    constexpr size_t INDEX_FIVE = 5;
    constexpr size_t INDEX_SIX = 6;
    constexpr size_t INDEX_SEVEN = 7;
    constexpr size_t INDEX_EIGHT = 8;
    constexpr size_t INDEX_NINE = 9;
    constexpr int32_t ZERO = 0;
    constexpr int32_t ONE = 1;
    constexpr int32_t TWO = 2;
    constexpr int32_t THREE = 3;
    constexpr int32_t FOUR = 4;
    constexpr int32_t FIVE = 5;
    constexpr int32_t SIX = 6;
    constexpr int32_t SEVEN = 7;
    constexpr int32_t EIGHT = 8;

    /**Get current time millisecond.*/
    inline uint64_t GetCurrentMillisecond()
    {
        using namespace std::chrono;
        return time_point_cast<milliseconds>(steady_clock::now()).time_since_epoch().count();
    }

    /**Get current time microseconds.*/
    inline uint64_t GetCurrentMicroseconds()
    {
        using namespace std::chrono;
        return time_point_cast<microseconds>(steady_clock::now()).time_since_epoch().count();
    }

    // log tag length limit
    constexpr uint8_t MAX_LOG_TAG_LEN = 64;

    /**Generates log-tag by fileName and lineNumber, must be 'constexpr' to ensure the efficiency of Logger.*/
    constexpr std::array<char, MAX_LOG_TAG_LEN> GenLogTag(std::string_view fp, std::string_view func)
    {
        constexpr uint8_t MAX_CONTENT_LEN = MAX_LOG_TAG_LEN - 1;
        std::array<char, MAX_LOG_TAG_LEN> chars = {0};
        size_t pos = fp.find_last_of('/');
        if (pos == std::string_view::npos) {
            pos = 0;
        }
        uint8_t writeCursor = 0;
        chars[writeCursor++] = '[';
        for (size_t offSet = pos + 1; offSet < fp.length() && writeCursor < MAX_CONTENT_LEN; offSet++) {
            chars[writeCursor++] = fp[offSet];
        }
        if (writeCursor < MAX_CONTENT_LEN) {
            chars[writeCursor++] = ':';
        }
        if (writeCursor < MAX_CONTENT_LEN) {
            chars[writeCursor++] = '(';
        }
        for (size_t offSet = 0; offSet < func.length() && writeCursor < MAX_CONTENT_LEN; offSet++) {
            chars[writeCursor++] = func[offSet];
        }
        if (writeCursor < MAX_CONTENT_LEN) {
            chars[writeCursor++] = ')';
        }
        if (writeCursor < MAX_CONTENT_LEN) {
            chars[writeCursor++] = ']';
        }
        // record the actual tag-length in the end byte
        chars[MAX_CONTENT_LEN] = writeCursor;
        return chars;
    }

    // log level
    enum LogRank : uint8_t {
        DEBUG = 3, INFO = 4, WARN = 5, ERROR = 6
    };

#ifdef __OHOS__
#ifndef LOG_TAG
#define LOG_TAG "UiTestKit"
#endif
#undef LOG_DOMAIN
#define LOG_DOMAIN 0xD003100
// print pretty log with pretty format, auto-generate tag by fileName and functionName at compile time
#define LOG(LEVEL, FMT, VARS...) do { \
    static constexpr auto tagChars= GenLogTag(__FILE__, __FUNCTION__); \
    static constexpr int8_t tagLen = tagChars[MAX_LOG_TAG_LEN - 1];   \
    if constexpr (tagLen > 0) { \
        auto tag = std::string_view(tagChars.data(), tagLen); \
        static constexpr LogType type = LogType::LOG_CORE; \
        HILOG_##LEVEL(type, "%{public}s " FMT, tag.data(), ##VARS); \
    } \
}while (0)
#else
// nop logger
#define LOG(LEVEL, FMT, VARS...) do {}while (0)
#endif

// print debug log
#define LOG_D(FMT, VARS...) LOG(DEBUG, FMT, ##VARS)
// print info log
#define LOG_I(FMT, VARS...) LOG(INFO, FMT, ##VARS)
// print warning log
#define LOG_W(FMT, VARS...) LOG(WARN, FMT, ##VARS)
// print error log
#define LOG_E(FMT, VARS...) LOG(ERROR, FMT, ##VARS)
}

#define DCHECK(cond) \
do { \
    if (!(cond)) { \
        LOG_E("DCHECK FAILED, %{public}s %{public}d: %{public}s", __FILE__, __LINE__, #cond); \
        _Exit(0); \
    } \
} while (0)

enum class WmsLogTag : uint8_t {
    DEFAULT = 0,               // C04200
    DMS,                       // C04201
    WMS_MAIN,                  // C04202
    WMS_SUB,                   // C04203
    WMS_SCB,                   // C04204
    WMS_DIALOG,                // C04205
    WMS_SYSTEM,                // C04206
    WMS_FOCUS,                 // C04207
    WMS_LAYOUT,                // C04208
    WMS_IMMS,                  // C04209
    WMS_LIFE,                  // C0420A
    WMS_KEYBOARD,              // C0420B
    WMS_EVENT,                 // C0420C
    WMS_UIEXT,                 // C0420D
    WMS_PIP,                   // C0420E
    WMS_RECOVER,               // C0420F
    WMS_MULTI_USER,            // C04210
    WMS_TOAST,                 // C04211
    WMS_MULTI_WINDOW,          // C04212
    WMS_INPUT_KEY_FLOW,        // C04213
    WMS_PIPELINE,              // C04214
    WMS_HIERARCHY,             // C04215
    WMS_PATTERN,               // C04216
    WMS_ATTRIBUTE,             // C04217
    WMS_PC,                    // C04218
    WMS_DECOR,                 // C04219
    WMS_LAYOUT_PC,             // C0421A
    WMS_STARTUP_PAGE,          // C0421B
    WMS_COMPAT,                // C0421C
    END = 256,                 // Last one, do not use
};

const std::unordered_map<WmsLogTag, const char *> DOMAIN_CONTENTS_MAP = {
    { WmsLogTag::DEFAULT, "WMS" },
    { WmsLogTag::DMS, "DMS" },
    { WmsLogTag::WMS_MAIN, "WMSMain" },
    { WmsLogTag::WMS_SUB, "WMSSub" },
    { WmsLogTag::WMS_SCB, "WMSScb" },
    { WmsLogTag::WMS_DIALOG, "WMSDialog" },
    { WmsLogTag::WMS_SYSTEM, "WMSSystem" },
    { WmsLogTag::WMS_FOCUS, "WMSFocus" },
    { WmsLogTag::WMS_LAYOUT, "WMSLayout" },
    { WmsLogTag::WMS_IMMS, "WMSImms" },
    { WmsLogTag::WMS_LIFE, "WMSLife" },
    { WmsLogTag::WMS_KEYBOARD, "WMSKeyboard" },
    { WmsLogTag::WMS_EVENT, "WMSEvent" },
    { WmsLogTag::WMS_UIEXT, "WMSUiext" },
    { WmsLogTag::WMS_PIP, "WMSPiP" },
    { WmsLogTag::WMS_RECOVER, "WMSRecover" },
    { WmsLogTag::WMS_MULTI_USER, "WMSMultiUser" },
    { WmsLogTag::WMS_TOAST, "WMSToast" },
    { WmsLogTag::WMS_MULTI_WINDOW, "WMSMultiWindow" },
    { WmsLogTag::WMS_INPUT_KEY_FLOW, "InputKeyFlow" },
    { WmsLogTag::WMS_PIPELINE, "WMSPipeLine" },
    { WmsLogTag::WMS_HIERARCHY, "WMSHierarchy" },
    { WmsLogTag::WMS_PATTERN, "WMSPattern" },
    { WmsLogTag::WMS_ATTRIBUTE, "WMSAttribute" },
    { WmsLogTag::WMS_PC, "WMSPc" },
    { WmsLogTag::WMS_DECOR, "WMSDecor" },
    { WmsLogTag::WMS_LAYOUT_PC, "WMSLayoutPc" },
    { WmsLogTag::WMS_STARTUP_PAGE, "WMSStartupPage" },
    { WmsLogTag::WMS_COMPAT, "WMSCompat" },
};
constexpr unsigned int HILOG_DOMAIN_WINDOW = 0xD004200;

#define C_W_FUNC __func__

#ifdef IS_RELEASE_VERSION
#define WMS_FILE_NAME ""
#else
#define WMS_FILE_NAME (__builtin_strrchr(__FILE_NAME__, '/') ?   \
                       __builtin_strrchr(__FILE_NAME__, '/') + 1 : __FILE_NAME__)
#endif

#define FMT_PREFIX "[%{public}s] %{public}s: "

#define FMT_PREFIX_NO_FUNC "[%{public}s]: "

#define PRINT_TLOG(level, tag, ...)                                                                     \
    do {                                                                                                \
        uint32_t hilogDomain = HILOG_DOMAIN_WINDOW + static_cast<uint32_t>(tag);                        \
        const char *domainContent = DOMAIN_CONTENTS_MAP.count(tag) ? DOMAIN_CONTENTS_MAP.at(tag) : "";  \
        HILOG_IMPL(LOG_CORE, level, hilogDomain, domainContent, ##__VA_ARGS__);                         \
    } while (0)

#define TLOGI(tag, fmt, ...) \
PRINT_TLOG(LOG_INFO, tag, FMT_PREFIX fmt, WMS_FILE_NAME, C_W_FUNC, ##__VA_ARGS__)
#define TLOGW(tag, fmt, ...) \
PRINT_TLOG(LOG_WARN, tag, FMT_PREFIX fmt, WMS_FILE_NAME, C_W_FUNC, ##__VA_ARGS__)
#define TLOGE(tag, fmt, ...) \
PRINT_TLOG(LOG_ERROR, tag, FMT_PREFIX fmt, WMS_FILE_NAME, C_W_FUNC, ##__VA_ARGS__)

#endif