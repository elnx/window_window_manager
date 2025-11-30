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
std::unordered_map<std::string, std::queue<TaskPtr>> FfrtSerialQueueHelper::taskQueues_;
std::unordered_map<std::string, std::mutex> FfrtSerialQueueHelper::taskQueuesMutexes_;
std::shared_mutex FfrtSerialQueueHelper::hashMtx_;
std::shared_ptr<FfrtQueueHelper> FfrtSerialQueueHelper::ffrtQueueHelper_ = std::make_shared<FfrtQueueHelper>();

FfrtSerialQueueHelper::FfrtSerialQueueHelper(const std::string& taskName) : taskName_(taskName) {
    std::unique_lock<std::shared_mutex> lock(hashMtx_);
    taskQueues_[taskName];
    taskQueuesMutexes_[taskName];
}

FfrtSerialQueueHelper::~FfrtSerialQueueHelper() {
    std::mutex* queueMtx = nullptr;
    {
        std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
        auto mutexIter = taskQueuesMutexes_.find(taskName_);
        auto queueIter = taskQueues_.find(taskName_);
        if (mutexIter == taskQueuesMutexes_.end() || queueIter == taskQueues_.end()) {
            return;
        }
        queueMtx = &mutexIter->second;
    }
    
    std::lock_guard<std::mutex> queueLock(*queueMtx);
    if (!IsQueueEmpty(taskName_)) {
        PopTask(taskName_);
        if (!IsQueueEmpty(taskName_) && ffrtQueueHelper_) {
            ffrtQueueHelper_->SubmitTask(GetFrontTask(taskName_));
        }
    }
}

bool FfrtSerialQueueHelper::SubmitTask(TaskPtr task) {
    if (!task || !ffrtQueue_) {
        return false;
    }
    auto ffrtTask = [task = std::move(task)]() mutable {
        task->Execute();
    };
     ffrtQueueHelper_->SubmitTask(ffrtTask);
}

} // namespace OHOS::Rosen