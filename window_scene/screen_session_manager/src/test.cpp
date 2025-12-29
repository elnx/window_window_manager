#ifndef SCREEN_EVENT_MANAGER_H
#define SCREEN_EVENT_MANAGER_H

#include <map>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <memory>
#include "ScreenSession.h" // 假设包含ScreenId、ScreenEvent、SessionOption等定义
#include "IScreenSessionManagerClient.h" // 假设包含IScreenSessionManagerClient定义

struct ScreenEventTask {
    ScreenId screenId;
    SessionOption sessionOption;
    ScreenEvent event;
    sptr<IScreenSessionManagerClient> clientProxy;
};

class ScreenEventManager {
public:
    ScreenEventManager();
    ~ScreenEventManager();

    // 添加任务到队列
    void AddTask(ScreenId screenId, const SessionOption& option, ScreenEvent event, 
                 const sptr<IScreenSessionManagerClient>& client);

private:
    // 任务处理线程函数
    void ProcessTasks();

    // 存储任务：key为ScreenId（自动按从小到大排序），value为任务队列（按添加顺序执行）
    std::map<ScreenId, std::queue<ScreenEventTask>> taskMap_;
    std::mutex taskMutex_;
    std::condition_variable taskCond_;
    std::thread processThread_;
    bool isRunning_;
};

#endif // SCREEN_EVENT_MANAGER_H


#include "ScreenEventManager.h"
#include <TLOG.h> // 假设包含日志工具

ScreenEventManager::ScreenEventManager() : isRunning_(true) {
    // 启动任务处理线程
    processThread_ = std::thread(&ScreenEventManager::ProcessTasks, this);
}

ScreenEventManager::~ScreenEventManager() {
    // 停止线程
    isRunning_ = false;
    taskCond_.notify_one();
    if (processThread_.joinable()) {
        processThread_.join();
    }
}

void ScreenEventManager::AddTask(ScreenId screenId, const SessionOption& option, ScreenEvent event,
                                const sptr<IScreenSessionManagerClient>& client) {
    std::lock_guard<std::mutex> lock(taskMutex_);
    // 添加任务到对应ScreenId的队列
    taskMap_[screenId].push({screenId, option, event, client});
    TLOGI(WmsLogTag::DMS, "Add task, screenId: %" PRIu64 ", task count: %zu", 
          screenId, taskMap_[screenId].size());
    // 通知处理线程有新任务
    taskCond_.notify_one();
}

void ScreenEventManager::ProcessTasks() {
    while (isRunning_) {
        std::unique_lock<std::mutex> lock(taskMutex_);
        // 等待任务或退出信号
        taskCond_.wait(lock, [this]() { 
            return !isRunning_ || !taskMap_.empty(); 
        });

        if (!isRunning_) {
            break;
        }

        // 取出最小ScreenId的第一个任务
        auto it = taskMap_.begin();
        if (it == taskMap_.end()) {
            continue;
        }

        ScreenEventTask task = it->second.front();
        it->second.pop();
        // 如果队列空了，移除该ScreenId的键
        if (it->second.empty()) {
            taskMap_.erase(it);
        }

        lock.unlock(); // 释放锁，允许添加新任务

        // 执行任务
        if (task.clientProxy) {
            TLOGI(WmsLogTag::DMS, "Process task, screenId: %" PRIu64 ", event: %d", 
                  task.screenId, static_cast<int>(task.event));
            task.clientProxy->OnScreenConnectionChanged(task.sessionOption, task.event);
        } else {
            TLOGE(WmsLogTag::DMS, "Client proxy is null for screenId: %" PRIu64, task.screenId);
        }
    }
}