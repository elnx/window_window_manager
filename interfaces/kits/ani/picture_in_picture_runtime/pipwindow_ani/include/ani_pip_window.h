/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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
#ifndef ANI_PIPWINDOW_H
#define ANI_PIPWINDOW_H

#include "ani.h"
#include "pip_window_controller.h"
#include "ani_pip_controller.h"
#include "pip_window_option.h"
#include "picture_in_picture_manager.h"

namespace OHOS {
namespace Rosen {

class AniPiPWindow {
public:
    AniPiPWindow();
    ~AniPiPWindow();

    static void AddAniPiPControllerObj(AniPipController* pipController, ani_object obj);
    // sptr<AniPiPWindow> GetAniPiPWindow() { return pipwindowToken_; }
    ani_ref GetAniRef() { return aniRef_; }
    void SetAniRef(const ani_ref& aniRef) { aniRef_ = aniRef; }
    static ani_status Init(ani_env* env, ani_namespace nsp);
    sptr<PiPController> GetPiPController();
    void SetPiPController(sptr<PiPController> pipControllerToken);

    static ani_ref Create(ani_env* env, ani_long nativeObj, ani_object pipconfiguration, ani_object nativeXCompoent);
    static ani_boolean IsPiPEnabledAni(ani_env* env);

private:
    static inline std::unordered_map<AniPipController*, ani_object> localObjs;
    static inline std::mutex mtxLocalObjs_;
    
    ani_ref OnCreate(ani_env* env, ani_object pipconfiguration, ani_object nativeXCompoent);
    ani_ref CreatePiPController(ani_env* env, PipOptionAni pipOption);

    // sptr<AniPiPWindow> pipwindowToken_ = nullptr;
    ani_ref aniRef_ = nullptr;
};

enum DefaultWindowSizeType : uint32_t {
    NOT_SET,
    SMALL,
    LARGE,
};
}  // namespace Rosen
}  // namespace OHOS
#endif // ANI_PIPWINDOW_H