// kits\napi\floating_ball_napi\js_fb_window_listener.h
#ifndef OHOS_JS_FB_WINDOW_LISTENER_H
#define OHOS_JS_FB_WINDOW_LISTENER_H

#include "native_engine/native_value.h"
#include "floating_ball_interface.h"
#include "refbase.h"
#include "wm_common.h"

namespace OHOS {
namespace Rosen {
class JsFbWindowListener : public IFbLifeCycle,
                           public IFbClickObserver {
public:
    JsFbWindowListener(napi_env env, const std::shared_ptr<NativeReference>& callback)
        : env_(env), jsCallBack_(callback) {}
    ~JsFbWindowListener() override;
    std::shared_ptr<NativeReference> GetCallbackRef() const;
    void OnFloatingBallStart() override;
    void OnFloatingBallStop() override;

    void OnClickEvent() override;

private:
    void OnFbListenerCallback(const FloatingBallState& state);
    napi_env env_ = nullptr;
    std::shared_ptr<NativeReference> jsCallBack_ = nullptr;
};
}  // namespace Rosen
}  // namespace OHOS
#endif /* OHOS_JS_FB_WINDOW_LISTENER_H */
