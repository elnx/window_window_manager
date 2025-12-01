/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef OHOS_ROSEN_WINDOW_SCENE_FFRT_SERIAL_QUEUE_HELPER_H
#define OHOS_ROSEN_WINDOW_SCENE_FFRT_SERIAL_QUEUE_HELPER_H

#include <functional>
#include <unordered_map>
#include <queue>
#include <mutex>
#include <memory>
#include <shared_mutex>

#include "ffrt_queue_helper.h"

namespace OHOS::Rosen {

// ffrt serial queue helper is used to make sure the tasks are executed in serial order in ffrt thread pool.
class FfrtSerialQueueHelper {
public:
    // Submit a task to the serial queue. If the queue is empty, the fftr task will be submitted immediately.
    void SubmitTask(std::function<void()>&& task);    

private:
    std::queue<std::function<void()>> taskQueue_;
    std::mutex taskQueueMutex_;
    static std::shared_ptr<FfrtQueueHelper> ffrtQueueHelper_;

    void SubmitCurrentTask(std::function<void()>&& task);
    void PopCurrentTask();
    void SubmitNextTask();
};
} // namespace OHOS::Rosen
#endif // OHOS_ROSEN_WINDOW_SCENE_FFRT_SERIAL_QUEUE_HELPER_H