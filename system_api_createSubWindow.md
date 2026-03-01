# 跨进程父子窗口设计方案（优化版）

## 一、需求确认总结

| 事项 | 确认内容 |
|------|----------|
| 接口挂载对象 | `window` 对象 |
| 生命周期事件 | `foreground`、`background`、`destroy` |
|| 回调参数类型 | 仅返回事件名称（string） |
| 父窗销毁行为 | 仅通知回调，不自动销毁子窗口 |
| 权限控制 | 仅系统应用可创建跨进程子窗口 |
| 同名窗口处理 | 参考当前子窗口的检验范围 |
| 跨进程管理 | **复用现有 subSession_，通过 PID 判断是否跨进程** |

---

## 二、接口设计

### 2.1 TypeScript 接口

```typescript
/**
 * 创建跨进程子窗口并绑定到指定父窗口
 *
 * @param windowName 子窗口名称
 * @param parentWindowId 父窗口的 persistentId（跨进程）
 * @param parentLifecycleCallback 父窗口生命周期事件回调（异步）
 * @returns Promise<Window> 创建的子窗口对象
 */
createSubWindowWithParent(
  windowName: string,
.
  parentWindowId: number,
  parentLifecycleCallback: (event: string) => void
): Promise<Window>;
```

### 2.2 生命周期事件类型

| 事件名称 | 说明 |
|---------|------|
| `foreground` | 父窗口进入前台 |
| `background` | 父窗口进入后台 |
| `destroy` | 父窗口销毁 |

---

## 三、架构设计

### 3.1 整体流程图

```
┌──────────────────────────────────────────────────┐
│                    子窗口进程（客户端）           │
│  ┌──────────────────────────────────────────────┐   │
│  │  window.createSubWindowWithParent()      │   │
│  └────────────┬─────────────────────────────┘   │
└───────────────┼────────────────────────────────────┘
                │ NAPI: JsWindow::OnCreateSubWindowWithParent
                ▼
┌───────────────┼────────────────────────────────────┘
│  1. 验证系统应用权限                             │
│  2. 解析参数（windowName, parentWindowId, callback）│
│  3. 检查窗口名（参考现有子窗口逻辑）              │
│  4. 创建 WindowSessionProperty                    │
│  5. property->SetParentPersistentId(parentWindowId)   │
│  6. 保存回调引用                                   │
└───────────────┼────────────────────────────────────┘
                │ IPC: CreateAndConnectSpecificSession
                │   (property 携带 ParentPersistentId)
                ▼
┌───────────────┼────────────────────────────────────┐
│          服务端（WMS）                               │
│  ┌──────────────────────────────────────────────┐   │
│  │  SceneSessionManager                      │   │
│  │  ::CreateAndConnectSpecificSession   │   │
│  │  parentPersistentId = property        │   │
│  │    ->GetParentPersistentId() = 100     │   │
│  │                                      │[复用现有逻辑]
│  │  parentSession = GetSceneSession(100)  │   │
│  └────────────┬─────────────────────────────┘   │
└───────────────┼────────────────────────────────────┘
                │ NotifyCreateSubSession(100, subSession)
                ▼
┌───────────────┼────────────────────────────────────┐
│  1. parentSession->AddSubSession(subSession)  │[复用现有逻辑]
│  2. subSession->SetParentSession(parentSession) │
└───────────────┼────────────────────────────────────┘
                │ 返回子窗口
                ▼
┌───────────────┼────────────────────────────────────┐
│          子窗口进程（客户端）                           │
│  1. 创建 JsWindow 对象                             │[复用现有逻辑]
│  2. 将回调绑定到子窗口                         │
│  3. Promise.resolve(window)                        │
└───────────────────────────────────────────────────┘

[父窗口生命周期变化时]

┌───────────────┼────────────────────────────────────┐
│          父窗口进程（服务端）                         │
│  父窗口: Show() / Hide() / NotifyDisconnect()    │
│       │                                          │
│       ▼                                          │
│  ┌──────────────────────────────────────────────┐   │
│  │  [新增] NotifyCrossProcessChildren  │   │
│  │  Lifecycle(event)                    │   │
│  │                                      │   │
│  │  for (auto& subSession : GetSubSession()) {│[复用subSession_]
│  │    if (GetCallingPid() !=               │
│  │        subSession->GetCallingPid()) { │[通过PID判断跨进程]
│  │      // 跨进程子窗口，发送通知          │   │
│  │      subSession->NotifyParentLifecycleEvent(event) │
│  │    }                                   │   │
│  │  }                                     │   │
│  └──────────────────────────────────────────────┘   │
└───────────────┼────────────────────────────────────┘
                │ IPC: ISessionStage::NotifyParentLifecycleEvent
                ▼
┌───────────────┼────────────────────────────────────┐
│          子窗口进程（客户端）                           │
│  SessionStageStub 接收事件                      │
│       │                                          │
│       ▼                                          │
│  parentLifecycleCallback_(event)               │
│  → 应用层异步回调收到事件通知                     │
└───────────────────────────────────────────────────┘
```

### 3.2 事件通知流程详解

```
┌──────────────────────────────────────────────┐
│ 1. 父窗口生命周期变化（服务端 - WMS）              │
│  场景：父窗口调用 Show() / Hide() / Disconnect()   │
└─────────────┬──────────────────────────────────────────┘
              │
              ▼
┌──────────────────────────────────────────────┐
│ 2. SceneSession::Show/Hide/NotifyDisconnect()        │
│  [scene_session.cpp]                                │
│                                                          │
│  // 新增调用                                          │
│  NotifyCrossProcessChildrenLifecycle("foreground");     │
└─────────────┬──────────────────────────────────────────┘
              │
              ▼
┌──────────────────────────────────────────────┐
│ 3. 遍历父窗口的所有子窗口                          │
│  [scene_session.cpp]                                │
│                                                          │
│  int32_t parentPid = GetCallingPid();                │
│                                                          │
│  for (auto& subSession : GetSubSession()) {    │ 复用现有 subSession_
│      if (parentPid != subSession->GetCallingPid()) {│ 通过 PID 判断跨进程
│          // 这是跨进程子窗口                         │
│          subSession->NotifyParentLifecycleEvent(event);│
│      }                                               │
│  }                                                     │
└─────────────┬──────────────────────────────────────────┘
              │ IPC 调用（跨进程）
              │ ISessionStage 接口
              ▼
┌──────────────────────────────────────────────┐
│ 4. IPC 传输到子窗口进程                         │
│  [SessionStageProxy → SessionStageStub]               │
│                                                          │
│  // Proxy 发送                                         │
│  remote_->SendRequest(TRANS_ID_NOTIFY_       │
│      PARENT_LIFECYCLE_EVENT, data, reply); │
└─────────────┬──────────────────────────────────────────┘
              │ IPC 消息
              ▼
┌──────────────────────────────────────────────┐
│ 5. 子窗口进程接收 IPC 消息                        │
│  [SessionStageStub::OnRemoteRequest]                │
│                                                          │
│  case TRANS_ID_NOTIFY_PARENT_LIFECYCLE_EVENT:      │
│      return HandleNotifyParentLifecycleEvent(data, reply);│
│                                                          │
│  // 解析事件字符串                                    │
│  data.ReadString(event);                              │
│                                                          │
│  // 调用 SessionStage 实现                          │
│  sessionStage_->NotifyParentLifecycleEvent(event);    │
└─────────────┬──────────────────────────────────────────┘
              │
              ▼
┌──────────────────────────────────────────────┐
│ 6. SessionContainer/SceneSession 处理事件              │
│[session.cpp 或 scene_session.cpp]                  │
│                                                          │
│  // 异步执行回调（通过 taskScheduler）                │
│  taskScheduler_->PostAsyncTask([this, event]() {  │
│      parentLifecycleCallback_(event);                  │ 调用注册的回调
│  }, "NotifyParentLifecycleEvent");                 │
└─────────────┬──────────────────────────────────────────┘
              │
              ▼
┌──────────────────────────────────────────────┐
│ 7. Window 层执行 JS 回调                          │
│  [window.cpp]                                        │
│                                                          │
│  auto callbackFunc = [callback, this](...){           │
│      // 获取 napi 环境                                   │
│      napi_env env = callback->env_;                   │
│                                                          │
│      // 创建 JS 事件字符串                              │
│      napi_create_string_utf8(env, event.c_str(), ...); │
│                                                          │
│      // 获取 JS 回调函数                              │
│      napi_get_reference_value(env, callback->ref_, ...); │
│                                                          │
│      // 调用 JS 函数，传递事件字符串                      │
│      napi_call_function(env, jsCallback, nullptr, 1, &jsEvent); │
│  };                                                     │
└─────────────┬──────────────────────────────────────────┘
              │
              ▼
┌──────────────────────────────────────────────┐
│ 8. 应用侧 TS 代码收到事件                           │
│  [用户应用代码]                                    │
│                                                          │
│  const subWindow = await window.createSubWindowWithParent( │
│    'MySubWindow',                                      │
│    100,                                                   │
│    (event: string) => {  // ← 这里收到事件通知        │
│      console.log('父窗口事件:', event);                 │
│      if (event === 'destroy') {                           │
│        subWindow.destroy();                                   │
│      }                                                         │
│    }                                                          │
│  );                                                              │
└──────────────────────────────────────────────┘
```

#### 关键技术点

| 技术点 | 说明 |
|--------|------|
| **IPC 调用链路** | `SessionStageProxy`（父窗口侧）→ Binder/IPC → `SessionStageStub`（子窗口侧）<br>通过 `ISessionStage` 接口定义的 `NotifyParentLifecycleEvent` 方法 |
| **跨进程判定** | 父窗口的 PID 通过 `GetCallingPid()` 获取<br>遍历所有子窗口，比较 PID<br>PID 不同 = 跨进程，发送 IPC 通知 |
| **异步回调** | 通过 `taskScheduler_->PostAsyncTask()` 异步执行<br>避免阻塞主线程 |
| **NAPI 到 JS 的桥接** | C++ 层获取 JS 回调引用<br>创建 JS 字符串参数<br>调用 JS 回调函数 |

---

## 四、详细实现设计

### 4.1 NAPI 层（客户端）

#### 4.1.1 修改 [js_window.h](interfaces/kits/napi/window_runtime/window_napi/js_window.h:184)

```cpp
// 在 JsWindow 类中添加
class JsWindow final {
public:
    // ... 现有方法 ...

    // [新增] 跨进程创建子窗口
    static napi_value CreateSubWindowWithParent(napi_env env, napi_callback_info info);

private:
    napiValue OnCreateSubWindowWithOptions(napi_env env, napi_callback_info info);
    napi_value OnCreateSubWindowWithParent(napi_env env, napi_callback_info info);  // [新增]
};
```

#### 4.1.2 实现 [js_window.cpp](interfaces/kits/napi/window_runtime/window_napi/js_window.cpp:9099)

```cpp
// 在现有的 OnCreateSubWindowWithOptions 方法之后添加

// 新增入口函数
napiValue JsWindow::CreateSubWindowWithParent(napi_env env, napi_callback_info info)
{
    TLOGI(WmsLogTag::WMS_SUB, "CreateSubWindowWithParent called");
    JsWindow* me = nullptr;
    napi_unwrap(env, info.this, reinterpret_cast<void**>(&me));
    if (me != nullptr) {
        return me->OnCreateSubWindowWithParent(env, info);
    }
    return NapiGetUndefined(env);
}

// 实现核心逻辑
napiValue JsWindow::OnCreateSubWindowWithParent(napi_env env, napi_callback_info info)
{
    // 1. 参数验证
    size_t argc = 3;
    napi_value argv[3] = { nullptr };
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (argc < 3) {
        TLOGE(WmsLogTag::WMS_SUB, "Argc is invalid: %{public}zu", argc);
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "[window][createSubWindowWithParent]msg: Incorrect number of parameters.");
    }

    // 2. 检查系统应用权限
    if (!Permission::IsSystemCalling()) {
        TLOGE(WmsLogTag::WMS_SUB, "Not system app, permission denied");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_NOT_SYSTEM_APP,
            "[window][createSubWindowWithParent]msg: Only system app can create cross-process sub window.");
    }

    // 3. 解析参数：windowName
    std::string windowName;
    if (!ConvertFromJsValue(env, argv[INDEX_ZERO], windowName)) {
        TLOGE(WmsLogTag::WMS_SUB, "Failed to convert parameter to windowName");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "[window][createSubWindowWithParent]msg: Failed to convert parameter to windowName.");
    }

    // 4. 解析参数：parentWindowId
    int32_t parentWindowId;
    if (!ConvertFromJsValue(env, argv[INDEX_ONE], parentWindowId) || parentWindowId <= 0) {
        TLOGE(WmsLogTag::WMS_SUB, "Failed to convert parameter to parentWindowId");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "[window][createSubWindowWithParent]msg: Invalid parentWindowId.");
    }

    // 5. 验证回调是函数类型
    if (GetType(env, argv[INDEX_TWO]) != napi_function) {
        TLOGE(WmsLogTag::WMS_SUB, "Callback is not a function");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "[window][createSubWindowWithParent]msg: Callback must be a function.");
    }

    // 6. 检查窗口名是否已存在（复用现有逻辑）
    if (FindJsWindowObject(windowName) != nullptr) {
        TLOGE(WmsLogTag::WMS_SUB, "Window name already exists: %{public}s", windowName.c_str());
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_PARAM,
            "[window][createSubWindowWithParent]msg: Window name already exists.");
    }

    // 7. 保存回调引用
    auto callbackRef = std::make_shared<NativeReference>();
    napi_value callback = argv[INDEX_TWO];
    napi_status status = napi_create_reference(env, callback, 1, &callbackRef->env_, &callbackRef->ref_);
    if (status != napi_ok) {
        TLOGE(WmsLogTag::WMS_SUB, "Failed to create callback reference");
        return NapiThrowError(env, WmErrorCode::WM_ERROR_INVALID_CALLING,
            "[window][createSubWindowWithParent]msg: Failed to create callback reference.");
    }

    // 8. 创建 WindowSessionProperty
    sptr<WindowSessionProperty> property = new WindowSessionProperty();
    property->SetWindowName(windowName);
    property->SetWindowType(WindowType::WINDOW_TYPE_APP_SUB_WINDOW);
    property->SetWindowMode(WindowMode::WINDOW_MODE_FLOATING);
    property->SetParentPersistentId(parentWindowId);  // 关键：设置跨进程父窗口ID

    // 9. 异步创建窗口
    napi_value promise = nullptr;
    napi_value resolveFunc = nullptr;
    napi_value rejectFunc = nullptr;
    napi_create_promise(env, &resolveFunc, &rejectFunc, &promise);

    const char* const where = __func__;
    auto asyncTask = [windowName = std::move(windowName), property, callbackRef,
                      resolveFunc, rejectFunc, env, where]() mutable {
        napi_handle_scope scope(env);

        // 调用现有创建逻辑
        auto subWindow = Window::Create(windowName, property, context);
        if (subWindow == nullptr) {
            TLOGNE(WmsLogTag::WMS_SUB, "%{public}s create sub window failed", where);

            napi_value errorObj = JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_STATE_ABNORMALLY,
                "[window][createSubWindowWithParent]msg: Create sub window failed.");
            napi_call_function(env, rejectFunc, nullptr, 1, &errorObj);
            return;
        }

        // 将回调注册到子窗口
        subWindow->RegisterParentLifecycleCallback(callbackRef);

        // 创建 Window 对象返回
        napi_value windowObj = CreateJsWindowObject(env, subWindow);
        napi_call_function(env, resolveFunc, nullptr, 1, &windowObj);
    };

    napi_create_threadsafe_function(env, asyncTask, nullptr);

    return promise;
}
```

---

### 4.2 服务端层（WMS）- 通知逻辑

根据建议，**不需要新增 crossProcessParentChildrenMap_**，而是遍历现有的 `subSession_`，通过 PID 判断是否跨进程。

#### 4.2.1 修改 [scene_session.h](window_scene/session/host/include/scene_session.h)

```cpp
class SceneSession {
    // ... 现有成员 ...

    // [新增] 通知跨进程子窗口父窗口生命周期事件
    void NotifyCrossProcessChildrenLifecycle(const std::string& event);
};
```

#### 4.2.2 修改 [scene_session.cpp](window_scene/session/host/src/scene_session.cpp)

```cpp
// 新增方法
void SceneSession::NotifyCrossProcessChildrenLifecycle(const std::string& event)
{
    TLOGD(WmsLogTag::WMS_SUB, "NotifyCrossProcessChildrenLifecycle, parentId: %{public}d, event: %{public}s",
        GetPersistentId(), event.c_str());

    // 获取父窗口的 PID
    int32_t parentPid = GetCallingPid();

    // 遍历现有 subSession_ 列表（复用现有成员变量）
    for (const auto& subSession : GetSubSession()) {
        if (subSession == nullptr) {
            continue;
        }

        // 通过 PID 判断是否为跨进程子窗口
        if (parentPid != subSession->GetCallingPid()) {
            TLOGD(WmsLogTag::WMS_SUB, "Cross-process subWindow found, subId: %{public}d, event: %{public}s",
                subSession->GetPersistentId(), event.c_str());

            // 跨进程子窗口，发送生命周期事件通知
            subSession->NotifyParentLifecycleEvent(event);
        }
    }
}

// 在 Show() 方法中添加
WSError SceneSession::Show()
{
    // ... 现有逻辑 ...

    auto ret = Session::Show();
    if (ret == WSError::WS_OK) {
        // [新增] 通知跨进程子窗口
        NotifyCrossProcessChildrenLifecycle("foreground");
    }

    return ret;
}

// 在 Hide() 方法中添加
WSError SceneSession::Hide()
{
    // ... 现有逻辑 ...

    auto ret = Session::Hide();
    if (ret == WSError::WS_OK) {
        // [新增] 通知跨进程子窗口
        NotifyCrossProcessChildrenLifecycle("background");
    }

    return ret;
}

// 在 NotifyDisconnect() 方法中添加
void SceneSession::NotifyDisconnect()
{
    TLOGI(WmsLogTag::WMS_LIFE, "NotifyDisconnect, persistentId: %{public}d", GetPersistentId());

    // [新增] 通知跨进程子窗口 destroy 事件
    NotifyCrossProcessChildrenLifecycle("destroy");

    // ... 现有逻辑 ...
}
```

---

### 4.3 IPC 接口（服务端 → 客户端）

#### 4.3.1 修改 [session_stage_interface.h](window_scene/session/container/include/zidl/session_stage_interface.h)

```cpp
class ISessionStage : public IRemoteBroker {
public:
    // ... 现有接口 ...

    // [新增] 通知子窗口父窗口生命周期事件
    virtual WSError NotifyParentLifecycleEvent(const std::string& event) = 0;
};
```

#### 4.3.2 修改 [session_stage_ipc_interface_code.h](window_scene/session/container/include/zidl/session_stage_ipc_interface_code.h)

```cpp
enum class SessionStageInterfaceCode {
    // ... 现有代码 ...
    TRANS_ID_NOTIFY_PROPERTY_WHEN_TRIGGER_MODE,

    // [新增]
    TRANS_ID_NOTIFY_PARENT_LIFECYCLE_EVENT = 120,  // 使用下一个可用编号
};
```

#### 4.3.3 修改 [session_stage_proxy.cpp](window_scene/session/container/src/zidl/session_stage_proxy.cpp)

```cpp
WSError SessionStageProxy::NotifyParentLifecycleEvent(const std::string& event)
{
    if (remote_ == nullptr) {
        TLOGE(WmsLogTag::WMS_LIFE, "Remote is nullptr");
        return WSError::WS_ERROR_NULLPTR;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

    if (!data.WriteInterfaceToken(GetDescriptor())) {
        return WSError::WS_ERROR_IPC_FAILED;
    }
    if (!data.WriteString(event)) {
        return WSError::WS_ERROR_IPC_FAILED;
    }

    auto ret = remote_->SendRequest(
        static_cast<uint32_t>(SessionStageInterfaceCode::TRANS_ID_NOTIFY_PARENT_LIFECYCLE_EVENT),
        data, reply, option);
    if (ret != ERR_NONE) {
        TLOGE(WmsLogTag::WMS_LIFE, "SendRequest failed, ret: %{public}d", ret);
        return WSError::WS_ERROR_IPC_FAILED;
    }

    return WSError::WS_OK;
}
```

#### 4.3.4 修改 [session_stage_stub.cpp](window_scene/session/container/src/zidl/session_stage_stub.cpp)

```cpp
// 在 OnRemoteRequest 中添加 case 处理
int SessionStageStub::OnRemoteRequest(uint32_t code, MessageParcel& data,
    MessageParcel& reply, MessageOption& option)
{
    switch (code) {
        // ... 现有 case ...

        case SessionStageInterfaceCode::TRANS_ID_NOTIFY_PARENT_LIFECYCLE_EVENT:
            return HandleNotifyParentLifecycleEvent(data, reply);

        default:
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
    }
}

// 新增处理函数
int SessionStageStub::HandleNotifyParentLifecycleEvent(MessageParcel& data, MessageParcel& reply)
{
    std::string event;
    if (!data.ReadString(event)) {
        TLOGE(WmsLogTag::WMS_LIFE, "ReadString failed");
        return WSError::WS_ERROR_IPC_FAILED;
    }

    if (sessionStage_ != nullptr) {
        WSError ret = sessionStage_->NotifyParentLifecycleEvent(event);
        if (ret != WSError::WS_OK) {
            TLOGE(WmsLogTag::WMS_LIFE, "NotifyParentLifecycleEvent failed, ret: %{public}d", ret);
        }
    } else {
        TLOGE(WmsLogTag::WMS_LIFE, "sessionStage_ is nullptr");
    }

    return WSError::WS_OK;
}
```

---

### 4.4 客户端接收处理（SessionContainer/Session）

#### 4.4.1 修改 [session.h](window_scene/session/host/include/session.h) 或 [scene_session.h]

```cpp
class Session {
protected:
    // [新增] 父窗口生命周期回调
    std::function<void(const std::string&)> parentLifecycleCallback_;

public:
    // [新增] 注册父窗口生命周期回调
    void RegisterParentLifecycleCallback(std::function<void(const std::string&)> callback) {
        parentLifecycleCallback_ = callback;
    }
};
```

#### 4.4.2 实现接收处理

在 SessionContainer 或 SceneSession 中实现：

```cpp
WSError SessionContainer::NotifyParentLifecycleEvent(const std::string& event)
{
    TLOGD(WmsLogTag::WMS_LIFE, "NotifyParentLifecycleEvent, event: %{public}s", event.c_str());

    // 异步执行回调
    if (parentLifecycleCallback_) {
        taskScheduler_->PostAsyncTask([this, event]() {
            parentLifecycleCallback_(event);
        }, "NotifyParentLifecycleEvent");
    }

    return WSError::WS_OK;
}
```

---

### 4.5 Window 层绑定回调

#### 4.5.1 修改 [window.h](interfaces/include/window.h)

```cpp
classWindow {
public:
    // ... 现有方法 ...

    // [新增] 注册父窗口生命周期回调
    void RegisterParentLifecycleCallback(std::shared_ptr<NativeReference> callback);
};
```

#### 4.5.2 实现 [window.cpp](wm/src/window.cpp)

```cpp
void Window::RegisterParentLifecycleCallback(std::shared_ptr<NativeReference> callback)
{
    if (windowSceneSessionImpl_ != nullptr) {
        // 将回调传递到底层 SessionContainer/SceneSession
        auto callbackFunc = [callback, this](const std::string& event) {
            napi_env env = callback->env_;
            napi_handle_scope scope(env);

            napi_value jsEvent = nullptr;
            napi_create_string_utf8(env, event.c_str(), event.length(), &jsEvent);

            napi_value jsCallback = nullptr;
            napi_get_reference_value(env, callback->ref_, &jsCallback);

            napi_value undefined = NapiGetUndefined(env);
            napi_call_function(env, jsCallback, nullptr, 1, &jsEvent);
        };

        windowSceneSessionImpl_->RegisterParentLifecycleCallback(callbackFunc);
    }
}
```

---

## 五、生命周期事件通知关键点

### 5.1 跨进程判定逻辑（优化点）

```cpp
void SceneSession::NotifyCrossProcessChildrenLifecycle(const std::string& event)
{
    int32_t parentPid = GetCallingPid();

    // 遍历现有的 subSession_ 列表，通过 PID 判断
    for (const auto& subSession : GetSubSession()) {
        if (parentPid != subSession->GetCallingPid()) {
            // 跨进程子窗口
            subSession->NotifyParentLifecycleEvent(event);
        }
    }
}
```

**优势**：
- ✅ 无需新增映射表 `crossProcessParentChildrenMap_`
- ✅ 复用现有的 `subSession_` 成员变量
- ✅ 代码更简洁，逻辑更清晰

### 5.2 回调生命周期管理

- 回调引用保存在 `NativeReference` 中，与子窗口关联
- 采用异步回调模式（通过 `taskScheduler_->PostAsyncTask`）
- 子窗口销毁时，回调引用自动释放

### 5.3 权限校验

在 NAPI 层通过 `Permission::IsSystemCalling()` 校验是否为系统应用。

### 5.4 同名窗口处理

通过 `FindJsWindowObject(windowName)` 检查当前进程中是否已存在同名窗口，存在则返回错误。

---

## 六、实施步骤

| 阶段 | 任务 | 文件 |
|------|------|------|
| **阶段一：IPC接口定义** | 添加 IPC 接口和消息码 | session_stage_interface.h<br>session_stage_ipc_interface_code.h |
| **阶段二：IPC实现** | 实现 Proxy 和 Stub | session_stage_proxy.cpp<br>session_stage_stub.cpp |
| **阶段三：服务端通知逻辑** | 添加通知方法 | scene_session.h<br>scene_session.cpp |
| **阶段四：客户端回调** | 实现回调注册 | session.h 或 scene_session.h |
| **阶段五：Window层绑定** | Window 绑定回调 | window.h<br>window.cpp |
| **阶段六：NAPI层** | 实现新接口 | js_window.h<br>js_window.cpp |

---

## 七、风险点与缓解方案

| 风险点 | 缓解方案 |
|--------|---------|
| 父窗口不存在 | 在 `CreateAndConnectSpecificSession` 中已有逻辑：`GetSceneSession(parentPersistentId)` 为空时会返回错误 |
| 进程崩溃 | 父窗口销毁时通过 `NotifyDisconnect` 发送 `destroy` 事件，子窗口可在回调中处理 |
| 回调泄漏 | 子窗口销毁时回调引用自动释放（`NativeReference` 智能指针） |
| 事件风暴 | 当前设计事件发送与父窗口生命周期同步，无额外轮询 |
| 并发创建 | 同名校验和现有创建逻辑保证安全性 |
