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

#ifndef TASK_SEQUENCE_PROCESS_H
#define TASK_SEQUENCE_PROCESS_H

#include <functional>
#include <mutex>
#include <queue>
#include <unordered_map>
#include <memory>
#include <atomic>
#include <optional>
#include <cstdint>

namespace OHOS::Rosen {
// 单队列任务处理器（对应单个ID）
class TaskSequenceProcess {
public:
    // 构造函数：maxQueueSize-队列最大容量；isSerial-是否参与全局串行调度
    TaskSequenceProcess(uint32_t maxQueueSize, bool isSerial);
    ~TaskSequenceProcess() = default;

    // 入队任务（串行模式需传入全局SN，并行模式SN无效）
    void PushTask(const std::function<void()>& task, uint64_t sn = 0);

    // 弹出队列头部任务（返回任务，串行模式返回带SN的任务）
    std::optional<std::pair<uint64_t, std::function<void()>>> PopFrontTask();

    // 查看队列头部任务（不弹出，用于串行调度找最小SN）
    std::optional<std::pair<uint64_t, std::function<void()>>> PeekFrontTask() const;

    // 执行当前队列的下一个任务（并行模式专用）
    void ExecTask();

    // 标记任务执行完成（并行模式专用）
    void FinishTask();

    // 获取队列大小
    size_t GetQueueSize() const;

    // 获取是否为串行模式
    bool IsSerialMode() const { return isSerial_; }

private:
    const uint32_t maxQueueSize_;          // 队列最大容量
    const bool isSerial_;                  // 是否串行模式
    mutable std::mutex queueMutex_;        // 队列操作互斥锁
    std::queue<std::pair<uint64_t, std::function<void()>>> taskQueue_; // 任务队列（SN + 任务）
    std::atomic<bool> taskRunningFlag_{false}; // 本队列任务运行标记（并行模式用）
};

// 全局任务序列管理器（管理多ID队列，处理串行/并行调度，可实例化）
class TaskSequenceManager {
public:
    // 开放构造/析构，支持实例化
    TaskSequenceManager() = default;
    ~TaskSequenceManager() = default;

    // 添加任务到指定ID的队列
    // 参数：id-队列ID；task-任务；maxQueueSize-队列最大容量（首次创建时生效）；isSerial-是否全局串行
    void AddTask(uint32_t id, const std::function<void()>& task, uint32_t maxQueueSize = 1, bool isSerial = true);

    // 【对外暴露】通知串行任务完成，触发下一个任务执行
    void FinishSerialTask();

    // 禁止拷贝/赋值（避免浅拷贝导致的资源竞争）
    TaskSequenceManager(const TaskSequenceManager&) = delete;
    TaskSequenceManager& operator=(const TaskSequenceManager&) = delete;

    // 支持移动构造/赋值（按需）
    TaskSequenceManager(TaskSequenceManager&&) = default;
    TaskSequenceManager& operator=(TaskSequenceManager&&) = default;

private:
    // 串行模式：查找并执行当前全局SN最小的任务（仅执行当前，不自动触发后续）
    void TryExecuteNextSerialTask();

    std::unordered_map<uint32_t, std::unique_ptr<TaskSequenceProcess>> processMap_; // ID -> 单队列处理器
    mutable std::mutex mapMutex_;                                                   // 保护processMap_的互斥锁
    std::atomic<uint64_t> globalSn_{1};                                             // 全局SN生成器（串行模式用）
    std::atomic<bool> isGlobalSerialTaskRunning_{false};                            // 全局串行任务运行标记
};
} // namespace OHOS::Rosen

#endif // TASK_SEQUENCE_PROCESS_H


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

#include "task_sequence_process.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen {
// -------------------------- 单队列处理器（TaskSequenceProcess）实现 --------------------------
TaskSequenceProcess::TaskSequenceProcess(uint32_t maxQueueSize, bool isSerial)
    : maxQueueSize_(maxQueueSize > 0 ? maxQueueSize : 1), isSerial_(isSerial)
{
    TLOGI(WmsLogTag::DMS, "TaskSequenceProcess created [ID对应] - maxQueueSize: %u, isSerial: %d",
          maxQueueSize_, isSerial_);
}

void TaskSequenceProcess::PushTask(const std::function<void()>& task, uint64_t sn)
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    // 队列满时移除最早任务
    if (taskQueue_.size() >= maxQueueSize_) {
        taskQueue_.pop();
        TLOGI(WmsLogTag::DMS, "Queue full, pop oldest task (max: %u)", maxQueueSize_);
    }
    taskQueue_.emplace(sn, task);
    TLOGI(WmsLogTag::DMS, "Push task to queue - sn: %llu, queue size: %zu", sn, taskQueue_.size());
}

std::optional<std::pair<uint64_t, std::function<void()>>> TaskSequenceProcess::PeekFrontTask() const
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    if (taskQueue_.empty()) {
        return std::nullopt;
    }
    return taskQueue_.front();
}

std::optional<std::pair<uint64_t, std::function<void()>>> TaskSequenceProcess::PopFrontTask()
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    if (taskQueue_.empty()) {
        return std::nullopt;
    }
    auto task = taskQueue_.front();
    taskQueue_.pop();
    TLOGI(WmsLogTag::DMS, "Pop task from queue - sn: %llu, remain size: %zu", task.first, taskQueue_.size());
    return task;
}

void TaskSequenceProcess::ExecTask()
{
    // 并行模式：仅本队列无任务运行时执行
    if (taskRunningFlag_.load(std::memory_order_acquire)) {
        TLOGI(WmsLogTag::DMS, "Parallel queue task is running, skip");
        return;
    }

    auto taskOpt = PopFrontTask();
    if (!taskOpt) {
        TLOGI(WmsLogTag::DMS, "Parallel queue no task to execute");
        return;
    }

    auto [sn, task] = *taskOpt;
    TLOGI(WmsLogTag::DMS, "Execute parallel task - sn: %llu", sn);
    taskRunningFlag_.store(true, std::memory_order_release);
    task(); // 执行任务
    FinishTask(); // 任务完成后标记
}

void TaskSequenceProcess::FinishTask()
{
    taskRunningFlag_.store(false, std::memory_order_release);
    // 并行模式：继续执行本队列下一个任务
    ExecTask();
}

size_t TaskSequenceProcess::GetQueueSize() const
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    return taskQueue_.size();
}

// -------------------------- 任务管理器（TaskSequenceManager）实现 --------------------------
void TaskSequenceManager::AddTask(uint32_t id, const std::function<void()>& task, uint32_t maxQueueSize, bool isSerial)
{
    std::lock_guard<std::mutex> lock(mapMutex_);
    uint64_t sn = 0;

    // 1. 分配全局SN（仅串行模式）
    if (isSerial) {
        sn = globalSn_.fetch_add(1, std::memory_order_relaxed);
        TLOGI(WmsLogTag::DMS, "Allocate global SN - id: %u, sn: %llu", id, sn);
    }

    // 2. 获取/创建对应ID的队列处理器
    if (processMap_.find(id) == processMap_.end()) {
        processMap_[id] = std::make_unique<TaskSequenceProcess>(maxQueueSize, isSerial);
        TLOGI(WmsLogTag::DMS, "Create new queue processor - id: %u, isSerial: %d", id, isSerial);
    }
    auto& processor = processMap_[id];

    // 3. 任务入队
    processor->PushTask(task, sn);

    // 4. 触发任务执行（串行/并行分支）
    if (isSerial) {
        TryExecuteNextSerialTask(); // 串行：仅执行当前找到的任务，后续需外界调用FinishSerialTask
    } else {
        processor->ExecTask();      // 并行：本队列独立执行
    }
}

void TaskSequenceManager::TryExecuteNextSerialTask()
{
    // 全局已有串行任务运行，直接返回（确保同一时间仅执行一个串行任务）
    if (isGlobalSerialTaskRunning_.load(std::memory_order_acquire)) {
        TLOGI(WmsLogTag::DMS, "Global serial task is running, skip execute");
        return;
    }

    std::lock_guard<std::mutex> lock(mapMutex_);
    uint32_t targetId = 0;
    uint64_t minSn = UINT64_MAX;
    TaskSequenceProcess* targetProcessor = nullptr;

    // 1. 遍历所有串行队列，找到SN最小的任务
    for (auto& [id, processor] : processMap_) {
        if (!processor->IsSerialMode()) {
            continue; // 跳过并行队列
        }
        auto taskOpt = processor->PeekFrontTask();
        if (!taskOpt) {
            continue;
        }
        auto [sn, _] = *taskOpt;
        if (sn < minSn) {
            minSn = sn;
            targetId = id;
            targetProcessor = processor.get();
        }
    }

    // 2. 无串行任务可执行
    if (!targetProcessor) {
        TLOGI(WmsLogTag::DMS, "No serial task to execute");
        return;
    }

    // 3. 取出最小SN任务（弹出队列）
    auto taskOpt = targetProcessor->PopFrontTask();
    if (!taskOpt) {
        return;
    }
    auto [sn, task] = *taskOpt;
    TLOGI(WmsLogTag::DMS, "Execute current serial task - id: %u, sn: %llu", targetId, sn);

    // 4. 标记全局任务开始运行（防止并发执行）
    isGlobalSerialTaskRunning_.store(true, std::memory_order_release);

    // 5. 仅执行当前任务，不自动触发后续（后续需外界调用FinishSerialTask通知完成）
    task();
}

void TaskSequenceManager::FinishSerialTask()
{
    // 1. 标记全局串行任务执行完成
    isGlobalSerialTaskRunning_.store(false, std::memory_order_release);
    TLOGI(WmsLogTag::DMS, "Serial task finished, trigger next task");

    // 2. 触发下一个串行任务执行
    TryExecuteNextSerialTask();
}
} // namespace OHOS::Rosen