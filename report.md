# 画中画（PiP）接口文档（核心逻辑梳理）

> 入口文件：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.h`（PiP 控制器 JS/NAPI 对外接口入口）

---

### 总览

#### 目的

本文档用于帮助快速理解本项目 **画中画（Picture-in-Picture, PiP）** 的核心逻辑与对外接口：从 JS 调用开始，追踪到 `wm` 模块的控制器/管理器，再到窗口会话与 SceneSession 的底层链路，并给出核心类的类图。

> 按你的要求：总览先写“目的”，接口文档写完后再补充“核心逻辑摘要”（见本节文档末尾的 **“总览补充（接口文档之后）”**）。

---

### 接口文档

#### 0. 类型/枚举（JS 侧常用）

这些枚举通过 `InitEnums()` 导出（`interfaces/kits/napi/picture_in_picture_napi/js_pip_utils.cpp`）。

- **`PiPState`**（`interfaces/innerkits/wm/wm_common.h`）
  - `ABOUT_TO_START=1`, `STARTED=2`, `ABOUT_TO_STOP=3`, `STOPPED=4`, `ABOUT_TO_RESTORE=5`, `ERROR=6`
- **`PiPStateChangeReason`**（同上）
  - `REQUEST_START=0`, `AUTO_START=1`, `REQUEST_DELETE=2`, `PANEL_ACTION_DELETE=3`, `DRAG_DELETE=4`, `PANEL_ACTION_RESTORE=5`, `OTHER=6`
- **`PiPControlType`**（同上）
  - `VIDEO_PLAY_PAUSE=0`, `VIDEO_PREVIOUS=1`, `VIDEO_NEXT=2`, `FAST_FORWARD=3`, `FAST_BACKWARD=4`, `HANG_UP_BUTTON=5`, `MICROPHONE_SWITCH=6`, `CAMERA_SWITCH=7`, `MUTE_SWITCH=8`
- **`PiPControlStatus`**（同上）
  - `PLAY=1/PAUSE=0`、`OPEN=1/CLOSE=0`、`ENABLED=-2/DISABLED=-3`

#### 1. 创建控制器（PiPWindow 模块入口，强烈建议先读）

> 说明：虽然你指定的入口文件是 `js_pip_controller.h`，但业务侧第一步通常是通过 `PiPWindow.create()` 拿到 controller 对象，然后才调用 `startPiP/stopPiP/...`。

##### 1.1 `PiPWindow.create(config, [typeNode])`

- **接口**
  - 模块：`PiPWindow`
  - 方法：`create`
  - 返回：`Promise<JsPipController>`

- **参数**
  - **`config`**：PiP 配置对象（`js_pip_window_manager.cpp` 解析），关键字段：
    - `context`：Ability context（必填）
    - `componentController`：XComponentController（必填）
    - `templateType`：PiP 模板（必填，需在 `TEMPLATE_CONTROL_MAP` 中存在）
    - `controlGroups`：控制按钮组（可选，需与 templateType 匹配且数量 ≤3）
    - `contentWidth/contentHeight`：内容宽高（可选）
    - `defaultWindowSizeType`：默认大小（NOT_SET/SMALL/LARGE）
    - `customUIController`：自定义 UI controller（会被保存为 `napi_ref`）
    - `localStorage`：本地存储对象（可选，会被保存为 `napi_ref`）
    - `navigationId` / `handleId`：导航相关（可选）
  - **`typeNode`**（可选）：若传入则启用 “typeNode 模式”（会保存为 `napi_ref`）

- **错误码**
  - 参数校验失败：抛 `WM_ERROR_INVALID_PARAM(401)`
  - 设备不支持：Promise reject（使用 `WMError::WM_ERROR_DEVICE_NOT_SUPPORT` 数值）
  - 内部错误：Promise reject（使用 `WMError::WM_ERROR_PIP_INTERNAL_ERROR` 数值）

- **用途**
  - 构造 `PictureInPictureController`（wm）并封装成 `JsPipController`（NAPI），作为后续控制 PiP 的“句柄/入口”。

- **完整调用链**
  - JS：`PiPWindow.create(config, [typeNode])`
  - NAPI：`interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.cpp`
    - `JsPipWindowManager::OnCreatePipController`
    - `GetPictureInPictureOptionFromJs`（解析 config → `PipOption`）
    - `JsPipWindowManager::NapiSendTask`（异步）
      - `PictureInPictureManager::IsSupportPiP`
      - `Window::GetMainWindowWithContext`
      - `new PictureInPictureController(pipOptionPtr, mainWindow, mainWindowId, env)`
      - `CreateJsPipControllerObject(env, pipController)` → 生成 `JsPipController`
      - `mainWindow->UpdatePiPTemplateInfo(pipTemplateInfo)`

---

#### 2. `JsPipController`（核心入口：`js_pip_controller.h`）

> 下列接口均由 `CreateJsPipControllerObject()` 绑定到 JS 方法名（`js_pip_controller.cpp` 的 `BindFunctions()`）。

#### 2.1 `startPiP()`

- **接口**
  - JS 名称：`startPiP`
  - C++ 入口：`JsPipController::StartPictureInPicture`
  - 返回：通常 `Promise<void>`；若满足“启动应被中断”条件则直接返回 `undefined`（非 Promise）

- **参数**
  - 无

- **错误码**
  - 启动被中断：直接返回 `undefined`（`PictureInPictureManager::ShouldAbortPipStart()`）
  - `pipController` 已释放：Promise reject `WM_ERROR_PIP_STATE_ABNORMALLY(1300012)`
  - 启动失败：Promise reject `WM_JS_TO_ERROR_CODE_MAP.at(WMError)`（见 `utils/src/wm_common.cpp` 映射）
  - `napi_send_event` 失败：Promise reject（直接使用 `WMError::WM_ERROR_PIP_INTERNAL_ERROR` 数值）

- **用途**
  - 主动请求进入画中画（用户触发启动）。

- **完整调用链**
  - JS：`controller.startPiP()`
  - NAPI：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
    - `JsPipController::OnStartPictureInPicture`
      - `PictureInPictureManager::ShouldAbortPipStart()`
      - `pipController->SetStateChangeReason(PiPStateChangeReason::REQUEST_START)`
      - `pipController->StartPictureInPicture(StartPipType::USER_START)`
  - WM：`wm/src/picture_in_picture_controller.cpp`
    - `PictureInPictureController::StartPictureInPicture`
      - `IsPullPiPAndHandleNavigation()` → `NavigationController`（如配置了 navigationId）
      - `PictureInPictureControllerBase::StartPictureInPictureInner`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - `CreatePictureInPictureWindow(startType)`（虚函数，normal/web 不同实现）
    - `ShowPictureInPictureWindow(type)`
      - lifecycle 回调：`listener->OnPreparePictureInPictureStart(...)`
      - `SetUIContent()`
      - `window_->Show(...)`
      - `window_->UpdatePiPRect(...)`
      - `PictureInPictureManager::SetActiveController(this)`
  - WM：`wm/src/picture_in_picture_controller.cpp`
    - `PictureInPictureController::CreatePictureInPictureWindow`
      - `Window::CreatePiP(windowOption, pipTemplateInfo, context, errCode)`（`wm/src/window.cpp`）
      - `PictureInPictureManager::PutPipControllerInfo(windowId, this)`

---

#### 2.2 `stopPiP()`

- **接口**
  - JS 名称：`stopPiP`
  - C++ 入口：`JsPipController::StopPictureInPicture`
  - 返回：`Promise<void>`

- **参数**
  - 无

- **错误码**
  - `pipController` 已释放：Promise reject `WM_ERROR_STATE_ABNORMALLY(1300002)`
  - 停止失败：Promise reject `WM_JS_TO_ERROR_CODE_MAP.at(WMError)`
  - `napi_send_event` 失败：Promise reject（直接使用 `WMError::WM_ERROR_PIP_INTERNAL_ERROR` 数值）

- **用途**
  - 客户端请求关闭画中画（通常触发 PiP 窗口“准备关闭”流程，后续由会话侧真正关闭/销毁）。

- **完整调用链**
  - JS：`controller.stopPiP()`
  - NAPI：`js_pip_controller.cpp`
    - `pipController->SetStateChangeReason(PiPStateChangeReason::REQUEST_DELETE)`
    - `pipController->StopPictureInPictureFromClient()`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - `PictureInPictureControllerBase::StopPictureInPictureFromClient`
      - `window_->NotifyPrepareClosePiPWindow()`
  - Window/Session：`wm/src/window_scene_session_impl.cpp`
    - `WindowSceneSessionImpl::NotifyPrepareClosePiPWindow`
      - `hostSession->NotifyPiPWindowPrepareClose()`（IPC）
  - SceneSession（host）：`window_scene/session/host/src/scene_session.cpp`
    - `SceneSession::NotifyPiPWindowPrepareClose`
      - `onPrepareClosePiPSession_()`（若注册了回调则触发）
  - 备注：真正的关闭/销毁通常由系统侧 PiP UI 操作或会话状态推进，再回到 `PictureInPictureManager::DoClose/DoDestroy`。

---

#### 2.3 `setAutoStartEnabled(enable: boolean)`

- **接口**
  - JS 名称：`setAutoStartEnabled`
  - 返回：`void`

- **参数**
  - `enable`：是否允许后台自动启动 PiP

- **错误码**
  - 参数数量不为 1：抛 `WM_ERROR_INVALID_PARAM(401)`
  - 类型转换失败 / controller 为空：直接返回 `undefined`（不抛）

- **用途**
  - 设置“后台自动进入 PiP”的开关，并把内容大小/优先级同步给 main window。

- **完整调用链**
  - JS：`controller.setAutoStartEnabled(true|false)`
  - NAPI：`js_pip_controller.cpp`
    - `pipController_->SetAutoStartEnabled(enable)`
  - WM：`wm/src/picture_in_picture_controller.cpp`
    - `PictureInPictureController::SetAutoStartEnabled`
      - `mainWindow_->SetAutoStartPiP(isAutoStart, priority, contentWidth, contentHeight)`
      - `PictureInPictureManager::AttachAutoStartController/DetachAutoStartController`
      - 若使用 navigation：`NavigationController::DeletePIPMode(handleId_)`（关闭时清理）

---

#### 2.4 `updateContentNode(typeNode: object)`

- **接口**
  - JS 名称：`updateContentNode`
  - 返回：`Promise<void>`

- **参数**
  - `typeNode`：ArkUI 节点（会被保存为 `napi_ref`）

- **错误码**
  - 参数数量不为 1 / typeNode 为 null/undefined：抛 `WM_ERROR_INVALID_PARAM(401)`
  - 设备不支持：Promise reject `WM_ERROR_DEVICE_NOT_SUPPORT(801)`
  - controller 为空：Promise reject `WM_ERROR_PIP_INTERNAL_ERROR(1300014)`
  - `napi_send_event` 失败：Promise reject（直接使用 `WMError::WM_ERROR_PIP_INTERNAL_ERROR` 数值）

- **用途**
  - 切换/更新 PiP 内容的“TypeNode”，并在需要时通知观察者（typeNode 更新事件）。

- **完整调用链**
  - JS：`controller.updateContentNode(typeNode)`
  - NAPI：`js_pip_controller.cpp`
    - `PictureInPictureManager::IsSupportPiP()`
    - `oldTypeNodeRef = pipController->GetTypeNode()`
    - `pipController->UpdateContentNodeRef(typeNodeRef)`
    - `napi_delete_reference(env, oldTypeNodeRef)`（清理旧引用）
  - WM：`wm/src/picture_in_picture_controller.cpp`
    - `PictureInPictureController::UpdateContentNodeRef`
      - `pipOption_->SetTypeNodeRef(nodeRef)`
      - `NotifyNodeUpdate(nodeRef)`（仅 active controller 才广播）
      - `pipOption_->SetTypeNodeEnabled(true)`

---

#### 2.5 `updateContentSize(width: number, height: number)`

- **接口**
  - JS 名称：`updateContentSize`
  - 返回：`void`

- **参数**
  - `width`：> 0
  - `height`：> 0

- **错误码**
  - 参数数量不为 2 / width/height 非法 / controller 为空：抛 `WM_ERROR_INVALID_PARAM(401)`

- **用途**
  - 更新 PiP 内容宽高；PiP 已启动时会触发窗口尺寸更新（`UpdatePiPRect`）。

- **完整调用链**
  - JS：`controller.updateContentSize(w, h)`
  - NAPI：`js_pip_controller.cpp`
    - `pipController_->UpdateContentSize(width, height)`
  - WM：`wm/src/picture_in_picture_controller.cpp`
    - `PictureInPictureController::UpdateContentSize`
      - `mainWindow_->SetAutoStartPiP(isAutoStartEnabled_, priority, w, h)`（同步给主窗）
      - `pipOption_->SetContentSize(w, h)`
      - 若 state 为 STARTED：
        - `window_->UpdatePiPRect(rect, WindowSizeChangeReason::PIP_RATIO_CHANGE)`

---

#### 2.6 `updatePiPControlStatus(controlType: PiPControlType, status: PiPControlStatus)`

- **接口**
  - JS 名称：`updatePiPControlStatus`
  - 返回：`void`

- **参数**
  - `controlType`：见 `PiPControlType`
  - `status`：见 `PiPControlStatus`（注意 ENABLED/DISABLED 为负值）

- **错误码**
  - 参数数量不为 2 / 类型转换失败 / controller 为空：抛 `WM_ERROR_INVALID_PARAM(401)`

- **用途**
  - 更新 PiP 控制面板按钮状态（播放/暂停、开关等），并同步到 PiP window。

- **完整调用链**
  - JS：`controller.updatePiPControlStatus(type, status)`
  - NAPI：`js_pip_controller.cpp`
    - `pipController_->UpdatePiPControlStatus(controlType, status)`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - `pipOption_->SetPiPControlStatus(...)` 或 `SetPiPControlEnabled(...)`
    - `window_->UpdatePiPControlStatus(controlType, status)`

---

#### 2.7 `setPiPControlEnabled(controlType: PiPControlType, enabled: boolean)`

- **接口**
  - JS 名称：`setPiPControlEnabled`
  - 返回：`void`

- **参数**
  - `controlType`：见 `PiPControlType`
  - `enabled`：是否允许该控制按钮可用

- **错误码**
  - 参数数量不为 2 / 类型转换失败 / controller 为空：抛 `WM_ERROR_INVALID_PARAM(401)`

- **用途**
  - 通过 `ENABLED/DISABLED` 快捷设置某个控制按钮是否可用。

- **完整调用链**
  - JS：`controller.setPiPControlEnabled(type, true|false)`
  - NAPI：`js_pip_controller.cpp`
    - `pipController_->UpdatePiPControlStatus(type, enabled ? ENABLED : DISABLED)`
  - WM/Base：同 `updatePiPControlStatus`

---

#### 2.8 `getPiPWindowInfo()`

- **接口**
  - JS 名称：`getPiPWindowInfo`
  - 返回：`Promise<{ windowId: number, size: { width: number, height: number, scale: number } }>`

- **参数**
  - 无

- **错误码**
  - 设备不支持：Promise reject `WM_ERROR_DEVICE_NOT_SUPPORT(801)`
  - controller 为空 / pipWindow 为空：Promise reject `WM_ERROR_PIP_INTERNAL_ERROR(1300014)`
  - `napi_send_event` 失败：Promise reject（直接使用 `WMError::WM_ERROR_PIP_INTERNAL_ERROR` 数值）

- **用途**
  - 获取当前 PiP 窗口基本信息：windowId、窗口尺寸与缩放。

- **完整调用链**
  - JS：`controller.getPiPWindowInfo()`
  - NAPI：`js_pip_controller.cpp`
    - `PictureInPictureManager::IsSupportPiP()`
    - `pipWindow = pipController->GetPipWindow()`
    - `CreateJsPiPWindowInfoObject(env, pipWindow)`
  - NAPI utils：`js_pip_utils.cpp`
    - `window->GetRect()`
    - `window->GetLayoutTransform()` → 计算 `scale`

---

#### 2.9 `getPiPSettingSwitch()`

- **接口**
  - JS 名称：`getPiPSettingSwitch`
  - 返回：`Promise<boolean>`

- **参数**
  - 无

- **错误码**
  - controller 为空：Promise reject `WM_ERROR_PIP_INTERNAL_ERROR(1300014)`
  - 当前 UIType 不支持查询：Promise reject `WM_ERROR_DEVICE_NOT_SUPPORT(801)`

- **用途**
  - 查询系统设置中的 “PiP 开关” 状态（仅部分 multiWindowUIType 场景支持）。

- **完整调用链**
  - JS：`controller.getPiPSettingSwitch()`
  - NAPI：`js_pip_controller.cpp`
    - `pipController->GetPipSettingSwitchStatusEnabled()`（基于系统参数 `const.window.multiWindowUIType`）
    - `pipController->GetPiPSettingSwitchStatus()`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - `WindowSessionImpl::GetWindowWithId(mainWindowId_)`
    - `windowSessionImpl->GetPiPSettingSwitchStatus(switchStatus)`
  - WM：`wm/src/window_session_impl.cpp`
    - `SingletonContainer::Get<WindowAdapter>().GetPiPSettingSwitchStatus(switchStatus)`
  - WM：`wm/src/window_adapter.cpp`
    - `wmsProxy->GetPiPSettingSwitchStatus(switchStatus)`（跨进程）
  - SceneSessionManager（示例实现）：`window_scene/session_manager/src/scene_session_manager.cpp`
    - `SceneSessionManager::GetPiPSettingSwitchStatus`

---

#### 2.10 `isPiPActive()`

- **接口**
  - JS 名称：`isPiPActive`
  - 返回：`Promise<boolean>`

- **参数**
  - 无

- **错误码**
  - controller 为空：Promise reject `WM_ERROR_PIP_INTERNAL_ERROR(1300014)`
  - 底层查询失败：Promise reject `ConvertErrorToCode(...)` 映射结果（默认 `WM_ERROR_STATE_ABNORMALLY(1300002)`）

- **用途**
  - 查询 PiP 窗口的 active 状态（注意：controller 未处于 STARTED 状态时会直接返回 `false` 且 err=OK）。

- **完整调用链**
  - JS：`controller.isPiPActive()`
  - NAPI：`js_pip_controller.cpp`
    - `pipController->IsPiPActive(status)` → `ConvertErrorToCode(...)`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - 若 `curState_ != STATE_STARTED`：直接 `WM_OK`
    - `window_->IsPiPActive(status)`
  - Window（具体实现）：`wm/src/window_session_impl.cpp`
    - `WindowSessionImpl::IsPiPActive` → `hostSession->IsPiPActive(status)`

---

#### 2.11 `on(type: string, callback: Function)` / `off(type: string, [callback?: Function])`

- **接口**
  - JS 名称：`on` / `off`
  - 返回：`void`

- **参数**
  - `type`（建议值，见 `js_pip_controller.cpp` 常量）：
    - `stateChange`
    - `controlPanelActionEvent`
    - `controlEvent`
    - `pipWindowSizeChange`
    - `activeStatusChange`
  - `callback`：回调函数；`off` 省略 callback 时表示移除该 type 下的所有回调。

- **错误码**
  - `on` 参数不足 / callback 不可调用：抛 `WM_ERROR_INVALID_PARAM(401)`
  - 重复注册：内部返回 `WM_ERROR_INVALID_CALLING(1300004)`，最终以 `NapiThrowInvalidParam` 抛出 `401`
  - `off` 参数数量为 0 或 >2：抛 `WM_ERROR_INVALID_PARAM(401)`

- **用途**
  - 注册/注销 PiP 事件回调（生命周期、控制面板动作、控制按钮事件、尺寸变化、active 状态变化）。

- **完整调用链**
  - 注册阶段（on）
    - JS：`controller.on(type, cb)`
    - NAPI：`js_pip_controller.cpp`
      - `JsPipController::RegisterListenerWithType`
      - `new JsPiPWindowListener(env, callbackRef)`
      - 根据 type：
        - `pipController_->RegisterPiPLifecycle(...)`
        - `pipController_->RegisterPiPActionObserver(...)`
        - `pipController_->RegisterPiPControlObserver(...)`
        - `pipController_->RegisterPiPWindowSize(...)`
        - `pipController_->RegisterPiPActiveStatusChange(...)`
  - 事件产生与分发（系统 → JS）
    - Window/Session：`wm/src/window_session_impl.cpp`
      - `SetPipActionEvent` → `PictureInPictureManager::DoActionEvent(...)`
      - `SetPiPControlEvent` → `PictureInPictureManager::DoControlEvent(...)`
      - `NotifyPipWindowSizeChange` → `PictureInPictureManager::PipSizeChange(...)`
      - `NotifyPiPActiveStatusChange` → `PictureInPictureManager::DoActiveStatusChangeEvent(...)`
    - Manager：`wm/src/picture_in_picture_manager.cpp`
      - `GetActiveController()` → 调用 active controller 的 `DoActionEvent/DoControlEvent/PipSizeChange/ActiveStatusChange`
    - Controller(Base)：`wm/src/picture_in_picture_controller_base.cpp`
      - `DoActionEvent/DoControlEvent/PipSizeChange/ActiveStatusChange`
        - 遍历监听器并回调 `JsPiPWindowListener::*`
    - JS listener：`interfaces/kits/napi/picture_in_picture_napi/js_pip_window_listener.cpp`
      - 通过 `napi_send_event` 调回 JS 回调

- **回调参数（按 type）**
  - `stateChange`：`(state: PiPState, reason: string)`；出错时 `(PiPState.ERROR, errorCodeString)`
  - `controlPanelActionEvent`：`(actionEvent: string, statusCode: number)`
  - `controlEvent`：`({ controlType: PiPControlType, status: PiPControlStatus })`
  - `pipWindowSizeChange`：`({ width: number, height: number, scale: number })`
  - `activeStatusChange`：`(status: boolean)`

---

#### 2.12 `isPiPSupported()`（测试 API）

- **接口**
  - JS 名称：`isPiPSupported`
  - 返回：`boolean`

- **参数**
  - 无

- **错误码**
  - controller 为空：直接 `napi_throw` `WM_ERROR_PIP_INTERNAL_ERROR(1300014)`，并返回 `false`

- **用途**
  - 查询当前设备/系统是否支持 PiP（依赖 `WindowAdapter::GetIsPipEnabled`）。

- **完整调用链**
  - JS：`controller.isPiPSupported()`
  - NAPI：`js_pip_controller.cpp`
    - `pipController_->GetPipPossible(isPiPSupported)`
  - WM(Base)：`wm/src/picture_in_picture_controller_base.cpp`
    - `SingletonContainer::Get<WindowAdapter>().GetIsPipEnabled(isPipEnabledFlag)`

---

#### 总览补充（接口文档之后）：核心逻辑（摘要）

- **两类 NAPI 模块**
  - **`PiPWindow` 模块**：应用侧创建 PiP 控制器入口（`PiPWindow.create()`），返回 `JsPipController` 对象供业务调用。
    - 注册文件：`interfaces/kits/napi/picture_in_picture_napi/js_pipwindow_module.cpp`
    - 初始化：`interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.cpp` → `JsPipWindowManagerInit`
  - **`pip` 模块**：PiP 内容侧/系统侧辅助能力（初始化 XComponentController、获取 TypeNode 等）。
    - 注册文件：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_module.cpp`

- **PiP 全局状态**
  - `wm/src/picture_in_picture_manager.cpp` 的 `PictureInPictureManager` 维护 **activeController_**，保证系统内同一时刻只有一个“活跃 PiP 控制器”，并负责把窗口侧回调事件分发给当前 active controller。

- **关键调用主链（从启动到回调）**
  - 创建控制器：`PiPWindow.create()` → 生成 `PictureInPictureController`（wm）并包装成 `JsPipController`（NAPI）。
  - 启动 PiP：`JsPipController.startPiP()` → `PictureInPictureController::StartPictureInPicture()` → `Window::CreatePiP()` → `Window::Show()`。
  - 回调事件：Window/Session 产生的 PiP 事件 → `WindowSessionImpl` 转发到 `PictureInPictureManager` → 转发到 active controller → 转发到 `JsPiPWindowListener` → `napi_send_event` 回到 JS 回调。

---

### 类图

```mermaid
classDiagram
direction LR

class JsPipWindowManager {
  +create(config, typeNode) Promise~JsPipController~
  +isPiPEnabled() boolean
}

class JsPipController {
  -pipController_ : PictureInPictureController
  +startPiP() Promise~void~|undefined
  +stopPiP() Promise~void~
  +setAutoStartEnabled(enable)
  +updateContentNode(typeNode) Promise~void~
  +updateContentSize(w,h)
  +updatePiPControlStatus(type,status)
  +setPiPControlEnabled(type,enabled)
  +getPiPWindowInfo() Promise~PiPWindowInfo~
  +getPiPSettingSwitch() Promise~boolean~
  +isPiPActive() Promise~boolean~
  +on(type,cb)
  +off(type,cb?)
}

class JsPiPWindowListener {
  <<implements>>
  +OnPreparePictureInPictureStart(reason)
  +OnPictureInPictureStart(reason)
  +OnPreparePictureInPictureStop(reason)
  +OnPictureInPictureStop(reason)
  +OnPictureInPictureOperationError(code)
  +OnRestoreUserInterface(reason)
  +OnActionEvent(name,status)
  +OnControlEvent(type,status)
  +OnPipSizeChange(size)
  +OnActiveStatusChange(status)
}

class PictureInPictureManager {
  <<static>>
  -activeController_ : PictureInPictureControllerBase
  +IsSupportPiP()
  +ShouldAbortPipStart()
  +SetActiveController(controller)
  +DoActionEvent(name,status)
  +DoControlEvent(type,status)
  +PipSizeChange(w,h,scale)
  +DoActiveStatusChangeEvent(status)
  +DoClose(...)
}

class PictureInPictureControllerBase {
  <<abstract>>
  -pipOption_ : PipOption
  -window_ : Window
  -mainWindow_ : Window
  +StartPictureInPicture(startType)*
  +StopPictureInPictureFromClient()
  +UpdatePiPControlStatus(type,status)
  +RegisterPiPLifecycle(listener)
  +RegisterPiPActionObserver(listener)
  +RegisterPiPControlObserver(listener)
  +RegisterPiPWindowSize(listener)
  +RegisterPiPActiveStatusChange(listener)
  +DoActionEvent(name,status)
  +DoControlEvent(type,status)
  +PipSizeChange(w,h,scale)
  +ActiveStatusChange(status)
}

class PictureInPictureController {
  +StartPictureInPicture(startType)
  +CreatePictureInPictureWindow(startType)
  +SetAutoStartEnabled(enable)
  +UpdateContentSize(w,h)
  +UpdateContentNodeRef(nodeRef)
}

class PipOption {
  +SetContext(ptr)
  +SetXComponentController(xc)
  +SetPipTemplate(type)
  +SetContentSize(w,h)
  +SetTypeNodeRef(ref)
  +IsTypeNodeEnabled()
}

class Window {
  <<interface>>
  +Show(...)
  +Destroy()
  +UpdatePiPRect(rect, reason)
  +UpdatePiPControlStatus(type,status)
  +NotifyPrepareClosePiPWindow()
  +IsPiPActive(status)
  +CreatePiP(option, templateInfo, context, errCode)$
}

JsPipWindowManager --> JsPipController : CreateJsPipControllerObject()
JsPipController --> PictureInPictureController : sptr
PictureInPictureController --|> PictureInPictureControllerBase
PictureInPictureControllerBase --> PipOption
PictureInPictureControllerBase --> Window
JsPipController ..> JsPiPWindowListener : creates/holds callbacks
JsPiPWindowListener ..|> PictureInPictureControllerBase : IPiP* observers
PictureInPictureManager --> PictureInPictureControllerBase : activeController_
PictureInPictureManager ..> PictureInPictureControllerBase : dispatch events
```


