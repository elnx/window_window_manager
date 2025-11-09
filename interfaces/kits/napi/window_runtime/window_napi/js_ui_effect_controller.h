// kits\napi\window_runtime\window_napi\js_ui_effect_controller.h

#ifndef OHOS_JS_UI_EFFECT_CONTROLLER_H
#define OHOS_JS_UI_EFFECT_CONTROLLER_H
#include "js_runtime_utils.h"
#include "ui_effect_controller_client.h"
#include "ui_effect_controller_proxy.h"

namespace OHOS::Rosen {
class JsUIEffectController final {
public:
    static napi_status CreateJsObject(napi_env env, JsUIEffectController* filter, napi_value& obj);
    static void Finalizer(napi_env env, void* data, void* hint);
    static void BindNativeFunctions(napi_env env, napi_value object, const char* moduleName);
    static napi_value SetParams(napi_env env, napi_callback_info info);
    static napi_value AnimateTo(napi_env env, napi_callback_info info);
    JsUIEffectController();
    ~JsUIEffectController();
    WMError Init();

private:
    napi_value OnSetParams(napi_env env, napi_callback_info info);
    WMError InitClientAndServer();
    napi_value OnAnimateTo(napi_env env, napi_callback_info info);
    sptr<UIEffectControllerClient> client_;
    sptr<IUIEffectController> server_;
};
}
#endif