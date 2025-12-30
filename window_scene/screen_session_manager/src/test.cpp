class TaskSequenceProcess {
public:
    // 构造函数：指定队列最大容量
    explicit TaskSequenceProcess(uint32_t maxQueueSize);
    // 析构函数
    ~TaskSequenceProcess() = default;

    // ========== 原有核心接口 ==========
    // 从全局队列弹出任务
    std::function<void()> PopFromQueue();
    // 向全局队列推送任务
    void PushToQueue(const std::function<void()>& task);
    // 执行全局队列任务
    void ExecTask();
    // 添加全局任务（推送+执行）
    void AddTask(const std::function<void()>& task);
    // 完成全局任务后触发下一个执行
    void FinishTask();

    // ========== 新增分组任务接口 ==========
    // 对外接口：向指定分组推送任务（id+任务）
    void PushToGroup(uint32_t id, const std::function<void()>& task);
    // 完成指定分组任务后触发下一个执行
    void FinishGroupTask(uint32_t id);

private:
    // 带序列号标记的分组任务结构
    struct GroupTask {
        uint32_t sn;                 // 任务序列号（自增）
        std::function<void()> task;  // 任务函数
    };

    // 分组队列结构（每个id对应一个）
    struct GroupQueue {
        std::queue<GroupTask> taskQueue;       // 按sn递增排序的任务队列
        uint32_t currentSn = 0;                // 序列号计数器（生成下一个sn）
        std::atomic<bool> isTaskRunning = false; // 分组任务运行状态
    };

    // 执行指定分组的任务（按sn从小到大）
    void ExecGroupTask(uint32_t id);

    // ========== 成员变量 ==========
    // 原有全局队列相关
    uint32_t maxQueueSize_;                     // 队列最大容量
    std::queue<std::function<void()>> taskQueue_; // 全局任务队列
    std::mutex queueMutex_;                     // 保护全局队列的互斥锁
    std::atomic<bool> taskRunningFlag_{false};  // 全局任务运行标记

    // 新增分组相关
    std::unordered_map<uint32_t, GroupQueue> groupQueues_; // id -> 分组队列映射
    std::mutex groupMutex_;                                // 保护分组队列的互斥锁
};
} // namespace OHOS::Rosen

#endif // TASK_SEQUENCE_PROCESS_H
namespace OHOS::Rosen {
// 构造函数实现
TaskSequenceProcess::TaskSequenceProcess(uint32_t maxQueueSize)
    : maxQueueSize_(maxQueueSize)
{
    if (maxQueueSize_ <= 0) {
        maxQueueSize_ = 1;
    }
    TLOGI(WmsLogTag::DMS, "TaskSequenceProcess created with maxQueueSize: %{public}u", maxQueueSize_);
}

// ========== 原有函数实现 ==========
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

// ========== 新增分组函数实现 ==========
void TaskSequenceProcess::PushToGroup(uint32_t id, const std::function<void()>& task)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    // 获取或创建分组队列（unordered_map的operator[]会自动创建不存在的键）
    auto& groupQueue = groupQueues_[id];
    // 生成自增序列号（从1开始）
    uint32_t sn = ++groupQueue.currentSn;
    // 添加任务到队列
    groupQueue.taskQueue.push({sn, task});
    TLOGI(WmsLogTag::DMS, "Push to group %u, sn: %u, queue size: %zu", 
          id, sn, groupQueue.taskQueue.size());
    
    // 队列满时移除最早的任务（sn最小的队首任务）
    if (groupQueue.taskQueue.size() > maxQueueSize_) {
        TLOGI(WmsLogTag::DMS, "Group %u queue full, remove sn: %u", 
              id, groupQueue.taskQueue.front().sn);
        groupQueue.taskQueue.pop();
    }
    
    // 当前无任务运行时，触发执行
    if (!groupQueue.isTaskRunning.load()) {
        ExecGroupTask(id);
    }
}

void TaskSequenceProcess::ExecGroupTask(uint32_t id)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    auto it = groupQueues_.find(id);
    if (it == groupQueues_.end() || it->second.taskQueue.empty()) {
        TLOGI(WmsLogTag::DMS, "Group %u has no task to execute", id);
        return;
    }
    
    // 取出队首sn最小的任务
    GroupTask groupTask = it->second.taskQueue.front();
    it->second.taskQueue.pop();
    // 标记分组任务为运行中
    it->second.isTaskRunning.store(true);
    
    // 解锁后执行任务（避免任务执行时长时间持有锁）
    lock.unlock();
    TLOGI(WmsLogTag::DMS, "Execute group %u task, sn: %u", id, groupTask.sn);
    groupTask.task();
}

void TaskSequenceProcess::FinishGroupTask(uint32_t id)
{
    std::lock_guard<std::mutex> lock(groupMutex_);
    auto it = groupQueues_.find(id);
    if (it == groupQueues_.end()) {
        TLOGI(WmsLogTag::DMS, "Group %u not found when finishing task", id);
        return;
    }
    
    // 队列非空则继续执行下一个任务，否则标记为未运行
    if (!it->second.taskQueue.empty()) {
        lock.unlock(); // 解锁后执行，避免锁竞争
        ExecGroupTask(id);
    } else {
        it->second.isTaskRunning.store(false);
        TLOGI(WmsLogTag::DMS, "Group %u all tasks finished", id);
    }
}
} // namespace OHOS::Rosen