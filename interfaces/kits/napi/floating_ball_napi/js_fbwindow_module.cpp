// kits\napi\floating_ball_napi\js_fbwindow_module.cpp
#include "native_engine/native_engine.h"
#include "js_fb_window_manager.h"

namespace {
static napi_module g_winManagerModule = {
    .nm_filename = nullptr,
    .nm_register_func = OHOS::Rosen::JsFbWindowManagerInit,
    .nm_modname = "window.floatingBall",
};

extern "C" __attribute__((constructor)) void NapiApplicationFbWindowAutoRegister()
{
    napi_module_register(&g_winManagerModule);
}
}