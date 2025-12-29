# 画中画（PiP）核心层 `wm` 单元测试梳理与补充方案（unittest.md）

> 依据：`report.md`（PiP 链路与类图），并结合现有 UT：`wm/test/unittest/*`
>
> 目标：为 PiP **核心层 `wm`** 涉及类/接口补齐 UT 覆盖，给出**编号清单**、**覆盖矩阵**与**待补用例设计**。

---

### 结论（接口覆盖率统计，基于本文件编号口径）

> **统计口径**：以本文第 1 节“编号接口点”（如 1.1、2.13…）为统计对象；**不计入**标记为 **[待确认实现]** 与 **[待补充/需评估可测性]** 的条目；将 **[已覆盖] / [部分覆盖] / [已覆盖-仅返回值]** 计为“已覆盖”。

- **修改前覆盖率**（补测前基线）：**82.76%**（72 / 87）  
  - **强覆盖率（仅 [已覆盖]）**：**71.26%**（62 / 87）

- **修改后覆盖率**（补测后）：**96.63%**（86 / 89）  
  - **强覆盖率（仅 [已覆盖]）**：**83.15%**（74 / 89）

- **修改后仍待补充接口点（3 个）**
  - **1.12** `PictureInPictureManager::GetPipEnabled()`
  - **3.10** `PictureInPictureController::GetCustomNodeController()`
  - **5.8** `WebPictureInPictureController::SetPipInitialSurfaceRect()`

---

### 背景与范围

- **范围（核心层）**：`wm/include` 与 `wm/src` 下 PiP 相关实现：  
  `PictureInPictureManager` / `PictureInPictureControllerBase` / `PictureInPictureController` / `WebPictureInPictureController` / `PipOption` / `NativePiPWindowListener`
- **入口/桥接（仍归入 wm 侧可测接口）**：
  - Web：`interfaces/innerkits/wm/web_picture_in_picture_controller_interface.h`
  - NDK C API：`interfaces/kits/ndk/wm/oh_window_pip.h`（实现位于 `wm/src/oh_window_pip.cpp`）
  - 会话侧回灌：`wm/src/window_session_impl.cpp` 中 `SetPipActionEvent/SetPiPControlEvent/NotifyPipWindowSizeChange/NotifyPiPActiveStatusChange` 等

**标记说明**

- **[已覆盖]**：`wm/test/unittest` 现有 UT 已覆盖到核心逻辑分支（会在后面表格列出对应文件）
- **[部分覆盖]**：已有 UT 触达接口但断言不充分/关键分支未跑到
- **[待补充]**：暂无 UT 或关键分支缺失，需要新增用例
- **[待确认实现]**：头文件声明存在，但在仓内未找到实现（需先确认是否遗漏/是否应删声明/补实现后再测）

---

### 1. 需覆盖的类/接口清单（编号 + 覆盖标记）

#### 1) `PictureInPictureManager`（`wm/include/picture_in_picture_manager.h`）

1.1 `IsSupportPiP()` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.2 `ShouldAbortPipStart()` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.3 `PutPipControllerInfo(windowId, controller)` / `RemovePipControllerInfo(windowId)` / `GetPipControllerInfo(windowId)` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.4 `HasActiveController()` / `SetActiveController()` / `IsActiveController()` / `RemoveActiveController()` / `IsAttachedToSameWindow()` / `GetCurrentWindow()` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.5 `AttachAutoStartController(handleId, controller)` / `DetachAutoStartController(handleId, controller)` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.6 `DoPreRestore()` / `DoRestore()` / `DoPrepareSource()` / `DoLocateSource()` / `DoDestroy()` / `DoActiveStatusChangeEvent()` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.7 `DoClose(destroyWindow, byPriority)` / `DoCloseWithReason(destroyWindow, byPriority, reason)` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.8 `DoActionEvent(actionName, status)`（含 action map 分流）**[部分覆盖]**（`picture_in_picture_manager_test.cpp` 仅覆盖 `close` 分支；建议补未知 action 的转发分支断言）  
1.9 `DoControlEvent(controlType, status)` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.10 `PipSizeChange(width, height, scale)` **[已覆盖]**（`picture_in_picture_manager_test.cpp`）  
1.11 `AutoStartPipWindow()` **[部分覆盖]**（`picture_in_picture_manager_test.cpp` 覆盖 autoStartController_ 为 null、TypeNode 分支；**导航分支**缺失：navController null / top 非目的页 / handle 未注册 / wptr 失效等）  
1.12 `GetPipEnabled()` **[待补充]**（与 `PictureInPictureControllerBase::GetPipEnabled()` 不同：该函数走 `WindowAdapter::GetIsPipEnabled`）  
1.13 `AttachActivePipController()` / `DetachActivePipController()` **[待确认实现]**（仓内未找到定义，需先确认是否应补实现或移除声明）

#### 2) `PictureInPictureControllerBase`（`wm/include/picture_in_picture_controller_base.h`）

2.1 `StopPictureInPicture(destroyWindow, stopType, withAnim)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.2 `StopPictureInPictureFromClient()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.3 `DestroyPictureInPictureWindow()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.4 `SetPipWindow()` / `GetPipWindow()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.5 `GetMainWindowId()` **[部分覆盖]**（多处间接触达；建议补明确断言）  
2.6 `SetControllerId()` / `GetControllerId()` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.7 `UpdatePiPControlStatus(controlType, status)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.8 `IsContentSizeChanged()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.9 `DoActionEvent(actionName, status)`（含 `CONTROL_TYPE_MAP` 反写 option）**[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.10 `DoControlEvent(controlType, status)`（含 observer 回调与 option 写入）**[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.11 `PreRestorePictureInPicture()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.12 `LocateSource()` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.13 `PipSizeChange(width, height, scale)` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.14 `GetPipPossible(bool&)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.15 `ActiveStatusChange(status)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.16 `Register*/Unregister*`：  
- `RegisterPiPLifecycle/UnregisterPiPLifecycle` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
- `RegisterPiPActionObserver/UnregisterPiPActionObserver` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
- `RegisterPiPControlObserver/UnregisterPiPControlObserver` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
- `RegisterPiPTypeNodeChange/UnRegisterPiPTypeNodeChange` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
- `RegisterPiPActiveStatusChange/UnregisterPiPActiveStatusChange` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
 - `RegisterPiPWindowSize/UnregisterPiPWindowSize` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
 - `RegisterPiPStart/UnregisterPiPStart` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.17 `UnregisterAllPiPLifecycle/UnregisterAllPiPControlObserver/UnregisterAllPiPWindowSize/UnregisterAllPiPStart` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.18 `GetPictureInPicture*Observer()`（获取 listener 列表） **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.19 `OnPictureInPictureStart()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.20 `SetSurfaceId()/GetSurfaceId()` **[已覆盖]**（`picture_in_picture_controller_base_test.cpp`）  
2.21 `GetPipEnabled()`（基于 `const.window.multiWindowUIType`）**[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.22 `GetPipSettingSwitchStatusEnabled()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.23 `GetPiPSettingSwitchStatus()`（经 `WindowSessionImpl::GetPiPSettingSwitchStatus`）**[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.24 `SetStateChangeReason()/GetStateChangeReason()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
2.25 `IsPiPActive(bool&)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）

#### 3) `PictureInPictureController`（普通 PiP，`wm/include/picture_in_picture_controller.h`）

3.1 `StartPictureInPicture(startType)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.2 `CreatePictureInPictureWindow(startType)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.3 `SetAutoStartEnabled(enable)` / `IsAutoStartEnabled(bool&)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.4 `UpdateContentSize(width, height)` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.5 `UpdateContentNodeRef(nodeRef)` / `NotifyNodeUpdate(nodeRef)` **[部分覆盖]**（`UpdateContentNodeRef` 已覆盖；`NotifyNodeUpdate` 的“仅 active 才广播”建议补断言）  
3.6 `PrepareSource()` / `LocateSource()` / `UpdatePiPSourceRect()` **[部分覆盖]**（已有调用，建议增强对窗口侧调用/rect 计算的断言）  
3.7 `RestorePictureInPictureWindow()` / `PreRestorePictureInPicture()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.8 `SetXComponentController(xc)` / `ResetExtController()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.9 `GetTypeNode()` / `IsTypeNodeEnabled()` **[已覆盖]**（`picture_in_picture_controller_test.cpp`）  
3.10 `GetCustomNodeController()` **[待补充]**（当前未见 UT 覆盖）  
3.11 `IsPullPiPAndHandleNavigation()` / `GetPiPNavigationId()` **[部分覆盖]**（导航分支覆盖较多；`GetPiPNavigationId` 未见明确断言）  
3.12 `DeletePIPMode()`（导航退出清理）**[已覆盖]**（`picture_in_picture_controller_test.cpp`）

#### 4) `PipOption`（`wm/include/picture_in_picture_option.h`）

4.1 `ClearNapiRefs(env)` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.2 `Set/GetContext`、`Set/GetNavigationId`、`Set/GetPipTemplate`、`Set/GetDefaultWindowSizeType` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.3 `SetContentSize/GetContentSize` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.4 `SetPiPControlStatus/GetControlStatus`、`SetPiPControlEnabled/GetControlEnable` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.5 `Set/GetControlGroup`、`Set/GetCornerAdsorptionEnabled` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.6 `Set/GetNodeControllerRef`、`Set/GetTypeNodeRef`、`Set/GetStorageRef` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.7 `SetTypeNodeEnabled/IsTypeNodeEnabled` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.8 `Set/GetXComponentController` **[部分覆盖]**（更多在 `picture_in_picture_controller_test.cpp` 间接覆盖；建议在 option_test 里补“setter/getter 基本契约”）  
4.9 `GetPipPriority` / `GetPiPTemplateInfo` **[已覆盖]**（`picture_in_picture_option_test.cpp`）  
4.10 `SetHandleId/GetHandleId` **[已覆盖]**（`picture_in_picture_option_test.cpp`）

#### 5) `WebPictureInPictureController`（`wm/include/web_picture_in_picture_controller.h`）

5.1 `CreatePictureInPictureWindow()` / `StartPictureInPicture()` **[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.2 `UpdateContentSize()` **[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.3 `RestorePictureInPictureWindow()` **[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.4 `SetXComponentController()` **[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.5 `GetWebRequestId()`（溢出回绕）**[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.6 `UpdateWinRectByComponent()` **[已覆盖]**（`web_picture_in_picture_controller_test.cpp`）  
5.7 `SetPipParentWindowId()` **[部分覆盖]**（`web_picture_in_picture_controller_test.cpp` 覆盖“不支持/参数异常”分支；成功分支可能依赖运行环境）  
5.8 `SetPipInitialSurfaceRect()` **[待补充]**（当前 UT 未覆盖字段写入/参数边界）  
5.9 `SetUIContent()` / `UpdatePiPSourceRect()` **[待补充/需评估可测性]**（多数依赖窗口/渲染环境，建议优先验证入参/状态机与对外调用是否发生）

#### 6) `WebPictureInPictureControllerInterface`（`interfaces/innerkits/wm/web_picture_in_picture_controller_interface.h`）

6.1 `Create(pipConfig)`（入参校验 + OK 路径）**[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.2 `StartPip(controllerId)` / `StopPip()` **[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.3 `UpdateContentSize()` / `UpdatePiPControlStatus()` / `setPiPControlEnabled()` **[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.4 `SetPipParentWindowId()` **[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.5 `Register*/Unregister*/*UnregisterAll*`（4 类回调 + 全量清理）**[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.6 `SetPipInitialSurfaceRect()` / `UnsetPipInitialSurfaceRect()` **[已覆盖]**（`web_picture_in_picture_controller_interface_test.cpp`）  
6.7 **回调实际触发链路**（listener 回调 → 函数指针回调被调用）**[已覆盖]**（`web_picture_in_picture_controller_interface_callback_test.cpp`）

#### 7) `NativePiPWindowListener`（`wm/include/native_pip_window_listener.h` / `wm/src/native_pip_window_listener.cpp`）

7.1 生命周期回调：`OnPrepare*Start/OnStart/OnPrepare*Stop/OnStop/OnRestore/OnError` **[已覆盖]**（`native_pip_window_listener_test.cpp`）  
7.2 `OnControlEvent` / `OnPipSizeChange` / `OnPipStart` **[已覆盖]**（`native_pip_window_listener_test.cpp`）  
7.3 “callback 为空时不崩溃且不调用” **[已覆盖]**（`native_pip_window_listener_test.cpp`）

#### 8) NDK C API：`OH_PictureInPicture_*`（`interfaces/kits/ndk/wm/oh_window_pip.h` + `wm/src/oh_window_pip.cpp`）

8.1 `OH_PictureInPicture_Create/DestroyPipConfig` **[已覆盖]**（`oh_window_pip_test.cpp`）  
8.2 config setter：`SetPipMainWindowId/SetPipTemplateType/SetPipRect/SetPipControlGroup/SetPipNapiEnv` **[已覆盖]**（`oh_window_pip_test.cpp`）  
8.3 controller 生命周期：`CreatePip/DeletePip` **[已覆盖]**（`oh_window_pip_test.cpp`）  
8.4 基本能力：`StartPip/StopPip/UpdatePipContentSize/UpdatePipControlStatus/SetPipControlEnabled` **[已覆盖]**（`oh_window_pip_test.cpp`）  
8.5 回调注册：`Register/Unregister/UnregisterAll`（start/lifecycle/control/resize）**[已覆盖]**（`oh_window_pip_test.cpp`）  
8.6 `Set/UnsetPipInitialSurfaceRect`、`SetParentWindowId` **[已覆盖]**（`oh_window_pip_test.cpp`）  
8.7 `oh_window_pip.cpp` 内部 ID 管理（`IsIdMapFull/FindNextAvailableId`）与 “DeletePip 在 started 状态拒绝删除” **[待补充/可测性待评估]**（可能需要加可测试钩子或通过“Start 成功”驱动）

#### 9) `WindowSessionImpl`（PiP 回灌点，`wm/src/window_session_impl.cpp`）

9.1 `SetPipActionEvent(action, status)`（PostTask → `PictureInPictureManager::DoActionEvent`）**[部分覆盖]**（`window_session_impl_test4.cpp` 仅覆盖基础路径/返回值，缺少“任务执行导致 manager 被调用”的断言）  
9.2 `SetPiPControlEvent(type, status)`（PostTask → `PictureInPictureManager::DoControlEvent`）**[已覆盖-仅返回值]**（`window_session_impl_test4.cpp`）  
9.3 `NotifyPipWindowSizeChange(width, height, scale)`（PostTask → `PictureInPictureManager::PipSizeChange`）**[已覆盖-仅返回值]**（`window_session_impl_test4.cpp`）  
9.4 `NotifyPiPActiveStatusChange(status)`（PostTask → `PictureInPictureManager::DoActiveStatusChangeEvent`）**[已覆盖-仅返回值]**（`window_session_impl_test4.cpp`）  
9.5 `UpdatePiPControlStatus` / `SetAutoStartPiP` / `UpdatePiPTemplateInfo` **[已覆盖]**（`window_session_impl_test4.cpp`）  
9.6 `GetPiPSettingSwitchStatus` / `IsPiPActive` **[已覆盖]**（`window_session_impl_test5.cpp`）

#### 10) `WindowSceneSessionImpl`（PiP 窗口侧，`wm/src/window_scene_session_impl.cpp`）

10.1 `NotifyPrepareClosePiPWindow()` **[已覆盖]**（`window_scene_session_impl_test2.cpp` / `window_scene_session_impl_test3.cpp`）

---

### 2. 现有 UT 覆盖矩阵（已覆盖 vs 待补充）

> 说明：本表用“接口编号”对齐上节清单；“现有 UT”列给出主覆盖文件，便于快速定位。

| 编号 | 接口/模块 | 方法/能力点 | 现有 UT（文件） | 覆盖情况 | 待补充重点 |
|---|---|---|---|---|---|
| 1.9 | `PictureInPictureManager` | `DoControlEvent` | `picture_in_picture_manager_test.cpp` | 已覆盖 | - |
| 1.10 | `PictureInPictureManager` | `PipSizeChange` | `picture_in_picture_manager_test.cpp` | 已覆盖 | - |
| 1.11 | `PictureInPictureManager` | `AutoStartPipWindow`（导航分支） | `picture_in_picture_manager_test.cpp` | 部分覆盖 | navController=null / top 非 destination / handle 未注册 / wptr 失效 / promote 失败 |
| 1.12 | `PictureInPictureManager` | `GetPipEnabled`（WindowAdapter） | - | 待补充 | 需要 mock `WindowAdapter` 或引入 `mock_static_call` |
| 1.13 | `PictureInPictureManager` | `AttachActivePipController/DetachActivePipController` | - | 待确认实现 | 先确认实现缺失问题，再补 UT |
| 2.6 | `PictureInPictureControllerBase` | `SetControllerId/GetControllerId` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.12 | `PictureInPictureControllerBase` | `LocateSource` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.13 | `PictureInPictureControllerBase` | `PipSizeChange`（回调） | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.16 | `PictureInPictureControllerBase` | `Register/UnregisterPiPWindowSize` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.16 | `PictureInPictureControllerBase` | `Register/UnregisterPiPStart` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.17 | `PictureInPictureControllerBase` | `UnregisterAll*`（4 类） | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.18 | `PictureInPictureControllerBase` | `GetPictureInPicture*Observer()` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 2.20 | `PictureInPictureControllerBase` | `SetSurfaceId/GetSurfaceId` | `picture_in_picture_controller_base_test.cpp` | 已覆盖 | - |
| 3.5 | `PictureInPictureController` | `NotifyNodeUpdate`（仅 active 广播） | `picture_in_picture_controller_test.cpp` | 部分覆盖 | 需要构造 active/non-active 两种状态并断言 observer 是否收到 |
| 3.10 | `PictureInPictureController` | `GetCustomNodeController` | - | 待补充 | option->customNodeController_ 赋值后取回一致（或返回 nullptr 的规则） |
| 5.8 | `WebPictureInPictureController` | `SetPipInitialSurfaceRect` | - | 待补充 | 入参边界与字段写入（initX/initY/initW/initH） |
| 6.7 | `WebPictureInPictureControllerInterface` | 回调真实触发 | `web_picture_in_picture_controller_interface_callback_test.cpp` | 已覆盖 | - |
| 7.x | `NativePiPWindowListener` | 全部回调路径 | `native_pip_window_listener_test.cpp` | 已覆盖 | - |
| 9.3 | `WindowSessionImpl` | `NotifyPipWindowSizeChange` | `window_session_impl_test4.cpp` | 已覆盖（仅返回值） | 若要强覆盖：需要 handler 可同步执行 task |

> 备注：表中未列出的接口点，多数已由现有 UT 覆盖（见第 1 节标记）。

---

### 3. 待补充 UT 用例设计（按：接口 / 用例 / 解释）

> 本节聚焦 **[待补充]** 与 **[部分覆盖]** 的接口点，给出建议的新增用例；命名仅示例，落地时建议保持与现有风格一致（`HWTEST_F(..., ..., TestSize.Level1)`）。

#### A. `PictureInPictureManager`（补 `DoControlEvent` / `PipSizeChange` / `AutoStartPipWindow(导航)`）

- **接口**：1.9 `PictureInPictureManager::DoControlEvent(controlType, status)`
  - **单元测试用例**
    - `DoControlEvent_NoActiveController_NoCrash`
    - `DoControlEvent_WithActiveController_ForwardToController`
  - **单元测试解释**
    - 前者验证空指针保护；后者用可观测的 mock controller（派生自 `PictureInPictureControllerBase`，覆写 `DoControlEvent` 或用计数器）验证转发发生。

- **接口**：1.10 `PictureInPictureManager::PipSizeChange(width, height, scale)`
  - **单元测试用例**
    - `PipSizeChange_NoActiveController_NoCrash`
    - `PipSizeChange_WithActiveController_ForwardToController`
  - **单元测试解释**
    - 与上同理，验证 Manager 仅做“active 分发”，避免将 size 事件丢给非 active controller。

- **接口**：1.11 `PictureInPictureManager::AutoStartPipWindow()`（导航分支）
  - **单元测试用例**
    - `AutoStartPipWindow_NavControllerNull_ReturnWithoutStart`
    - `AutoStartPipWindow_TopNotDestination_ReturnWithoutStart`
    - `AutoStartPipWindow_HandleNotRegistered_ReturnWithoutStart`
    - `AutoStartPipWindow_WptrNullOrPromoteFail_ReturnWithoutStart`
    - `AutoStartPipWindow_RegisteredHandle_StartAuto`
  - **单元测试解释**
    - 这一组用例用来“跑齐 if/return 早退链路”，确保不会误启动、不会空指针；若现有 mock 框架可注入 `NavigationController::GetNavigationController` 与 `WindowSceneSessionImpl::GetMainWindowWithId`，则可在 UT 内完成闭环断言（start 被调用次数）。

#### B. `PictureInPictureControllerBase`（补 windowSize/start observer + UnregisterAll + SurfaceId）

- **接口**：2.16 `Register/UnregisterPiPWindowSize` + 2.13 `PipSizeChange`
  - **单元测试用例**
    - `RegisterPiPWindowSize_Null_ReturnNullptr`
    - `RegisterPiPWindowSize_Duplicate_ReturnOk_AndNotDuplicate`
    - `UnregisterPiPWindowSize_Null_ReturnNullptr`
    - `PipSizeChange_InvokeSizeListener_BothOverloads`
  - **单元测试解释**
    - `RegisterListener` 的契约是“重复注册返回 OK 但不重复写入”；`PipSizeChange` 需要验证 listener 的两种接口（带 controllerId/不带）都被调用。

- **接口**：2.16 `Register/UnregisterPiPStart` +（可选联动）2.20 `SetSurfaceId/GetSurfaceId`
  - **单元测试用例**
    - `RegisterPiPStart_Null_ReturnNullptr`
    - `RegisterPiPStart_Duplicate_ReturnOk_AndNotDuplicate`
    - `UnregisterPiPStart_Null_ReturnNullptr`
    - `NotifyStartObserver_OnPipStart_ParamsForwarded`（需要能触发 `OnPipStart` 的路径；若当前无法触发，则至少覆盖 register/unregister 契约）
  - **单元测试解释**
    - `pipStartListeners_` 是 native/web API 启动回调的重要承载；需要验证注册集合正确维护，并确保未来加入触发逻辑时不会破坏 ABI。

- **接口**：2.17 `UnregisterAllPiP*`
  - **单元测试用例**
    - `UnregisterAllPiPLifecycle_ClearVector`
    - `UnregisterAllPiPControlObserver_ClearVector`
    - `UnregisterAllPiPWindowSize_ClearVector`
    - `UnregisterAllPiPStart_ClearVector`
    - `UnregisterAll_CalledTwice_NoCrash`
  - **单元测试解释**
    - 用于保证“全量清理”稳定，避免 native 场景重复解绑导致崩溃/内存泄漏。

- **接口**：2.18 `GetPictureInPicture*Observer()`
  - **单元测试用例**
    - `GetObservers_AfterRegister_ReturnContainsListener`
    - `GetObservers_AfterUnregisterAll_ReturnEmpty`
  - **单元测试解释**
    - 属于可观测性 API：让上层能拿到当前注册情况；UT 保障后续重构不破坏契约。

- **接口**：2.12 `LocateSource()`（增强断言）
  - **单元测试用例**
    - `LocateSource_WindowNull_NoCall`
    - `LocateSource_WindowNotNull_SetTransparentAndUpdateSourceRect`
  - **单元测试解释**
    - 通过扩展 `MockWindow`（增加 `SetTransparent`/`UpdatePiPRect`/`UpdatePiPSourceRect` 等）验证关键调用发生。

#### C. `PictureInPictureController`（补 `NotifyNodeUpdate`/`GetCustomNodeController`/`GetPiPNavigationId`）

- **接口**：3.5 `NotifyNodeUpdate(nodeRef)`（active 才广播）
  - **单元测试用例**
    - `NotifyNodeUpdate_NotActive_NoObserverCalled`
    - `NotifyNodeUpdate_Active_ObserverCalledWithNodeRef`
  - **单元测试解释**
    - 这是 TypeNode 模式下“内容替换/更新”的核心；active gating 能避免多 controller 并存时的错误分发。

- **接口**：3.10 `GetCustomNodeController()`
  - **单元测试用例**
    - `GetCustomNodeController_DefaultNull`
    - `GetCustomNodeController_AfterSet_ReturnSameRef`
  - **单元测试解释**
    - 保障 NAPI ref 的存取契约，避免出现引用丢失导致 JS 侧 controller 失效。

- **接口**：3.11 `GetPiPNavigationId()`
  - **单元测试用例**
    - `GetPiPNavigationId_EmptyWhenOptionNullOrEmpty`
    - `GetPiPNavigationId_ReturnOptionValue`
  - **单元测试解释**
    - 该接口直接影响 `AutoStartPipWindow()` 的导航分支决策，建议明确断言。

#### D. `WebPictureInPictureController` / `WebPictureInPictureControllerInterface`（补“回调真实触发”与 `SetPipInitialSurfaceRect`）

- **接口**：5.8 `WebPictureInPictureController::SetPipInitialSurfaceRect`
  - **单元测试用例**
    - `SetPipInitialSurfaceRect_SaveFields`
    - `SetPipInitialSurfaceRect_ZeroWidthOrHeight_BehaviorDefined`（按实现约定：是否接受 0，或由上层拦截）
  - **单元测试解释**
    - 该能力用于“启动第一帧位置/尺寸”，属于 web PiP 体验关键点；UT 保障字段写入与边界行为稳定。

- **接口**：6.7 `WebPictureInPictureControllerInterface` 回调触发链路
  - **单元测试用例**
    - `LifeCycleListener_InvokeNativePiPWindowListener_CallbackCalled`
    - `ControlEventListener_Invoke_CallbackCalled`
    - `ResizeListener_Invoke_CallbackCalled`
    - `StartPipListener_Invoke_CallbackCalled`
  - **单元测试解释**
    - 现有 UT 已覆盖“注册/去重/解绑”，但缺少“触发后回调参数正确”验证；这类用例可直接 new 一个 `NativePiPWindowListener` 并手动调用其 `OnXxx` 来断言函数指针接收到的参数（无需依赖真实窗口环境）。

#### E. `NativePiPWindowListener`（补纯逻辑 UT）

- **接口**：7.x `NativePiPWindowListener::*`
  - **单元测试用例**
    - `LifeCycleCallback_Null_NoCall`
    - `LifeCycleCallback_StateMappingCorrect`（ABOUT_TO_START/STARTED/ABOUT_TO_STOP/STOPPED/ABOUT_TO_RESTORE/ERROR）
    - `ControlEventCallback_Null_NoCall` / `ControlEventCallback_ParamsForwarded`
    - `ResizeCallback_Null_NoCall` / `ResizeCallback_ParamsForwarded`
    - `StartPipCallback_Null_NoCall` / `StartPipCallback_ParamsForwarded`
  - **单元测试解释**
    - 该类基本不依赖系统资源，适合用“函数指针计数器 + 参数捕获”做纯逻辑 UT，成本低、收益高。

#### F. `WindowSessionImpl::NotifyPipWindowSizeChange`（补基础覆盖）

- **接口**：9.3 `WindowSessionImpl::NotifyPipWindowSizeChange(width, height, scale)`
  - **单元测试用例**
    - `NotifyPipWindowSizeChange_ReturnWsOk`
    - `NotifyPipWindowSizeChange_TaskExecuted_CallManager`（可选：若能将 handler_ 配置为同步执行）
  - **单元测试解释**
    - 最低要求覆盖“接口不崩溃且返回 WS_OK”；理想情况下把 handler 的任务跑起来，断言 Manager 收到 `PipSizeChange`（需要测试框架支持）。


