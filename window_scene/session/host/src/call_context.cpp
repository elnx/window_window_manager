#include "CallContext.hpp"
using namespace callctx;

void asyncWorkExample() {
    CallContextData ctx = {.C = 42, .userId = "alice"};
    ScopedCallContext scoped(ctx);  // 自动设置 thread_local 上下文

    withCallContext([](const CallContextData& ctx) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "C = " << ctx.C << ", user = " << ctx.userId << std::endl;
    });

    withCallContext([](const CallContextData& ctx) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "C = " << ctx.C << ", user = " << ctx.userId << std::endl;
    });
}