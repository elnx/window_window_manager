#pragma once
#include <mutex>
#include <map> // 核心：用std::map按screenId升序存储
#include <queue>
#include <atomic>
#include <functional>
#include <string>
#include <map>
#include <unordered_set>

// 原有类型定义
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

// 日志宏（保持原有）
#define TLOGI(tag, fmt, ...) printf("[INFO] " fmt "\n", ##__VA_ARGS__)
#define TLOGW(tag, fmt, ...) printf("[WARN] " fmt "\n", ##__VA_ARGS__)
#define TLOGE(tag, fmt, ...) printf("[ERROR] " fmt "\n", ##__VA_ARGS__)
#define TLOGD(tag, fmt, ...) printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
namespace WmsLogTag { enum DMS {}; }
#define PRIu64 "lu"

// 工具函数声明
std::string MapToString(const std::map<int, int>& map);

// 事件任务结构体：封装screenId对应的事件和参数
struct EventTask {
    SessionOption option;
    ScreenEvent event;
};

class ScreenSessionManagerClient {
public:
    ScreenSessionManagerClient() : isTaskRunning_(false) {}
    ~ScreenSessionManagerClient() = default;

    // 原有核心函数
    void OnScreenConnectionChanged(SessionOption option, ScreenEvent screenEvent);

private:
    // 核心：执行最小screenId的首个事件
    void ExecuteMinScreenIdTask();
    // 核心：执行单个事件任务（封装原有业务逻辑）
    void ExecuteEventTask(const EventTask& task);
    // 原有业务函数
    bool HandleScreenConnection(const SessionOption& option);
    void HandleScreenDisconnectEvent(const SessionOption& option, ScreenEvent screenEvent);

private:
    // ---------- 核心数据结构 ----------
    // std::map：天然按screenId升序排序，直接取begin()就是最小screenId
    std::map<uint64_t, std::queue<EventTask>> screenEventMap_;
    std::mutex mapMutex_; // 保护screenEventMap_的线程安全锁
    std::atomic<bool> isTaskRunning_; // 标记是否有任务在执行（保证串行）

    // ---------- 原有业务成员 ----------
    std::mutex screenEventMutex_;
    std::unordered_set<uint64_t> connectedScreenSet_;
};



#include "ScreenSessionManagerClient.h"

// 工具函数实现
std::string MapToString(const std::map<int, int>& map) {
    std::string str;
    for (const auto& p : map) {
        str += std::to_string(p.first) + ":" + std::to_string(p.second) + ",";
    }
    return str;
}

// ---------- 核心逻辑：OnScreenConnectionChanged（改造后） ----------
void ScreenSessionManagerClient::OnScreenConnectionChanged(SessionOption option, ScreenEvent screenEvent) {
    // 原有日志输出
    TLOGI(WmsLogTag::DMS,
        "sId: %{public}" PRIu64 " sEvent: %{public}d rsId: %{public}" PRIu64 " name: %{public}s iName: %{public}s",
        option.screenId_, static_cast<int>(screenEvent), option.rsId_, option.name_.c_str(), option.innerName_.c_str());

    // 原有过滤逻辑（完全保留）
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
    lock.unlock(); // 提前释放业务锁，避免阻塞队列操作

    // ---------- 核心改造：将事件加入对应screenId的队列 ----------
    EventTask task{option, screenEvent};
    {
        std::lock_guard<std::mutex> mapLock(mapMutex_);
        // 1. 找到/创建对应screenId的队列，加入事件
        screenEventMap_[option.screenId_].push(task);
        TLOGI(WmsLogTag::DMS,
            "Add event to screenId: %" PRIu64 " queue, queue size: %zu, total screenId count: %zu",
            option.screenId_, screenEventMap_[option.screenId_].size(), screenEventMap_.size());
    }

    // ---------- 触发执行：仅当无任务执行时，启动最小screenId任务执行 ----------
    if (!isTaskRunning_.load()) {
        ExecuteMinScreenIdTask();
    }
}

// ---------- 核心逻辑：执行最小screenId的首个事件 ----------
void ScreenSessionManagerClient::ExecuteMinScreenIdTask() {
    EventTask currentTask;
    uint64_t currentScreenId = 0;
    bool hasTask = false;

    // 第一步：加锁取出最小screenId的首个事件
    {
        std::lock_guard<std::mutex> mapLock(mapMutex_);
        // 遍历std::map（天然升序），找第一个非空队列的screenId
        for (auto& pair : screenEventMap_) {
            if (!pair.second.empty()) {
                currentScreenId = pair.first;
                currentTask = pair.second.front(); // 取队首（最先存储的事件）
                pair.second.pop(); // 移除已取出的事件
                hasTask = true;
                // 如果该screenId的队列已空，从map中移除（节省资源）
                if (pair.second.empty()) {
                    screenEventMap_.erase(pair.first);
                    TLOGI(WmsLogTag::DMS, "ScreenId: %" PRIu64 " queue empty, remove from map", currentScreenId);
                }
                break; // 找到最小screenId，退出遍历
            }
        }
    }

    // 无任务则直接返回
    if (!hasTask) {
        TLOGI(WmsLogTag::DMS, "No task to execute, map is empty");
        isTaskRunning_.store(false);
        return;
    }

    // 第二步：标记任务开始执行，执行当前事件
    isTaskRunning_.store(true);
    TLOGI(WmsLogTag::DMS,
        "Start execute task, screenId: %" PRIu64 ", event: %d",
        currentScreenId, static_cast<int>(currentTask.event));
    ExecuteEventTask(currentTask);

    // 第三步：任务执行完后，递归检查是否还有任务需要执行
    ExecuteMinScreenIdTask();
}

// ---------- 核心逻辑：执行单个事件任务（复用原有业务逻辑） ----------
void ScreenSessionManagerClient::ExecuteEventTask(const EventTask& task) {
    std::lock_guard<std::mutex> lock(screenEventMutex_); // 任务内加业务锁，保证原子性
    try {
        const auto& option = task.option;
        const auto& event = task.event;

        // 原有业务逻辑（完全复用）
        if (event == ScreenEvent::CONNECTED) {
            TLOGD(WmsLogTag::DMS, "ScreenSessionManagerClient processing callback, isRotationLocked: %{public}d"
                  "rotation: %{public}d, rotationOrientationMap: %{public}s",
                  option.isRotationLocked_, option.rotation_, MapToString(option.rotationOrientationMap_).c_str());
            if (HandleScreenConnection(option)) {
                connectedScreenSet_.insert(option.screenId_);
                TLOGI(WmsLogTag::DMS,
                    "screen event wait connecting, sId: %{public}" PRIu64 " sEvent: %{public}d rsId: %{public}" PRIu64,
                    option.screenId_, static_cast<int>(event), option.rsId_);
            } else {
                TLOGI(WmsLogTag::DMS,
                    "screen event not conent, sId: %{public}" PRIu64 " sEvent: %{public}d rsId: %{public}" PRIu64,
                    option.screenId_, static_cast<int>(event), option.rsId_);
            }
        }
        if (event == ScreenEvent::DISCONNECTED) {
            HandleScreenDisconnectEvent(option, event);
        }

        TLOGI(WmsLogTag::DMS,
            "Task execute success, screenId: %" PRIu64 ", event: %d",
            option.screenId_, static_cast<int>(event));
    } catch (const std::exception& e) {
        TLOGE(WmsLogTag::DMS,
            "Task execute exception, screenId: %" PRIu64 ", error: %s",
            task.option.screenId_, e.what());
    } catch (...) {
        TLOGE(WmsLogTag::DMS,
            "Task execute unknown exception, screenId: %" PRIu64,
            task.option.screenId_);
    }
}

// ---------- 原有业务函数实现（替换为你的真实逻辑） ----------
bool ScreenSessionManagerClient::HandleScreenConnection(const SessionOption& option) {
    // 示例：替换为你的真实连接逻辑
    TLOGI(WmsLogTag::DMS, "HandleScreenConnection for screenId: %" PRIu64, option.screenId_);
    return true;
}

void ScreenSessionManagerClient::HandleScreenDisconnectEvent(const SessionOption& option, ScreenEvent screenEvent) {
    // 示例：替换为你的真实断开逻辑
    TLOGI(WmsLogTag::DMS, "HandleScreenDisconnectEvent for screenId: %" PRIu64, option.screenId_);
    connectedScreenSet_.erase(option.screenId_);
}