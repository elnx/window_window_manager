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
#include <unordered_map>
#include <atomic>

namespace OHOS::Rosen {
// 新增：定义带sn标记的分组任务结构
struct TaskSequenceProcess::GroupTask {
    uint32_t sn;                 // 任务序列号
    std::function<void()> task;  // 任务函数
};

// 新增：定义分组队列结构
struct TaskSequenceProcess::GroupQueue {
    std::queue<GroupTask> taskQueue;       // 任务队列（按sn递增排序）
    uint32_t currentSn = 0;                // 当前序列号（用于生成下一个sn）
    std::atomic<bool> isTaskRunning = false; // 任务运行状态标记
};

TaskSequenceProcess::TaskSequenceProcess(uint32_t maxQueueSize)
    : maxQueueSize_(maxQueueSize)
{
    if (maxQueueSize_ <= 0) {
        maxQueueSize_ = 1;
    }
    TLOGI(WmsLogTag::DMS, "TaskSequenceProcess created with maxQueueSize: %{public}u", maxQueueSize_);
}

TaskSequenceProcess::~TaskSequenceProcess() = default;

std::function<void()> TaskSequenceProcess::PopFromQueue()
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    TLOGI(WmsLogTag::DMS, "TaskSequenceProcess taskQueue_.size(): %{public}zu", taskQueue_.size());
    if (taskQueue_.empty()) {
        TLOGI(WmsLogTag::DMS, "TaskSequenceProcess do not pop");
        return std::function<void()>();
    }
    std::function<void()> task = taskQueue_.front();
    taskQueue_.pop();
    return task;
}

void TaskSequenceProcess::PushToQueue(const std::function<void()>& task)
{
    std::lock_guard<std::mutex> lock(queueMutex_);
    if (taskQueue_.size() >= maxQueueSize_) {
        taskQueue_.pop();
    }
    taskQueue_.push(task);
}

void TaskSequenceProcess::ExecTask()
{
    std::function<void()> task = PopFromQueue();
    if (!task) {
        TLOGI(WmsLogTag::DMS, "TaskSequenceProcess do not execute");
        return;
    }
    taskRunningFlag_.store(true);
    task();
}

void TaskSequenceProcess::AddTask(const std::function<void()>& task)
{
    PushToQueue(task);
    ExecTask();
}

void TaskSequenceProcess::FinishTask()
{
    ExecTask();
    taskRunningFlag_.store(false);
}

// 新增：对外接口，向指定分组添加任务
void TaskSequenceProcess::PushToGroup(uint32_t id, const std::function<void()>& task)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    // 获取或创建分组队列
    auto& groupQueue = groupQueues_[id];
    // 生成自增序列号（从1开始）
    uint32_t sn = ++groupQueue.currentSn;
    // 添加任务到队列
    groupQueue.taskQueue.push({sn, task});
    TLOGI(WmsLogTag::DMS, "Push to group %u, sn: %u, queue size: %zu", 
          id, sn, groupQueue.taskQueue.size());
    
    // 队列满时移除最早的任务（sn最小）
    if (groupQueue.taskQueue.size() > maxQueueSize_) {
        TLOGI(WmsLogTag::DMS, "Group %u queue full, remove sn: %u", 
              id, groupQueue.taskQueue.front().sn);
        groupQueue.taskQueue.pop();
    }
    
    // 如果当前没有任务运行，触发执行
    if (!groupQueue.isTaskRunning.load()) {
        ExecGroupTask(id);
    }
}

// 新增：执行指定分组的任务（按sn从小到大）
void TaskSequenceProcess::ExecGroupTask(uint32_t id)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    auto it = groupQueues_.find(id);
    if (it == groupQueues_.end() || it->second.taskQueue.empty()) {
        TLOGI(WmsLogTag::DMS, "Group %u has no task to execute", id);
        return;
    }
    
    // 取出队列中sn最小的任务（队首）
    GroupTask groupTask = it->second.taskQueue.front();
    it->second.taskQueue.pop();
    // 标记任务为运行中
    it->second.isTaskRunning.store(true);
    
    // 解锁后执行任务（避免任务执行时长时间持有锁）
    lock.unlock();
    TLOGI(WmsLogTag::DMS, "Execute group %u task, sn: %u", id, groupTask.sn);
    groupTask.task();
}

// 新增：完成当前分组任务后触发下一个任务执行
void TaskSequenceProcess::FinishGroupTask(uint32_t id)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    auto it = groupQueues_.find(id);
    if (it == groupQueues_.end()) {
        TLOGI(WmsLogTag::DMS, "Group %u not found when finishing task", id);
        return;
    }
    
    // 若还有任务则继续执行，否则标记为未运行
    if (!it->second.taskQueue.empty()) {
        lock.unlock(); // 解锁后执行下一个任务
        ExecGroupTask(id);
    } else {
        it->second.isTaskRunning.store(false);
        TLOGI(WmsLogTag::DMS, "Group %u all tasks finished", id);
    }
}

private:
    // 原有成员变量
    uint32_t maxQueueSize_;
    std::queue<std::function<void()>> taskQueue_;
    std::mutex queueMutex_;
    std::atomic<bool> taskRunningFlag_{false};
    
    // 新增：分组相关成员
    std::unordered_map<uint32_t, GroupQueue> groupQueues_; // id到分组队列的映射
    std::mutex groupMutex_; // 保护分组队列的互斥锁
}; // namesp