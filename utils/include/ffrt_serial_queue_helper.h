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

#include "ffrt_queue_helper.h"

namespace OHOS::Rosen {

class FfrtSerialTask {
    public:
        virtual ~FfrtSerialTask() = default;
        virtual void Execute() = 0;
};

template <typename Func, typename... Args>
class FfrtSerialGenericTask : public FfrtSerialTask {
    public:
        FfrtSerialGenericTask(Func&& func, Args&&... args)
            : func_(std::forward<Func>(func)),
              args_(std::make_tuple(std::forward<Args>(args)...)) {}

        void Execute() override {
            std::apply(func_, args_);
        }
    private:
        std::function<void(Args...)> func_;
        std::tuple<Args...> args_;
};

template <typename Func, typename... Args>
std::unique_ptr<FfrtSerialTask> CreateSerialTask(Func&& func, Args&&... args) {
    return std::make_unique<FfrtSerialGenericTask<Func, Args...>>(
        std::forward<Func>(func), std::forward<Args>(args)...);
}

using TaskPtr = std::unique_ptr<FfrtSerialTask>;

class FfrtSerialQueueHelper {
public:
    static std::unordered_map<std::string, std::queue<TaskPtr>> taskQueues_;
    static std::unordered_map<std::string, std::mutex> taskQueuesMutexes_;
    static std::shared_mutex hashMtx_;
    static std::shared_ptr<FfrtQueueHelper> ffrtQueueHelper_;

    FfrtSerialQueueHelper(const std::string& taskName);
    ~FfrtSerialQueueHelper();

    template <typename Func, typename... Args>
    static void PushTask(const std::string& taskName, Func&& func, Args&&... args) {
        auto task = CreateSerialTask(std::forward<Func>(func), std::forward<Args>(args)...);
        std::mutex* queueMtx = nullptr;
        {
            std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
            queueMtx = &taskQueuesMutexes_[taskName];
        }
        std::lock_guard<std::mutex> queueLock(*queueMtx);
        taskQueues_[taskName].push(std::move(task));
    }

    static bool IsQueueEmpty(const std::string& taskName) {
        std::shared_lock<std::shared_mutex> hashLock(hashMtx_);
        auto it = taskQueues_.find(taskName);
        return (it == taskQueues_.end()) || it->second.empty();
    }

    static TaskPtr GetFrontTask(const std::string& taskName) {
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
        TaskPtr task = std::move(queue.front());
        return task;
    }

    static void PopTask(const std::string& taskName) {
        std::mutex* queueMtx = nullptr;
        {
            std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
            auto mutexIter = taskQueuesMutexes_.find(taskName);
            auto queueIter = taskQueues_.find(taskName);
            if (mutexIter == taskQueuesMutexes_.end() || queueIter == taskQueues_.end()) {
                return;
            }
            queueMtx = &mutexIter->second;
            if (queueIter->second.empty()) {
                taskQueuesMutexes_.erase(mutexIter);
                taskQueues_.erase(queueIter);
                return;
            }
        }
        std::lock_guard<std::mutex> queueLock(*queueMtx);
        auto& queue = taskQueues_[taskName];
        if (!queue.empty()) {
            queue.pop();
        }
        {
            std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
            if (queue.empty()) {
                taskQueuesMutexes_.erase(taskName);
                taskQueues_.erase(taskName);
            }
        }
    }

    static void SubmitTaskInSerialQueue(const std::string& taskName, TaskPtr task) {
        std::mutex* queueMtx = nullptr;
        {
            std::unique_lock<std::shared_mutex> hashLock(hashMtx_);
            queueMtx = &taskQueuesMutexes_[taskName];
        }
        std::lock_guard<std::mutex> queueLock(*queueMtx);
        if (taskQueues_[taskName].empty()) {
            taskQueues_[taskName].push(std::move(task));
            if (ffrtQueueHelper_) {
                TaskPtr task = GetFrontTask(taskName);
                if (!task) return;
                ffrtQueueHelper_->SubmitTask(std::move(task));
            }
        } else {
            taskQueues_[taskName].push(std::move(task));
        }
    }

private:
    std::string taskName_;
    bool SubmitTask(TaskPtr task);
};
} // namespace OHOS::Rosen

#endif // OHOS_ROSEN_WINDOW_SCENE_FFRT_SERIAL_QUEUE_HELPER_H