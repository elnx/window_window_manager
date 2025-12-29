# PiP 核心层 `wm` 单元测试补齐计划（test_plan.md）

> 对应报告：`unittest.md`（接口编号与覆盖矩阵）  
> 目标：以最小改动成本补齐 **高风险/高收益** 的 UT 缺口，优先保障 PiP 的状态机、事件分发与 native/web 回调稳定性。

---

### 1. 总体策略

- **优先级原则**
  - **P0**：纯逻辑、无外部依赖、回归风险高（回调映射/集合维护/分发正确性）
  - **P1**：需要少量 mock 但仍可稳定跑（Manager 转发、Base 的窗口 size/start observer）
  - **P2**：依赖系统/窗口/导航环境较重（AutoStart 导航分支、NDK Create/Start 真正成功路径）
- **落地原则**
  - 尽量新增“小而专”的测试文件，避免把已有 `*_test.cpp` 变得难维护
  - 如果必须触达私有/静态内部状态（如 `oh_window_pip.cpp` 的 ID map），优先通过“行为驱动”间接验证；不行再考虑加 **可测试钩子**（仅在 `#ifdef UNIT_TEST` 下暴露）

---

### 2. 待补充 UT 修改计划（按优先级）

| 优先级 | 对应编号（unittest.md） | 目标接口/能力点 | 建议改动 | 建议新增/修改文件 | 关键用例（摘要） | 依赖/风险 |
|---|---|---|---|---|---|---|
| P0 | 7.1~7.3 | `NativePiPWindowListener` 全回调映射与空指针保护 | 新增 UT | `wm/test/unittest/native_pip_window_listener_test.cpp` | 生命周期 state 映射正确；control/resize/start 参数透传；callback==nullptr 不调用 | 无（纯逻辑） |
| P0 | 6.7 | `WebPictureInPictureControllerInterface`：回调真实触发链路 | 新增 UT | `wm/test/unittest/web_picture_in_picture_controller_interface_test.cpp`（追加用例）或新建 `web_pip_controller_interface_callback_test.cpp` | 注册后，手动触发 `NativePiPWindowListener::OnXxx`，断言函数指针收到正确参数 | 需要能拿到 listener 实例（可在测试中直接 new） |
| P1 | 2.16/2.17/2.18/2.20 | `PictureInPictureControllerBase`：windowSize/start observer、UnregisterAll、getter、surfaceId | 新增 UT（建议独立于 controller_test） | `wm/test/unittest/picture_in_picture_controller_base_test.cpp` | Register/Unregister/重复注册契约；UnregisterAll 清空；getter 返回集合；Set/GetSurfaceId | 需要一个最小可实例化的派生类（测试内定义 stub 派生） |
| P1 | 1.9/1.10 | `PictureInPictureManager`：`DoControlEvent` / `PipSizeChange` 转发 | 追加 UT | `wm/test/unittest/picture_in_picture_manager_test.cpp` | 无 active 不崩溃；有 active 时转发到 controller（可用 stub controller + 计数器） | 需要可注入/可观测的 controller 实现 |
| P1 | 9.3 | `WindowSessionImpl::NotifyPipWindowSizeChange` | 追加 UT | `wm/test/unittest/window_session_impl_test4.cpp`（追加用例） | 返回 WS_OK；（可选）handler 同步执行时断言 manager 被调用 | handler_ 多为异步，若无法同步执行则只做基础覆盖 |
| P2 | 1.11 | `PictureInPictureManager::AutoStartPipWindow` 导航分支 | 追加 UT | `wm/test/unittest/picture_in_picture_manager_test.cpp`（新增一组用例） | navController null / top 非 destination / handle 未注册 / wptr 失效 / promote fail / 成功 start | 依赖 `NavigationController::GetNavigationController` & `WindowSceneSessionImpl::GetMainWindowWithId` 的可 mock 性 |
| P2 | 8.7 | `oh_window_pip.cpp`：ID map 边界 / started 禁删 | 追加 UT（可测性评估后再做） | `wm/test/unittest/oh_window_pip_test.cpp` | 填满 ID map 的边界；DeletePip 在 started=TRUE 时返回 param error | 目前 started 路径可能依赖 Start 成功；可能需要 `#ifdef UNIT_TEST` 钩子 |
| P2 | 3.5/3.10/3.11 | `PictureInPictureController`：`NotifyNodeUpdate` active gating / `GetCustomNodeController` / `GetPiPNavigationId` | 追加 UT | `wm/test/unittest/picture_in_picture_controller_test.cpp`（追加用例） | active/non-active 下 observer 是否收到；custom node ref 存取；navId getter | 需要补充 observer mock 或访问 option 中的 ref |

---

### 3. 预计文件改动清单（落地时）

- **新增**
  - `wm/test/unittest/native_pip_window_listener_test.cpp`
  - `wm/test/unittest/picture_in_picture_controller_base_test.cpp`（或命名为 `_new_test.cpp`，视项目习惯）
- **修改**
  - `wm/test/unittest/web_picture_in_picture_controller_interface_test.cpp`（补“触发回调”用例）
  - `wm/test/unittest/picture_in_picture_manager_test.cpp`（补 DoControlEvent/PipSizeChange 与可选 AutoStart 导航分支）
  - `wm/test/unittest/window_session_impl_test4.cpp`（补 NotifyPipWindowSizeChange 基础覆盖）
  - `wm/test/unittest/picture_in_picture_controller_test.cpp`（可选补 NotifyNodeUpdate/custom node/navId）
- **构建配置**
  - 更新 `wm/test/unittest/BUILD.gn`：将新增 test cpp 加入编译目标

---

### 4. 风险与依赖（提前规避）

- **静态单例/全局状态**
  - `PictureInPictureManager` 使用静态成员（activeController_/map）；用例间要注意清理，避免串扰
- **异步 handler**
  - `WindowSessionImpl` 的 PiP 回灌方法通过 `handler_->PostTask` 异步执行；如果测试框架无法同步执行任务，则以“返回值/不崩溃”覆盖为主
- **待确认实现**
  - `PictureInPictureManager::AttachActivePipController/DetachActivePipController`：当前仅在头文件声明，仓内未找到实现；需要先确认是否遗漏实现文件或应删除声明后再谈 UT


