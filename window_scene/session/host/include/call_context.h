#pragma once

#include <optional>
#include <string>
#include <functional>
#include <thread>
#include <mutex>
#include <iostream>

namespace callctx {

// ========== 1. 定义上下文数据结构 ==========
struct CallContextData {
    int C = 0;
    std::string userId;

    // 你可以按需添加更多字段
    // std::string traceId;
    // std::string requestId;
};

// ========== 2. thread_local 上下文管理类 ==========
class CallContext {
public:
    static void set(const CallContextData& ctx) {
        getInternal() = ctx;
    }

    static std::optional<CallContextData> get() {
        return getInternal();
    }

    static void clear() {
        getInternal().reset();
    }

private:
    static thread_local std::optional<CallContextData>& getInternal() {
        static thread_local std::optional<CallContextData> ctx;
        return ctx;
    }
};

// ========== 3. RAII 封装：Scoped 设置上下文 ==========
class ScopedCallContext {
public:
    explicit ScopedCallContext(const CallContextData& ctx) {
        CallContext::set(ctx);
    }

    ~ScopedCallContext() {
        CallContext::clear();
    }
};

// ========== 4. 快照 + 异步包装器 ==========
inline void withCallContext(std::function<void(const CallContextData&)> func) {
    auto ctxOpt = CallContext::get();
    if (ctxOpt) {
        auto captured = *ctxOpt; // 捕获调用时的快照
        std::thread([func = std::move(func), captured]() {
            CallContext::set(captured); // 在异步中重建上下文（可选）
            func(captured);
            CallContext::clear();       // 清理防泄露
        }).detach();
    } else {
        // 没有上下文也可以执行，但可能不符合预期
        std::thread([func = std::move(func)]() {
            func(CallContextData{}); // 传一个空默认上下文
        }).detach();
    }
}

} // namespace callctx
