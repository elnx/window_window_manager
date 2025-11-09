// kits\napi\window_runtime\window_manager_napi\window_manager_module.cpp

#include "js_window_manager.h"

static napi_module g_winManagerModule = {
    .nm_filename = "module/libwindow_napi.so/window.js",
    .nm_register_func = OHOS::Rosen::JsWindowManagerInit,
    .nm_modname = "window",
};

extern "C" __attribute__((constructor)) void NAPI_application_windowmanager_AutoRegister()
{
    napi_module_register(&g_winManagerModule);
}
