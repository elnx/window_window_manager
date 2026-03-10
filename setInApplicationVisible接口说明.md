# setInApplicationVisible 接口调用时序图

## 接口说明

`setInApplicationVisible` 接口用于设置闪控球在应用内的可见性。

## 调用时序图

### 场景一：闪控球已启动（STATE_STARTED）

```mermaid
sequenceDiagram
    participant JS as JavaScript
    participant NAPI as JsFbController
    participant FBC as FloatingBallController
    participant Window as Window

    JS->>NAPI: setInApplicationVisible(isVisible)
    Note over NAPI: 设置闪控球在应用内可见性接口入口

    NAPI->>NAPI: OnSetInApplicationVisible(isVisible)
    Note over NAPI: 处理设置闪控球在应用内可见性

    NAPI->>FBC: SetInApplicationVisible(isVisible)
    Note over FBC: 设置闪控球在应用内可见性

    FBC->>{}: 检查状态为 STATE_STARTED
    Note over FBC: 闪控球已启动

    FBC->>FBC: 更新 visibleInApp_ 状态
    Note over FBC: 保存可见性状态

    FBC->>Window: UpdateFloatingBall(fbTemplateInfo)
    Note over Window: 立即更新闪控球窗口属性

    Window-->>NAPI: WMError
    NAPI-->>JS: Promise<undefined>
```

### 场景二：闪控球未启动（非 STATE_STARTED）

```mermaid
sequenceDiagram
    participant JS as JavaScript
    participant NAPI as JsFbController
    participant FBC as FloatingBallController

    JS->>NAPI: setInApplicationVisible(isVisible)
    Note over NAPI: 设置闪控球在应用内可见性接口入口

    NAPI->>NAPI: OnSetInApplicationVisible(isVisible)
    Note over NAPI: 处理设置闪控球在应用内可见性

    NAPI->>FBC: SetInApplicationVisible(isVisible)
    Note over FBC: 设置闪控球在应用内可见性

    FBC->>{}: 检查状态非 STATE_STARTED
    Note over FBC: 闪控球未启动

    FBC->>FBC: 更新 visibleInApp_ 状态
    Note over FBC: 仅保存可见性状态，不更新窗口

    FBC-->>NAPI: WM_OK
    NAPI-->>JS: Promise<undefined>
```

## 文件修改清单

| 文件 | 说明 |
|------|------|
| interfaces/kits/napi/floating_ball_napi/js_fb_window_controller.h | 声明 SetInApplicationVisible 静态方法和 OnSetInApplicationVisible 私有方法 |
| interfaces/kits/napi/floating_ball_napi/js_fb_window_controller.cpp | 绑定 setInApplicationVisible 接口，实现入口函数和处理函数 |
| wm/include/floating_ball_controller.h | 声明 SetInApplicationVisible 方法，添加 visibleInApp_ 成员变量 |
| wm/src/floating_ball_controller.cpp | 实现 SetInApplicationVisible 方法 |
| wm/include/floating_ball_option.h | 添加 SetInApplicationVisible 和 GetInApplicationVisible 方法 |
| wm/src/floating_ball_option.cpp | 实现 SetInApplicationVisible 和 GetInApplicationVisible 方法 |
| interfaces/innerkits/wm/floating_ball_template_base_info.h | 添加 inApplicationVisible_ 成员变量 |

## 调用链路说明

### 通用流程

1. **JavaScript层**：调用 `setInApplicationVisible(isVisible)` 接口
2. **NAPI层**：`JsFbController::SetInApplicationVisible` 接收调用，转发到 `OnSetInApplicationVisible`
3. **参数校验**：检查参数是否为 boolean 类型
4. **异步任务**：创建异步任务执行设置操作
5. **控制器层**：`FloatingBallController::SetInApplicationVisible` 处理业务逻辑
6. **状态更新**：更新 `visibleInApp_` 成员变量
7. **返回结果**：错误码沿调用链返回到JavaScript层

### 场景一：闪控球已启动（curState_ == STATE_STARTED）

- **状态检查**：检查闪控球状态为 `STATE_STARTED`
- **窗口更新**：调用 `Window::UpdateFloatingBall` 立即更新窗口属性
- **返回结果**：返回窗口更新的错误码

### 场景二：闪控球未启动（curState_ != STATE_STARTED）

- **状态检查**：检查闪控球状态非 `STATE_STARTED`
- **延迟更新**：仅保存 `visibleInApp_` 状态，不调用窗口更新接口
- **返回结果**：返回 `WM_OK`，状态将在闪控球启动时应用

## 实现细节

### NAPI 层实现

- **接口绑定**：在 `BindFunctions` 中绑定 `setInApplicationVisible` 到 `JsFbController::SetInApplicationVisible`
- **入口函数**：`SetInApplicationVisible` 获取 this 指针并调用 `OnSetInApplicationVisible`
- **处理函数**：`OnSetInApplicationVisible` 执行参数校验，创建异步任务
- **异步执行**：在异步任务中调用 `FloatingBallController::SetInApplicationVisible`
- **异步完成**：根据返回的错误码 resolve 或 reject Promise

### Controller 层实现

- **状态管理**：使用 `visibleInApp_` 成员变量保存可见性状态
- **状态检查**：检查闪控球状态是否为 `STATE_STARTED`
- **场景一处理**（已启动）：
  - 更新 `visibleInApp_` 状态
  - 调用 `Window::UpdateFloatingBall` 立即更新窗口属性
  - 返回窗口更新的错误码
- **场景二处理**（未启动）：
  - 仅更新 `visibleInApp_` 状态
  - 不调用窗口更新接口
  - 返回 `WM_OK`
- **错误处理**：处理窗口为空或状态异常的情况

### Option 层实现

- **数据存储**：在 `FbOption` 中添加 `inApplicationVisible_` 成员变量
- **访问方法**：提供 `SetInApplicationVisible` 和 `GetInApplicationVisible` 方法
- **模板信息**：在 `FloatingBallTemplateBaseInfo` 中添加 `inApplicationVisible_` 成员变量

## 注意事项

1. **当前实现**：仅实现了客户端部分，未涉及 IPC 通信和服务端
2. **状态持久化**：`visibleInApp_` 状态在 Controller 中持久化，即使闪控球未启动也会保存
3. **延迟更新**：如果闪控球未启动，状态会被保存但不会立即更新窗口
4. **线程安全**：使用 `controllerMutex_` 保护状态更新操作
5. **错误处理**：返回 `WMError::WM_ERROR_FB_STATE_ABNORMALLY` 当窗口为空时
