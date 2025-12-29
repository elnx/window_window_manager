# 新增接口：`getPiPActiveStatus()`（查询画中画生命周期状态：侧边栏显示/隐藏）—实现计划

> 约束：**不修改项目源码**（本文仅输出计划与拟新增代码草案，便于后续落地）。
>
> 目标接口：`getPiPActiveStatus(): Promise<boolean>`
>
> 需求规则对齐：
> - **(1)** 先判断 `curState_` 是否为 `PiPWindowState::STATE_STARTED`（PiP 是否已创建）。未创建则 **返回 `false`**，并 **打印日志**。
> - **(2)** 返回值必须是 **`Promise<boolean>`**。
> - **(3)** 若已创建，通过 **session（window_scene 的 SceneSession / 你称的 screen_session）** 判断 PiP 是否处于“侧边栏显示/隐藏”状态：显示 `true`，隐藏 `false`。

---

## 计划调用链条（完整路径）

### JS → NAPI → WM → window_session → scene_session（侧边栏状态来源）

1. **JS**
   - `controller.getPiPActiveStatus(): Promise<boolean>`

2. **NAPI（PiPController）**
   - 文件：
     - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.h`
     - `interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
   - 绑定：
     - `BindFunctions(...): BindNativeFunction(..., "getPiPActiveStatus", ..., JsPipController::GetPiPActiveStatus)`
   - 执行：
     - `JsPipController::OnGetPiPActiveStatus(...)` 通过 `NapiAsyncTask::Schedule(...)` 返回 Promise
     - execute 阶段调用 WM 层新增函数（见下文）

3. **WM（PictureInPictureControllerBase）**
   - 文件：
     - `wm/include/picture_in_picture_controller_base.h`
     - `wm/src/picture_in_picture_controller_base.cpp`
   - 新增函数（计划）：
     - `WMError GetPiPActiveStatus(bool& activeStatus);`
   - 逻辑：
     - 先检查 `curState_` 是否 `STATE_STARTED`（未创建：日志 + `activeStatus=false` + `WM_OK`）
     - 已创建：走 session 链路查询“侧边栏显示/隐藏”

4. **Window / Session（现有链路，用于接入 SceneSession 状态）**
   - `window_`（PiP window 的 `sptr<Window>`，实际实现通常为 `WindowSessionImpl`）
   - 调用：
     - `window_->IsPiPActive(activeStatus)`

5. **WindowSessionImpl（现有实现）**
   - 文件：`wm/src/window_session_impl.cpp`
   - `WMError WindowSessionImpl::IsPiPActive(bool& status)`
     - `hostSession->IsPiPActive(status)`

6. **SceneSession（现有“权威状态”存储点）**
   - 文件：`window_scene/session/host/src/scene_session.cpp`
   - `WMError SceneSession::IsPiPActive(bool& status)`
     - `status = pipActiveStatus_.load();`
   - `pipActiveStatus_` 的更新来源：
     - `WSError SceneSession::NotifyPiPActiveStatusChange(bool status)` 会 `pipActiveStatus_.store(status)`
     - 该通知由 `sessionStage_->NotifyPiPActiveStatusChange(status)` 进一步向客户端/容器侧分发

> 结论：在现有架构下，“侧边栏显示/隐藏”最直接可复用的查询口就是 `SceneSession::IsPiPActive()` 里维护的 `pipActiveStatus_`（它本身就是通过 session 链路维护/查询的状态）。因此本计划满足你要求的“通过 screen_session（实际是 SceneSession）判断”。

---

## 计划新增函数（签名与落点）

### A. NAPI：新增 `getPiPActiveStatus()` 对外接口

- **文件**：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.h`
  - `static napi_value GetPiPActiveStatus(napi_env env, napi_callback_info info);`
  - `napi_value OnGetPiPActiveStatus(napi_env env, napi_callback_info info);`

- **文件**：`interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp`
  - `BindFunctions()` 新增：
    - `"getPiPActiveStatus" -> JsPipController::GetPiPActiveStatus`
  - 参考 `isPiPActive()` 的实现风格：
    - `NapiAsyncTask::Schedule("JsPipController::OnGetPiPActiveStatus", ...)`
    - execute：调用 WM 层新增 `pipController->GetPiPActiveStatus(activeStatus)`
    - complete：
      - `WM_OK` → resolve `boolean`
      - 非 OK → reject（错误码映射沿用 `ConvertErrorToCode` 或 `WM_JS_TO_ERROR_CODE_MAP` 的既有策略）

### B. WM：新增 `GetPiPActiveStatus`（不影响既有 `IsPiPActive` 行为）

- **文件**：`wm/include/picture_in_picture_controller_base.h`
  - `WMError GetPiPActiveStatus(bool& activeStatus);`

- **文件**：`wm/src/picture_in_picture_controller_base.cpp`
  - `WMError PictureInPictureControllerBase::GetPiPActiveStatus(bool& activeStatus)`

> 备注：不直接修改现有 `IsPiPActive(bool&)` 的原因：它是既有 JS API（`isPiPActive()`）的底层实现之一，直接改动会改变现有行为（例如新增日志/新增分支），风险更高；新增一个“专用查询”函数更符合“增量、低风险”的接口扩展方式。

---

## 新增函数说明（如何严格满足 3 条核心规则）

### 1) `PictureInPictureControllerBase::GetPiPActiveStatus(bool& activeStatus)`

#### (1) 先判断 PiP 是否已创建（`curState_`）

- 判断条件：
  - `curState_ != PiPWindowState::STATE_STARTED`
- 行为：
  - `activeStatus = false;`
  - **打印日志**（建议 `TLOGI`，tag `WMS_PIP`）：
    - 建议包含：当前 `curState_`、controllerId/mainWindowId（若可用），说明“PiP 未创建/未 STARTED”
  - 返回：
    - `return WMError::WM_OK;`（满足“未创建返回 false”，并保持 Promise resolve 而非 reject）

#### (3) 已创建：通过 session 链路判断“侧边栏显示/隐藏”

- 前置：
  - `curState_ == STATE_STARTED`
- 行为：
  - 若 `window_ == nullptr`：
    - `activeStatus = false;`
    - `TLOGE(...)`
    - `return WMError::WM_ERROR_PIP_INTERNAL_ERROR;`
  - 否则：
    - 调用 `WMError ret = window_->IsPiPActive(activeStatus);`
      - 该调用最终会到 `SceneSession::IsPiPActive()` 返回 `pipActiveStatus_`
    - 如果 `ret != WM_OK`：
      - `activeStatus = false;`
      - `TLOGE(...)`
      - `return WMError::WM_ERROR_PIP_INTERNAL_ERROR;`
    - 否则：
      - `return WM_OK;`

> 语义约定：`pipActiveStatus_ == true` 视为“侧边栏显示”，`false` 视为“侧边栏隐藏”（由系统/容器侧通过 `NotifyPiPActiveStatusChange` 驱动更新）。

### 2) NAPI：`JsPipController::OnGetPiPActiveStatus(...)` 返回 Promise

- 必须返回 `Promise<boolean>`：
  - 复用 `NapiAsyncTask::Schedule(...)` 的模式（与 `isPiPActive()` 一致）
- 不在 NAPI 层做 `curState_` 判断（因为 `curState_` 在 WM controller 内部）：
  - 由 WM 新函数统一处理，确保需求(1)得到保证

---

## 计划新增代码（草案/伪代码，用于后续落地）

> 注意：下面是“计划新增代码草案”，当前不会写入项目源码。

### A. WM：新增 `GetPiPActiveStatus`

```cpp
// wm/include/picture_in_picture_controller_base.h
WMError GetPiPActiveStatus(bool& activeStatus);
```

```cpp
// wm/src/picture_in_picture_controller_base.cpp
WMError PictureInPictureControllerBase::GetPiPActiveStatus(bool& activeStatus)
{
    if (curState_ != PiPWindowState::STATE_STARTED) {
        activeStatus = false;
        TLOGI(WmsLogTag::WMS_PIP, "GetPiPActiveStatus: not started, curState:%{public}u", curState_);
        return WMError::WM_OK;
    }
    if (window_ == nullptr) {
        activeStatus = false;
        TLOGE(WmsLogTag::WMS_PIP, "GetPiPActiveStatus: window_ is nullptr");
        return WMError::WM_ERROR_PIP_INTERNAL_ERROR;
    }
    WMError ret = window_->IsPiPActive(activeStatus); // -> WindowSessionImpl -> SceneSession::IsPiPActive
    if (ret != WMError::WM_OK) {
        activeStatus = false;
        TLOGE(WmsLogTag::WMS_PIP, "GetPiPActiveStatus: query failed, ret:%{public}d", ret);
        return WMError::WM_ERROR_PIP_INTERNAL_ERROR;
    }
    return WMError::WM_OK;
}
```

### B. NAPI：新增 `getPiPActiveStatus()` Promise API

```cpp
// interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.h
static napi_value GetPiPActiveStatus(napi_env env, napi_callback_info info);
napi_value OnGetPiPActiveStatus(napi_env env, napi_callback_info info);
```

```cpp
// interfaces/kits/napi/picture_in_picture_napi/js_pip_controller.cpp
// BindFunctions: BindNativeFunction(..., "getPiPActiveStatus", ..., JsPipController::GetPiPActiveStatus);

napi_value JsPipController::OnGetPiPActiveStatus(napi_env env, napi_callback_info info)
{
    wptr<PictureInPictureController> weakController(pipController_);
    auto errCodePtr = std::make_shared<WmErrorCode>(WmErrorCode::WM_OK);
    auto statusPtr = std::make_shared<bool>(false);

    NapiAsyncTask::ExecuteCallback execute = [weakController, errCodePtr, statusPtr] {
        auto controller = weakController.promote();
        if (!controller) {
            *errCodePtr = WmErrorCode::WM_ERROR_PIP_INTERNAL_ERROR;
            *statusPtr = false;
            return;
        }
        bool status = false;
        WMError ret = controller->GetPiPActiveStatus(status); // new WM function
        *errCodePtr = ConvertErrorToCode(ret);
        *statusPtr = (*errCodePtr == WmErrorCode::WM_OK) ? status : false;
    };

    NapiAsyncTask::CompleteCallback complete =
        [errCodePtr, statusPtr](napi_env env, NapiAsyncTask& task, int32_t) {
            if (*errCodePtr == WmErrorCode::WM_OK) {
                task.Resolve(env, CreateJsValue(env, *statusPtr));
            } else {
                task.Reject(env, CreateJsError(env, static_cast<int32_t>(*errCodePtr),
                    "JsPipController::OnGetPiPActiveStatus failed."));
            }
        };

    napi_value result = nullptr;
    NapiAsyncTask::Schedule("JsPipController::OnGetPiPActiveStatus", env,
        CreateAsyncTaskWithLastParam(env, nullptr, std::move(execute), std::move(complete), &result));
    return result;
}
```

---

## 结合 report.md 现有接口的合理性校验（结论：计划合理）

对照 `report.md`：

- 现有 `isPiPActive()`（JS）已经提供了“查询 active 状态”的能力，但它的 WM 层实现（`PictureInPictureControllerBase::IsPiPActive`）在 `curState_ != STATE_STARTED` 时 **不打印日志**，且语义在文档里描述为“active 状态”。
- 本次新增 `getPiPActiveStatus()`：
  - 在语义上明确绑定“侧边栏显示/隐藏”（通过 `SceneSession::pipActiveStatus_` 维护）
  - 在实现上新增独立 WM 查询函数，确保 **满足你要求的日志与状态判定顺序**，同时避免改动既有接口行为
  - Promise 风格与现有 `isPiPActive()` 一致（`NapiAsyncTask::Schedule`），对外体验一致、风险可控


