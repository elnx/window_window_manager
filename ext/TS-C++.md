TS侧调用C++侧接口的完整流程
1. NAPI模块初始化
入口点：window_manager_module.cpp:18-27


static napi_module g_winManagerModule = {
    .nm_filename = "module/libwindow_napi.so/window.js",
    .nm_register_func = OHOS::Rosen::JsWindowManagerInit,
    .nm_modname = "window",
};
模块注册后会调用JsWindowManagerInit函数进行初始化。

2. NAPI初始化流程
初始化函数：js_window_manager.cpp:2072-2119


napi_value JsWindowManagerInit(napi_env env, napi_value exportObj) {
    // 创建JsWindowManager对象并包装到exportObj中
    std::unique_ptr<JsWindowManager> jsWinManager = std::make_unique<JsWindowManager>();
    napi_wrap(env, exportObj, jsWinManager.release(), JsWindowManager::Finalizer, nullptr, nullptr);
    
    // 注册枚举类型
    napi_set_named_property(env, exportObj, "WindowType", WindowTypeInit(env));
    napi_set_named_property(env, exportObj, "WindowMode", WindowModeInit(env));
    // ... 其他枚举
    
    // 绑定方法到TS侧
    BindNativeFunction(env, exportObj, "create", moduleName, JsWindowManager::Create);
    BindNativeFunction(env, exportObj, "createWindow", moduleName, JsWindowManager::CreateWindow);
    BindNativeFunction(env, exportObj, "find", moduleName, JsWindowManager::FindWindow);
    // ... 其他方法
}
3. 枚举类型导出
WindowType定义：js_window_utils.cpp:207-266


napi_value WindowTypeInit(napi_env env) {
    napi_value objValue = nullptr;
    napi_create_object(env, &objValue);
    
    // 导出各种窗口类型枚举
    napi_set_named_property(env, objValue, "TYPE_APP", CreateJsValue(env,
        static_cast<int32_t>(ApiWindowType::TYPE_APP)));
    napi_set_named_property(env, objValue, "TYPE_SYSTEM_ALERT", CreateJsValue(env,
        static_cast<int32_t>(ApiWindowType::TYPE_SYSTEM_ALERT)));
    // ... 其他窗口类型
    
    return objValue;
}
这样TS侧就可以通过window.WindowType.TYPE_APP访问枚举值。

4. 方法调用流程（以createWindow为例）
4.1 TS侧调用

// TS侧代码
import window from '@ohos.window';
const win = await window.createWindow(config);
4.2 NAPI静态方法入口
静态方法：js_window_manager.cpp:89-94


napi_value JsWindowManager::CreateWindow(napi_env env, napi_callback_info info) {
    TLOGD(WmsLogTag::WMS_LIFE, "[NAPI]");
    JsWindowManager* me = CheckParamsAndGetThis<JsWindowManager>(env, info);
    return (me != nullptr) ? me->OnCreateWindow(env, info) : nullptr;
}
4.3 参数解析和异步任务创建
实际处理函数：js_window_manager.cpp:664-712


napi_value JsWindowManager::OnCreateWindow(napi_env env, napi_callback_info info) {
    // 解析TS传入的参数
    size_t argc = 4;
    napi_value argv[4] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    
    // 解析WindowOption配置
    WindowOption option;
    void* contextPtr = nullptr;
    ParseConfigOption(env, nativeObj, option, contextPtr);
    
    // 创建异步任务
    napi_value result = nullptr;
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, callback, &result);
    
    // 定义异步执行逻辑
    auto asyncTask = [option, contextPtr, env, task = napiAsyncTask, where = __func__] {
        if (WindowHelper::IsSystemWindow(option.GetWindowType())) {
            return CreateNewSystemWindowTask(contextPtr, windowOption, env, *task);
        }
        if (WindowHelper::IsSubWindow(option.GetWindowType())) {
            return CreateNewSubWindowTask(windowOption, env, *task);
        }
    };
    
    // 发送异步任务
    napi_send_event(env, asyncTask, napi_eprio_high, "OnCreateWindow");
    return result;
}
4.4 调用底层C++接口
系统窗口创建：js_window_manager.cpp:379-386


static void CreateNewSystemWindowTask(void* contextPtr, sptr<WindowOption> windowOption,
    napi_env env, NapiAsyncTask& task) {
    
    // 权限检查
    if (windowOption->GetWindowType() == WindowType::WINDOW_TYPE_FLOAT) {
        if (!CheckCallingPermission("ohos.permission.SYSTEM_FLOAT_WINDOW")) {
            task.Reject(env, JsErrUtils::CreateJsError(env, WmErrorCode::WM_ERROR_NO_PERMISSION,
                "TYPE_FLOAT CheckCallingPermission failed"));
            return;
        }
    }
    
    // 关键：调用底层C++接口
    WMError wmError = WMError::WM_OK;
    sptr<Window> window = Window::Create(windowOption->GetWindowName(), windowOption, 
        context->lock(), wmError);
    
    // 处理结果
    if (window != nullptr && wmErrorCode == WmErrorCode::WM_OK) {
        task.Resolve(env, CreateJsWindowObject(env, window));
    } else {
        task.Reject(env, JsErrUtils::CreateJsError(env, wmErrorCode, "Create window failed"));
    }
}
5. JS对象创建与返回
JS对象创建：js_window.cpp:7484-7511


napi_value CreateJsWindowObject(napi_env env, sptr<Window>& window) {
    std::string windowName = window->GetWindowName();
    
    // 避免重复创建
    std::shared_ptr<NativeReference> jsWindowObj = FindJsWindowObject(windowName);
    if (jsWindowObj != nullptr && jsWindowObj->GetNapiValue() != nullptr) {
        return jsWindowObj->GetNapiValue();
    }
    
    // 创建JS对象
    napi_value objValue = nullptr;
    napi_create_object(env, &objValue);
    
    // 将C++对象包装到JS对象中
    std::unique_ptr<JsWindow> jsWindow = std::make_unique<JsWindow>(window);
    napi_wrap(env, objValue, jsWindow.release(), JsWindow::Finalizer, nullptr, nullptr);
    
    // 绑定Window对象的方法
    BindFunctions(env, objValue, "JsWindow");
    
    // 创建引用并存储
    napi_ref result = nullptr;
    napi_create_reference(env, objValue, 1, &result);
    jsWindowRef.reset(reinterpret_cast<NativeReference*>(result));
    
    return objValue;
}
6. Window方法绑定
方法绑定：js_window.cpp:9979-10078


void BindFunctions(napi_env env, napi_value object, const char* moduleName) {
    BindNativeFunction(env, object, "show", moduleName, JsWindow::Show);
    BindNativeFunction(env, object, "hide", moduleName, JsWindow::Hide);
    BindNativeFunction(env, object, "destroy", moduleName, JsWindow::Destroy);
    BindNativeFunction(env, object, "moveTo", moduleName, JsWindow::MoveTo);
    BindNativeFunction(env, object, "resize", moduleName, JsWindow::Resize);
    // ... 其他窗口操作方法
}
7. 具体方法调用示例（以Show为例）
7.1 TS侧调用

// TS侧代码
await window.show();
7.2 NAPI层处理
Show方法入口：js_window.cpp:120-124


napi_value JsWindow::Show(napi_env env, napi_callback_info info) {
    TLOGD(WmsLogTag::DEFAULT, "Show");
    JsWindow* me = CheckParamsAndGetThis<JsWindow>(env, info);
    return (me != nullptr) ? me->OnShow(env, info) : nullptr;
}
实际处理：js_window.cpp:1459-1498


napi_value JsWindow::OnShow(napi_env env, napi_callback_info info) {
    WMError errCode = WMError::WM_OK;
    size_t argc = 4;
    napi_value argv[4] = {nullptr};
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    
    wptr<Window> weakToken(windowToken_);
    napi_value result = nullptr;
    napi_value lastParam = (argc == 0) ? nullptr : 
        (GetType(env, argv[0]) == napi_function ? argv[0] : nullptr);
    std::shared_ptr<NapiAsyncTask> napiAsyncTask = CreateEmptyAsyncTask(env, lastParam, &result);
    
    // 异步任务
    auto asyncTask = [weakToken, errCode, env, task = napiAsyncTask] {
        auto weakWindow = weakToken.promote();
        if (weakWindow == nullptr) {
            task->Reject(env, JsErrUtils::CreateJsError(env, WMError::WM_ERROR_NULLPTR));
            return;
        }
        
        // 关键：调用底层C++接口
        WMError ret = weakWindow->Show(0, false, true);
        if (ret == WMError::WM_OK) {
            task->Resolve(env, NapiGetUndefined(env));
        } else {
            task->Reject(env, JsErrUtils::CreateJsError(env, ret, "Window show failed"));
        }
    };
    
    // 调度异步任务
    NapiAsyncTask::Schedule("JsWindow::OnShow", env, 
        CreateAsyncTaskWithLastParam(env, lastParam, std::move(asyncTask), 
        std::move(complete), &result));
    return result;
}
核心技术点总结
1. NAPI（Native API）桥接
模块注册：通过napi_module_register注册NAPI模块
对象包装：使用napi_wrap将C++对象包装到JS对象中
方法绑定：使用BindNativeFunction绑定C++方法到JS对象
属性设置：使用napi_set_named_property设置枚举和属性
2. 异步任务处理
任务创建：使用NapiAsyncTask创建异步任务
执行回调：在ExecuteCallback中调用底层C++接口
完成回调：在CompleteCallback中处理结果并返回给TS侧
任务调度：使用napi_send_event或NapiAsyncTask::Schedule调度任务
3. 类型转换与参数解析
参数获取：使用napi_get_cb_info获取TS传入的参数
类型检查：使用GetType检查JS值类型
值转换：使用各种ConvertFromJsValue函数进行类型转换
错误处理：使用napi_throw和JsErrUtils::CreateJsError处理错误
4. 对象生命周期管理
对象包装：使用napi_wrap包装C++对象
引用管理：使用napi_create_reference创建引用
垃圾回收：通过Finalizer回调处理对象销毁
缓存机制：使用g_jsWindowMap缓存已创建的JS对象
调用链路图

TS侧代码
    ↓
window.createWindow(config)
    ↓
JsWindowManager::CreateWindow (静态方法入口)
    ↓
JsWindowManager::OnCreateWindow (参数解析)
    ↓
CreateNewSystemWindowTask (异步任务)
    ↓
Window::Create (底层C++接口)
    ↓
CreateJsWindowObject (创建JS对象)
    ↓
BindFunctions (绑定Window方法)
    ↓
返回JS对象给TS侧
这种设计模式实现了TS与C++之间的高效桥接，支持异步操作、错误处理和对象生命周期管理，为开发者提供了流畅的窗口管理API体验。

补充说明：
js_window中的createSubWindowWithOptions是创建主窗口、子窗口或悬浮窗下的子窗口（在该window实例下创建子窗）
js_window_stage中的createSubWindow是创建该WindowStage实例下的子窗口，即为主窗创建子窗

查看文档：
https://developer.huawei.com/consumer/cn/doc/harmonyos-references/arkts-apis-window-window#createsubwindowwithoptions12
https://gitcode.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/js-apis-window-sys.md

createSubWindow(name: string): Promise<Window>