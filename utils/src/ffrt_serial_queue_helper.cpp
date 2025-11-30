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
std::unordered_map<std::string, std::queue<std::unique_ptr<FfrtSerialTask>>> FfrtSerialQueueHelper::taskQueues_;
std::unordered_map<std::string, std::mutex> FfrtSerialQueueHelper::taskQueuesMutexes_;
std::shared_mutex FfrtSerialQueueHelper::hashMtx_;
std::shared_ptr<FfrtQueueHelper> FfrtSerialQueueHelper::ffrtQueueHelper_ = std::make_shared<FfrtQueueHelper>();

void FfrtSerialQueueHelper::SubmitTaskInSerialQueue(const std::string& taskName, std::function<void()>&& task)
{
    std::mutex* queueMtx = nullptr;
    {
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        queueMtx = &taskQueuesMutexes_[taskName];
    }
    std::lock_guard<std::mutex> queueLock(*queueMtx);
    auto serialTask = std::make_unique<FfrtSerialTask>(std::move(task));
    if (taskQueues_[taskName].empty()) {
        PushTask(taskName, serialTask);
        SubmitTask(serialTask);
    } else {
        PushTask(taskName, serialTask);
    }
}

void FfrtSerialQueueHelper::PopAndSubmitNextTask(const std::string& taskName)
{
    // pop current task
    PopTask(taskName);
    // check if next task exists
    if (!IsQueueEmpty(taskName)) {
        auto nextTask = GetFrontTask(taskName);
        SubmitTask(std::move(nextTask));
    }
}

void FfrtSerialQueueHelper::PushTask(const std::string& taskName, std::unique_ptr<FfrtSerialTask> task)
{
    std::mutex* queueMtx = nullptr;
    {
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        queueMtx = &taskQueuesMutexes_[taskName];
    }
    std::lock_guard<std::mutex> queueLock(*queueMtx);
    taskQueues_[taskName].push(std::move(task));
}

std::unique_ptr<FfrtSerialTask> FfrtSerialQueueHelper::PopTask(const std::string& taskName)
{
    std::mutex* queueMtx = nullptr;
    bool needCleanup = false;
    { 
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        auto mutexIter = taskQueuesMutexes_.find(taskName);
        auto queueIter = taskQueues_.find(taskName);
        if (mutexIter == taskQueuesMutexes_.end() || queueIter == taskQueues_.end() || queueIter->second.empty()) {
            return nullptr;
        }
        queueMtx = &mutexIter->second;
    }
    std::lock_guard<std::mutex> queueLock(*queueMtx);
    auto queueIter = taskQueues_.find(taskName);
    if (queueIter == taskQueues_.end() || queueIter->second.empty()) {
        return nullptr;
    }
    auto poppedTask = std::move(queueIter->second.front());
    queueIter->second.pop();
    if (queueIter->second.empty()) {
        needCleanup = true;
    }
    if (needCleanup) {
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        taskQueuesMutexes_.erase(taskName);
        taskQueues_.erase(taskName);
    }
    return poppedTask;
}

bool FfrtSerialQueueHelper::IsQueueEmpty(const std::string& taskName)
{
    std::shared_lock<std::shared_mutex> hashLock(hashMtx_);
    auto it = taskQueues_.find(taskName);
    return (it == taskQueues_.end()) || it->second.empty();
}

const std::unique_ptr<FfrtSerialTask> FfrtSerialQueueHelper::GetFrontTask(const std::string& taskName)
{
    std::mutex* queueMtx = nullptr;
    {
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        auto mutexIter = taskQueuesMutexes_.find(taskName);
        auto queueIter = taskQueues_.find(taskName);
        if (mutexIter == taskQueuesMutexes_.end() || queueIter == taskQueues_.end() || queueIter->second.empty()) {
            return nullptr;
        }
        queueMtx = &mutexIter->second;
    }
    std::lock_guard<std::mutex> queueLock(*queueMtx);
    auto& queue = taskQueues_[taskName];
    if (queue.empty()) {
        return nullptr;
    }
    return queue.front();
}

void FfrtSerialQueueHelper::SubmitTask(std::unique_ptr<FfrtSerialTask> task)
{
    if (!task || !ffrtQueueHelper_) {
        return;
    }
    ffrtQueueHelper_->SubmitTask(std::move(*task));
}
} // namespace OHOS::Rosen