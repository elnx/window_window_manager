/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef WM_SUBWINDOW_DESTROY_FINISHED_CALLBACK_H
#define WM_SUBWINDOW_DESTROY_FINISHED_CALLBACK_H

#include <future.h>
#include "wm_common.h"

namespace OHOS {
namespace Rosen {

class SubWindowDestroyFinishedCallback : public RefBase {
public:
    void OnNotifyResult(int32_t persistentId)
    {
        future_.SetValue(persistentId);
    }

    void GetResult(long timeOut)
    {
        future_.GetResult(timeOut);
    }

private:
    RunnableFuture<int> future_{};
};
} // Rosen
} // OHOS
#endif // WM_SUBWINDOW_DESTROY_FINISHED_CALLBACK_H