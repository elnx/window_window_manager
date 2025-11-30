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
using FfrtSerialTask = std::function<void()>;

// ffrt serial queue helper is used to make sure the tasks are executed in serial order in ffrt thread pool.
class FfrtSerialQueueHelper {
public:
    // Submit a task to the serial queue. If the queue is empty, the fftr task will be submitted immediately.
    static void SubmitTaskInSerialQueue(const std::string& taskName, std::function<void()>&& task);
    // Put this function in the end of each task execution function.
    // If the queue is not empty, the next task will be submitted to the ffrt queue.
    static void PopAndSubmitNextTask(const std::string& taskName);

private:
    static std::unordered_map<std::string, std::queue<FfrtSerialTask>> taskQueues_;
    static std::unordered_map<std::string, std::mutex> taskQueuesMutexes_;
    static std::shared_mutex hashMtx_;
    static std::shared_ptr<FfrtQueueHelper> ffrtQueueHelper_;

    static void PushTask(const std::string& taskName, std::unique_ptr<FfrtSerialTask> task);
    static const std::unique_ptr<FfrtSerialTask> PopTask(const std::string& taskName);
    static bool IsQueueEmpty(const std::string& taskName);
    static const std::unique_ptr<FfrtSerialTask> GetFrontTask(const std::string& taskName);
    static void SubmitTask(std::unique_ptr<FfrtSerialTask> task);
};
} // namespace OHOS::Rosen
#endif // OHOS_ROSEN_WINDOW_SCENE_FFRT_SERIAL_QUEUE_HELPER_H