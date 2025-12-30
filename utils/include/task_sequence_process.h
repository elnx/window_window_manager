void TaskSequenceProcess::PushToGroup(uint32_t id, const std::function<void()>& task)
{
    std::lock_guard<std::mutex> lock(groupsMutex_);
    // 获取或创建对应id的任务组
    auto& group = groups_[id];
    
    // 队列满时移除最早的任务（最小sn）
    if (group.taskQueue.size() >= maxQueueSize_) {
        group.taskQueue.pop();
        TLOGI(WmsLogTag::DMS, "Group %u queue full, remove oldest task", id);
    }
    
    // 生成序列号并添加任务
    uint64_t currentSn = group.nextSn++;
    group.taskQueue.push({currentSn, task});
    TLOGI(WmsLogTag::DMS, "Push to group %u, sn: %llu, queue size: %zu", 
          id, currentSn, group.taskQueue.size());
    
    // 尝试执行下一个任务
    TryExecuteNextTask();
}

void TaskSequenceProcess::TryExecuteNextTask()
{
    // 如果已有任务在运行则直接返回
    if (isGroupTaskRunning_.load(std::memory_order_acquire)) {
        TLOGI(WmsLogTag::DMS, "Group task is running, skip");
        return;
    }

    std::lock_guard<std::mutex> lock(groupsMutex_);
    uint32_t targetGroupId = 0;
    TaskWithSn* targetTask = nullptr;

    // 查找所有队列中sn最小的任务
    for (auto& [groupId, group] : groups_) {
        if (group.taskQueue.empty()) {
            continue;
        }
        auto& frontTask = group.taskQueue.front();
        if (!targetTask || frontTask.sn < targetTask->sn) {
            targetTask = &frontTask;
            targetGroupId = groupId;
        }
    }

    // 无任务可执行
    if (!targetTask) {
        TLOGI(WmsLogTag::DMS, "No group task to execute");
        return;
    }

    // 取出任务并执行
    auto task = targetTask->task;
    uint64_t taskSn = targetTask->sn;
    groups_[targetGroupId].taskQueue.pop();
    TLOGI(WmsLogTag::DMS, "Execute group %u task, sn: %llu", targetGroupId, taskSn);

    // 标记任务开始运行
    isGroupTaskRunning_.store(true, std::memory_order_release);

    // 执行任务并在完成后触发下一个任务
    auto wrappedTask = [this, task]() {
        task();
        this->FinishGroupTask();
    };
    wrappedTask();
}

void TaskSequenceProcess::FinishGroupTask()
{
    // 标记任务执行完成，尝试执行下一个任务
    isGroupTaskRunning_.store(false, std::memory_order_release);
    TryExecuteNextTask();
}
} // namespace OHOS::Rosen

namespace OHOS::Rosen {
class TaskSequenceProcess {
public:
    // 原有声明...
    void PushToGroup(uint32_t id, const std::function<void()>& task);

private:
    // 原有成员...
    struct TaskWithSn;
    struct GroupInfo;
    void TryExecuteNextTask();
    void FinishGroupTask();

    std::unordered_map<uint32_t, GroupInfo> groups_;       // 按id管理的任务组
    std::mutex groupsMutex_;                               // 保护groups_的互斥锁
    std::atomic<bool> isGroupTaskRunning_{false};          // 全局任务执行状态标记
};
} // namespace OHOS::Rosen