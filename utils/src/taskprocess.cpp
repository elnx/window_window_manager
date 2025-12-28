// 改造1：OnScreenConnectionChanged中按固定顺序加锁
void ScreenSessionManagerClient::OnScreenConnectionChanged(...) {
    // 步骤1：先拿mapMutex_（若需要），再拿screenEventMutex_（严格顺序）
    std::unique_lock<std::mutex> mapLock(mapMutex_, std::defer_lock); // 延迟加锁
    std::unique_lock<std::mutex> eventLock(screenEventMutex_, std::defer_lock);
    
    // 按固定顺序加锁（std::lock保证不死锁）
    std::lock(mapLock, eventLock);

    // 原有过滤逻辑（此时已持有两个锁，但顺序固定）
    auto iter = connectedScreenSet_.find(option.screenId_);
    // ... 过滤逻辑

    eventLock.unlock(); // 立即释放screenEventMutex_，仅保留mapLock
    // 入队逻辑（仅持有mapMutex_）
    EventTask task{option, screenEvent};
    screenEventMap_[option.screenId_].push(task);
    mapLock.unlock();

    // 触发执行（无锁）
    if (!isTaskRunning_.load()) {
        ExecuteMinScreenIdTask();
    }
}

// 改造2：ExecuteEventTask中仅在必要时拿screenEventMutex_，且禁止嵌套拿mapMutex_
void ScreenSessionManagerClient::ExecuteEventTask(...) {
    // 仅在访问业务数据时加screenEventMutex_，且不调用任何可能拿mapMutex_的函数
    if (event == ScreenEvent::CONNECTED) {
        std::lock_guard<std::mutex> lock(screenEventMutex_);
        // 执行连接逻辑，禁止调用OnScreenConnectionChanged
        if (HandleScreenConnection(option)) {
            connectedScreenSet_.insert(option.screenId_);
        }
    }
    // ... 其他逻辑
}

// 头文件新增
#include <chrono>
#include <thread>
#include <atomic>

struct EventTask {
    SessionOption option;
    ScreenEvent event;
    uint32_t timeoutMs_{5000}; // 任务超时时间（5秒）
    std::atomic<bool> isCancelled_{false}; // 任务取消标记
};

class ScreenSessionManagerClient {
private:
    std::atomic<bool> taskWatchdog_{false}; // 看门狗标记
    // ... 其他成员
};

// 改造ExecuteEventTask：添加超时监控
void ScreenSessionManagerClient::ExecuteEventTask(const EventTask& task) {
    std::atomic<bool> taskDone{false};
    std::thread watchdogThread([&]() {
        // 看门狗：超时则标记任务取消
        std::this_thread::sleep_for(std::chrono::milliseconds(task.timeoutMs_));
        if (!taskDone.load()) {
            task.isCancelled_.store(true);
            taskWatchdog_.store(true);
            TLOGW(WmsLogTag::DMS, "Task timeout for screenId: %" PRIu64, task.option.screenId_);
        }
    });

    try {
        std::lock_guard<std::mutex> lock(screenEventMutex_);
        if (task.isCancelled_.load()) {
            TLOGW(WmsLogTag::DMS, "Task cancelled before execute, screenId: %" PRIu64, task.option.screenId_);
            taskDone.store(true);
            return;
        }

        // 业务逻辑中检查取消标记，避免死循环
        if (event == ScreenEvent::CONNECTED) {
            if (HandleScreenConnection(option, task.isCancelled_)) { // 传入取消标记
                connectedScreenSet_.insert(option.screenId_);
            }
        }
        taskDone.store(true);
    } catch (...) {
        taskDone.store(true);
    }

    watchdogThread.join();
    // 超时则强制标记任务完成，释放所有锁
    if (task.isCancelled_.load() || taskWatchdog_.load()) {
        isTaskRunning_.store(false);
        taskWatchdog_.store(false);
    }
}

// 改造HandleScreenConnection：支持取消
bool ScreenSessionManagerClient::HandleScreenConnection(const SessionOption& option, std::atomic<bool>& isCancelled) {
    // 业务逻辑中定期检查取消标记，避免死循环
    while (/* 硬件交互中 */) {
        if (isCancelled.load()) {
            TLOGW(WmsLogTag::DMS, "Task cancelled, screenId: %" PRIu64, option.screenId_);
            return false;
        }
        // ... 硬件交互逻辑
    }
    return true;
}

void ScreenSessionManagerClient::ExecuteMinScreenIdTask() {
    while (true) {
        EventTask currentTask;
        uint64_t currentScreenId = 0;
        bool hasTask = false;

        // 1. 取最小screenId的任务（仅持有mapMutex_）
        {
            std::lock_guard<std::mutex> mapLock(mapMutex_);
            auto it = screenEventMap_.begin();
            while (it != screenEventMap_.end()) {
                if (!it->second.empty()) {
                    currentScreenId = it->first;
                    currentTask = it->second.front();
                    it->second.pop();
                    hasTask = true;
                    if (it->second.empty()) {
                        screenEventMap_.erase(it);
                    }
                    break;
                }
                ++it;
            }
        }

        // 2. 无任务则退出循环
        if (!hasTask) {
            isTaskRunning_.store(false);
            break;
        }

        // 3. 执行任务（仅持有screenEventMutex_，无mapMutex_）
        isTaskRunning_.store(true);
        ExecuteEventTask(currentTask);
    }
}

// 示例：获取screenEventMutex_时添加超时
bool TryLockWithTimeout(std::mutex& mtx, uint32_t timeoutMs) {
    std::unique_lock<std::mutex> lock(mtx, std::defer_lock);
    return lock.try_lock_for(std::chrono::milliseconds(timeoutMs));
}

// 在ExecuteEventTask中使用
void ScreenSessionManagerClient::ExecuteEventTask(...) {
    if (!TryLockWithTimeout(screenEventMutex_, 1000)) { // 1秒超时
        TLOGE(WmsLogTag::DMS, "Get screenEventMutex_ timeout, screenId: %" PRIu64, task.option.screenId_);
        isTaskRunning_.store(false);
        return;
    }
    // ... 业务逻辑（此时已拿到锁）
}