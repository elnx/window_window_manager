#ifndef SCREEN_CONNECTION_MANAGER_H
#define SCREEN_CONNECTION_MANAGER_H

#include <map>
#include <queue>
#include <mutex>
#include <functional>
#include "task_sequence_process.h"

namespace OHOS::Rosen {
class ScreenConnectionManager {
public:
    static ScreenConnectionManager& GetInstance();
    void AddScreenConnectionTask(uint32_t screenId, const std::function<void()>& task);

private:
    ScreenConnectionManager();
    ~ScreenConnectionManager() = default;
    ScreenConnectionManager(const ScreenConnectionManager&) = delete;
    ScreenConnectionManager& operator=(const ScreenConnectionManager&) = delete;

    void ProcessNextTask();

    std::mutex mapMutex_;
    std::map<uint32_t, std::queue<std::function<void()>>> screenTasks_; // 按screenId排序，小的在前
    TaskSequenceProcess taskProcessor_;
};
} // namespace OHOS::Rosen

#endif // SCREEN_CONNECTION_MANAGER_H
#include "screen_connection_manager.h"
#include "window_manager_hilog.h"

namespace OHOS::Rosen {
ScreenConnectionManager::ScreenConnectionManager() : taskProcessor_(1) {}

ScreenConnectionManager& ScreenConnectionManager::GetInstance() {
    static ScreenConnectionManager instance;
    return instance;
}

void ScreenConnectionManager::AddScreenConnectionTask(uint32_t screenId, const std::function<void()>& task) {
    std::lock_guard<std::mutex> lock(mapMutex_);
    // 将任务添加到对应screenId的队列
    screenTasks_[screenId].push(task);
    TLOGI(WmsLogTag::DMS, "Add task for screenId: %{public}u, current queue size: %{public}zu",
          screenId, screenTasks_[screenId].size());
    
    // 触发任务处理
    taskProcessor_.AddTask([this]() {
        ProcessNextTask();
    });
}

void ScreenConnectionManager::ProcessNextTask() {
    std::function<void()> currentTask;
    uint32_t currentScreenId = 0;
    bool hasTask = false;

    // 查找最小screenId的首个任务
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        if (!screenTasks_.empty()) {
            auto it = screenTasks_.begin();
            currentScreenId = it->first;
            if (!it->second.empty()) {
                currentTask = it->second.front();
                it->second.pop();
                // 如果队列空了，移除该screenId的键
                if (it->second.empty()) {
                    screenTasks_.erase(it);
                }
                hasTask = true;
            }
        }
    }

    if (hasTask && currentTask) {
        TLOGI(WmsLogTag::DMS, "Execute task for screenId: %{public}u", currentScreenId);
        currentTask(); // 执行实际任务（包含clientProxy->OnScreenConnectionChanged调用）
        
        // 执行完毕后检查是否有下一个任务
        taskProcessor_.FinishTask();
    } else {
        TLOGI(WmsLogTag::DMS, "No more tasks to process");
        taskProcessor_.FinishTask();
    }
}
} // namespace OHOS::Rosen
使用说明
当需要调用clientProxy->OnScreenConnectionChanged时，通过以下方式添加任务：
cpp
运行
// 假设参数已准备好
auto task = [clientProxy, screenSession, screenId, rotationOptions]() {
    clientProxy->OnScreenConnectionChanged(
        GetSessionOption(screenSession, screenId, rotationOptions),
        ScreenEvent::CONNECTED
    );
};
ScreenConnectionManager::GetInstance().AddScreenConnectionTask(screenId, task);

#include "task_sequence_process.h"
#include <map>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

namespace OHOS::Rosen {
class ScreenTaskManager {
public:
    // 单例模式，确保全局唯一实例
    static ScreenTaskManager& GetInstance() {
        static ScreenTaskManager instance;
        return instance;
    }

    // 添加任务到对应screenId的队列
    void AddScreenTask(uint32_t screenId, const std::function<void()>& task) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // 为screenId创建对应的任务队列（如果不存在）
        if (screenQueues_.find(screenId) == screenQueues_.end()) {
            screenQueues_[screenId] = std::make_unique<TaskSequenceProcess>(1); // 每个队列长度为1
        }

        // 包装任务，添加执行完成后的回调（用于触发下一个任务）
        auto wrappedTask = [this, screenId, task]() {
            task(); // 执行原始任务
            OnTaskFinished(screenId); // 任务完成后通知管理器
        };

        // 添加到对应队列
        screenQueues_[screenId]->AddTask(wrappedTask);

        // 将screenId加入优先队列（去重）
        if (std::find(pendingScreens_.begin(), pendingScreens_.end(), screenId) == pendingScreens_.end()) {
            pendingScreens_.push(screenId);
        }

        // 如果当前没有任务在执行，立即触发执行
        if (!isRunning_.load()) {
            TriggerNextTask();
        }
    }

private:
    ScreenTaskManager() = default;
    ~ScreenTaskManager() = default;

    // 任务执行完成后触发下一个任务
    void OnTaskFinished(uint32_t screenId) {
        std::lock_guard<std::mutex> lock(mutex_);
        isRunning_.store(false);
        
        // 检查当前screenId的队列是否还有任务
        if (screenQueues_.count(screenId) && !screenQueues_[screenId]->IsEmpty()) { // 需要给TaskSequenceProcess添加IsEmpty方法，或通过尝试Pop判断
            pendingScreens_.push(screenId);
        }

        // 触发下一个任务
        TriggerNextTask();
    }

    // 触发下一个最高优先级（最小screenId）的任务
    void TriggerNextTask() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (isRunning_.load() || pendingScreens_.empty()) {
            return;
        }

        // 获取最小screenId
        uint32_t minScreenId = pendingScreens_.top();
        pendingScreens_.pop();

        // 执行对应队列的任务
        if (screenQueues_.count(minScreenId)) {
            isRunning_.store(true);
            screenQueues_[minScreenId]->ExecTask();
        }
    }

    // 检查队列是否为空（由于不能修改原有类，这里用尝试Pop的方式判断，实际使用时可优化）
    bool IsQueueEmpty(TaskSequenceProcess* queue) {
        auto task = queue->PopFromQueue();
        if (task) {
            queue->PushToQueue(task); // 放回任务
            return false;
        }
        return true;
    }

    std::mutex mutex_;
    std::atomic<bool> isRunning_{false}; // 标记当前是否有任务在执行
    std::map<uint32_t, std::unique_ptr<TaskSequenceProcess>> screenQueues_; // screenId到任务队列的映射
    std::priority_queue<uint32_t, std::vector<uint32_t>, std::greater<uint32_t>> pendingScreens_; // 按screenId升序的优先队列
};
} // namespace OHOS::Rosen

// 执行下一个任务（从最小screenId队列取任务）
void ScreenSessionManager::ExecuteNextScreenTask() {
    std::lock_guard<std::mutex> lock(screenTaskMutex_);

    // 若当前有任务执行或无任务队列，直接返回
    if (isTaskExecuting_ || screenTaskQueues_.empty()) {
        return;
    }

    // 获取最小screenId的任务队列（map默认按key升序，第一个即为最小）
    auto it = screenTaskQueues_.begin();
    if (it->second.empty()) {
        screenTaskQueues_.erase(it); // 清理空队列
        return ExecuteNextScreenTask(); // 递归检查下一个队列
    }

    // 取出队列中的第一个任务
    std::function<void()> task = it->second.front();
    it->second.pop();
    // 若队列空了，移除该screenId的队列
    if (it->second.empty()) {
        screenTaskQueues_.erase(it);
    }

    // 标记为正在执行
    isTaskExecuting_ = true;

    // 解锁后执行任务（避免任务执行时持有锁）
    lock.unlock();

    // 执行实际任务（调用OnScreenConnectionChanged）
    task();

    // 任务执行完成，更新状态并尝试执行下一个任务
    isTaskExecuting_ = false;
    ExecuteNextScreenTask();
}

// 添加任务到对应screenId的队列
void ScreenSessionManager::AddScreenConnectionTask(int screenId, const RotationOptions& rotationOptions) {
    // 封装任务：捕获screenId和rotationOptions，执行OnScreenConnectionChanged
    auto task = [this, screenId, rotationOptions]() {
        clientProxy->OnScreenConnectionChanged(
            GetSessionOption(screenSession, screenId, rotationOptions), // 假设screenSession可访问
            ScreenEvent::CONNECTED
        );
    };

    std::lock_guard<std::mutex> lock(screenTaskMutex_);
    // 将任务加入对应screenId的队列（自动创建队列 if not exists）
    screenTaskQueues_[screenId].push(task);

    // 尝试执行下一个任务（若当前无任务执行，则触发执行）
    if (!isTaskExecuting_) {
        // 解锁后调用，避免嵌套锁
        lock.unlock();
        ExecuteNextScreenTask();
    }
}

#include <mutex>
#include <map>
#include <queue>
#include <functional>
#include <atomic>

class ScreenSessionManager {
private:
    // 保护任务队列的互斥锁
    std::mutex screenTaskMutex_;
    // 任务队列映射：key为screenId（自动按升序排序），value为对应任务队列
    std::map<int, std::queue<std::function<void()>>> screenTaskQueues_;
    // 标记当前是否有任务正在执行（原子变量保证线程安全）
    std::atomic<bool> isTaskExecuting_{false};

    // 执行下一个任务（内部私有方法）
    void ExecuteNextScreenTask();

public:
    // 添加屏幕连接任务到队列
    void AddScreenConnectionTask(int screenId, const RotationOptions& rotationOptions);
    // ... 其他已有成员
};


#include <mutex>
#include <map>
#include <atomic>
#include "task_sequence_process.h"

class ScreenSessionManager {
private:
    // 保护任务管理器映射的互斥锁
    std::mutex screenTaskMutex_;
    // 每个screenId对应一个TaskSequenceProcess（队列长度默认1）
    std::map<int, std::unique_ptr<TaskSequenceProcess>> screenTaskProcessors_;
    // 标记当前是否有任务正在执行（确保全局唯一执行）
    std::atomic<bool> isGlobalTaskRunning_{false};

    // 执行下一个最小screenId的任务
    void ExecuteNextMinScreenTask();

public:
    // 添加OnScreenConnectionChanged任务
    void AddScreenConnectionTask(int screenId, const RotationOptions& rotationOptions);
    // ... 其他已有成员
};

// 执行下一个最小screenId的任务
void ScreenSessionManager::ExecuteNextMinScreenTask() {
    std::lock_guard<std::mutex> lock(screenTaskMutex_);

    // 若已有任务在执行，或无任务队列，直接返回
    if (isGlobalTaskRunning_ || screenTaskProcessors_.empty()) {
        return;
    }

    // 找到最小screenId的任务处理器（map默认按key升序，第一个即为最小）
    auto it = screenTaskProcessors_.begin();
    auto& processor = it->second;

    // 尝试从该处理器中取出任务执行
    std::function<void()> task = processor->PopFromQueue();
    if (!task) {
        // 任务队列为空，移除该处理器
        screenTaskProcessors_.erase(it);
        // 递归检查下一个最小screenId
        return ExecuteNextMinScreenTask();
    }

    // 标记全局任务开始执行
    isGlobalTaskRunning_ = true;

    // 解锁后执行任务（避免任务执行时持有锁）
    lock.unlock();

    // 执行任务，并在任务完成后触发下一个任务
    task();

    // 任务执行完成，更新状态并检查下一个任务
    isGlobalTaskRunning_ = false;
    ExecuteNextMinScreenTask();
}

// 添加任务到对应screenId的队列，并触发执行
void ScreenSessionManager::AddScreenConnectionTask(int screenId, const RotationOptions& rotationOptions) {
    std::lock_guard<std::mutex> lock(screenTaskMutex_);

    // 为当前screenId创建TaskSequenceProcess（默认队列长度1，符合需求）
    if (screenTaskProcessors_.find(screenId) == screenTaskProcessors_.end()) {
        screenTaskProcessors_[screenId] = std::make_unique<TaskSequenceProcess>(1); // 显式指定长度1
    }
    auto& processor = screenTaskProcessors_[screenId];

    // 封装任务：执行OnScreenConnectionChanged，无需手动调用FinishTask（由ExecuteNextMinScreenTask链式触发）
    auto task = [this, screenId, rotationOptions]() {
        clientProxy->OnScreenConnectionChanged(
            GetSessionOption(screenSession, screenId, rotationOptions), // 假设screenSession可访问
            ScreenEvent::CONNECTED
        );
    };

    // 将任务推入对应screenId的队列（TaskSequenceProcess会自动维护队列长度为1）
    processor->PushToQueue(task);

    // 若当前无全局任务执行，触发执行下一个任务
    if (!isGlobalTaskRunning_) {
        // 解锁后调用，避免嵌套锁
        lock.unlock();
        ExecuteNextMinScreenTask();
    }
}