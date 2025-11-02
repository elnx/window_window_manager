// kits\napi\floating_ball_napi\js_fb_window_controller.h

#ifndef OHOS_JS_FB_CONTROLLER_H
#define OHOS_JS_FB_CONTROLLER_H

#include <map>
#include <refbase.h>
#include "floating_ball_controller.h"
#include "wm_common.h"
#include "js_fb_window_listener.h"

namespace OHOS {
namespace Rosen {
napi_value CreateJsFbControllerObject(napi_env env, const sptr<FloatingBallController>& floatingController);
class JsFbController {
public:
    explicit JsFbController(const sptr<FloatingBallController>& floatingController);
    virtual ~JsFbController();
    static void Finalizer(napi_env env, void* data, void* hint);
    static napi_value StartFloatingBall(napi_env env, napi_callback_info info);
    static napi_value StopFloatingBall(napi_env env, napi_callback_info info);
    static napi_value RestoreMainWindow(napi_env env, napi_callback_info info);
    static napi_value UpdateFloatingBall(napi_env env, napi_callback_info info);
    static napi_value RegisterCallback(napi_env env, napi_callback_info info);
    static napi_value UnregisterCallback(napi_env env, napi_callback_info info);
    static napi_value GetFloatingBallWindowInfo(napi_env env, napi_callback_info info);

private:
    napi_value OnStartFloatingBall(napi_env env, napi_callback_info info);
    napi_value StartFloatingBallTask(napi_env env, const FbOption& option);
    napi_value OnUpdateFloatingBall(napi_env env, napi_callback_info info);
    napi_value OnStopFloatingBall(napi_env env, napi_callback_info info);
    napi_value OnRestoreMainWindow(napi_env env, napi_callback_info info);

    napi_value OnRegisterCallback(napi_env env, napi_callback_info info);
    napi_value OnUnregisterCallback(napi_env env, napi_callback_info info);

    napi_value OnGetFloatingBallWindowInfo(napi_env env, napi_callback_info info);

    bool IsCallbackRegistered(napi_env env, const std::string& type, napi_value jsListenerObject);
    napi_value RegisterListenerWithType(napi_env env, const std::string& type, napi_value value);
    napi_value UnRegisterListenerWithType(napi_env env, const std::string& type, napi_value value);
    WmErrorCode UnRegisterListener(const std::string& type, const sptr<JsFbWindowListener>& fbWindowListener);

    WMError ProcessStateChangeRegister(const sptr<JsFbWindowListener>& listener);
    WMError ProcessClickEventRegister(const sptr<JsFbWindowListener>& listener);
    WMError ProcessStateChangeUnRegister(const sptr<JsFbWindowListener>& listener);
    WMError ProcessClickEventUnRegister(const sptr<JsFbWindowListener>& listener);

    napi_value GetFloatingBallOptionFromJs(napi_env env, napi_value optionObject, FbOption& option);
    napi_value CheckParams(napi_env env, const FbOption& option);
    napi_value GetIcon(napi_env env, napi_value value, FbOption& option);

    sptr<FloatingBallController> fbController_ = nullptr;
    std::unordered_map<std::string, std::set<sptr<JsFbWindowListener>>> jsCbMap_;
    std::mutex callbBackMutex_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_JS_FB_CONTROLLER_H
