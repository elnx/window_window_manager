## 画中画（PiP）接口梳理报告

本报告聚焦鸿蒙窗口子系统中的 **画中画（Picture-in-Picture, PiP）** 模块，覆盖：

- **外部入口（对应用/三方开放）**：`interfaces/kits/napi/picture_in_picture_napi/` 下的 `js_pip_controller.h`、`js_pip_window_manager.h`
- **内部通信入口（PiP窗口内部UI侧）**：`resources/abc/pip/source/PiPContent.ets`（编译到 `resources/abc/pip/interface/PiPContent.js`，进一步打包为 `pip_content.abc` 供系统窗口加载）
- **内部接口（供 PiPContent.ets 调用）**：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.h`（NAPI 模块名为 `pip`）

> 说明：你在需求中写的 `resources/abc/pip/interface/PiPContent.ets`，仓库里对应的 ETS 源码路径实际为 `resources/abc/pip/source/PiPContent.ets`；`resources/abc/pip/interface/PiPContent.js` 是其编译产物。

---

## 一、关键组件与产物关系（入口总览）

### 1.1 外部入口：`PiPWindow`（创建控制器）与 `PiPController`（控制 PiP 生命周期/内容/事件）

- **NAPI 模块注册**
  - **模块名**：`PiPWindow`
  - **注册文件**：`interfaces/kits/napi/picture_in_picture_napi/js_pipwindow_module.cpp`
  - **nm_filename**：`module/libpipwindow_napi.so/PiPWindow.js`
  - **导出初始化**：`OHOS::Rosen::JsPipWindowManagerInit`

- **外部入口核心类**
  - `interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.{h,cpp}`：导出 `create()` / `isPiPEnabled()` + 枚举对象
  - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.{h,cpp}`：导出 `startPiP()` / `stopPiP()` / `on()` / `off()` 等
  - `interfaces/kits/napi/picture_in_picture_napi/js_pip_window_listener.{h,cpp}`：把 native 事件回调到 JS

### 1.2 内部入口：PiP 窗口内部 UI（`pip_content.abc`）

- **ETS 源码（内部通信入口）**：`resources/abc/pip/source/PiPContent.ets`
- **JS 产物**：`resources/abc/pip/interface/PiPContent.js`
- **最终 ABC**：`/system/etc/window/resources/pip_content.abc`（在 `wm/src/picture_in_picture_controller.cpp` 中硬编码）

PiP 窗口创建并展示后，会在 native 侧通过：
- `PictureInPictureController::SetUIContent()` → `window_->SetUIContentByAbc("/system/etc/window/resources/pip_content.abc", ...)`
将 `PiPContent` 作为 PiP 窗口页面加载。

### 1.3 内部 NAPI：`pip`（供 PiPContent/WebPiPContent 使用）

- **NAPI 模块注册**
  - **模块名**：`pip`
  - **注册文件**：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_module.cpp`
  - **nm_filename**：`module/libpip_napi.so/pip.js`
  - **导出初始化**：`OHOS::Rosen::JsPipManagerInit`

- **内部入口核心类**
  - `interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.{h,cpp}`：导出 `initXComponentController()` / `getTypeNode()` / `on('nodeUpdate')` 等
  - `resources/abc/pip/source/WebPiPContent.ets`：web 场景使用 `initWebXComponentController()`

---

## 二、错误码体系（接口文档统一引用）

### 2.1 WMError（native 内部返回码）

定义位置：`interfaces/innerkits/wm/wm_common.h`（`enum class WMError`）

PiP 常见相关项（仅列本模块出现的）：
- `WMError::WM_OK`
- `WMError::WM_ERROR_DEVICE_NOT_SUPPORT`（801）
- `WMError::WM_ERROR_PIP_CREATE_FAILED`
- `WMError::WM_ERROR_PIP_STATE_ABNORMALLY`
- `WMError::WM_ERROR_PIP_INTERNAL_ERROR`
- `WMError::WM_ERROR_PIP_REPEAT_OPERATION`
- `WMError::WM_ERROR_PIP_DESTROY_FAILED`

### 2.2 WmErrorCode（JS API 对外错误码）

定义位置：`interfaces/innerkits/wm/wm_common.h`（`enum class WmErrorCode`）

PiP 常见相关项：
- `WmErrorCode::WM_OK`（0）
- `WmErrorCode::WM_ERROR_INVALID_PARAM`（401）
- `WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT`（801）
- `WmErrorCode::WM_ERROR_PIP_DESTROY_FAILED`（1300011）
- `WmErrorCode::WM_ERROR_PIP_STATE_ABNORMALLY`（1300012）
- `WmErrorCode::WM_ERROR_PIP_CREATE_FAILED`（1300013）
- `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR`（1300014）
- `WmErrorCode::WM_ERROR_PIP_REPEAT_OPERATION`（1300015）
- `WmErrorCode::WM_ERROR_INVALID_CALLING`（1300004）
- `WmErrorCode::WM_ERROR_STATE_ABNORMALLY`（1300002）

### 2.3 WMError → WmErrorCode 映射

定义位置：`interfaces/innerkits/wm/wm_common.h`
- `extern const std::map<WMError, WmErrorCode> WM_JS_TO_ERROR_CODE_MAP;`
- `WmErrorCode ConvertErrorToCode(WMError error, WmErrorCode defaultCode = WmErrorCode::WM_ERROR_STATE_ABNORMALLY);`

在 NAPI 层常见使用方式：
- `CreateJsError(env, static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)), "...")`
- 或 `CreateJsError(env, static_cast<int32_t>(WmErrorCode::XXX), "...")`

---

## 三、外部入口接口（`PiPWindow` / `PiPController`）

> 外部入口主要集中在：
> - `interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.{h,cpp}`
> - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.{h,cpp}`

### 3.0 `PiPWindow` 导出枚举/常量对象

- **接口名（名称 + 路径）**
  - 名称：`PiPWindow.PiPTemplateType`
  - 名称：`PiPWindow.PiPState`
  - 名称：`PiPWindow.PiPControlType`
  - 名称：`PiPWindow.PiPControlStatus`
  - 名称：`PiPWindow.VideoPlayControlGroup`
  - 名称：`PiPWindow.VideoCallControlGroup`
  - 名称：`PiPWindow.VideoMeetingControlGroup`
  - 名称：`PiPWindow.VideoLiveControlGroup`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_utils.cpp`（`InitEnums`）

- **接口文档**
  - **功能介绍**
    - `PiPWindow` 模块初始化时导出的枚举/常量对象，供 JS 侧构造 `PiPWindow.create(config)` 入参（`templateType`、`controlGroups`）以及处理回调事件（`PiPState`、`PiPControlType/Status`）使用。
  - **形参**：无（属性对象）
  - **返回值**：对象常量（被冻结 `napi_object_freeze`，不可修改）
  - **错误码**：无

- **调用逻辑图**
  - **接口调用链**
    - `JsPipWindowManagerInit()` → `InitEnums(env, exportObj)` → `napi_define_properties(...)`（导出上述对象）
  - **调用逻辑图（flowchart）**

```mermaid
graph TD;
  A["NAPI JsPipWindowManagerInit"] --> B["InitEnums(env, exports)"];
  B --> C["napi_define_properties"];
  C --> D["exports enums objects"];
```

### 3.1 `PiPWindow.isPiPEnabled`

- **接口名（名称 + 路径）**
  - 名称：`PiPWindow.isPiPEnabled()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.cpp`

- **接口文档**
  - **功能介绍**：查询当前设备/系统配置是否允许 PiP（由 `WindowAdapter().GetIsPipEnabled` 决定）。
  - **形参**：无
  - **返回值**：`boolean`
  - **错误码**：无（同步直接返回 `boolean`）

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipWindowManager::IsPipEnabled` → `PictureInPictureManager::GetPipEnabled()` → `WindowAdapter::GetIsPipEnabled`
  - **调用逻辑图（flowchart）**

```mermaid
graph TD;
  A["JS PiPWindow isPiPEnabled"] --> B["NAPI JsPipWindowManager OnIsPipEnabled"];
  B --> C["PictureInPictureManager GetPipEnabled"];
  C --> D["WindowAdapter GetIsPipEnabled"];
  D --> E["return boolean"];
```

---

### 3.2 `PiPWindow.create`（创建 `PiPController`）

- **接口名（名称 + 路径）**
  - 名称：`PiPWindow.create(config[, typeNode])`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_window_manager.cpp`

- **接口文档**
  - **功能介绍**
    - 解析 `config` 生成 `PipOption`，异步创建 native `PictureInPictureController`，并返回 JS 侧可调用的 `PiPController` 对象（`JsPipController`）。
  - **形参**
    - `config: object`
      - `context`: UIAbility Context（NAPI unwrap 出 `std::weak_ptr<AbilityRuntime::Context>` 指针）
      - `navigationId?: string`：与 Navigation 容器联动时使用
      - `templateType?: number`：PiP 模板类型（见 `PiPTemplateType` 枚举）
      - `contentWidth?: number`、`contentHeight?: number`：内容期望尺寸（用于初始比例/autoStart）
      - `defaultWindowSizeType?: number`：默认窗口尺寸（`NOT_SET/SMALL/LARGE`）
      - `componentController`: `XComponentController`（主窗口视频/内容承载组件的 controller）
      - `controlGroups?: number[]`：控制面板分组（受模板类型约束，最多 3 个）
      - `customUIController?: any`：自定义 UI NodeController（以 `napi_ref` 形式存入 `PipOption`）
      - `localStorage?: object`：透传给 `pip_content.abc` 的 storage
      - `cornerAdsorptionEnabled?: boolean`：是否允许贴边吸附
      - `handleId?: number`：导航栈 handle（用于 Navigation 模式下的 PiP 标记）
    - `typeNode?: ArkUI typeNode.XComponent`
      - 若提供且非 `undefined`，会开启 “typeNode 模式”，把该 nodeRef 存到 `PipOption.typeNodeRef`，并 `PipOption.useTypeNode = true`
  - **参数校验与默认规则（来自实现）**
    - **必填约束**
      - `context` 必须可 unwrap 且非空，否则失败。
      - `componentController` 必须可解析为 `XComponentController` 且非空，否则失败。
    - **`templateType` 合法范围**
      - 必须存在于 `PiPTemplateType` 枚举集合（`VIDEO_PLAY/VIDEO_CALL/VIDEO_MEETING/VIDEO_LIVE`），否则失败。
    - **`defaultWindowSizeType` 合法范围**
      - 只能取：`NOT_SET(0)` / `SMALL(1)` / `LARGE(2)`，否则失败。
    - **`controlGroups` 规则（`checkControlsRules`）**
      - 数量 **最多 3 个**。
      - 每个 `controlGroup` 必须属于当前 `templateType` 允许的集合（由 `TEMPLATE_CONTROL_MAP` 约束）。
      - 当 `templateType == VIDEO_PLAY` 时，`VIDEO_PREVIOUS_NEXT` 与 `FAST_FORWARD_BACKWARD` **不能同时出现**。
      - 当 `templateType == VIDEO_LIVE` 且 `controlGroups` 为 `undefined` 时，会默认补一个 `VIDEO_PLAY_PAUSE`。
    - **`localStorage` 规则**
      - 若不是 `object`，会被置空（不透传给 `pip_content.abc`）。
  - **返回值**
    - `Promise<PiPController>`
  - **错误码（可能抛出/Reject）**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：`config` 缺失/字段非法（context/XComponentController 为空、controlGroups 与 templateType 不匹配等）
    - `WMError::WM_ERROR_DEVICE_NOT_SUPPORT (801)`：设备不支持 PiP（当前实现中直接用 `WMError` 值构造 JS Error）
    - `WMError::WM_ERROR_PIP_INTERNAL_ERROR`：context/mainWindow 为空或创建失败等

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipWindowManager::OnCreatePipController`
      - → `GetPictureInPictureOptionFromJs(config, PipOption)`
      - → `checkOptionParams(PipOption)`（参数规则校验）
      - → `NapiSendTask()`（napi_send_event 异步）
        - → `Window::GetMainWindowWithContext(context)`
        - → `new PictureInPictureController(pipOption, mainWindow, mainWindowId, env)`
        - → `CreateJsPipControllerObject(env, pipController)`（包装成 JS 对象）
        - → `mainWindow->UpdatePiPTemplateInfo(pipTemplateInfo)`
  - **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant JS as JS App
  participant P as PiPWindow(NAPI)
  participant PO as PipOption
  participant W as Window
  participant C as PictureInPictureController
  participant J as JsPipController

  JS->>P: create(config, typeNode?)
  P->>PO: GetPictureInPictureOptionFromJs()
  P->>P: checkOptionParams()
  P-->>JS: Promise (pending)
  P->>W: GetMainWindowWithContext(context)
  P->>C: new PictureInPictureController(pipOption, mainWindow,...)
  P->>J: CreateJsPipControllerObject(env, C)
  P->>W: mainWindow->UpdatePiPTemplateInfo()
  P-->>JS: Promise resolve(JsPipController)
```

---

### 3.3 `PiPController.startPiP`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.startPiP()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**
    - 触发 PiP 启动（用户主动启动），并在 native 侧创建/复用 PiP 窗口、加载 `pip_content.abc`，进入 STARTED 状态。
  - **形参**：无
  - **返回值**：`Promise<void>`
  - **错误码（Reject）**
    - `WmErrorCode::WM_ERROR_PIP_STATE_ABNORMALLY (1300012)`：controller 已失效（`pipController == nullptr`）
    - `WmErrorCode::WM_ERROR_PIP_REPEAT_OPERATION (1300015)`：重复操作（native 返回 `WM_ERROR_PIP_REPEAT_OPERATION` 时映射）
    - `WmErrorCode::WM_ERROR_PIP_CREATE_FAILED (1300013)` / `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：创建或展示失败
  - **行为注意**
    - 若 `PictureInPictureManager::ShouldAbortPipStart()` 为 true（存在正在 starting 的 active controller），当前实现会 **直接返回 `undefined`**（不会返回 Promise）。

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnStartPictureInPicture`
      - → `pipController->SetStateChangeReason(REQUEST_START)`
      - → `pipController->StartPictureInPicture(StartPipType::USER_START)`
        - → `PictureInPictureControllerBase::StartPictureInPictureInner()`
          - → `CreatePictureInPictureWindow()`
          - → `ShowPictureInPictureWindow()`
            - → `SetUIContent()`（加载 `pip_content.abc`）
            - → `window_->Show()`
            - → `PictureInPictureManager::SetActiveController()`
  - **调用逻辑图（flowchart）**

```mermaid
graph TD;
  A["JS PiPController startPiP"] --> B["NAPI JsPipController OnStartPictureInPicture"];
  B --> C{"ShouldAbortPipStart"};
  C -- yes --> C1["return undefined"];
  C -- no --> D["SetStateChangeReason REQUEST_START"];
  D --> E["PictureInPictureController StartPictureInPicture USER_START"];
  E --> F["Create or reuse PiP window"];
  F --> G["SetUIContentByAbc pip_content.abc"];
  G --> H["window show"];
  H --> I["activeController = this"];
  I --> J["Promise resolve"];
```

---

### 3.4 `PiPController.stopPiP`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.stopPiP()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**：客户端请求关闭 PiP 窗口（触发 “prepare close” 流程）。
  - **形参**：无
  - **返回值**：`Promise<void>`
  - **错误码（Reject）**
    - `WmErrorCode::WM_ERROR_STATE_ABNORMALLY (1300002)`：controller 失效
    - `WmErrorCode::WM_ERROR_PIP_REPEAT_OPERATION (1300015)`：重复 stop
    - `WmErrorCode::WM_ERROR_PIP_DESTROY_FAILED (1300011)`：关闭失败

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnStopPictureInPicture`
      - → `pipController->SetStateChangeReason(REQUEST_DELETE)`
      - → `pipController->StopPictureInPictureFromClient()`
        - → `window_->NotifyPrepareClosePiPWindow()`（进入 stop 流程）
  - **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant JS as JS App
  participant J as JsPipController
  participant C as PictureInPictureControllerBase
  participant W as PiP Window

  JS->>J: stopPiP()
  J->>C: SetStateChangeReason(REQUEST_DELETE)
  J->>C: StopPictureInPictureFromClient()
  C->>W: NotifyPrepareClosePiPWindow()
  J-->>JS: Promise resolve/reject
```

---

### 3.5 `PiPController.setAutoStartEnabled`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.setAutoStartEnabled(enable)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**：配置 PiP 自动启动能力（后台自动触发 PiP 启动的控制器绑定/解绑）。
  - **形参**
    - `enable: boolean`
  - **返回值**：`void`
  - **错误码**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不为 1

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnSetAutoStartEnabled(enable)`
      - → `pipController_->SetAutoStartEnabled(enable)`
        - enable=true：`mainWindow_->SetAutoStartPiP(true, priority, contentWidth, contentHeight)` + `PictureInPictureManager::AttachAutoStartController(handleId, controller)`
        - enable=false：`mainWindow_->SetAutoStartPiP(false, ...)` + `DetachAutoStartController(...)` +（Navigation 场景）`navController->DeletePIPMode(handleId)`

```mermaid
graph TD;
  A["JS setAutoStartEnabled(enable)"] --> B["NAPI JsPipController"];
  B --> C["PictureInPictureController SetAutoStartEnabled"];
  C --> D{"enable"};
  D -- yes --> E["mainWindow SetAutoStartPiP true"];
  E --> F["AttachAutoStartController"];
  D -- no --> G["mainWindow SetAutoStartPiP false"];
  G --> H["DetachAutoStartController"];
```

---

### 3.6 `PiPController.updateContentNode`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.updateContentNode(typeNode)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**
    - 更新 PiP 内容承载节点引用（`napi_ref`），并通知 PiP 窗口内部（通过 `nodeUpdate` 事件链路）切换显示内容。
  - **形参**
    - `typeNode: ArkUI typeNode.XComponent`（不可为 `null/undefined`）
  - **返回值**：`Promise<void>`
  - **错误码（Reject / Throw）**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数非法（数量不为 1 / typeNode 为 null/undefined）
    - `WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT (801)`：设备不支持 PiP
    - `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：controller 失效或内部错误

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnUpdateContentNode(typeNode)`
      - → `pipController->UpdateContentNodeRef(typeNodeRef)`
        - → `PictureInPictureController::UpdateContentNodeRef(nodeRef)`
          - → `pipOption_->SetTypeNodeRef(nodeRef)`
          - → `NotifyNodeUpdate(nodeRef)`（若 active）
            - → `IPiPTypeNodeObserver::OnPipTypeNodeChange(nodeRef)`
            - → `JsPiPWindowListener::OnPipTypeNodeChange` → 回调 JS（内部 `pip.on('nodeUpdate')` 能接到）

```mermaid
sequenceDiagram
  participant App as App(JS)
  participant Ctrl as PiPController(NAPI)
  participant Native as PictureInPictureController
  participant L as JsPiPWindowListener
  participant PiPUI as PiPContent(requireNapi('pip'))

  App->>Ctrl: updateContentNode(typeNode)
  Ctrl->>Native: UpdateContentNodeRef(napi_ref)
  Native->>L: OnPipTypeNodeChange(nodeRef)
  L-->>PiPUI: emit nodeUpdate(typeNode)
  Ctrl-->>App: Promise resolve/reject
```

---

### 3.7 `PiPController.updateContentSize`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.updateContentSize(width, height)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**：更新 PiP 内容期望尺寸（影响 PiP 窗口比例，且会同步更新 autoStart 配置）。
  - **形参**
    - `width: number`（必须 > 0）
    - `height: number`（必须 > 0）
  - **返回值**：`void`
  - **错误码（Throw）**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不为 2 / width/height 非正 / controller 为空

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnUpdateContentSize(width,height)` → `pipController_->UpdateContentSize(width,height)`
      - 更新 `PipOption.contentWidth/Height`
      - 若处于 STARTED：`window_->UpdatePiPRect(rect, WindowSizeChangeReason::PIP_RATIO_CHANGE)`

```mermaid
graph TD;
  A["JS updateContentSize(w,h)"] --> B["Validate params"];
  B --> C["PictureInPictureController UpdateContentSize"];
  C --> D["Update PipOption and AutoStart config"];
  D --> E{"state == STARTED"};
  E -- yes --> F["window UpdatePiPRect PIP_RATIO_CHANGE"];
  E -- no --> G["skip window update"];
```

---

### 3.8 `PiPController.updatePiPControlStatus` / `PiPController.setPiPControlEnabled`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.updatePiPControlStatus(controlType, status)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
  - 名称：`PiPController.setPiPControlEnabled(controlType, enabled)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**
    - `updatePiPControlStatus`：更新某个控制项（播放/静音等）的当前状态，并同步到 PiP 窗口控制面板。
    - `setPiPControlEnabled`：启用/禁用某个控制项（内部以 `PiPControlStatus::ENABLED/-2`、`DISABLED/-3` 表示）。
  - **形参**
    - `controlType: number`（见 `PiPControlType`）
    - `status: number`（见 `PiPControlStatus`）或 `enabled: boolean`
  - **返回值**：`void`
  - **错误码（Throw）**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不为 2 / 类型转换失败 / controller 为空

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController` → `PictureInPictureControllerBase::UpdatePiPControlStatus(controlType, status)`
      - → `window_->UpdatePiPControlStatus(controlType, status)`
  - **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant JS as JS App
  participant J as JsPipController
  participant C as PictureInPictureControllerBase
  participant W as PiP Window

  JS->>J: updatePiPControlStatus(type,status)
  J->>C: UpdatePiPControlStatus(type,status)
  C->>W: UpdatePiPControlStatus(type,status)
  J-->>JS: return void
```

---

### 3.9 `PiPController.getPiPWindowInfo`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.getPiPWindowInfo()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**：获取当前 PiP 窗口信息（windowId、size、scale）。
  - **形参**：无
  - **返回值**
    - `Promise<{ windowId: number, size: { width: number, height: number, scale: number } }>`
  - **错误码（Reject）**
    - `WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT (801)`：设备不支持 PiP
    - `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：controller/window 为空

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::OnGetPiPWindowInfo`
      - → `pipController->GetPipWindow()` → `CreateJsPiPWindowInfoObject()`

```mermaid
graph TD;
  A["JS getPiPWindowInfo"] --> B["NAPI JsPipController"];
  B --> C{"IsSupportPiP"};
  C -- no --> X["Reject DEVICE_NOT_SUPPORT"];
  C -- yes --> D["GetPipWindow"];
  D --> E{"window != null"};
  E -- no --> Y["Reject PIP_INTERNAL_ERROR"];
  E -- yes --> F["CreateJsPiPWindowInfoObject"];
  F --> G["Resolve windowId and size"];
```

---

### 3.10 `PiPController.getPiPSettingSwitch` / `PiPController.isPiPActive`

- **接口名（名称 + 路径）**
  - 名称：`PiPController.getPiPSettingSwitch()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
  - 名称：`PiPController.isPiPActive()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**
    - `getPiPSettingSwitch`：读取系统 PiP 设置开关状态（部分 UIType 才启用）。
    - `isPiPActive`：查询 PiP 窗口是否处于 active 状态（native 通过 `window_->IsPiPActive`）。
  - **形参**：无
  - **返回值**
    - `Promise<boolean>`
  - **错误码（Reject）**
    - `getPiPSettingSwitch`
      - `WmErrorCode::WM_ERROR_DEVICE_NOT_SUPPORT (801)`：当前设备/UIType 不支持该设置查询
      - `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：controller 为空
    - `isPiPActive`
      - `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：controller/window 异常（通过 `ConvertErrorToCode` 映射）

- **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant JS as JS App
  participant J as JsPipController
  participant C as PictureInPictureControllerBase
  participant W as Window

  JS->>J: isPiPActive()
  J->>C: IsPiPActive(out status)
  C->>W: window->IsPiPActive(out status)
  J-->>JS: Promise<boolean>
```

---

### 3.11 `PiPController.on/off`（外部事件回调）

- **接口名（名称 + 路径）**
  - 名称：`PiPController.on(type, callback)`
  - 名称：`PiPController.off(type[, callback])`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**
    - 注册/注销 PiP 相关事件监听。底层通过 `JsPiPWindowListener` 实现多接口回调（生命周期/控制面板动作/控制事件/尺寸变化/active 状态）。
  - **形参**
    - `type: string`（见下表）
    - `callback: Function`
  - **返回值**
    - `on(...)`: `void`
    - `off(...)`: `void`（支持仅传 type 以移除该 type 全部回调，或传 type+callback 移除指定回调）
  - **错误码（Throw）**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不合法 / callback 不可调用 / type 不可解析
    - 说明：实现内部会识别“重复注册”并返回 `WM_ERROR_INVALID_CALLING`，但对外表现为 **抛出 `WM_ERROR_INVALID_PARAM (401)`**（`NapiThrowInvalidParam`），并打印日志 “Callback already registered!”。

- **事件类型与回调参数**
  - **`stateChange`**
    - 注册接口：`pipController_->RegisterPiPLifecycle(listener)`
    - 回调形态：
      - 正常：`(state: number, reason: string) => void`
      - 错误：`(PiPState.ERROR, errorCodeString: string) => void`
    - `reason` 字符串映射见 `js_pip_window_listener.cpp`：
      - `requestStart` / `autoStart` / `requestDelete` / `panelActionDelete` / `dragDelete` / `panelActionRestore` / `other`
  - **`controlPanelActionEvent`**
    - 注册接口：`pipController_->RegisterPiPActionObserver(listener)`
    - 回调：`(actionEvent: string, statusCode: number) => void`
  - **`controlEvent`**
    - 注册接口：`pipController_->RegisterPiPControlObserver(listener)`
    - 回调：`(event: { controlType: number, status: number }) => void`
  - **`pipWindowSizeChange`**
    - 注册接口：`pipController_->RegisterPiPWindowSize(listener)`
    - 回调：`(size: { width: number, height: number, scale: number }) => void`
  - **`activeStatusChange`**
    - 注册接口：`pipController_->RegisterPiPActiveStatusChange(listener)`
    - 回调：`(active: boolean) => void`

- **调用逻辑图**
  - **接口调用链**
    - JS → `JsPipController::RegisterListenerWithType`
      - → `new JsPiPWindowListener(env, callbackRef)`
      - → `pipController_->RegisterXXX(listener)`（按 type 分发）
    - native 事件触发
      - → `PictureInPictureControllerBase` 分发到 `IPiP*` listener
      - → `JsPiPWindowListener` 用 `napi_send_event` 回调 JS

```mermaid
graph TD;
  A["JS controller.on(type, cb)"] --> B["NAPI RegisterListenerWithType"];
  B --> C["Create JsPiPWindowListener(cbRef)"];
  C --> D{"type"};
  D -- stateChange --> E["RegisterPiPLifecycle"];
  D -- controlEvent --> F["RegisterPiPControlObserver"];
  D -- actionEvent --> G["RegisterPiPActionObserver"];
  D -- pipWindowSizeChange --> H["RegisterPiPWindowSize"];
  D -- activeStatusChange --> I["RegisterPiPActiveStatusChange"];
```

---

### 3.11.1 `PiPController.on/off` 与 `pip.on/off` 的关键差异（建议重点关注）

| 维度 | 外部 `PiPController.on/off` | 内部 `pip.on/off`（PiPContent 使用） |
|---|---|---|
| 模块名 | `PiPWindow.create()` 返回的 controller 对象 | `requireNapi('pip')` / `import pip from '@ohos.pip'` |
| 事件类型 | `stateChange` / `controlPanelActionEvent` / `controlEvent` / `pipWindowSizeChange` / `activeStatusChange` | `stateChange` / `nodeUpdate` |
| `on` 参数数量 | `>= 2`（type + callback） | `>= 2`（type + callback） |
| `off` 参数数量 | `1 或 2`：支持 `off(type)` 批量移除该 type；也支持 `off(type, cb)` 移除指定 cb | **必须 2**：`off(type, cb)`，不支持仅传 type 批量移除 |
| 回调参数形态（典型） | `stateChange(state, reason)` / `controlEvent({controlType,status})` 等 | `nodeUpdate(typeNode)` / `stateChange(...)` |

---

### 3.12 `PiPController.isPiPSupported`（测试接口）

- **接口名（名称 + 路径）**
  - 名称：`PiPController.isPiPSupported()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`

- **接口文档**
  - **功能介绍**：查询 controller 对应场景下 PiP 是否 possible（底层 `pipController_->GetPipPossible`）。
  - **形参**：无
  - **返回值**：`boolean`
  - **错误码（Throw）**
    - `WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR (1300014)`：controller 为空（会 throw，且返回 false）

- **调用逻辑图**

```mermaid
graph TD;
  A["JS isPiPSupported"] --> B["NAPI JsPipController"];
  B --> C{"controller != null"};
  C -- no --> D["throw PIP_INTERNAL_ERROR and return false"];
  C -- yes --> E["pipController GetPipPossible(out)"];
  E --> F["return boolean"];
```

---

## 四、内部通信入口：`PiPContent`（PiP窗口内部页面）

### 4.1 `PiPContent`（typeNode + NodeController 模式）

- **入口文件（名称 + 路径）**
  - 名称：`PiPContent`
  - 路径：`resources/abc/pip/source/PiPContent.ets`（编译：`resources/abc/pip/interface/PiPContent.js`）

- **功能介绍（核心逻辑）**
  - PiP 窗口 UI 加载后，通过 `pip` 内部 NAPI 获取：
    - `nodeController = pip.getCustomUIController()`（用于自定义控制面板 UI）
    - `xComponent = pip.getTypeNode()`（typeNode 内容承载节点）
  - 通过 `pip.on('nodeUpdate', listener)` 监听内容节点更新（来自外部 `PiPController.updateContentNode()`）
  - 通过 `pip.on('stateChange', listener)` 监听 PiP 生命周期状态变化，在 `ABOUT_TO_STOP` 时清理 node
  - `pip.setPipNodeType(node, markPip)`：把 node 标记为 PiP 模式（并在必要时从 parent 移除）
  - `pip.setTypeNodeEnabled()`：通知 native “PiP 已开始/切换到 typeNode 模式”（实际触发 `OnPictureInPictureStart()`）

- **内部调用链（PiPContent.ets -> 内部 NAPI）**
  - `aboutToAppear()`
    - `pip.getCustomUIController()` → `JsPipManager::GetCustomUIController`
    - `pip.on('nodeUpdate', ...)` → `JsPipManager::RegisterCallback(UPDATE_TYPE_CB)`
    - `pip.getTypeNode()` → `JsPipManager::GetTypeNode`
    - `pip.setPipNodeType(node, ...)` → `JsPipManager::SetPipNodeType`
    - `pip.setTypeNodeEnabled()` → `JsPipManager::SetTypeNodeEnabled`
    - `pip.on('stateChange', ...)` → `JsPipManager::RegisterCallback(STATE_CHANGE_CB)`
  - `aboutToDisappear()`
    - `pip.off('stateChange', ...)`
    - `pip.off('nodeUpdate', ...)`

- **调用逻辑图（sequence：外部 updateContentNode → PiPContent nodeUpdate）**

```mermaid
sequenceDiagram
  participant App as App(JS)
  participant C as PiPController(NAPI)
  participant Native as PictureInPictureController
  participant PipUI as PiPContent(abc)
  participant PipNapi as pip(内部NAPI)

  App->>C: updateContentNode(newTypeNode)
  C->>Native: UpdateContentNodeRef(nodeRef)
  Native-->>PipNapi: IPiPTypeNodeObserver::OnPipTypeNodeChange
  PipNapi-->>PipUI: pip.on('nodeUpdate') callback(newTypeNode)
  PipUI->>PipNapi: setPipNodeType(newTypeNode, true/false)
```

---

### 4.2 `WebPiPContent`（Web 场景 XComponent）

- **入口文件（名称 + 路径）**
  - 名称：`WebPiPContent`
  - 路径：`resources/abc/pip/source/WebPiPContent.ets`（编译：`resources/abc/pip/interface/WebPiPContent.js`）

- **功能介绍**
  - PiP 窗口中仅创建一个 `XComponent(SURFACE)`，onLoad 时调用：
    - `pip.initWebXComponentController(xComponentController, surfaceIdString)`
  - surfaceId 来自 `xComponentController.getXComponentSurfaceId()`，在 native 侧解析为 `uint64_t` 并设置到 controller。

---

## 五、内部接口：`pip` 模块（`JsPipManager`）

> 内部接口用于 PiP 窗口内部页面（`PiPContent/WebPiPContent`）与 native PiP 控制器之间通信。

### 5.1 `pip.initXComponentController`

- **接口名（名称 + 路径）**
  - 名称：`pip.initXComponentController(xComponentController)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - 在 PiP 窗口内部，把 `XComponentController` 绑定到当前 PiP controller（用于 swap/ext controller 等机制）。
  - **形参**
    - `xComponentController: XComponentController`
  - **返回值**：`void`
  - **错误码**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不足（<1）
    - 其他错误以日志记录为主（找不到 pipWindow/controller 时直接返回 `undefined`）

- **调用逻辑图**
  - **接口调用链**
    - PiPContent → `JsPipManager::OnInitXComponentController`
      - → `Window::Find(PIP_WINDOW_NAME)`（`pip_window`）
      - → `PictureInPictureManager::GetPipControllerInfo(windowId)`
      - → `pipController->SetXComponentController(xComponentController)`

```mermaid
graph TD;
  A["PiPContent initXComponentController"] --> B["Find Window pip_window"];
  B --> C["GetPipControllerInfo(windowId)"];
  C --> D["SetXComponentController"];
```

---

### 5.2 `pip.initWebXComponentController`

- **接口名（名称 + 路径）**
  - 名称：`pip.initWebXComponentController(xComponentController, surfaceIdString)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - Web PiP 场景：绑定 controller，并设置 surfaceId；随后通知所有 `PiPStartObserver` 触发 `OnPipStart(...)`。
  - **形参**
    - `xComponentController: XComponentController`
    - `surfaceIdString: string`（内部按 `uint64_t` 解析）
  - **返回值**：`void`
  - **错误码**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不为 2

- **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant UI as WebPiPContent
  participant N as JsPipManager
  participant M as PictureInPictureManager
  participant C as PictureInPictureControllerBase

  UI->>N: initWebXComponentController(ctrl, surfaceIdStr)
  N->>M: GetPipControllerInfo(pipWindowId)
  N->>C: SetXComponentController(ctrl)
  N->>C: SetSurfaceId(uint64)
  N-->>C: notify PiPStartObservers(OnPipStart)
```

---

### 5.3 `pip.getCustomUIController` / `pip.getTypeNode`

- **接口名（名称 + 路径）**
  - 名称：`pip.getCustomUIController()`
  - 名称：`pip.getTypeNode()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - 取回 `PipOption` 中保存的 `customUIController`（NodeController）与 `typeNode`（XComponent node）。
  - **形参**：无
  - **返回值**
    - `getCustomUIController(): NodeController | undefined`
    - `getTypeNode(): typeNode.XComponent | undefined`
  - **错误码**：无（找不到资源时返回 `undefined`）

- **调用逻辑图**

```mermaid
graph TD;
  A["pip.getTypeNode / pip.getCustomUIController"] --> B["Find pip_window"];
  B --> C["GetPipControllerInfo(windowId)"];
  C --> D["GetTypeNode / GetCustomNodeController (napi_ref)"];
  D --> E["napi_get_reference_value => JS object"];
```

---

### 5.4 `pip.setTypeNodeEnabled`

- **接口名（名称 + 路径）**
  - 名称：`pip.setTypeNodeEnabled()`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - PiPContent 在加载并准备好 node 后调用，当前实现会直接触发：
      - `pipController->OnPictureInPictureStart()`
    - 从行为上看，它相当于 **“通知 PiP 已开始/让 lifecycle listener 进入 STARTED 回调”** 的触发器。
  - **形参**：无
  - **返回值**：`void`
  - **错误码**：无（找不到 window/controller 时返回 `undefined`）

- **调用逻辑图**

```mermaid
graph TD;
  A["PiPContent setTypeNodeEnabled"] --> B["GetPipControllerInfo"];
  B --> C["PictureInPictureControllerBase OnPictureInPictureStart"];
  C --> D["IPiPLifeCycle listeners => stateChange callback"];
```

---

### 5.5 `pip.setPipNodeType`

- **接口名（名称 + 路径）**
  - 名称：`pip.setPipNodeType(typeNode, markPip)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - 设置 `typeNode` 的 surface callback mode：
      - `markPip=true` → `SurfaceCallbackMode::PIP`
      - `markPip=false` → `SurfaceCallbackMode::DEFAULT`
  - **形参**
    - `typeNode: ArkUI typeNode.XComponent`
    - `markPip: boolean`
  - **返回值**：`void`
  - **错误码**：无（参数转换失败时直接 return `undefined`）

- **调用逻辑图**

```mermaid
graph TD;
  A["pip.setPipNodeType(node, mark)"] --> B["XComponentController SetSurfaceCallbackMode"];
  B --> C["SurfaceCallbackMode = PIP or DEFAULT"];
```

---

### 5.6 `pip.on/off`（内部事件：`stateChange` / `nodeUpdate`）

- **接口名（名称 + 路径）**
  - 名称：`pip.on(type, callback)`
  - 名称：`pip.off(type, callback)`
  - 路径：`interfaces/kits/napi/picture_in_picture_napi/inner/js_pip_manager.cpp`

- **接口文档**
  - **功能介绍**
    - `pip.on`
      - `stateChange`：注册 PiP 生命周期变化（复用 `JsPiPWindowListener` 的 `IPiPLifeCycle`）
      - `nodeUpdate`：注册 typeNode 变更（`IPiPTypeNodeObserver`）
    - `pip.off`
      - 当前实现要求 **必须传 2 个参数**（`type` + `callback`），不支持只传 `type` 批量移除。
  - **形参**
    - `type: 'stateChange' | 'nodeUpdate'`
    - `callback: Function`
  - **返回值**：`void`
  - **错误码**
    - `WmErrorCode::WM_ERROR_INVALID_PARAM (401)`：参数数量不匹配/类型转换失败/callback 不可调用（此类会直接 throw）
    - 说明：重复注册/注册失败时，内部会返回 `WM_ERROR_INVALID_CALLING` 等错误，但对外表现为 **不抛异常，直接返回 `undefined`**（并打印日志）。
  - **事件类型与回调参数**
    - **`stateChange`**
      - 回调形态（与外部 `PiPController.on('stateChange')` 同源，复用 `JsPiPWindowListener`）：
        - 正常：`(state: number, reason: string) => void`
        - 错误：`(PiPState.ERROR, errorCodeString: string) => void`
    - **`nodeUpdate`**
      - 回调形态：`(typeNode: ArkUI typeNode.XComponent) => void`

- **调用逻辑图（sequence）**

```mermaid
sequenceDiagram
  participant UI as PiPContent
  participant N as JsPipManager
  participant C as PictureInPictureControllerBase
  participant L as JsPiPWindowListener

  UI->>N: on('nodeUpdate', cb)
  N->>L: new JsPiPWindowListener(cbRef)
  N->>C: RegisterPiPTypeNodeChange(L)
  Note over C,L: 当外部 updateContentNode/或 native 触发 nodeRef 更新
  C-->>L: OnPipTypeNodeChange(nodeRef)
  L-->>UI: cb(typeNode)
```

---

## 六、Web 画中画接口：`WebPictureInPictureControllerInterface`

> Web 场景的 PiP 控制入口，提供 **native 侧“创建/启动/停止/更新/事件注册”** 的统一封装。
> 入口头文件：`interfaces/innerkits/wm/web_picture_in_picture_controller_interface.h`
> 实现：`wm/src/web_picture_in_picture_controller_interface.cpp`

### 6.1 接口总览（对外方法）

- **创建与生命周期**
  - `Create(const PiPConfig& pipConfig)`：创建 Web PiP controller（内部生成 `WebPictureInPictureController`）
  - `StartPip(uint32_t controllerId)`：启动 PiP（`StartPipType::NATIVE_START`）
  - `StopPip()`：停止 PiP
  - `IsStarted()`：查询是否已进入 started（仅本地状态，不等同于窗口真实状态）

- **内容与控制面板**
  - `UpdateContentSize(width, height)`：更新内容期望尺寸
  - `UpdatePiPControlStatus(controlType, status)`：更新控制项状态
  - `setPiPControlEnabled(controlType, enabled)`：启用/禁用控制项（转换为 `PiPControlStatus::ENABLED/DISABLED`）

- **Web 相关扩展**
  - `SetPipParentWindowId(windowId)`：设置 PiP parent window
  - `SetPipInitialSurfaceRect(x, y, width, height)`：设置初始 surface rect（带互斥保护）
  - `UnsetPipInitialSurfaceRect()`：清除初始 rect

- **事件监听（Native 回调）**
  - `RegisterStartPipListener` / `UnregisterStartPipListener`
  - `RegisterLifeCycleListener` / `UnregisterLifeCycleListener`
  - `RegisterControlEventListener` / `UnregisterControlEventListener`
  - `RegisterResizeListener` / `UnregisterResizeListener`
  - `UnregisterAllPiPStart` / `UnregisterAllPiPLifecycle` / `UnregisterAllPiPControlObserver` / `UnregisterAllPiPWindowSize`

### 6.2 `Create` 入口参数校验与构建流程

- **校验规则（`checkCreatePipParams`）**
  - `mainWindowId` 不能为 0
  - `width/height` 不能为 0
  - `env` 不能为空
  - `controlGroup` 必须符合 `pipTemplateType` 允许集合
  - `controlGroup` 数量最多 3；`VIDEO_PLAY` 下 `VIDEO_PREVIOUS_NEXT` 与 `FAST_FORWARD_BACKWARD` 不能同时存在

- **调用逻辑图（flowchart）**

```mermaid
graph TD;
  A["Create(pipConfig)"] --> B{"GetPipEnabled()"};
  B -- false --> C["return WM_ERROR_DEVICE_NOT_SUPPORT"];
  B -- true --> D["checkCreatePipParams()"];
  D -- invalid --> E["return WM_ERROR_INVALID_PARAM"];
  D -- ok --> F["sptrWebPipController_=new WebPictureInPictureController(pipConfig)"];
  F --> G["return WM_OK"];
```

### 6.3 Start/Stop 与内容更新关键路径

- **StartPip**
  - 设置 controllerId → `StartPictureInPicture(StartPipType::NATIVE_START)` → 成功后 `isStarted_ = true`
  - controller 为空返回 `WM_ERROR_PIP_INTERNAL_ERROR`

- **StopPip**
  - `StopPictureInPictureFromClient()` → 成功后 `isStarted_ = false`
  - controller 为空返回 `WM_ERROR_PIP_INTERNAL_ERROR`

- **UpdateContentSize**
  - `width/height` < 1 返回 `WM_ERROR_INVALID_PARAM`
  - 否则调用 `WebPictureInPictureController::UpdateContentSize`

```mermaid
sequenceDiagram
  participant W as Web Interface
  participant C as WebPictureInPictureController

  W->>C: StartPictureInPicture(NATIVE_START)
  C-->>W: WM_OK
  W->>W: isStarted_ = true

  W->>C: StopPictureInPictureFromClient()
  C-->>W: WM_OK
  W->>W: isStarted_ = false
```

### 6.4 事件监听注册/注销机制

- **统一封装**
  - 外层 API 接收 `NativePip*Callback`，包装为 `NativePiPWindowListener`
  - 用 `ListenerType` 分流注册到 `WebPictureInPictureController` 的不同 observer
  - 本地维护四组 callback set：`lifeCycle` / `controlEvent` / `resize` / `startPip`
  - 通过 `shared_mutex` 保证注册与遍历线程安全

- **异常与重复处理**
  - 未启用 PiP：返回 `WM_ERROR_DEVICE_NOT_SUPPORT`
  - `callback == nullptr`：返回 `WM_ERROR_INVALID_PARAM`
  - 重复注册/未注册取消：返回 `WM_ERROR_INVALID_PARAM`

```mermaid
graph TD;
  A["RegisterXxxListener(cb)"] --> B{"cb valid & pip enabled"};
  B -- no --> C["return error"];
  B -- yes --> D["Wrap NativePiPWindowListener"];
  D --> E["RegisterListenerWithType(type, listener)"];
  E --> F["WebPictureInPictureController Register observer"];
  F --> G["cache in local set"];
```

---

## 七、全局同名接口检索结果（满足“找到函数后全局搜索同名接口”）

本次梳理涉及的关键对外/对内接口名，在仓库内的出现位置概览如下（用于快速定位所有同名调用点）：

- **`startPiP`**
  - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
  - `wm/src/picture_in_picture_controller.cpp`
  - `wm/src/web_picture_in_picture_controller.cpp`
- **`stopPiP`**
  - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
- **`updateContentNode` / `updateContentSize` / `updatePiPControlStatus` / `setAutoStartEnabled` / `setPiPControlEnabled` / `getPiPWindowInfo` / `getPiPSettingSwitch` / `isPiPActive` / `isPiPSupported`**
  - 主要集中在 `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
- **内部 `pip` 模块的 `requireNapi('pip') / @ohos.pip`**
  - `resources/abc/pip/source/PiPContent.ets`、`resources/abc/pip/source/WebPiPContent.ets`
  - 对应编译产物 `resources/abc/pip/interface/PiPContent.js`、`resources/abc/pip/interface/WebPiPContent.js`

---

## 八、总体类图（逻辑清晰、结构明确）

```mermaid
classDiagram
  direction LR

  class JsPipWindowManager {
    +isPiPEnabled()
    +create(config, typeNode?)
  }

  class JsPipController {
    +startPiP()
    +stopPiP()
    +setAutoStartEnabled(enable)
    +updateContentNode(typeNode)
    +updateContentSize(w,h)
    +updatePiPControlStatus(type,status)
    +setPiPControlEnabled(type,enabled)
    +getPiPWindowInfo()
    +getPiPSettingSwitch()
    +isPiPActive()
    +on(type, cb)
    +off(type, cb?)
  }

  class JsPipManager {
    +initXComponentController(ctrl)
    +initWebXComponentController(ctrl, surfaceId)
    +getCustomUIController()
    +getTypeNode()
    +setTypeNodeEnabled()
    +setPipNodeType(node, markPip)
    +on(type, cb)
    +off(type, cb)
  }

  class JsPiPWindowListener {
    +OnPreparePictureInPictureStart(reason)
    +OnPictureInPictureStart(reason)
    +OnPreparePictureInPictureStop(reason)
    +OnPictureInPictureStop(reason)
    +OnPictureInPictureOperationError(errorCode)
    +OnRestoreUserInterface(reason)
    +OnActionEvent(actionEvent, statusCode)
    +OnControlEvent(controlType, statusCode)
    +OnPipSizeChange(size)
    +OnPipTypeNodeChange(nodeRef)
    +OnActiveStatusChange(active)
  }

  class IPiPLifeCycle
  <<interface>> IPiPLifeCycle
  class IPiPActionObserver
  <<interface>> IPiPActionObserver
  class IPiPControlObserver
  <<interface>> IPiPControlObserver
  class IPiPWindowSize
  <<interface>> IPiPWindowSize
  class IPiPTypeNodeObserver
  <<interface>> IPiPTypeNodeObserver
  class IPiPActiveStatusObserver
  <<interface>> IPiPActiveStatusObserver

  class PictureInPictureManager {
    +IsSupportPiP()
    +PutPipControllerInfo(windowId, controller)
    +GetPipControllerInfo(windowId)
    +SetActiveController(controller)
    +DoClose(destroyWindow, byPriority)
    +DoRestore()
    +DoActionEvent(actionName, status)
    +DoControlEvent(controlType, status)
  }

  class PictureInPictureControllerBase {
    +StartPictureInPicture(startType)
    +StopPictureInPictureFromClient()
    +UpdatePiPControlStatus(type,status)
    +RegisterPiPLifecycle(listener)
    +RegisterPiPTypeNodeChange(listener)
    +OnPictureInPictureStart()
    +GetPipWindow()
    +GetTypeNode()
    +GetCustomNodeController()
  }

  <<abstract>> PictureInPictureControllerBase

  class PictureInPictureController {
    +StartPictureInPicture(startType)
    +UpdateContentSize(w,h)
    +UpdateContentNodeRef(nodeRef)
    +SetXComponentController(ctrl)
    +SetUIContentByAbc(abcPath)
  }

  class PipOption {
    +context
    +navigationId
    +templateType
    +contentWidth
    +contentHeight
    +controlGroups
    +customNodeControllerRef
    +typeNodeRef
    +storageRef
  }

  class Window {
    +CreatePiP(...)
    +Show()
    +Destroy()
    +UpdatePiPRect()
    +UpdatePiPControlStatus()
    +SetUIContentByAbc()
  }

  class PiPContent {
    +aboutToAppear()
    +on(type, cb)
    +setPipNodeType()
  }

  class WebPiPContent {
    +initWebXComponentController()
  }

  JsPipWindowManager --> JsPipController : create() returns
  JsPipController o--> PictureInPictureController : wraps sptr
  JsPipController --> JsPiPWindowListener : creates/holds callback listeners
  JsPipManager --> JsPiPWindowListener : creates/holds callback listeners

  JsPiPWindowListener ..|> IPiPLifeCycle
  JsPiPWindowListener ..|> IPiPActionObserver
  JsPiPWindowListener ..|> IPiPControlObserver
  JsPiPWindowListener ..|> IPiPWindowSize
  JsPiPWindowListener ..|> IPiPTypeNodeObserver
  JsPiPWindowListener ..|> IPiPActiveStatusObserver

  PictureInPictureController --|> PictureInPictureControllerBase
  PictureInPictureControllerBase --> PipOption
  PictureInPictureControllerBase --> Window : manages PiP window
  PictureInPictureManager --> PictureInPictureControllerBase : active + map

  PiPContent --> JsPipManager : requireNapi('pip')
  WebPiPContent --> JsPipManager : requireNapi('pip')
```

