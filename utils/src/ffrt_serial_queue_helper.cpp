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

#include "ffrt_serial_queue_helper.h"

namespace OHOS::Rosen {
std::queue<std::function<void()>> FfrtSerialQueueHelper::taskQueue_;
std::mutex FfrtSerialQueueHelper::taskQueueMutex_;
std::shared_ptr<FfrtQueueHelper> FfrtSerialQueueHelper::ffrtQueueHelper_ = std::make_shared<FfrtQueueHelper>();

void FfrtSerialQueueHelper::SubmitTask(std::function<void()>&& task)
{
    std::lock_guard<std::mutex> queueLock(taskQueueMutex_);
    if (taskQueue_.empty()) {
        taskQueue_.push(std::move(task));
        SubmitCurrentTask(task);
    } else {
        taskQueue_.push(std::move(task));
    }
}

void FfrtSerialQueueHelper::SubmitCurrentTask(std::function<void()>&& task)
{
    if (!ffrtQueueHelper_) {
        return;
    }
    auto taskWrapper = [task = task]() {
        (task)();
        PopCurrentTask();
        SubmitNextTask();
    };
    ffrtQueueHelper_->SubmitTask(taskWrapper);
}

void FfrtSerialQueueHelper::PopCurrentTask()
{
    if (taskQueue_.empty()) {
        return;
    }
    taskQueue_.pop();
}

void FfrtSerialQueueHelper::SubmitNextTask()
{
    // check if next task exists
    if (taskQueue_.empty()) {
        return;
    }
    auto nextTask = taskQueue_.front();
    SubmitCurrentTask(nextTask);
}
} // namespace OHOS::Rosen