// kits\ani\window_runtime\window_stage_ani\include\ani_window_stage.h

#ifndef OHOS_ANI_WINDOW_STAGE_H
#define OHOS_ANI_WINDOW_STAGE_H

#include "ani.h"
#include "ani_window_register_manager.h"
#include "window_scene.h"

namespace OHOS {
namespace Rosen {
#ifdef _WIN32
#define WINDOW_EXPORT __attribute__((dllexport))
#else
#define WINDOW_EXPORT __attribute__((visibility("default")))
#endif

class AniWindowStage {
public:
    explicit AniWindowStage(const std::shared_ptr<Rosen::WindowScene>& windowScene);
    ~AniWindowStage();
    static ani_object NativeTransferStatic(ani_env* aniEnv, ani_class cls, ani_object input);
    static ani_object NativeTransferDynamic(ani_env* aniEnv, ani_class cls, ani_long nativeObj);
    static void LoadContent(ani_env* env, ani_object obj, ani_long nativeObj,
        ani_string path, ani_object storage);
    static void DisableWindowDecor(ani_env* env, ani_object obj, ani_long nativeObj);
    static void SetShowOnLockScreen(ani_env* env, ani_class cls, ani_long nativeObj, ani_boolean showOnLockScreen);
    static void RegisterWindowCallback(ani_env* env, ani_object obj, ani_long nativeObj, ani_string type,
        ani_ref callback);
    static void UnregisterWindowCallback(ani_env* env, ani_object obj, ani_long nativeObj, ani_string type,
        ani_ref callback);

    static void SetImageForRecent(ani_env* env, ani_class cls, ani_long nativeObj, ani_object imageResource,
        ani_int value);
    static void RemoveImageForRecent(ani_env* env, ani_class cls, ani_long nativeObj);
    static void SetCustomDensity(ani_env* env, ani_object obj, ani_long nativeObj,
        ani_double density, ani_boolean applyToSubWindow);
    static void SetDefaultDensityEnabled(ani_env* env, ani_object obj, ani_long nativeObj, ani_boolean enabled);
    static void SetSupportedWindowModes(
        ani_env* env, ani_object obj, ani_long nativeObj, ani_object aniSupportedWindowModes);
    static void SetSupportedWindowModesWithGrayOutMaximizeButton(
        ani_env* env, ani_object obj, ani_long nativeObj,
        ani_object aniSupportedWindowModes, ani_boolean grayOutMaximizeButton);

    std::weak_ptr<WindowScene> GetWindowScene() { return windowScene_; }
    ani_ref GetMainWindow(ani_env* env);
    ani_boolean WindowIsWindowSupportWideGamut(ani_env* env, ani_class cls, ani_object obj);
    ani_ref OnCreateSubWindow(ani_env *env, ani_string name);
private:
    void OnLoadContent(ani_env* env, ani_string path, ani_object storage);
    void OnDisableWindowDecor(ani_env* env);
    void OnSetShowOnLockScreen(ani_env* env, ani_boolean showOnLockScreen);
    void OnRegisterWindowCallback(ani_env* env, ani_string type, ani_ref callback);
    void OnUnregisterWindowCallback(ani_env* env, ani_string type, ani_ref callback);

    void OnSetImageForRecent(ani_env* env, ani_object imageResource, ani_int value);
    void OnRemoveImageForRecent(ani_env* env);
    void OnSetCustomDensity(ani_env* env, ani_double density, ani_boolean applyToSubWindow);
    void OnSetDefaultDensityEnabled(ani_env* env, ani_boolean enabled);
    void OnSetSupportedWindowModes(ani_env* env, ani_object aniSupportedWindowModes);
    void OnSetSupportedWindowModesWithGrayOutMaximizeButton(
        ani_env* env, ani_object aniSupportedWindowModes, ani_boolean grayOutMaximizeButton);

    std::weak_ptr<WindowScene> windowScene_;
    std::unique_ptr<AniWindowRegisterManager> registerManager_ = nullptr;
};

ani_object CreateAniWindowStage(ani_env* env, std::shared_ptr<Rosen::WindowScene>& windowScene);
AniWindowStage* GetWindowStageFromAni(void* aniObj);
void DropWindowStageByAni(ani_object obj);
}  // namespace Rosen
}  // namespace OHOS
#endif  // OHOS_ANI_WINDOW_STAGE_H
