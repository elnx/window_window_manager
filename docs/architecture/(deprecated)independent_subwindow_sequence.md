# 子窗独立显示 - 序列图和详细技术规范

## 1. 关键场景序列图

### 1.1 场景：主窗隐藏时的子窗行为（STRICT vs LOOSE模式）

```mermaid
sequenceDiagram
    participant App as 应用程序
    participant MainSession as MainSession
    participant SubStrict as SubSession(STRICT)
    participant SubLoose as SubSession(LOOSE)
    participant WMS as WindowManagerService

    Note over MainSession,SubLoose: 场景：主窗隐藏

    App->>MainSession: Hide()
    MainSession->>MainSession: Background()

    par STRICT模式子窗
        MainSession->>SubStrict: HandleParentHidden()
        SubStrict->>SubStrict: CanShowIndependently()=false
        SubStrict->>SubStrict: UpdateVisibility(false)
        SubStrict-->>WMS: 隐藏窗口
    and LOOSE模式子窗
        MainSession->>SubLoose: HandleParentHidden()
        SubLoose->>SubLoose: CanShowIndependently()=true
        SubLoose->>SubLoose: 保持当前可见性
        Note over SubLoose: 子窗继续显示
    end

    MainSession-->>App: WS_OK
```

### 1.2 场景：LOOSE模式子窗独立显示

```mermaid
sequenceDiagram
    participant App as 应用程序
    participant MainSession as MainSession
    participant SubSession as SubSession(LOOSE)
    participant RSSurfaceNode as RSSurfaceNode
    participant RenderService as RenderService

    Note over App,RenderService: 场景：LOOSE模式子窗独立显示

    App->>SubSession: create(property)
    Note over SubSession: attachmentMode = LOOSE
    SubSession->>MainSession: AddSubSession()

    App->>MainSession: Hide()
    MainSession->>MainSession: Background()
    MainSession->>SubSession: HandleParentHidden()
    SubSession->>SubSession: CanShowIndependently()=true
    Note over SubSession: 保持可见性不变

    App->>SubSession: Show(property)
    SubSession->>SubSession: 检查CanShowIndependently()
    SubSession->>RSSurfaceNode: SetBounds(rect)
    SubSession->>RenderService: AddSurfaceNode()
    RenderService-->>SubSession: OK
    SubSession-->>App: WS_OK

    Note over SubSession: 子窗独立显示成功
```

### 1.3 场景：z-order管理

```mermaid
sequenceDiagram
    participant App as 应用程序
    participant SubSession as SubSession(LOOSE)
    participant SceneSessionMgr as SceneSessionManager
    participant RenderService as RenderService

    Note over App,RenderService: 场景：独立z-order设置

    App->>SubSession: setIndependentZOrder(5)
    SubSession->>SubSession: 检查CanShowIndependently()

    alt 检查通过
        SubSession->>SubSession: independentZOrder_ = 5
        SubSession->>SubSession: SetZOrder(5)
        SubSession->>SceneSessionMgr: UpdateZOrder(5)
        SceneSessionMgr->>RenderService: UpdateZOrder(windowId, 5)
        RenderService-->>SceneSessionMgr: OK
        SubSession-->>App: WS_OK
    else 检查失败（STRICT模式）
        SubSession-->>App: WS_ERROR_INVALID_OPERATION
    end
```

### 1.4 场景：主窗销毁（所有模式）

```mermaid
sequenceDiagram
    participant App as 应用程序
    participant MainSession as MainSession
    participant SubStrict as SubSession(STRICT)
    participant SubLoose as SubSession(LOOSE)
    participant SubIndep as SubSession(INDEPENDENT)

    Note over MainSession,SubIndep: 场景：主窗销毁

    App->>MainSession: Disconnect()
    MainSession->>MainSession: DisconnectTask()

    par 销毁所有子窗（无论模式）
        MainSession->>SubStrict: Disconnect()
        SubStrict->>SubStrict: 清理资源
        MainSession->>SubLoose: Disconnect()
        SubLoose->>SubLoose: 清理资源
        MainSession->>SubIndep: Disconnect()
        SubIndep->>SubIndep: 清理资源
    end

    MainSession->>MainSession: 清理自身资源
    MainSession-->>App: WS_OK

    Note over SubStrict,SubIndep: 所有子窗都被销毁
```

## 2. 详细技术规范

### 2.1 数据结构定义

#### 2.1.1 窗口依附模式枚举

```cpp
/**
 * @brief 窗口依附模式
 * @details 定义子窗口相对于主窗口的依附程度和行为模式
 */
enum class WindowAttachmentMode : uint32_t {
    /**
     * 严格依附模式（默认）
     * - 子窗生命周期严格跟随主窗
     * - 主窗隐藏时子窗必须隐藏
     * - 子窗z-order固定高于主窗
     * - 适用场景：对话框、模态窗口
     */
    STRICT = 0,

    /**
     * 松散依附模式
     * - 子窗可独立显示，主窗隐藏时保持可见
     * - 子窗可独立设置z-order
     * - 主窗销毁时仍销毁子窗
     * - 适用场景：工具面板、辅助窗口
     */
    LOOSE = 1,

    /**
     * 独立模式
     * - 子窗几乎完全独立，仅保持逻辑关联
     * - 生命周期高度解耦
     * - 需要特殊权限
     * - 适用场景：画中画、悬浮球、系统级窗口
     */
    INDEPENDENT = 2
};
```

#### 2.1.2 扩展的窗口属性

```cpp
/**
 * @brief 扩展的窗口属性
 */
struct ExtendedWindowProperty {
    // 基础属性
    WindowAttachmentMode attachmentMode = WindowAttachmentMode::STRICT;
    bool allowIndependentShow = false;

    // LOOSE/INDEPENDENT模式特有属性
    uint32_t independentZOrder = 0;
    bool hasIndependentZOrder = false;

    // 序列化支持
    bool Marshalling(Parcel& parcel) const;
    static ExtendedWindowProperty* Unmarshalling(Parcel& parcel);
};
```

### 2.2 核心类接口定义

#### 2.2.1 SceneSession扩展接口

```cpp
class SceneSession : public Session {
public:
    // ===== 新增：依附模式管理 =====

    /**
     * @brief 设置窗口依附模式
     * @param mode 目标依附模式
     * @return WSError WS_OK-成功, WS_ERROR_INVALID_PERMISSION-权限不足
     *
     * @note 只能从STRICT切换到LOOSE，不能反向切换
     * @note INDEPENDENT模式需要系统级权限
     */
    virtual WSError SetAttachmentMode(WindowAttachmentMode mode);

    /**
     * @brief 获取当前窗口依附模式
     * @return WindowAttachmentMode 当前模式
     */
    virtual WindowAttachmentMode GetAttachmentMode() const;

    /**
     * @brief 检查窗口是否可以独立显示
     * @return true-可以独立显示, false-必须跟随父窗口
     */
    virtual bool CanShowIndependently() const;

    // ===== 新增：父窗口事件处理 =====

    /**
     * @brief 处理父窗口隐藏事件
     * @note 由MainSession在隐藏时调用
     */
    virtual void HandleParentHidden();

    /**
     * @brief 处理父窗口显示事件
     * @note 由MainSession在显示时调用
     */
    virtual void HandleParentShown();

protected:
    // 新增成员变量
    WindowAttachmentMode attachmentMode_ = WindowAttachmentMode::STRICT;

    /**
     * @brief 检查是否有使用INDEPENDENT模式的权限
     * @return true-有权限, false-无权限
     */
    virtual bool CheckIndependentPermission() const;
};
```

#### 2.2.2 SubSession扩展接口

```cpp
class SubSession : public SceneSession {
public:
    // ===== 重写：显示/隐藏行为 =====

    /**
     * @brief 显示子窗口
     * @param property 窗口属性
     * @return WSError
     *
     * @note STRICT模式：父窗口隐藏时无法显示
     * @note LOOSE/INDEPENDENT模式：可独立显示
     */
    WSError Show(sptr<WindowSessionProperty> property) override;

    /**
     * @brief 隐藏子窗口
     * @return WSError
     */
    WSError Hide() override;

    // ===== 新增：独立z-order管理 =====

    /**
     * @brief 设置独立的z-order
     * @param zOrder z-order值
     * @return WSError
     *
     * @note 仅LOOSE/INDEPENDENT模式有效
     */
    WSError SetIndependentZOrder(uint32_t zOrder);

    /**
     * @brief 获取独立的z-order
     * @return z-order值，0表示未设置
     */
    uint32_t GetIndependentZOrder() const;

    // ===== 重写：能力查询 =====

    /**
     * @brief 检查是否可以独立显示
     * @return true-LOOSE/INDEPENDENT模式, false-STRICT模式
     */
    bool CanShowIndependently() const override;

protected:
    // 独立z-order相关成员
    uint32_t independentZOrder_ = 0;
    bool hasIndependentZOrder_ = false;
};
```

#### 2.2.3 MainSession扩展接口

```cpp
class MainSession : public SceneSession {
public:
    // ===== 重写：生命周期管理 =====

    /**
     * @brief 主窗口进入后台
     * @param isFromClient 是否来自客户端调用
     * @param identityToken 身份令牌
     * @return WSError
     *
     * @note 会通知所有子窗口处理父窗口隐藏事件
     */
    WSError Background(bool isFromClient = false,
                      const std::string& identityToken = "") override;

    /**
     * @brief 主窗口隐藏
     * @return WSError
     */
    WSError Hide() override;

    // ===== 新增：子窗口查询 =====

    /**
     * @brief 获取所有独立显示的子窗口
     * @return 子窗口列表
     */
    std::vector<sptr<SceneSession>> GetIndependentSubSessions() const;

    /**
     * @brief 获取严格依附的子窗口
     * @return 子窗口列表
     */
    std::vector<sptr<SceneSession>> GetStrictSubSessions() const;

private:
    /**
     * @brief 处理独立子窗口的可见性
     * @param parentHiding 父窗口是否正在隐藏
     */
    void HandleIndependentSubSessionsOnHide(bool parentHiding);

    /**
     * @brief 处理严格依附子窗口的可见性
     * @param parentHiding 父窗口是否正在隐藏
     */
    void HandleStrictSubSessionsOnHide(bool parentHiding);
};
```

### 2.3 实现细节

#### 2.3.1 权限检查实现

```cpp
bool SceneSession::CheckIndependentPermission() const
{
    // 1. 检查是否为系统应用
    if (!IsSystemApp()) {
        TLOGE(WmsLogInfo::DEFAULT,
            "INDEPENDENT mode requires system app permission");
        return false;
    }

    // 2. 检查是否有特殊权限
    if (!HasWindowPermission("ohos.permission.MANAGE_INDEPENDENT_WINDOW")) {
        TLOGE(WmsLogInfo::DEFAULT,
            "Missing MANAGE_INDEPENDENT_WINDOW permission");
        return false;
    }

    // 3. 检查窗口类型是否允许
    WindowType type = GetSessionProperty()->GetWindowType();
    if (type != WindowType::WINDOW_TYPE_FLOAT &&
        type != WindowType::WINDOW_TYPE_PIP &&
        type != WindowType::WINDOW_TYPE_FB) {
        TLOGE(WmsLogInfo::DEFAULT,
            "INDEPENDENT mode only allowed for specific window types");
        return false;
    }

    return true;
}
```

#### 2.3.2 模式切换实现

```cpp
WSError SceneSession::SetAttachmentMode(WindowAttachmentMode mode)
{
    // 1. 权限检查
    if (mode == WindowAttachmentMode::INDEPENDENT) {
        if (!CheckIndependentPermission()) {
            return WSError::WS_ERROR_INVALID_PERMISSION;
        }
    }

    // 2. 模式切换规则检查
    if (attachmentMode_ != WindowAttachmentMode::STRICT &&
        mode == WindowAttachmentMode::STRICT) {
        TLOGE(WmsLogInfo::DEFAULT,
            "Cannot switch back to STRICT mode from %{public}d",
            attachmentMode_);
        return WSError::WS_ERROR_INVALID_OPERATION;
    }

    // 3. 保存旧模式
    WindowAttachmentMode oldMode = attachmentMode_;

    // 4. 更新模式
    attachmentMode_ = mode;

    // 5. 模式切换后的状态调整
    OnAttachmentModeChanged(oldMode, mode);

    TLOGI(WmsLogInfo::DEFAULT,
        "Window attachment mode changed: %{public}d -> %{public}d",
        oldMode, mode);

    return WSError::WS_OK;
}

void SceneSession::OnAttachmentModeChanged(
    WindowAttachmentMode oldMode,
    WindowAttachmentMode newMode)
{
    // 从STRICT切换到LOOSE/INDEPENDENT
    if (oldMode == WindowAttachmentMode::STRICT &&
        (newMode == WindowAttachmentMode::LOOSE ||
         newMode == WindowAttachmentMode::INDEPENDENT)) {

        // 恢复子窗口的可见性（如果之前被父窗口隐藏导致隐藏）
        RestoreVisibilityIfNeeded();

        // 通知窗口管理器更新z-order策略
        NotifyZOrderStrategyChanged();
    }
}
```

#### 2.3.3 父窗口隐藏处理实现

```cpp
void SceneSession::HandleParentHidden()
{
    if (!CanShowIndependently()) {
        // STRICT模式：跟随父窗口隐藏
        TLOGI(WmsLogInfo::DEFAULT,
            "STRICT mode subwindow following parent to hide");

        UpdateVisibilityInner(false);

        // 保存是因为父窗口隐藏而被隐藏
        hiddenByParent_ = true;
    } else {
        // LOOSE/INDEPENDENT模式：保持当前可见性
        TLOGI(WmsLogInfo::DEFAULT,
            "LOOSE/INDEPENDENT mode subwindow keeping visible");

        // 清除父窗口隐藏标记
        hiddenByParent_ = false;
    }
}

void SceneSession::HandleParentShown()
{
    if (!CanShowIndependently()) {
        // STRICT模式：检查是否需要恢复可见性
        // （如果之前是因为父窗口隐藏而隐藏的）
        if (hiddenByParent_ && wasVisibleBeforeParentHidden_) {
            TLOGI(WmsLogInfo::DEFAULT,
                "STRICT mode subwindow restoring visibility");

            UpdateVisibilityInner(true);
            hiddenByParent_ = false;
        }
    }
    // LOOSE/INDEPENDENT模式：保持当前状态不变
}
```

#### 2.3.4 MainSession中的子窗口处理

```cpp
WSError MainSession::Background(bool isFromClient, const std::string& identityToken)
{
    TLOGI(WmsLogInfo::DEFAULT, "MainSession::Background called");

    // 1. 执行主窗口的后台逻辑
    WSError ret = SceneSession::Background(isFromClient, identityToken);
    if (ret != WSError::WS_OK) {
        TLOGE(WmsLogInfo::DEFAULT, "MainSession Background failed: %{public}d", ret);
        return ret;
    }

    // 2. 处理子窗口的可见性
    HandleSubSessionsOnParentBackground();

    return WSError::WS_OK;
}

void MainSession::HandleSubSessionsOnParentBackground()
{
    auto subSessions = GetSubSession();
    TLOGI(WmsLogInfo::DEFAULT,
        "Handling %{public}zu sub sessions on parent background",
        subSessions.size());

    for (auto& subSession : subSessions) {
        if (subSession == nullptr) {
            continue;
        }

        // 根据子窗口的依附模式分别处理
        WindowAttachmentMode mode = subSession->GetAttachmentMode();

        if (mode == WindowAttachmentMode::STRICT) {
            // STRICT模式：通知子窗口父窗口隐藏
            subSession->HandleParentHidden();
        } else {
            // LOOSE/INDEPENDENT模式：保持子窗口当前状态
            TLOGI(WmsLogInfo::DEFAULT,
                "Keeping LOOSE/INDEPENDENT subwindow visible");
        }
    }
}
```

#### 2.3.5 独立z-order实现

```cpp
WSError SubSession::SetIndependentZOrder(uint32_t zOrder)
{
    // 1. 检查是否允许独立z-order
    if (!CanShowIndependently()) {
        TLOGE(WmsLogInfo::DEFAULT,
            "Cannot set independent z-order in STRICT mode");
        return WSError::WS_ERROR_INVALID_OPERATION;
    }

    // 2. 保存独立z-order
    independentZOrder_ = zOrder;
    hasIndependentZOrder_ = true;

    // 3. 应用z-order
    SetZOrder(zOrder);

    TLOGI(WmsLogInfo::DEFAULT,
        "Set independent z-order: %{public}u", zOrder);

    return WSError::WS_OK;
}

void SubSession::SetZOrder(uint32_t zOrder)
{
    // 调用基类实现
    SceneSession::SetZOrder(zOrder);

    // 通知RenderService更新
    if (surfaceNode_ != nullptr) {
        surfaceNode_->SetPositionZ(static_cast<float>(zOrder));
    }
}
```

### 2.4 序列化支持

```cpp
// ExtendedWindowProperty 序列化
bool ExtendedWindowProperty::Marshalling(Parcel& parcel) const
{
    // 写入依附模式
    if (!parcel.WriteUint32(static_cast<uint32_t>(attachmentMode))) {
        return false;
    }

    // 写入独立显示标志
    if (!parcel.WriteBool(allowIndependentShow)) {
        return false;
    }

    // 写入独立z-order
    if (!parcel.WriteUint32(independentZOrder)) {
        return false;
    }

    // 写入是否有独立z-order
    if (!parcel.WriteBool(hasIndependentZOrder)) {
        return false;
    }

    return true;
}

ExtendedWindowProperty* ExtendedWindowProperty::Unmarshalling(Parcel& parcel)
{
    auto* property = new ExtendedWindowProperty();
    if (property == nullptr) {
        return nullptr;
    }

    // 读取依附模式
    uint32_t mode = 0;
    if (!parcel.ReadUint32(mode)) {
        delete property;
        return nullptr;
    }
    property->attachmentMode = static_cast<WindowAttachmentMode>(mode);

    // 读取独立显示标志
    if (!parcel.ReadBool(property->allowIndependentShow)) {
        delete property;
        return nullptr;
    }

    // 读取独立z-order
    if (!parcel.ReadUint32(property->independentZOrder)) {
        delete property;
        return nullptr;
    }

    // 读取是否有独立z-order
    if (!parcel.ReadBool(property->hasIndependentZOrder)) {
        delete property;
        return nullptr;
    }

    return property;
}
```

### 2.5 事件通知机制

```cpp
/**
 * @brief 窗口依附模式变化事件
 */
struct AttachmentModeChangeEvent {
    int32_t windowId;              // 窗口ID
    WindowAttachmentMode oldMode;  // 旧模式
    WindowAttachmentMode newMode;  // 新模式
    uint64_t timestamp;            // 时间戳
};

/**
 * @brief 注册依附模式变化监听器
 * @param callback 回调函数
 */
void RegisterAttachmentModeChangeListener(
    std::function<void(const AttachmentModeChangeEvent&)> callback);

/**
 * @brief 通知依附模式变化
 * @param event 变化事件
 */
void NotifyAttachmentModeChanged(const AttachmentModeChangeEvent& event);
```

## 3. 测试用例规范

### 3.1 单元测试

```cpp
// 测试模式设置
TEST(SceneSessionTest, SetAttachmentMode_StrictToLoose)
{
    auto session = CreateTestSceneSession();
    ASSERT_EQ(session->GetAttachmentMode(), WindowAttachmentMode::STRICT);

    auto ret = session->SetAttachmentMode(WindowAttachmentMode::LOOSE);
    EXPECT_EQ(ret, WSError::WS_OK);
    EXPECT_EQ(session->GetAttachmentMode(), WindowAttachmentMode::LOOSE);
}

TEST(SceneSessionTest, SetAttachmentMode_LooseToStrict_ShouldFail)
{
    auto session = CreateTestSceneSession();
    session->SetAttachmentMode(WindowAttachmentMode::LOOSE);

    auto ret = session->SetAttachmentMode(WindowAttachmentMode::STRICT);
    EXPECT_EQ(ret, WSError::WS_ERROR_INVALID_OPERATION);
}

// 测试独立显示能力
TEST(SubSessionTest, CanShowIndependently_StrictMode)
{
    auto subSession = CreateTestSubSession();
    EXPECT_FALSE(subSession->CanShowIndependently());
}

TEST(SubSessionTest, CanShowIndependently_LooseMode)
{
    auto subSession = CreateTestSubSession();
    subSession->SetAttachmentMode(WindowAttachmentMode::LOOSE);
    EXPECT_TRUE(subSession->CanShowIndependently());
}

// 测试独立z-order
TEST(SubSessionTest, SetIndependentZOrder_StrictMode_ShouldFail)
{
    auto subSession = CreateTestSubSession();
    auto ret = subSession->SetIndependentZOrder(5);
    EXPECT_EQ(ret, WSError::WS_ERROR_INVALID_OPERATION);
}

TEST(SubSessionTest, SetIndependentZOrder_LooseMode_ShouldSucceed)
{
    auto subSession = CreateTestSubSession();
    subSession->SetAttachmentMode(WindowAttachmentMode::LOOSE);

    auto ret = subSession->SetIndependentZOrder(5);
    EXPECT_EQ(ret, WSError::WS_OK);
    EXPECT_EQ(subSession->GetIndependentZOrder(), 5);
}
```

### 3.2 集成测试

```cpp
// 测试主窗隐藏时的子窗行为
TEST(IntegrationTest, MainHideWithStrictSubWindow)
{
    auto mainSession = CreateMainSession();
    auto subSession = CreateSubSession(WindowAttachmentMode::STRICT);
    mainSession->AddSubSession(subSession);

    // 显示所有窗口
    mainSession->Show();
    subSession->Show();
    EXPECT_TRUE(mainSession->IsVisible());
    EXPECT_TRUE(subSession->IsVisible());

    // 隐藏主窗
    mainSession->Hide();

    // STRICT模式子窗应该跟随隐藏
    EXPECT_FALSE(mainSession->IsVisible());
    EXPECT_FALSE(subSession->IsVisible());
}

TEST(IntegrationTest, MainHideWithLooseSubWindow)
{
    auto mainSession = CreateMainSession();
    auto subSession = CreateSubSession(WindowAttachmentMode::LOOSE);
    mainSession->AddSubSession(subSession);

    // 显示所有窗口
    mainSession->Show();
    subSession->Show();
    EXPECT_TRUE(mainSession->IsVisible());
    EXPECT_TRUE(subSession->IsVisible());

    // 隐藏主窗
    mainSession->Hide();

    // LOOSE模式子窗应该保持可见
    EXPECT_FALSE(mainSession->IsVisible());
    EXPECT_TRUE(subSession->IsVisible());
}

// 测试主窗销毁时的行为
TEST(IntegrationTest, MainDestroyWithAllModes)
{
    auto mainSession = CreateMainSession();
    auto subStrict = CreateSubSession(WindowAttachmentMode::STRICT);
    auto subLoose = CreateSubSession(WindowAttachmentMode::LOOSE);
    auto subIndep = CreateSubSession(WindowAttachmentMode::INDEPENDENT);

    mainSession->AddSubSession(subStrict);
    mainSession->AddSubSession(subLoose);
    mainSession->AddSubSession(subIndep);

    // 销毁主窗
    mainSession->Disconnect();

    // 所有模式的子窗都应该被销毁
    EXPECT_TRUE(subStrict->IsDestroyed());
    EXPECT_TRUE(subLoose->IsDestroyed());
    EXPECT_TRUE(subIndep->IsDestroyed());
}
```

## 4. 性能优化要点

### 4.1 内存优化

```cpp
// 使用紧凑的存储方式
class SceneSession {
    // 使用位域存储枚举（节省空间）
    uint32_t attachmentMode_ : 2;  // 只需要2位存储3个值
    uint32_t hiddenByParent_ : 1;
    uint32_t hasIndependentZOrder_ : 1;
};
```

### 4.2 查询优化

```cpp
// 缓存独立子窗列表，避免每次都遍历
class MainSession {
private:
    mutable std::vector<sptr<SceneSession>> cachedIndependentSubSessions_;
    mutable bool cacheValid_ = false;

    void InvalidateSubSessionCache() {
        cacheValid_ = false;
    }

    const std::vector<sptr<SceneSession>>& GetIndependentSubSessions() const {
        if (!cacheValid_) {
            cachedIndependentSubSessions_.clear();
            for (auto& sub : subSessions_) {
                if (sub->CanShowIndependently()) {
                    cachedIndependentSubSessions_.push_back(sub);
                }
            }
            cacheValid_ = true;
        }
        return cachedIndependentSubSessions_;
    }
};
```

---

*文档版本: v1.0*
*创建日期: 2026-02-04*
*作者: Window Manager Team*
