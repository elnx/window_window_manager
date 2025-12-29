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