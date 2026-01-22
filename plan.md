# 画中画（PiP）多实例 + 车载类型需求方案（Plan）

> 目标：在现有 PiP 基础上新增 `VIDEO_DRIVE` 类型，支持**按配置分组的多实例**，并完成**服务端配置下发/保存**与**客户端多实例事件路由**，同时覆盖 Web PiP 场景。
> 约束：仅输出开发思路与修改方案，不改代码。

---

## 1. 需求分析（规则拆解）

### 1.1 类型与优先级
- 新增 `PiPTemplateType::VIDEO_DRIVE`
- 优先级：`VIDEO_DRIVE` 高，`VIDEO_CALL/VIDEO_MEETING` 中，其他低（**优先级写死，不支持配置**）

### 1.2 分组与配额（配置驱动）
- 配置中按“模板类型分组”定义多实例上限（示例：`VIDEO_PLAY/VIDEO_CALL/VIDEO_MEETING/VIDEO_LIVE` 一组最多 1；`VIDEO_DRIVE` 一组最多 2）
- 组间互不影响；同组内超限时按 `PiPTemplateInfo.priority` 降序淘汰
- 优先级相同则淘汰**最早创建**的（需要服务端 `SceneSession` 与客户端 `PictureInPictureController` 均记录创建时间）
- 组配置要求：
  - 不同组 `PiPTemplateType` **不能重合**
  - 所有组类型并集应等于当前支持的 `PiPTemplateType` 集合（用于创建时校验）

### 1.3 配置下发与保存
- 服务端：`JsSceneSessionManager` 接收上层调用并传递至 `SceneSessionManager`
- 客户端：`WindowSessionImpl::Connect()` 建联时获取配置并存入 `PictureInPictureManager`
- 未下发配置时使用默认配置（示例：`VIDEO_PLAY/VIDEO_CALL/VIDEO_MEETING/VIDEO_LIVE` 一组最多 1）
> 说明：`ApplyFeatureConfig()` 仅支持 `string`，配置建议使用 **JSON 字符串**，需要实现 JSON 解析。

### 1.4 多实例事件路由
- 服务端发送到客户端的 PiP 事件**无需携带 `windowId`**
- 客户端窗口粒度与服务端 connect，事件回调处通过 `GetWindowId()` 获取 `windowId`，按 `windowId` 查找 controller（`PIP_ACTION_MAP` 中的事件同样适配）

### 1.5 PiPContent 关联与 windowId
- `PiPContent.ets` / `WebPiPContent.ets` 使用 `this.getUIContext().getWindowId()` 获取 `windowId`
- 内部 `pip` NAPI 调用使用 `windowId` 精准定位 controller，避免单实例依赖 `Window::Find(PIP_WINDOW_NAME)`

---

## 2. 现有信息（代码现状）

### 2.1 类型与校验
- `PiPTemplateType` 定义在 `interfaces/innerkits/wm/wm_common.h`
- `js_pip_window_manager.cpp` 使用固定 `TEMPLATE_CONTROL_MAP` 校验模板类型与控制组
- `web_picture_in_picture_controller_interface.cpp` 也使用固定 `TEMPLATE_CONTROL_MAP`

### 2.2 单实例假设点
- `PictureInPictureManager` 当前通过 `activeController_` 进行事件路由  
  文件：`wm/include/picture_in_picture_manager.h`、`wm/src/picture_in_picture_manager.cpp`
- `PictureInPictureController::StartPictureInPicture()` 会复用同 mainWindow 的 PiP window 或直接关闭旧 PiP  
  文件：`wm/src/picture_in_picture_controller.cpp`
- `SceneSessionManager::ClosePipWindowIfExist()` 直接关闭任意一个 PiP session  
  文件：`window_scene/session_manager/src/scene_session_manager.cpp`
- `SceneSessionManager::CheckPiPPriority()` 使用“更高优先级前台 PiP 则拒绝创建”逻辑  
  文件同上

### 2.3 事件入口不含 windowId
- `WindowSessionImpl` 事件入口目前不带 `windowId`  
  `SetPipActionEvent`、`SetPiPControlEvent`、`NotifyPipWindowSizeChange`、`NotifyPiPActiveStatusChange`  
  文件：`wm/src/window_session_impl.cpp`

### 2.4 PiPContent 与 JsPipManager 绑定方式
- `JsPipManager` 通过 `Window::Find(PIP_WINDOW_NAME)` 获取 PiP window  
  文件：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`
- `PiPContent.ets` 与 `WebPiPContent.ets` 均未携带 `windowId`

### 2.5 配置下发链路
- `JsSceneSessionManager::ApplyFeatureConfig()` → `SceneSessionManager::ApplyFeatureConfig()`  
  文件：`window_scene/interfaces/kits/napi/scene_session_manager/js_scene_session_manager.cpp`  
  与 `window_scene/session_manager/src/scene_session_manager.cpp`
- `SystemSessionConfig` 在 `window_scene/common/include/window_session_property.h` 中可扩展
- 客户端连接阶段可通过 `WindowSessionImpl::Connect()` 获得 `SystemSessionConfig`

---

## 3. 预计修改逻辑（核心策略）

### 3.1 配置模型（分组 + 上限）
建议新增 PiP 多实例配置结构（示例）：
- `PiPGroupConfig`：
  - `groupId`
  - `types: vector<PiPTemplateType>`
  - `maxCount`
- `PiPMultiConfig`：
  - `groups: vector<PiPGroupConfig>`

校验规则：
- `types` 不能重叠
- 所有 `types` 并集 == 当前支持的模板集合
- `maxCount >= 1`
- 类型必须为合法枚举
- 校验失败时：回退默认配置并打日志（保持系统可用）

默认配置（未下发时使用）：
- 组 1：`VIDEO_PLAY/VIDEO_CALL/VIDEO_MEETING/VIDEO_LIVE`，`maxCount = 1`
- 组 2：`VIDEO_DRIVE`，`maxCount = 2`

### 3.2 创建时间与淘汰排序（优先级写死）
在客户端与服务端分别记录创建时间：
- 客户端：`PictureInPictureControllerBase`/`PictureInPictureController` 增加 `createTimestamp`
- 服务端：`SceneSession` 增加 `createTimestamp`

同组淘汰排序规则：
- 排序键：`priority DESC` → `createTimestamp DESC`（保留新创建，淘汰更早创建）
- 超过 `maxCount` 时关闭排序末尾的窗口（victims）
> 优先级取值在代码中写死，不通过配置下发。

### 3.3 创建/淘汰策略（沿用既有：先淘汰再创建）
- 采用现有“先淘汰再创建”策略
- **普通画中画 resume 逻辑**：当超过创建限制且与原本 PiP 窗口属于同一主窗时，不销毁窗口，直接复用  
  实现点：`PictureInPictureController::StartPictureInPicture`

---

## 4. 开发方案（分层落地）

### 4.1 公共定义与配置下发
1. **新增/扩展配置结构**
   - 在 `SystemSessionConfig` 中加入 `PiPMultiConfig`
   - 完成 `Marshalling/Unmarshalling`
2. **服务端配置下发**
   - `JsSceneSessionManager::ApplyFeatureConfig()` 仅接收 `string` 配置（建议 JSON）
   - `SceneSessionManager::ApplyFeatureConfig()` 解析 JSON 字符串并落地到 `systemConfig_`
3. **客户端保存**
   - `WindowSessionImpl::Connect()` 获取 `SystemSessionConfig` 后调用  
     `PictureInPictureManager::SetMultiPipConfig(config)`

### 4.2 创建校验与模板类型合法性
1. `PiPWindow.create()` 参数校验不再依赖固定 `TEMPLATE_CONTROL_MAP`：
   - `templateType` 必须在**配置支持集合**内
2. `controlGroups` 校验仍可基于模板类型的控制组 map，但模板类型集合由配置决定
3. 未配置时使用默认配置集合

### 4.3 多实例管理（客户端）
1. `PictureInPictureManager` 改造：
   - `PIP_ACTION_MAP` 事件入口处通过 `GetWindowId()` 获取窗口 id
   - `DoActionEvent/DoControlEvent/PipSizeChange/DoActiveStatusChangeEvent/DoClose` 等全部按 `windowId` 路由
   - 删除 `activeController_`，不再维护全局单实例指针
   - 评估 `windowToControllerMap_`：该 map 维护**全部 controller**（可能包含非 active 的窗口），
     因此**不能**替代 “active” 语义
   - 如仍需 “active” 语义（例如仅对活跃 PiP 做 UI/状态回调）：
     - 建议建立 `windowToActiveControllerMap_` / `activeWindowIdSet`，或通过 controller 状态筛选
2. `PictureInPictureController::StartPictureInPicture()`：
   - 多实例模式下可创建多个 PiP window
   - 由 manager 按组配额决定是否允许 start 或触发关闭 victims
   - **同主窗超限时复用已有 PiP window（普通 PiP resume 逻辑）**
3. `ShouldAbortPipStart()`：
   - 从“全局仅允许一个 STARTING”调整为“同组/同 controller 维度”限制

### 4.4 多实例管理（服务端）
1. `SceneSessionManager::ClosePipWindowIfExist()`：
   - 多实例模式下不再“一刀切关闭”
2. `SceneSessionManager::CheckPiPPriority()`：
   - 替换为“按组配额 + 优先级/创建时间排序”策略

### 4.5 事件路由（windowId）
1. `WindowSessionImpl` 事件入口保持不带 `windowId`：
   - `SetPipActionEvent`
   - `SetPiPControlEvent`
   - `NotifyPipWindowSizeChange`
   - `NotifyPiPActiveStatusChange`
2. 事件回调处通过 `GetWindowId()` 获取 `windowId`，再路由到对应 controller

### 4.6 PiPContent 与 JsPipManager 改造
1. `PiPContent.ets` / `WebPiPContent.ets`：
   - 增加 `windowId` 成员：`this.windowId = this.getUIContext().getWindowId()`
   - 所有 `pip.*` 调用传入 `windowId`
2. `JsPipManager`：
   - API 增加 `windowId` 参数（`initXComponentController`、`initWebXComponentController`、`getTypeNode`、`getCustomUIController`、`setTypeNodeEnabled`、`setPipNodeType`、`on/off`）
   - 使用 `PictureInPictureManager::GetPipControllerInfo(windowId)` 获取 controller
   - 移除 `Window::Find(PIP_WINDOW_NAME)` 依赖

### 4.7 AutoStart 逻辑适配（多实例）
1. `PictureInPictureController::SetAutoStartEnabled()`：
   - enable=true 时，将当前 controller 标记为自启动 controller
   - enable=false 时解除绑定
2. `PictureInPictureManager`：
   - 维护 `mainWindowId -> controllers` 映射（一个主窗可关联多个自启动 controller）
3. 服务端事件 `ACTION_BACKGROUND_AUTO_START`：
   - 由主窗 session 收到事件
   - 通过 `GetWindowId()` 获取 `mainWindowId`
   - 查询并触发该主窗下的自启动 controller 进入 auto-start 流程

### 4.8 Web PiP 适配
1. `web_picture_in_picture_controller_interface.cpp`：
   - `Create()` 校验模板类型时使用配置集合
2. Web PiP 走同一多实例管理逻辑（优先级/配额/事件路由）

---

## 5. 修改代码范围（参考清单）

### 5.1 公共定义与配置
- `interfaces/innerkits/wm/wm_common.h`（新增 `VIDEO_DRIVE`）
- `window_scene/common/include/window_session_property.h`
- `window_scene/common/src/window_session_property.cpp`

### 5.2 服务端
- `window_scene/interfaces/kits/napi/scene_session_manager/js_scene_session_manager.cpp`
- `window_scene/session_manager/src/scene_session_manager.cpp`
- `window_scene/session_manager/include/scene_session_manager.h`
- `window_scene/session/host/src/scene_session.cpp`（新增创建时间）

### 5.3 客户端 PiP 核心
- `wm/include/picture_in_picture_manager.h`
- `wm/src/picture_in_picture_manager.cpp`
- `wm/src/picture_in_picture_controller.cpp`
- `wm/src/picture_in_picture_controller_base.cpp`
- `wm/src/picture_in_picture_option.cpp`
- `wm/include/picture_in_picture_option.h`
- `wm/src/window_session_impl.cpp`

### 5.4 NAPI / ETS
- `interfaces/kits/napi/picture_in_picture_napi/js_pip_utils.cpp`
- `interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.cpp`
- `interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`
- `resources/abc/pip/source/PiPContent.ets`
- `resources/abc/pip/source/WebPiPContent.ets`

### 5.5 Web PiP
- `wm/src/web_picture_in_picture_controller_interface.cpp`

### 5.6 IPC（按 windowId 关闭）
- 复用现有 session 关闭逻辑（先淘汰再创建策略）

### 5.7 测试覆盖（建议）
- `wm/test/unittest/picture_in_picture_manager_test.cpp`
- `wm/test/unittest/picture_in_picture_option_test.cpp`
- `window_scene/test/unittest/scene_session_manager_test7.cpp`
- `window_scene/test/unittest/scene_session_manager_supplement_test.cpp`
- `window_scene/test/unittest/session_stage_proxy_test.cpp`
- 新增：多实例配额/优先级/创建时间排序、windowId 路由、配置回传链路、AutoStart 多 controller、active 语义替代测试

---

## 6. 风险与注意事项
- 删除 `activeController_` 后，需确认是否仍存在依赖“active”语义的调用路径；
  若存在，应以 `windowToActiveControllerMap_` 或状态筛选替代
- `ShouldAbortPipStart()` 需要调整策略，避免全局阻断导致多实例无法启动
- “先淘汰再创建”需确保同主窗复用场景不误销毁，避免恢复失败
- 配置校验失败时需回退默认配置以保证可用性

