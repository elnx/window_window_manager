// kits\napi\window_runtime\window_stage_napi\window_stage_module.cpp

#include "native_engine/native_engine.h"

extern const char _binary_window_stage_js_start[];
extern const char _binary_window_stage_js_end[];
extern const char _binary_window_stage_abc_start[];
extern const char _binary_window_stage_abc_end[];

static napi_module g_winStageModule = {
    .nm_filename = "application/libwindowstage.so/window_stage.js",
    .nm_modname = "application.WindowStage",
};

extern "C" __attribute__((constructor)) void NAPI_application_WindowStage_AutoRegister()
{
    napi_module_register(&g_winStageModule);
}

extern "C" __attribute__((visibility("default")))
void NAPI_application_WindowStage_GetJSCode(const char** buf, int* bufLen)
{
    if (buf != nullptr) {
        *buf = _binary_window_stage_js_start;
    }

    if (bufLen != nullptr) {
        *bufLen = _binary_window_stage_js_end - _binary_window_stage_js_start;
    }
}

// window_stage JS register
extern "C" __attribute__((visibility("default")))
void NAPI_application_WindowStage_GetABCCode(const char** buf, int* buflen)
{
    if (buf != nullptr) {
        *buf = _binary_window_stage_abc_start;
    }
    if (buflen != nullptr) {
        *buflen = _binary_window_stage_abc_end - _binary_window_stage_abc_start;
    }
}

