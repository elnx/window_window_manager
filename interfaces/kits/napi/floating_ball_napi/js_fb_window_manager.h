// kits\napi\floating_ball_napi\js_fb_window_manager.h
#ifndef OHOS_JS_FB_WINDOW_MANAGER_H
#define OHOS_JS_FB_WINDOW_MANAGER_H

#include "js_runtime_utils.h"

namespace OHOS {
namespace Rosen {
napi_value JsFbWindowManagerInit(napi_env env, napi_value exportObj);
class JsFbWindowManager {
public:
    JsFbWindowManager();
    virtual ~JsFbWindowManager();
    static napi_value CreateFbController(napi_env env, napi_callback_info info);
    static void Finalizer(napi_env env, void* data, void* hint);
    static napi_value IsFbEnabled(napi_env env, napi_callback_info info);
private:
    napi_value OnCreateFbController(napi_env env, napi_callback_info info);
    napi_value NapiSendTask(napi_env env, void* contextPtr);
    napi_value OnIsFbEnabled(napi_env env, napi_callback_info info);
};
}
}
#endif // OHOS_JS_FB_WINDOW_MANAGER_H