#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <queue>
#include <atomic>
#include <algorithm>
#include <vector>
#include <thread>
#include <string>
#include <chrono>
#include <memory>
#include <functional>
#include <map>
#include <numeric>
#include <stdexcept>

// 原有类型定义（保留）
enum class ScreenEvent { CONNECTED, DISCONNECTED };
struct SessionOption {
    uint64_t screenId_;
    uint64_t rsId_;
    std::string name_;
    std::string innerName_;
    int isRotationLocked_;
    int rotation_;
    std::map<int, int> rotationOrientationMap_;
};
#define TLOGI(tag, fmt, ...) printf("[INFO] " fmt "\n", ##__VA_ARGS__)
#define TLOGW(tag, fmt, ...) printf("[WARN] " fmt "\n", ##__VA_ARGS__)
#define TLOGE(tag, fmt, ...) printf("[ERROR] " fmt "\n", ##__VA_ARGS__)
#define TLOGD(tag, fmt, ...) printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
namespace WmsLogTag { enum DMS {}; }
#define PRIu64 "lu"

// 工具函数（原逻辑保留）
std::string MapToString(const std::map<int, int>& map) {
    std::string str;
    for (const auto& p : map) {
        str += std::to_string(p.first) + ":" + std::to_string(p.second) + ",";
    }
    return str;
}

/************************ 1. 通用线程池（替换临时线程） ************************/
class ThreadPool {
public:
    // 构造：固定线程数
    explicit ThreadPool(size_t threadNum = 4) : isStop_(false) {
        if (threadNum == 0) threadNum = 1;
        for (size_t i = 0; i < threadNum; ++i) {
            workers_.emplace_back([this]() {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(queueMutex_);
                        // 等待任务或停止信号
                        cv_.wait(lock, [this]() { return isStop_ || !tasks_.empty(); });
                        if (isStop_ && tasks_.empty()) return;
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    // 执行任务
                    try {
                        task();
                    } catch (const std::exception& e) {
                        TLOGE(WmsLogTag::DMS, "ThreadPool task exception: %s", e.what());
                    } catch (...) {
                        TLOGE(WmsLogTag::DMS, "ThreadPool task unknown exception");
                    }
                }
            });
        }
    }

    // 提交任务
    template<class F>
    void Submit(F&& f) {
        {
            std::lock_guard<std::mutex> lock(queueMutex_);
            if (isStop_) throw std::runtime_error("Submit task to stopped ThreadPool");
            tasks_.emplace(std::forward<F>(f));
        }
        cv_.notify_one();
    }

    // 优雅停止：等待所有任务完成
    void Stop() {
        {
            std::lock_guard<std::mutex> lock(queueMutex_);
            isStop_ = true;
        }
        cv_.notify_all();
        for (auto& worker : workers_) {
            if (worker.joinable()) worker.join();
        }
    }

    // 析构：自动停止
    ~ThreadPool() {
        Stop();
    }

private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex queueMutex_;
    std::condition_variable cv_;
    std::atomic<bool> isStop_;
};

/************************ 2. 任务监控结构体（资源监控） ************************/
struct TaskMonitorData {
    std::atomic<uint64_t> totalTaskCount{0};       // 总任务数
    std::atomic<uint64_t> timeoutTaskCount{0};     // 超时任务数
    std::atomic<uint64_t> successTaskCount{0};     // 成功任务数
    std::atomic<uint64_t> failTaskCount{0};        // 失败任务数
    std::atomic<uint64_t> cancelTaskCount{0};      // 取消任务数
    std::unordered_map<uint64_t, size_t> queueSizeMap; // 各screenId队列长度
    std::atomic<uint64_t> totalExecTimeMs{0};      // 总执行耗时(ms)
    std::atomic<uint64_t> avgExecTimeMs{0};        // 平均执行耗时(ms)

    // 重置监控数据
    void Reset() {
        totalTaskCount = 0;
        timeoutTaskCount = 0;
        successTaskCount = 0;
        failTaskCount = 0;
        cancelTaskCount = 0;
        totalExecTimeMs = 0;
        avgExecTimeMs = 0;
        std::lock_guard<std::mutex> lock(mutex_);
        queueSizeMap.clear();
    }

    // 更新队列长度
    void UpdateQueueSize(uint64_t screenId, size_t size) {
        std::lock_guard<std::mutex> lock(mutex_);
        queueSizeMap[screenId] = size;
    }

    // 更新执行耗时（自动计算平均）
    void UpdateExecTime(uint64_t execTimeMs) {
        totalExecTimeMs += execTimeMs;
        avgExecTimeMs = totalExecTimeMs / (totalTaskCount > 0 ? totalTaskCount : 1);
    }

private:
    std::mutex mutex_; // 保护queueSizeMap
};

/************************ 3. 扩展任务结构体（支持中断） ************************/
struct ScreenTask {
    SessionOption option;
    ScreenEvent event;
    std::atomic<bool> isTimeout_{false};   // 任务是否超时
    std::atomic<bool> isCancelled_{false}; // 任务是否被取消
    uint64_t taskId_{0};                   // 任务唯一ID（监控用）
    std::chrono::steady_clock::time_point createTime_; // 任务创建时间
};

/************************ 4. 增强版屏幕任务组（全优化） ************************/
class ScreenTaskGroup {
public:
    // 构造函数：全局默认超时+最大队列数+线程池大小
    ScreenTaskGroup(size_t maxQueueCount, uint32_t defaultTimeoutMs, size_t threadPoolSize = 4)
        : maxQueueCount_(maxQueueCount)
        , defaultTimeoutMs_(defaultTimeoutMs)
        , isTaskRunning_(false)
        , isStop_(false)
        , nextTaskId_(1)
        , threadPool_(std::make_unique<ThreadPool>(threadPoolSize)) {
        TLOGI(WmsLogTag::DMS, "ScreenTaskGroup init, maxQueue: %zu, defaultTimeout: %ums, threadPoolSize: %zu",
            maxQueueCount_, defaultTimeoutMs_, threadPoolSize);
    }

    // 析构函数：优雅停止（等待所有任务完成/超时）
    ~ScreenTaskGroup() {
        {
            std::lock_guard<std::mutex> lock(groupMutex_);
            isStop_ = true;
            cv_.notify_all();
        }

        // 1. 等待超时监控线程退出
        if (timeoutMonitorThread_.joinable()) {
            timeoutMonitorThread_.join();
        }

        // 2. 停止线程池（等待所有任务执行完成）
        threadPool_->Stop();

        // 3. 输出最终监控数据
        TLOGI(WmsLogTag::DMS, "ScreenTaskGroup exit, monitor data: totalTask=%llu, timeout=%llu, success=%llu, fail=%llu, avgExecTime=%llums",
            (unsigned long long)monitorData_.totalTaskCount,
            (unsigned long long)monitorData_.timeoutTaskCount,
            (unsigned long long)monitorData_.successTaskCount,
            (unsigned long long)monitorData_.failTaskCount,
            (unsigned long long)monitorData_.avgExecTimeMs);
    }

    // 配置指定screenId的超时时间（差异化超时）
    void SetScreenTimeout(uint64_t screenId, uint32_t timeoutMs) {
        std::lock_guard<std::mutex> lock(timeoutConfigMutex_);
        screenTimeoutMap_[screenId] = timeoutMs;
        TLOGI(WmsLogTag::DMS, "Set screenId: %" PRIu64 " timeout to %ums", screenId, timeoutMs);
    }

    // 获取指定screenId的超时时间（无配置则用默认）
    uint32_t GetScreenTimeout(uint64_t screenId) {
        std::lock_guard<std::mutex> lock(timeoutConfigMutex_);
        auto iter = screenTimeoutMap_.find(screenId);
        return (iter != screenTimeoutMap_.end()) ? iter->second : defaultTimeoutMs_;
    }

    // 添加任务（连接/断开均适用）
    void AddTask(const SessionOption& option, ScreenEvent event) {
        std::lock_guard<std::mutex> lock(groupMutex_);
        if (isStop_) {
            TLOGW(WmsLogTag::DMS, "ScreenTaskGroup is stopped, skip task, screenId: %" PRIu64, option.screenId_);
            return;
        }

        // 队列数量超限检查
        if (screenTaskQueues_.size() > maxQueueCount_) {
            TLOGW(WmsLogTag::DMS,
                "ScreenTaskGroup queue count(%zu) exceed max(%zu), screenId: %" PRIu64,
                screenTaskQueues_.size(), maxQueueCount_, option.screenId_);
            monitorData_.failTaskCount++;
            return;
        }

        // 构造任务（生成唯一ID+记录创建时间）
        ScreenTask task;
        task.option = option;
        task.event = event;
        task.taskId_ = nextTaskId_++;
        task.createTime_ = std::chrono::steady_clock::now();

        // 插入/追加任务到对应screenId队列
        screenTaskQueues_[option.screenId_].push(task);
        size_t queueSize = screenTaskQueues_[option.screenId_].size();
        TLOGD(WmsLogTag::DMS,
            "Add task[%llu] to queue, screenId: %" PRIu64 ", event: %d, queue size: %zu",
            (unsigned long long)task.taskId_, option.screenId_, static_cast<int>(event), queueSize);

        // 更新监控数据
        monitorData_.totalTaskCount++;
        monitorData_.UpdateQueueSize(option.screenId_, queueSize);

        // 通知调度器有新任务
        cv_.notify_one();
    }

    // 调度下一个任务（核心：选screenId最小的队列取队首）
    void ScheduleNextTask() {
        std::unique_lock<std::mutex> lock(groupMutex_);

        // 终止标记触发/已有任务执行：直接返回
        if (isStop_ || isTaskRunning_) {
            return;
        }

        // 筛选所有非空队列的screenId
        std::vector<uint64_t> nonEmptyScreenIds;
        for (const auto& pair : screenTaskQueues_) {
            if (!pair.second.empty()) {
                nonEmptyScreenIds.push_back(pair.first);
            }
        }

        if (nonEmptyScreenIds.empty()) {
            TLOGD(WmsLogTag::DMS, "No task in ScreenTaskGroup to schedule");
            return;
        }

        // 按screenId升序排序，选择最小的
        std::sort(nonEmptyScreenIds.begin(), nonEmptyScreenIds.end());
        uint64_t targetScreenId = nonEmptyScreenIds.front();
        auto& targetQueue = screenTaskQueues_[targetScreenId];
        
        if (targetQueue.empty()) {
            TLOGW(WmsLogTag::DMS, "Target queue empty, screenId: %" PRIu64, targetScreenId);
            return;
        }

        // 取出队首任务（弹出）
        currentTask_ = targetQueue.front();
        targetQueue.pop();
        size_t newQueueSize = targetQueue.size();
        uint32_t taskTimeoutMs = GetScreenTimeout(targetScreenId);
        TLOGI(WmsLogTag::DMS,
            "Schedule task[%llu], screenId: %" PRIu64 ", event: %d, timeout: %ums, queue size: %zu",
            (unsigned long long)currentTask_.taskId_, currentTask_.option.screenId_,
            static_cast<int>(currentTask_.event), taskTimeoutMs, newQueueSize);

        // 更新监控数据（队列长度）
        monitorData_.UpdateQueueSize(targetScreenId, newQueueSize);

        // 标记任务开始执行，解锁避免阻塞
        isTaskRunning_ = true;
        lock.unlock();

        // 1. 提交任务到线程池执行（替换临时线程）
        threadPool_->Submit([this, task = currentTask_, taskTimeoutMs]() {
            ExecuteTask(task, taskTimeoutMs);
        });

        // 2. 启动高精度超时监控
        StartHighPrecisionTimeoutMonitor(currentTask_, taskTimeoutMs);
    }

    // 获取监控数据（外部统计用）
    TaskMonitorData GetMonitorData() const {
        return monitorData_;
    }

    // 重置监控数据
    void ResetMonitorData() {
        monitorData_.Reset();
    }

    // 注入连接任务执行器（原HandleScreenConnection）
    using ConnectExecutor = std::function<bool(const SessionOption&, ScreenTask&)>;
    void SetConnectExecutor(ConnectExecutor executor) {
        connectExecutor_ = std::move(executor);
    }

    // 注入断开任务执行器（原HandleScreenDisconnectEvent）
    using DisconnectExecutor = std::function<void(const SessionOption&, ScreenEvent, ScreenTask&)>;
    void SetDisconnectExecutor(DisconnectExecutor executor) {
        disconnectExecutor_ = std::move(executor);
    }

    // 注入原逻辑的锁和集合
    void SetScreenSetMutex(std::mutex* mutex) {
        screenSetMutex_ = mutex;
    }
    void SetConnectedScreenSet(std::unordered_set<uint64_t>* set) {
        connectedScreenSet_ = set;
    }

private:
    /************************ 高精度超时监控（优化超时精度） ************************/
    void StartHighPrecisionTimeoutMonitor(ScreenTask& task, uint32_t timeoutMs) {
        // 确保旧的超时线程已退出
        if (timeoutMonitorThread_.joinable()) {
            timeoutMonitorThread_.join();
        }

        // 高精度超时监控：用steady_clock计时，循环检查（精度微秒级）
        timeoutMonitorThread_ = std::thread([this, &task, timeoutMs]() {
            const auto timeoutDeadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
            const auto checkInterval = std::chrono::microseconds(100); // 100微秒检查一次（可配置）

            while (std::chrono::steady_clock::now() < timeoutDeadline) {
                // 检查任务是否已完成/取消/停止，提前退出
                {
                    std::lock_guard<std::mutex> lock(groupMutex_);
                    if (isStop_ || task.isCancelled_ || !isTaskRunning_) {
                        return;
                    }
                }
                std::this_thread::sleep_for(checkInterval);
            }

            // 超时触发：标记任务并通知完成
            std::lock_guard<std::mutex> lock(groupMutex_);
            if (!isStop_ && !task.isCancelled_ && isTaskRunning_) {
                task.isTimeout_ = true;
                monitorData_.timeoutTaskCount++;
                TLOGW(WmsLogTag::DMS,
                    "Task[%llu] timeout, screenId: %" PRIu64 ", event: %d",
                    (unsigned long long)task.taskId_, task.option.screenId_, static_cast<int>(task.event));
                OnTaskCompleted(true);
            }
        });
    }

    /************************ 任务执行（支持中断+耗时统计） ************************/
    void ExecuteTask(ScreenTask& task, uint32_t timeoutMs) {
        auto startTime = std::chrono::steady_clock::now();
        bool isSuccess = false;

        try {
            TLOGD(WmsLogTag::DMS,
                "Execute task[%llu], screenId: %" PRIu64 ", event: %d, isRotationLocked: %d",
                (unsigned long long)task.taskId_, task.option.screenId_,
                static_cast<int>(task.event), task.option.isRotationLocked_);

            if (task.event == ScreenEvent::CONNECTED) {
                // 执行连接任务（轮询中断标记，支持可中断）
                if (connectExecutor_ && !task.isTimeout_ && !task.isCancelled_) {
                    isSuccess = connectExecutor_(task.option, task);
                } else {
                    if (task.isTimeout_) {
                        TLOGW(WmsLogTag::DMS, "Connect task[%llu] timeout, skip execution", (unsigned long long)task.taskId_);
                    } else if (task.isCancelled_) {
                        TLOGW(WmsLogTag::DMS, "Connect task[%llu] cancelled, skip execution", (unsigned long long)task.taskId_);
                        monitorData_.cancelTaskCount++;
                    }
                    isSuccess = false;
                }

                // 超时则直接标记失败
                if (task.isTimeout_) {
                    isSuccess = false;
                }

                // 更新connectedScreenSet
                if (isSuccess && screenSetMutex_ && connectedScreenSet_) {
                    std::lock_guard<std::mutex> lock(*screenSetMutex_);
                    connectedScreenSet_->insert(task.option.screenId_);
                }
            } else if (task.event == ScreenEvent::DISCONNECTED) {
                // 执行断开任务（轮询中断标记，支持可中断）
                if (disconnectExecutor_ && !task.isTimeout_ && !task.isCancelled_) {
                    disconnectExecutor_(task.option, task.event, task);
                    isSuccess = true; // 断开任务执行即成功
                } else {
                    if (task.isTimeout_) {
                        TLOGW(WmsLogTag::DMS, "Disconnect task[%llu] timeout, skip execution", (unsigned long long)task.taskId_);
                    } else if (task.isCancelled_) {
                        TLOGW(WmsLogTag::DMS, "Disconnect task[%llu] cancelled, skip execution", (unsigned long long)task.taskId_);
                        monitorData_.cancelTaskCount++;
                    }
                    isSuccess = false;
                }
            }

            // 更新监控数据
            if (isSuccess) {
                monitorData_.successTaskCount++;
            } else {
                monitorData_.failTaskCount++;
            }

            TLOGI(WmsLogTag::DMS,
                "Task[%llu] %s, screenId: %" PRIu64 " rsId: %" PRIu64,
                (unsigned long long)task.taskId_, isSuccess ? "success" : "failed",
                task.option.screenId_, task.option.rsId_);

        } catch (const std::exception& e) {
            TLOGE(WmsLogTag::DMS,
                "Task[%llu] exception, screenId: %" PRIu64 ", error: %s",
                (unsigned long long)task.taskId_, task.option.screenId_, e.what());
            monitorData_.failTaskCount++;
            isSuccess = false;
        } catch (...) {
            TLOGE(WmsLogTag::DMS,
                "Task[%llu] unknown exception, screenId: %" PRIu64,
                (unsigned long long)task.taskId_, task.option.screenId_);
            monitorData_.failTaskCount++;
            isSuccess = false;
        }

        // 标记任务已取消（防止超时线程重复处理）
        task.isCancelled_ = true;
        
        // 统计执行耗时
        auto endTime = std::chrono::steady_clock::now();
        uint64_t execTimeMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
        monitorData_.UpdateExecTime(execTimeMs);

        // 非超时场景触发完成回调
        if (!task.isTimeout_) {
            OnTaskCompleted(false);
        }
    }

    // 任务执行完成/超时回调：通知调度器继续执行下一个
    void OnTaskCompleted(bool isTimeout = false) {
        std::lock_guard<std::mutex> lock(groupMutex_);
        isTaskRunning_ = false;
        
        if (isTimeout) {
            TLOGW(WmsLogTag::DMS,
                "Task[%llu] completed (timeout), screenId: %" PRIu64 ", event: %d",
                (unsigned long long)currentTask_.taskId_, currentTask_.option.screenId_,
                static_cast<int>(currentTask_.event));
        }

        TLOGD(WmsLogTag::DMS, "Task completed (timeout: %d), try schedule next task", isTimeout);
        cv_.notify_one();
        ScheduleNextTask();
    }

private:
    std::unordered_map<uint64_t, std::queue<ScreenTask>> screenTaskQueues_; // screenId -> 任务队列
    const size_t maxQueueCount_;                                          // 最大队列数
    const uint32_t defaultTimeoutMs_;                                    // 全局默认超时时间(ms)
    std::unordered_map<uint64_t, uint32_t> screenTimeoutMap_;             // 按screenId配置的超时时间
    std::mutex timeoutConfigMutex_;                                       // 保护screenTimeoutMap_

    std::mutex groupMutex_;                                               // 队列保护锁
    std::condition_variable cv_;                                          // 调度通知条件变量
    std::atomic<bool> isTaskRunning_;                                     // 是否有任务在执行
    std::atomic<bool> isStop_;                                            // 终止标记
    ScreenTask currentTask_;                                              // 当前执行的任务
    std::thread timeoutMonitorThread_;                                   // 超时监控线程
    std::atomic<uint64_t> nextTaskId_;                                    // 下一个任务ID（自增）

    std::unique_ptr<ThreadPool> threadPool_;                              // 任务执行线程池
    TaskMonitorData monitorData_;                                         // 任务监控数据

    // 外部注入的执行器
    ConnectExecutor connectExecutor_;                                     // 连接任务执行器
    DisconnectExecutor disconnectExecutor_;                               // 断开任务执行器

    // 原逻辑依赖
    std::mutex* screenSetMutex_{nullptr};                                // screenEventMutex_
    std::unordered_set<uint64_t>* connectedScreenSet_{nullptr};          // connectedScreenSet_
};

/************************ 5. 原类集成（支持差异化超时配置） ************************/
class ScreenSessionManagerClient {
public:
    ScreenSessionManagerClient() {
        // 初始化任务组：最大队列数10 + 默认超时3000ms + 线程池大小4
        screenTaskGroup_ = std::make_unique<ScreenTaskGroup>(10, 3000, 4);
        
        // 示例：为特定screenId配置差异化超时（如screenId=100超时5000ms）
        screenTaskGroup_->SetScreenTimeout(100, 5000);
        
        // 注入连接任务执行器（支持中断：轮询isTimeout_/isCancelled_）
        screenTaskGroup_->SetConnectExecutor(
            [this](const SessionOption& option, ScreenTask& task) {
                // 模拟阻塞操作（如网络IO），轮询中断标记
                for (int i = 0; i < 10; ++i) {
                    // 检查中断标记，立即退出
                    if (task.isTimeout_ || task.isCancelled_) {
                        TLOGW(WmsLogTag::DMS, "Connect task[%llu] interrupted, screenId: %" PRIu64,
                            (unsigned long long)task.taskId_, option.screenId_);
                        return false;
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // 模拟IO等待
                }
                // 原连接逻辑
                return HandleScreenConnection(option);
            }
        );
        
        // 注入断开任务执行器（支持中断：轮询isTimeout_/isCancelled_）
        screenTaskGroup_->SetDisconnectExecutor(
            [this](const SessionOption& option, ScreenEvent event, ScreenTask& task) {
                // 模拟阻塞操作（如网络IO），轮询中断标记
                for (int i = 0; i < 5; ++i) {
                    // 检查中断标记，立即退出
                    if (task.isTimeout_ || task.isCancelled_) {
                        TLOGW(WmsLogTag::DMS, "Disconnect task[%llu] interrupted, screenId: %" PRIu64,
                            (unsigned long long)task.taskId_, option.screenId_);
                        return;
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 模拟IO等待
                }
                // 原断开逻辑
                HandleScreenDisconnectEvent(option, event);
            }
        );
        
        // 注入原逻辑的锁和集合
        screenTaskGroup_->SetScreenSetMutex(&screenEventMutex_);
        screenTaskGroup_->SetConnectedScreenSet(&connectedScreenSet_);
    }

    void OnScreenConnectionChanged(SessionOption option, ScreenEvent screenEvent) {
        // 原日志输出
        TLOGI(WmsLogTag::DMS,
            "sId: %{public}" PRIu64 " sEvent: %{public}d rsId: %{public}" PRIu64 " name: %{public}s iName: %{public}s",
            option.screenId_, static_cast<int>(screenEvent), option.rsId_, option.name_.c_str(), option.innerName_.c_str());

        // 原过滤逻辑：无效任务直接丢弃
        std::unique_lock<std::mutex> lock(screenEventMutex_);
        auto iter = connectedScreenSet_.find(option.screenId_);
        if (iter == connectedScreenSet_.end()) {
            if (screenEvent == ScreenEvent::DISCONNECTED) {
                TLOGW(WmsLogTag::DMS,
                    "discard disconnect task, sid:%{public}" PRIu64" sEvent:%{public}d rsId: %{public}" PRIu64,
                    option.screenId_, static_cast<int>(screenEvent), option.rsId_);
                return;
            }
        } else {
            if (screenEvent == ScreenEvent::CONNECTED) {
                TLOGE(WmsLogTag::DMS,
                    "discard connect task, sid:%{public}" PRIu64" sEvent:%{public}d rsId: %{public}" PRIu64,
                    option.screenId_, static_cast<int>(screenEvent), option.rsId_);
                return;
            }
        }
        lock.unlock(); // 提前解锁，避免持有锁时操作任务组

        // 统一添加任务到任务组
        screenTaskGroup_->AddTask(option, screenEvent);

        // 触发任务调度
        screenTaskGroup_->ScheduleNextTask();
    }

    // 获取监控数据（外部监控用）
    TaskMonitorData GetTaskMonitorData() const {
        return screenTaskGroup_->GetMonitorData();
    }
    
    // 原断开事件处理函数（保留）
    void HandleScreenDisconnectEvent(const SessionOption& option, ScreenEvent screenEvent) {
        TLOGI(WmsLogTag::DMS,
            "Handle disconnect event, screenId: %" PRIu64 " rsId: %" PRIu64,
            option.screenId_, option.rsId_);
        // 原断开逻辑：比如从connectedScreenSet移除screenId
        std::lock_guard<std::mutex> lock(screenEventMutex_);
        connectedScreenSet_.erase(option.screenId_);
    }

private:
    // 原连接处理函数（保留）
    bool HandleScreenConnection(const SessionOption& option) {
        TLOGD(WmsLogTag::DMS,
            "Handle connect event, screenId: %" PRIu64 " rotation: %d",
            option.screenId_, option.rotation_);
        return true; // 示例返回，替换为真实逻辑
    }

    // 原成员变量
    std::mutex screenEventMutex_;
    std::unordered_set<uint64_t> connectedScreenSet_;

    // 新增：任务组
    std::unique_ptr<ScreenTaskGroup> screenTaskGroup_;
};