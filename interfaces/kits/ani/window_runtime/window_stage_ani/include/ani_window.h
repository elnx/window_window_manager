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

#ifndef OHOS_ANI_WINDOW_H
#define OHOS_ANI_WINDOW_H

#include "ani.h"
#include "window.h"

namespace OHOS {
namespace Rosen {
#ifdef _WIN32
#define WINDOW_EXPORT __attribute__((dllexport))
#else
#define WINDOW_EXPORT __attribute__((visibility("default")))
#endif

class AniWindow {
public:
    explicit AniWindow(const sptr<Window>& window);
    sptr<Window> GetWindow() { return windowToken_; }
private:
    sptr<Window> windowToken_ = nullptr;
};

ani_object CreateAniWindowObject(ani_env* env, sptr<Window>& window);
/* window obj stored in ANI */
AniWindow* GetWindowObjectFromAni(void* aniObj);
void DropWindowObjectByAni(ani_object obj);

}  // namespace Rosen
}  // namespace OHOS
#endif  // OHOS_ANI_WINDOW_H
