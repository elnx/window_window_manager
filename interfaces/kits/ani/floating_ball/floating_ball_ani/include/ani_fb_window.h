#ifndef ANI_FBWINDOW_H
#define ANI_FBWINDOW_H

#include "ani.h"
#include "ani_fb_window_controller.h"
#include "floating_ball_option.h"
#include "floating_ball_manager.h"

namespace OHOS {
namespace Rosen {
class AniFbWindow {
public:  // js files can use
    AniFbWindow();
    ~AniFbWindow();
    // sptr<AniPiPWindow> GetAniPiPWindow() { return pipwindowToken_; } ???
    ani_ref GetAniRef() { return aniRef_; }
    void SetAniRef(const ani_ref& aniRef) { aniRef_ = aniRef; }
    static ani_status Init(ani_env* env, ani_namespace nsp);
    static ani_ref Create(ani_env* env, ani_long nativeObj, ani_object floatingBallConfigurationss);
    static ani_boolean IsFloatingBallEnabledAni(ani_env* env);
private:  // js files can't use
    ani_ref OnCreate(ani_env* env, ani_object floatingBallConfigurationss);
    ani_ref CreateFbController(ani_env* env, void* contextPtr);
    ani_ref aniRef_ = nullptr;
};

}  // namespace Rosen
}  // namespace OHOS
#endif