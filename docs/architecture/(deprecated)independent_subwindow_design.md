# PC生态子窗独立显示架构设计方案

## 1. 问题背景分析

### 1.1 当前限制

基于现有SceneSession框架代码分析，当前窗口体系存在以下限制：

1. **主窗管理限制**
   - 普通应用主窗由UIAbility框架统一管理（MainSession），应用不能直接创建
   - 主窗生命周期由系统统一控制

2. **子窗生命周期限制**（SubSession）
   - 子窗生命周期严格跟随主窗
   - 主窗销毁会自动销毁所有子窗（见`SceneSession::DisconnectTask`）
   - 子窗的可见性受主窗影响（主窗最小化/隐藏时子窗也被隐藏）

3. **层级限制**
   - 子窗层级一定比主窗高（z-order管理）
   - 子窗无法与主窗混排到同一层级

### 1.2 PC生态诉求

1. **主窗最小化时子窗独立显示**
   - 类似Windows系统的行为：主窗最小化到任务栏，子窗（如工具面板）保持显示

2. **子窗与主窗同层级混排**
   - 子窗可以独立调整z-order，不一定总是在主窗之上
   - 支持窗口层级的灵活管理

## 2. 架构设计方案

### 2.1 核心概念设计

#### 2.1.1 窗口依附模式（Window Attachment Mode）

定义新的窗口依附模式枚举：

```cpp
enum class WindowAttachmentMode : uint32_t {
    // 严格依附模式（当前行为）
    // - 子窗生命周期跟随主窗
    // - 主窗隐藏时子窗也隐藏
    // - 子窗层级固定高于主窗
    STRICT = 0,

    // 松散依附模式（新增）
    // - 子窗可独立显示，主窗隐藏时子窗仍可见
    // - 子窗可独立管理z-order
    // - 主窗销毁时仍会销毁子窗（保证资源正确释放）
    LOOSE = 1,

    // 独立模式（新增，特殊场景使用）
    // - 子窗完全独立，几乎不依赖主窗
    // - 仅保持逻辑关联，生命周期完全解耦
    // - 用于特殊场景如画中画、悬浮球等
    INDEPENDENT = 2
};
```

#### 2.1.2 生命周期解耦策略

**设计原则**：
- 在保证资源正确释放的前提下，实现子窗的独立显示能力
- 保持向后兼容，默认行为不变
- 提供灵活的API供应用选择合适的模式

**核心机制**：

1. **可见性解耦**
   - 主窗隐藏时，检查子窗的依附模式
   - LOOSE/INDEPENDENT模式的子窗保持可见
   - STRICT模式的子窗跟随主窗隐藏

2. **层级解耦**
   - LOOSE/INDEPENDENT模式子窗可独立设置z-order
   - 不强制要求子窗z-order高于主窗

3. **生命周期保持**
   - 主窗销毁时仍销毁所有子窗（保证不资源泄漏）
   - 这是不可协商的，所有模式都遵循此规则

### 2.2 类图设计

```
┌─────────────────────────────────────────────────────────────────┐
│                        SceneSession                             │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │ - attachmentMode_: WindowAttachmentMode                  │   │
│  │ - subSessions_: vector<sptr<SceneSession>>               │   │
│  │ - independentSubSessions_: vector<sptr<SceneSession>>    │   │
│  ├──────────────────────────────────────────────────────────┤   │
│  │ + SetAttachmentMode(mode: WindowAttachmentMode)          │   │
│  │ + GetAttachmentMode(): WindowAttachmentMode              │   │
│  │ + NotifyVisibilityChange(visible: bool) override         │   │
│  │ + HandleParentHidden()                                   │   │
│  │ + CanShowIndependently(): bool                           │   │
│  └──────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
                              △
                              │
           ┌──────────────────┴──────────────────┐
           │                                     │
┌──────────────────────┐          ┌──────────────────────────┐
│    MainSession       │          │     SubSession           │
│  ┌────────────────┐  │          │  ┌────────────────────┐  │
│  │ - subSessions_ │  │          │  │ - attachmentMode_  │  │
│  └────────────────┘  │          │  └────────────────────┘  │
│  + Background()      │          │  + Show() override       │
│  + Hide()            │          │  + Hide() override       │
│  + Minimize()        │          │  + SetZOrder()           │
└──────────────────────┘          └──────────────────────────┘
```

### 2.3 关键修改点

#### 2.3.1 SceneSession基类修改

**文件**: `window_scene/session/host/include/scene_session.h`

```cpp
class SceneSession : public Session {
public:
    // 新增：设置窗口依附模式
    void SetAttachmentMode(WindowAttachmentMode mode);
    WindowAttachmentMode GetAttachmentMode() const;

    // 新增：检查是否可以独立显示
    virtual bool CanShowIndependently() const;

    // 修改：通知可见性变化（增加对依附模式的判断）
    void NotifyVisibilityChange(bool visible) override;

protected:
    // 新增成员：依附模式
    WindowAttachmentMode attachmentMode_ = WindowAttachmentMode::STRICT;

    // 修改：处理父窗口隐藏事件
    virtual void HandleParentHidden();
};
```

#### 2.3.2 SubSession修改

**文件**: `window_scene/session/host/include/sub_session.h`

```cpp
class SubSession : public SceneSession {
public:
    // 重写：Show/Hide方法，考虑依附模式
    WSError Show(sptr<WindowSessionProperty> property) override;
    WSError Hide() override;

    // 新增：设置独立的z-order
    WSError SetIndependentZOrder(uint32_t zOrder);

    // 重写：是否可以独立显示
    bool CanShowIndependently() const override;

private:
    // LOOSE/INDEPENDENT模式下的独立z-order
    uint32_t independentZOrder_ = 0;
    bool hasIndependentZOrder_ = false;
};
```

#### 2.3.3 MainSession修改

**文件**: `window_scene/session/host/include/main_session.h`

```cpp
class MainSession : public SceneSession {
public:
    // 重写：Background/Hide时通知子窗口
    WSError Background(bool isFromClient = false,
                      const std::string& identityToken = "") override;
    WSError Hide() override;

    // 新增：获取独立显示的子窗口列表
    std::vector<sptr<SceneSession>> GetIndependentSubSessions() const;

private:
    // 新增：处理独立子窗口的可见性
    void HandleIndependentSubSessionsOnHide(bool parentHiding);
};
```

## 3. 规格约束

### 3.1 各种窗口依附模式的行为定义

| 行为维度      | STRICT模式  | LOOSE模式        | INDEPENDENT模式 |
| --------- | --------- | -------------- | ------------- |
| **主窗隐藏时** | 子窗跟随隐藏    | 子窗保持可见         | 子窗保持可见        |
| **主窗显示时** | 子窗跟随显示    | 子窗状态独立         | 子窗状态独立        |
| **层级关系**  | 子窗固定在主窗之上 | 子窗可独立设置z-order | 子窗完全独立管理      |
| **主窗销毁时** | 子窗跟随销毁    | 子窗跟随销毁         | 子窗跟随销毁        |
| **可见性控制** | 受主窗控制     | 可独立控制          | 完全独立控制        |
| **输入事件**  | 正常分发      | 正常分发           | 正常分发          |
| **使用场景**  | 默认行为，对话框等 | PC工具窗口、面板      | 画中画、悬浮球       |

### 3.2 生命周期关联规则

```
主窗生命周期事件流转：
┌─────────────────────────────────────────────────────────────┐
│  MainSession                                                │
│                                                             │
│  Create ──┬──> Foreground ──> Background ──> Disconnect     │
│           │        │                │             │         │
│           │        │                ├─> STRICT子窗: 隐藏     │
│           │        │                ├─> LOOSE子窗: 保持      │
│           │        │                └─> INDEPENDENT: 保持   │
│           │        │                             │          │
│           │        └─> Show ──> Hide ──────────┘            │
│           │                │                                │
│           └────────> 销毁所有子窗 ──────────────────────┘    │
│                    (无论什么模式)                            │
└─────────────────────────────────────────────────────────────┘
```

### 3.3 层级管理规则

**z-order管理策略**：

1. **STRICT模式**
   ```
   主窗: z-order = N
   子窗: z-order = N + 1 (强制)
   ```

2. **LOOSE模式**
   ```
   主窗: z-order = N
   子窗: z-order = M (可独立设置，M可以小于N)
   ```

3. **INDEPENDENT模式**
   ```
   主窗: z-order = N
   子窗: z-order = M (完全独立管理)
   ```

### 3.4 限制条件

1. **模式切换限制**
   - 窗口创建后，依附模式只能从STRICT切换到LOOSE
   - 不允许从LOOSE/INDEPENDENT切换回STRICT（避免状态混乱）
   - INDEPENDENT模式需要特殊权限（系统应用或特定场景）

2. **数量限制**
   - 单个主窗下，LOOSE/INDEPENDENT模式子窗总数不超过10个
   - 防止资源过度占用

3. **权限限制**
   - 普通应用只能使用STRICT和LOOSE模式
   - INDEPENDENT模式需要系统级权限

## 4. 北向接口设计

### 4.1 TypeScript接口定义

```typescript
/**
 * 窗口依附模式枚举
 */
enum WindowAttachmentMode {
  /** 严格依附模式 - 默认 */
  STRICT = 0,

  /** 松散依附模式 - 主窗隐藏时子窗保持可见 */
  LOOSE = 1,

  /** 独立模式 - 特殊场景使用 */
  INDEPENDENT = 2
}

/**
 * 窗口配置扩展接口
 */
interface WindowConfig {
  // ... 现有字段 ...

  /**
   * 窗口依附模式
   * @default WindowAttachmentMode.STRICT
   */
  attachmentMode?: WindowAttachmentMode;

  /**
   * 是否允许独立显示
   * @default false
   */
  allowIndependentShow?: boolean;
}

/**
 * 窗口类扩展接口
 */
interface Window {
  /**
   * 设置窗口依附模式
   * @param mode 依附模式
   */
  setAttachmentMode(mode: WindowAttachmentMode): Promise<void>;

  /**
   * 获取窗口依附模式
   */
  getAttachmentMode(): WindowAttachmentMode;

  /**
   * 设置独立的z-order层级（仅LOOSE/INDEPENDENT模式有效）
   * @param zOrder z-order值
   */
  setIndependentZOrder(zOrder: number): Promise<void>;

  /**
   * 检查是否可以独立显示
   */
  canShowIndependently(): boolean;
}
```

### 4.2 新增API列表

| API | 描述 | 参数 | 返回值 |
|-----|------|------|--------|
| `setAttachmentMode(mode)` | 设置窗口依附模式 | WindowAttachmentMode | Promise\<void\> |
| `getAttachmentMode()` | 获取窗口依附模式 | - | WindowAttachmentMode |
| `setIndependentZOrder(zOrder)` | 设置独立z-order | number | Promise\<void\> |
| `canShowIndependently()` | 是否可独立显示 | - | boolean |

### 4.3 与现有API的兼容性

1. **向后兼容**
   - 默认行为保持不变（STRICT模式）
   - 现有应用无需修改代码
   - 新API为可选扩展

2. **API版本控制**
   - 新增API从API Version 12开始支持
   - 低版本应用调用返回`WM_ERROR_INVALID_CALLING`

3. **降级策略**
   - 低版本系统忽略attachmentMode配置
   - 自动降级为STRICT模式

## 5. 实现要点

### 5.1 需要修改的核心文件

```
window_scene/
├── session/host/
│   ├── include/
│   │   ├── scene_session.h          [核心修改]
│   │   ├── main_session.h           [核心修改]
│   │   └── sub_session.h            [核心修改]
│   └── src/
│       ├── scene_session.cpp        [实现新增逻辑]
│       ├── main_session.cpp         [实现主窗行为]
│       └── sub_session.cpp          [实现子窗行为]
├── common/
│   └── include/
│       └── window_session_property.h [新增模式字段]
└── interfaces/
    ├── innerkits/wm/
    │   └── wm_common.h              [新增枚举定义]
    └── kits/napi/
        └── window_runtime/
            └── window_napi/
                └── js_window.cpp    [新增JS API]
```

### 5.2 关键代码修改点

#### 5.2.1 wm_common.h - 新增枚举

```cpp
/**
 * @brief 窗口依附模式
 */
enum class WindowAttachmentMode : uint32_t {
    /** 严格依附模式 */
    STRICT = 0,
    /** 松散依附模式 */
    LOOSE = 1,
    /** 独立模式 */
    INDEPENDENT = 2
};
```

#### 5.2.2 WindowSessionProperty - 新增字段

```cpp
class WindowSessionProperty : public Parcelable {
public:
    void SetAttachmentMode(WindowAttachmentMode mode);
    WindowAttachmentMode GetAttachmentMode() const;

private:
    WindowAttachmentMode attachmentMode_ = WindowAttachmentMode::STRICT;
};
```

#### 5.2.3 SceneSession - 核心逻辑实现

```cpp
// scene_session.cpp

void SceneSession::SetAttachmentMode(WindowAttachmentMode mode)
{
    if (mode == WindowAttachmentMode::INDEPENDENT) {
        // INDEPENDENT模式需要权限检查
        if (!CheckIndependentPermission()) {
            TLOGE(WmsLogInfo::DEFAULT, "No permission for INDEPENDENT mode");
            return;
        }
    }

    // 模式切换限制：只能从STRICT切换到LOOSE
    if (attachmentMode_ != WindowAttachmentMode::STRICT &&
        mode == WindowAttachmentMode::STRICT) {
        TLOGE(WmsLogInfo::DEFAULT, "Cannot switch back to STRICT mode");
        return;
    }

    attachmentMode_ = mode;
}

bool SceneSession::CanShowIndependently() const
{
    // LOOSE和INDEPENDENT模式可以独立显示
    return attachmentMode_ == WindowAttachmentMode::LOOSE ||
           attachmentMode_ == WindowAttachmentMode::INDEPENDENT;
}

void SceneSession::HandleParentHidden()
{
    if (!CanShowIndependently()) {
        // STRICT模式：跟随父窗口隐藏
        UpdateVisibilityInner(false);
    }
    // LOOSE/INDEPENDENT模式：保持当前可见性状态
}
```

#### 5.2.4 MainSession - 主窗行为

```cpp
// main_session.cpp

WSError MainSession::Background(bool isFromClient, const std::string& identityToken)
{
    // 1. 执行主窗的后台逻辑
    WSError ret = SceneSession::Background(isFromClient, identityToken);
    if (ret != WSError::WS_OK) {
        return ret;
    }

    // 2. 处理子窗口的可见性
    HandleIndependentSubSessionsOnHide(true);

    return WSError::WS_OK;
}

void MainSession::HandleIndependentSubSessionsOnHide(bool parentHiding)
{
    auto subSessions = GetSubSession();
    for (auto& subSession : subSessions) {
        if (parentHiding) {
            // 通知子窗口父窗口正在隐藏
            subSession->HandleParentHidden();
        }
    }
}
```

#### 5.2.5 SubSession - 子窗行为

```cpp
// sub_session.cpp

WSError SubSession::Show(sptr<WindowSessionProperty> property)
{
    // 检查是否允许显示
    if (!CanShowIndependently()) {
        auto parentSession = GetParentSession();
        if (parentSession && !parentSession->IsVisible()) {
            // STRICT模式：父窗口隐藏时，不允许显示子窗口
            return WSError::WS_ERROR_INVALID_OPERATION;
        }
    }

    // 执行显示逻辑
    return SceneSession::Show(property);
}

WSError SubSession::SetIndependentZOrder(uint32_t zOrder)
{
    if (!CanShowIndependently()) {
        return WSError::WS_ERROR_INVALID_OPERATION;
    }

    independentZOrder_ = zOrder;
    hasIndependentZOrder_ = true;

    // 更新z-order
    SetZOrder(zOrder);

    return WSError::WS_OK;
}
```

### 5.3 向后兼容性保证

1. **默认值设置**
   - 所有新增字段都有明确的默认值
   - 默认行为与现有系统完全一致

2. **版本检查**
   ```cpp
   if (property->GetApiVersion() < 12) {
       // 低版本强制使用STRICT模式
       attachmentMode_ = WindowAttachmentMode::STRICT;
   }
   ```

3. **错误处理**
   - 无效的API调用返回错误而不是崩溃
   - 记录日志便于问题排查

4. **渐进式升级**
   - 新旧API并存
   - 旧API继续工作，新API提供增强功能

## 6. 测试要点

### 6.1 功能测试

1. **STRICT模式（默认）**
   - 主窗隐藏时子窗跟随隐藏 ✓
   - 子窗z-order固定高于主窗 ✓
   - 主窗销毁时子窗跟随销毁 ✓

2. **LOOSE模式**
   - 主窗隐藏时子窗保持可见 ✓
   - 子窗可独立设置z-order ✓
   - 主窗销毁时子窗跟随销毁 ✓
   - 子窗可独立显示/隐藏 ✓

3. **INDEPENDENT模式**
   - 完全独立的行为验证 ✓
   - 权限检查验证 ✓

### 6.2 兼容性测试

1. **向后兼容**
   - 旧应用无需修改正常运行 ✓
   - 默认行为保持不变 ✓

2. **跨版本**
   - 高版本系统运行低版本应用 ✓
   - 低版本系统运行高版本应用（降级）✓

### 6.3 性能测试

1. **资源消耗**
   - 多个独立子窗的内存占用 ✓
   - z-order管理性能 ✓

2. **稳定性**
   - 长时间运行稳定性 ✓
   - 频繁显示/隐藏测试 ✓

### 6.4 边界条件

1. **模式切换**
   - 尝试从LOOSE切换回STRICT（应拒绝）✓
   - 无权限应用使用INDEPENDENT（应拒绝）✓

2. **数量限制**
   - 超过10个LOOSE/INDEPENDENT子窗（应限制）✓

## 7. 使用示例

### 7.1 STRICT模式（默认）

```typescript
// 默认行为，无需任何配置
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
});

// 主窗隐藏时，子窗自动隐藏
await mainWindow.hide();
// 子窗也会隐藏
```

### 7.2 LOOSE模式

```typescript
// 创建松散依附的子窗
const subWindow = await window.createSubWindow('toolPanel', {
  name: 'Tool Panel',
  attachmentMode: WindowAttachmentMode.LOOSE
});

// 主窗隐藏时，子窗保持可见
await mainWindow.hide();
// 子窗仍然可见

// 子窗可以独立设置z-order
await subWindow.setIndependentZOrder(5);
```

### 7.3 运行时切换模式

```typescript
// 创建默认子窗
const subWindow = await window.createSubWindow('panel', {
  name: 'Panel'
});

// 运行时切换到LOOSE模式
await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);

// 现在主窗隐藏时，子窗会保持可见
```

## 8. 风险与缓解措施

### 8.1 风险分析

| 风险 | 影响 | 概率 | 缓解措施 |
|-----|------|------|---------|
| 用户混淆 | 用户体验下降 | 中 | 提供清晰文档，默认行为不变 |
| 资源泄漏 | 系统稳定性 | 低 | 主窗销毁时强制销毁所有子窗 |
| 性能下降 | 系统响应 | 低 | 限制独立子窗数量 |
| 兼容性问题 | 应用崩溃 | 中 | 严格的版本检查和错误处理 |
| 安全问题 | 权限提升 | 低 | INDEPENDENT模式需要特殊权限 |

### 8.2 监控指标

1. 独立子窗数量统计
2. 模式切换频率
3. 资源占用情况
4. 崩溃率统计

## 9. 总结

本架构设计通过引入**窗口依附模式**概念，在保证系统稳定性和向后兼容的前提下，实现了PC生态对子窗独立显示的需求。

**核心创新点**：

1. **分层设计**：STRICT/LOOSE/INDEPENDENT三种模式满足不同场景需求
2. **渐进增强**：默认行为不变，通过API扩展提供新能力
3. **安全可控**：权限检查、数量限制、模式切换约束
4. **向后兼容**：新旧API并存，低版本自动降级

**实施建议**：

1. 分阶段实施：先实现LOOSE模式，验证稳定后再实现INDEPENDENT
2. 充分测试：重点测试兼容性和边界条件
3. 文档先行：提供清晰的开发指南和最佳实践
4. 监控反馈：上线后密切监控关键指标，及时优化

---

*文档版本: v1.0*
*创建日期: 2026-02-04*
*作者: Window Manager Team*
