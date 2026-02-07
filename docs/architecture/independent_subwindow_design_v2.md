# PC生态独立窗口架构设计方案 V2

## 1. V1架构问题分析

### 1.1 V1方案的核心问题

**方案回顾**：V1方案通过在SubSession基础上引入`WindowAttachmentMode`枚举（STRICT/LOOSE/INDEPENDENT）来实现子窗独立显示。

**存在的主要问题**：

1. **侵入性修改**
   - 需要修改现有的`SceneSession`、`SubSession`、`MainSession`类的核心行为
   - 在现有子窗逻辑上增加条件判断，增加代码复杂度和维护成本
   - 容易引入回归问题，影响现有应用的稳定性

2. **状态管理复杂**
   - 运行时切换依附模式（STRICT → LOOSE）需要处理状态转换
   - 模式切换约束（不允许从LOOSE切回STRICT）增加了状态机的复杂度
   - 需要在多处检查依附模式才能决定行为

3. **JS API兼容性问题**
   - 需要在Window接口上新增`setAttachmentMode()`等方法
   - 旧版应用调用新API时的行为不确定
   - 接口变更需要多版本兼容处理

4. **语义不清晰**
   - "依附模式"是一个运行时属性，不是窗口类型的固有属性
   - 从类型系统角度看，不应该通过运行时状态来决定窗口的核心行为
   - 开发者需要在创建窗口后再调用方法设置模式，不符合"声明式"设计原则

### 1.2 设计原则反思

**V1的假设**：可以通过在现有窗口类型上增加运行时属性来扩展行为

**问题**：
- 窗口的独立性（是否依赖主窗）是窗口的**固有属性**，应该是**类型级别的**，而不是**实例级别的**
- 类型系统应该在编译期/创建期就确定行为，而不是运行时判断

**V2的核心思想**：
> **通过新增独立的窗口类型，从类型层面保证独立窗口的语义，实现真正的解耦。**

---

## 2. V2架构核心设计

### 2.1 核心概念：TYPE_APP_STANDALONE

#### 2.1.1 窗口类型定义

在现有的窗口类型枚举中新增独立窗口类型：

**文件**: `interfaces/innerkits/wm/wm_common.h`

```cpp
enum class WindowType : uint32_t {
    // App Main Windows (1-999)
    // ... 现有类型 ...

    // App Sub Windows (1000-1999)
    APP_SUB_WINDOW_BASE = 1000,
    WINDOW_TYPE_MEDIA = APP_SUB_WINDOW_BASE,
    WINDOW_TYPE_APP_SUB_WINDOW,          // 现有的子窗类型（跟随主窗）
    WINDOW_TYPE_APP_COMPONENT,
    // ... 现有类型 ...

    // App Standalone Windows (1500-1599) [NEW in V2]
    APP_STANDALONE_BASE = 1500,
    WINDOW_TYPE_APP_STANDALONE = APP_STANDALONE_BASE,  // 新增：独立窗口类型
    APP_STANDALONE_END = 1599,

    APP_WINDOW_END = APP_STANDALONE_END,  // 扩展App窗口范围

    // System Windows (2000+)
    // ... 现有类型 ...
};
```

**类型编号选择说明**：
- 1500-1599范围属于App窗口区域（1000-1999）
- 与现有子窗类型（1000-1499）区分开
- 保留后续扩展空间

#### 2.1.2 语义定义

| 窗口类型 | 语义 | 生命周期 | 可见性 | 层级 |
|---------|------|----------|--------|------|
| `WINDOW_TYPE_APP_MAIN_WINDOW` | 应用主窗 | 由UIAbility管理 | 独立 | 独立 |
| `WINDOW_TYPE_APP_SUB_WINDOW` | 普通子窗 | 跟随主窗 | 跟随主窗 | 固定在主窗之上 |
| `WINDOW_TYPE_APP_STANDALONE` | 独立窗口 | 独立于主窗 | 完全独立 | 完全独立 |

**核心差异**：
- **子窗（SUB_WINDOW）**：逻辑上是主窗的附属，生命周期绑定
- **独立窗口（STANDALONE）**：逻辑上独立，仅保持关联关系（用于资源管理）

### 2.2 类设计

#### 2.2.1 新增StandaloneSession类

**文件**: `window_scene/session/host/include/standalone_session.h`

```cpp
#ifndef STANDALONE_SESSION_H
#define STANDALONE_SESSION_H

#include "scene_session.h"

namespace OHOS::Rosen {
/**
 * @brief StandaloneSession - 独立窗口会话类
 *
 * 独立窗口是一种特殊的App窗口，具有以下特性：
 * 1. 生命周期完全独立，不受主窗影响
 * 2. 可见性完全独立，主窗隐藏/销毁时独立窗口保持可见
 * 3. z-order完全独立管理，可以与主窗在同一层级
 * 4. 通过UIAbility进行关联，仅用于统一资源管理
 */
class StandaloneSession : public SceneSession {
public:
    explicit StandaloneSession(const SessionInfo& sessionInfo,
                              const sptr<ISessionStage>& sessionStage,
                              const sptr<WindowSessionProperty>& property,
                              const std::shared_ptr<SessionStateCallback>& callback);

    ~StandaloneSession() override;

    // ========== 生命周期方法（完全独立） ==========

    /**
     * @brief 显示窗口
     * @note 与SubSession不同，无需检查父窗状态
     */
    WSError Show(sptr<WindowSessionProperty> property) override;

    /**
     * @brief 隐藏窗口
     * @note 只影响自身，不影响主窗
     */
    WSError Hide() override;

    /**
     * @brief 销毁窗口
     * @note 独立销毁，不影响主窗
     */
    void Disconnect() override;

    // ========== 层级管理（完全独立） ==========

    /**
     * @brief 设置窗口层级
     * @note 可以设置任意z-order，包括低于主窗的值
     */
    WSError SetZOrder(uint32_t zOrder) override;

    // ========== 关联管理 ==========

    /**
     * @brief 设置关联的主窗口
     * @param mainSession 主窗口Session
     * @note 仅用于资源管理，不影响生命周期
     */
    void SetAssociatedMainSession(const sptr<SceneSession>& mainSession);

    /**
     * @brief 获取关联的主窗口
     */
    sptr<SceneSession> GetAssociatedMainSession() const;

    /**
     * @brief 主窗口通知回调
     * @note 独立窗口可以选择性响应主窗事件
     */
    void OnMainWindowEvent(MainWindowEvent event, const nlohmann::json& data);

protected:
    // 独立窗口特有的状态管理
    bool IsIndependentWindow() const override { return true; }

private:
    // 关联的主窗口（弱引用，避免循环引用）
    wptr<SceneSession> associatedMainSession_;

    // 独立窗口的状态标记
    bool isIndependentMode_ = true;
};

} // namespace OHOS::Rosen

#endif // STANDALONE_SESSION_H
```

#### 2.2.2 类图

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              Session (Abstract)                            │
│  ┌──────────────────────────────────────────────────────────────────────┐  │
│  │ + Show()                                                             │  │
│  │ + Hide()                                                             │  │
│  │ + Disconnect()                                                       │  │
│  │ + SetZOrder()                                                        │  │
│  └──────────────────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────────────┘
                                      △
                                      │ 继承
                                      │
        ┌─────────────────────────────┼─────────────────────────────┐
        │                             │                             │
┌───────────────────────┐   ┌─────────────────────┐   ┌──────────────────────────┐
│     MainSession       │   │    SubSession       │   │  StandaloneSession [NEW]  │
│ (主窗口)              │   │ (子窗口)            │   │  (独立窗口)               │
│                       │   │                     │   │                          │
│ - 管理子窗            │   │ - 跟随主窗生命周期  │   │ - 完全独立生命周期        │
│ - UIAbility关联       │   │ - 固定z-order高     │   │ - 独立z-order            │
│                       │   │ - 父窗隐藏时隐藏    │   │ - 主窗隐藏时保持可见      │
│                       │   │                     │   │                          │
│ + Background()        │   │ + Show(): 检查父窗  │   │ + Show(): 无需检查        │
│ + Hide()              │   │ + Hide()            │   │ + Hide()                 │
│ + GetSubSessions()    │   │ + SetZOrder():受限  │   │ + Disconnect(): 独立     │
└───────────────────────┘   └─────────────────────┘   │ + SetZOrder(): 完全自由  │
                                                        │ + SetAssociatedMain()    │
                                                        └──────────────────────────┘
```

#### 2.2.3 Session创建流程

**文件**: `window_scene/session_manager/src/scene_session_manager.cpp`

```cpp
// 在CreateSpecificSession函数中增加StandaloneSession分支

sptr<SceneSession> SceneSessionManager::CreateSpecificSession(
    const SessionInfo& sessionInfo,
    const sptr<ISessionStage>& sessionStage,
    const sptr<WindowSessionProperty>& property,
    const std::shared_ptr<SessionStateCallback>& callback)
{
    sptr<SceneSession> sceneSession = nullptr;

    // ... 现有逻辑 ...

    // [NEW] 检查是否为独立窗口
    if (property != nullptr && property->GetWindowType() == WindowType::WINDOW_TYPE_APP_STANDALONE) {
        sceneSession = new StandaloneSession(sessionInfo, sessionStage, property, callback);
        TLOGI(WmsLogInfo::DEFAULT, "CreateSpecificSession: StandaloneSession created");
    }
    // 现有逻辑：主窗
    else if (property == nullptr && SessionHelper::IsMainWindow(static_cast<WindowType>(sessionInfo.windowType_))) {
        sceneSession = new MainSession(sessionInfo, sessionStage, property, callback);
    }
    // 现有逻辑：子窗
    else if (property != nullptr && SessionHelper::IsSubWindow(property->GetWindowType())) {
        sceneSession = new SubSession(sessionInfo, sessionStage, property, callback);
    }
    // ... 其他类型 ...

    return sceneSession;
}
```

### 2.3 生命周期管理

#### 2.3.1 生命周期对比

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                          生命周期对比图                                      │
└─────────────────────────────────────────────────────────────────────────────┘

MainSession (主窗):
  Create ──> Foreground ──> Background ──> Disconnect
              ▲                │
              │                └──> 影响SubSession
              │                       (跟随隐藏)
              └──> Show ──> Hide ──┘

SubSession (子窗):
  Create ──> Show ──> Hide ──> Disconnect
                │        ▲
                │        └── 受主窗影响
                └──> 受主窗限制

StandaloneSession (独立窗口) [NEW]:
  Create ──> Show ───> Hide ──> Disconnect
               │         │
               │         └──> 完全独立
               │             不受主窗影响
               └──> 完全独立
                   不受主窗限制
```

#### 2.3.2 主窗销毁处理

**重要设计决策**：主窗销毁时，独立窗口如何处理？

**选项A：独立窗口也销毁**
- 优点：简单，资源管理清晰
- 缺点：不符合"独立"语义

**选项B：独立窗口继续存在**
- 优点：真正独立
- 缺点：需要处理无主窗状态

**V2方案选择：选项A（销毁，但可配置）**

```cpp
// MainSession::Disconnect()

void MainSession::Disconnect()
{
    // 1. 销毁所有子窗（SubSession）
    auto subSessions = GetSubSessions();
    for (auto& subSession : subSessions) {
        subSession->Disconnect();
    }

    // 2. 销毁关联的独立窗口（StandaloneSession）
    // 可配置：如果应用希望独立窗口继续存在，可以通过配置
    auto standaloneSessions = GetAssociatedStandaloneSessions();
    bool keepStandalone = GetProperty()->GetKeepStandaloneOnDestroy();
    if (!keepStandalone) {
        for (auto& standaloneSession : standaloneSessions) {
            standaloneSession->Disconnect();
        }
    } else {
        // 解除关联，独立窗口继续存在
        for (auto& standaloneSession : standaloneSessions) {
            standaloneSession->SetAssociatedMainSession(nullptr);
        }
    }

    // 3. 销毁主窗自己
    SceneSession::Disconnect();
}
```

### 2.4 层级管理

#### 2.4.1 Z-Order管理策略

**现有子窗的z-order限制**：
```cpp
// SubSession::SetZOrder()
WSError SubSession::SetZOrder(uint32_t zOrder)
{
    auto parentSession = GetParentSession();
    if (parentSession) {
        uint32_t parentZOrder = parentSession->GetZOrder();
        if (zOrder <= parentZOrder) {
            // 子窗的z-order必须高于主窗
            return WSError::WS_ERROR_INVALID_OPERATION;
        }
    }
    return SceneSession::SetZOrder(zOrder);
}
```

**独立窗口的z-order自由**：
```cpp
// StandaloneSession::SetZOrder()
WSError StandaloneSession::SetZOrder(uint32_t zOrder)
{
    // 完全自由，可以设置任意值
    return SceneSession::SetZOrder(zOrder);
}
```

#### 2.4.2 层级混排示例

```
初始状态（主窗z-order=10）:
  ┌─────────────────────────┐
  │   MainWindow (z=10)     │
  │   [主应用窗口]           │
  └─────────────────────────┘

创建子窗（自动z-order=11）:
  ┌─────────────────────────┐
  │   MainWindow (z=10)     │
  │                         │
  │   ┌─────────────────┐   │
  │   │ SubWindow (z=11)│   │  <- 在主窗之上
  │   │ [对话框]         │   │
  │   └─────────────────┘   │
  └─────────────────────────┘

创建独立窗口并设置z-order=5:
  ┌─────────────────────────┐
  │   Standalone (z=5)      │  <- 在主窗之下
  │   [工具面板]             │
  └─────────────────────────┘
  ┌─────────────────────────┐
  │   MainWindow (z=10)     │
  │   ┌─────────────────┐   │
  │   │ SubWindow (z=11)│   │
  │   └─────────────────┘   │
  └─────────────────────────┘

设置独立窗口z-order=15:
  ┌─────────────────────────┐
  │   Standalone (z=15)     │  <- 在所有窗口之上
  │   [悬浮工具栏]           │
  └─────────────────────────┘
  ┌─────────────────────────┐
  │   MainWindow (z=10)     │
  │   ┌─────────────────┐   │
  │   │ SubWindow (z=11)│   │
  │   └─────────────────┘   │
  └─────────────────────────┘
```

---

## 3. JS/NAPI接口设计

### 3.1 核心原则：接口稳定性

**V2方案的优势**：JS接口完全不变，通过类型参数区分

### 3.2 TypeScript接口定义

**文件**: `interfaces/kits/napi/window_runtime/window_napi/js_window.d.ts`

```typescript
/**
 * 窗口类型枚举（V2扩展）
 */
enum WindowType {
  /** 主窗口 */
  TYPE_MAIN = 0,

  /** 子窗口（跟随主窗） */
  TYPE_SUB = 1,

  /** 系统窗口 */
  TYPE_SYSTEM_ALERT = 2,

  // ... 现有类型 ...

  /** 独立窗口（V2新增） */
  TYPE_STANDALONE = 1500,
}

/**
 * 窗口配置接口
 */
interface WindowConfig {
  /** 窗口类型 */
  windowType?: WindowType;

  /** 窗口名称 */
  name?: string;

  /** 窗口标题 */
  title?: string;

  // ... 其他现有属性 ...

  /**
   * 关联的主窗口ID（仅TYPE_STANDALONE使用）
   * @description 用于资源管理，不影响生命周期
   */
  associatedMainWindowId?: string;
}

/**
 * 窗口类
 */
class Window {
  /**
   * 创建窗口（接口不变，内部根据windowType创建不同Session）
   */
  static createWindow(config: WindowConfig): Promise<Window>;

  /**
   * 创建子窗口（现有接口，保持不变）
   */
  static createSubWindow(name: string, config?: WindowConfig): Promise<Window>;

  /**
   * 显示窗口
   */
  show(): Promise<void>;

  /**
   * 隐藏窗口
   */
  hide(): Promise<void>;

  /**
   * 设置窗口层级
   */
  setZOrder(zOrder: number): Promise<void>;

  // ... 其他现有方法，全部保持不变 ...
}
```

### 3.3 使用示例

#### 3.3.1 创建独立窗口

```typescript
import window from '@ohos.window';

// 方式1：通过createWindow创建独立窗口
const standaloneWindow = await window.createWindow({
  name: 'ToolPanel',
  windowType: window.WindowType.TYPE_STANDALONE,
  title: 'Tool Panel',
  associatedMainWindowId: mainWindow.id  // 可选，用于关联管理
});

// 独立窗口的使用方式与普通窗口完全一致
await standaloneWindow.show();
await standaloneWindow.setZOrder(15);  // 完全自由的层级设置

// 主窗隐藏时，独立窗口保持可见
await mainWindow.hide();
// standaloneWindow 仍然可见！
```

#### 3.3.2 兼容现有代码

```typescript
// 现有代码：创建子窗（行为完全不变）
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
});

// V1方案需要这样：
// await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);

// V2方案：创建独立窗（新API，不影响旧代码）
const standaloneWindow = await window.createWindow({
  name: 'ToolPanel',
  windowType: window.WindowType.TYPE_STANDALONE
});
```

### 3.4 NAPI实现

**文件**: `interfaces/kits/napi/window_runtime/window_napi/js_window.cpp`

```cpp
// 现有的CreateWindow函数，只需增加类型映射

napi_value JsWindow::CreateWindow(napi_env env, napi_callback_info info)
{
    // ... 解析参数 ...

    // 解析windowType
    WindowType windowType = WindowType::WINDOW_TYPE_APP_MAIN_WINDOW;
    if (configObj.has("windowType")) {
        int32_t apiWindowType = configObj.getInt("windowType");
        windowType = static_cast<WindowType>(apiWindowType);
    }

    // 根据windowType创建对应的Session
    // 核心逻辑：SessionManager会根据WindowType创建对应的Session类
    // - WINDOW_TYPE_APP_MAIN_WINDOW → MainSession
    // - WINDOW_TYPE_APP_SUB_WINDOW → SubSession
    // - WINDOW_TYPE_APP_STANDALONE → StandaloneSession (V2新增)

    sptr<WindowSessionProperty> property = new WindowSessionProperty();
    property->SetWindowType(windowType);

    // ... 创建窗口 ...

    return JsWindow::Create(env, window);
}
```

---

## 4. 迁移与兼容性策略

### 4.1 渐进式演进路径

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         V2方案渐进式演进路径                                  │
└─────────────────────────────────────────────────────────────────────────────┘

阶段1: 基础实现（Release 12.0）
  ├── 新增 WindowType::WINDOW_TYPE_APP_STANDALONE
  ├── 实现 StandaloneSession 类
  ├── 修改 SceneSessionManager 的创建逻辑
  └── NAPI接口支持windowType参数

阶段2: 功能完善（Release 12.1）
  ├── 完善独立窗口的生命周期管理
  ├── 增加关联管理API
  ├── 优化z-order管理
  └── 增加事件通知机制

阶段3: 高级特性（Release 13.0）
  ├── 独立窗口的多屏支持
  ├── 独立窗口的持久化
  ├── 独立窗口的动画效果
  └── 性能优化

阶段4: 生态完善（Release 13+）
  ├── 提供最佳实践指南
  ├── 提供迁移工具
  └── 生态应用适配
```

### 4.2 兼容性保证

#### 4.2.1 向后兼容

| 方面 | V1方案 | V2方案 |
|-----|--------|--------|
| **现有代码** | 需要修改调用setAttachmentMode | 完全不需要修改 |
| **默认行为** | 保持STRICT模式 | 保持现有行为 |
| **API变更** | 新增方法，影响接口 | 只增加参数，接口不变 |
| **低版本应用** | 需要处理模式降级 | 自动忽略windowType参数 |

#### 4.2.2 版本兼容矩阵

```
                    │ App API 11  │ App API 12  │ App API 13+
────────────────────┼─────────────┼─────────────┼──────────────
System API 11       │ ✓ 正常      │ ✗ 不支持    │ ✗ 不支持
                    │  (子窗)     │  (降级到子窗)│  (降级到子窗)
────────────────────┼─────────────┼─────────────┼──────────────
System API 12       │ ✓ 正常      │ ✓ 完整支持  │ ✓ 完整支持
                    │  (子窗)     │  (独立窗)   │  (独立窗)
────────────────────┼─────────────┼─────────────┼──────────────
System API 13+      │ ✓ 正常      │ ✓ 完整支持  │ ✓ 完整支持
                    │  (子窗)     │  (独立窗)   │  (独立窗+增强)
```

### 4.3 迁移指南

#### 4.3.1 从现有子窗迁移到独立窗

```typescript
// ===== 旧代码（子窗） =====
const toolPanel = await window.createSubWindow('ToolPanel', {
  name: 'Tool Panel'
});

// ===== 新代码（独立窗） =====
const toolPanel = await window.createWindow({
  name: 'ToolPanel',
  windowType: window.WindowType.TYPE_STANDALONE
});

// ===== 迁移要点 =====
// 1. createSubWindow → createWindow
// 2. 增加windowType参数
// 3. 其他API调用完全不变
```

#### 4.3.2 从V1方案迁移到V2方案

```typescript
// ===== V1方案（未实现） =====
const toolPanel = await window.createSubWindow('ToolPanel');
await toolPanel.setAttachmentMode(WindowAttachmentMode.LOSE);

// ===== V2方案 =====
const toolPanel = await window.createWindow({
  name: 'ToolPanel',
  windowType: window.WindowType.TYPE_STANDALONE
});

// ===== 优势 =====
// 1. 不需要额外的API调用
// 2. 类型在创建时确定，语义更清晰
// 3. 不需要处理运行时模式切换
```

---

## 5. 技术实现要点

### 5.1 核心文件清单

```
window_scene/
├── session/host/
│   ├── include/
│   │   ├── scene_session.h              [基础类，保持不变]
│   │   ├── main_session.h               [保持不变]
│   │   ├── sub_session.h                [保持不变]
│   │   └── standalone_session.h         [NEW] 独立窗口Session
│   └── src/
│       ├── scene_session.cpp            [保持不变]
│       ├── main_session.cpp             [保持不变]
│       ├── sub_session.cpp              [保持不变]
│       └── standalone_session.cpp       [NEW] 独立窗口实现
│
├── session_manager/
│   └── src/
│       └── scene_session_manager.cpp    [修改] 增加StandaloneSession创建分支
│
└── common/
    └── include/
        └── window_session_property.h    [修改] 支持STANDALONE类型

interfaces/
├── innerkits/wm/
│   └── wm_common.h                      [修改] 新增WINDOW_TYPE_APP_STANDALONE
│
└── kits/napi/window_runtime/window_napi/
    ├── js_window.cpp                    [修改] 支持windowType参数
    └── js_window.d.ts                   [修改] 类型定义
```

### 5.2 关键代码修改

#### 5.2.1 wm_common.h - 新增窗口类型

```cpp
// 在WindowType枚举中增加
enum class WindowType : uint32_t {
    // ... 现有类型 ...

    // App Standalone Windows (1500-1599)
    APP_STANDALONE_BASE = 1500,
    WINDOW_TYPE_APP_STANDALONE = APP_STANDALONE_BASE,

    APP_WINDOW_END = 1599,  // 扩展范围

    // ... 后续类型 ...
};
```

#### 5.2.2 SessionHelper - 增加类型判断

```cpp
// window_scene/common/include/session_helper.h

class SessionHelper {
public:
    // 现有方法
    static bool IsMainWindow(WindowType type);
    static bool IsSubWindow(WindowType type);

    // [NEW] 新增方法
    static bool IsStandaloneWindow(WindowType type) {
        return type == WindowType::WINDOW_TYPE_APP_STANDALONE;
    }
};
```

#### 5.2.3 SceneSessionManager - 修改创建逻辑

```cpp
// scene_session_manager.cpp

sptr<SceneSession> SceneSessionManager::CreateSpecificSession(...)
{
    // ... 参数解析 ...

    sptr<SceneSession> sceneSession = nullptr;

    // [NEW] 优先检查独立窗口
    if (property != nullptr && SessionHelper::IsStandaloneWindow(property->GetWindowType())) {
        sceneSession = new StandaloneSession(sessionInfo, sessionStage, property, callback);
        TLOGI(WmsLogInfo::DEFAULT, "Create StandaloneSession");
    }
    // 主窗（现有逻辑）
    else if (property == nullptr && SessionHelper::IsMainWindow(...)) {
        sceneSession = new MainSession(sessionInfo, sessionStage, property, callback);
    }
    // 子窗（现有逻辑）
    else if (property != nullptr && SessionHelper::IsSubWindow(...)) {
        sceneSession = new SubSession(sessionInfo, sessionStage, property, callback);
    }
    // ... 其他类型 ...

    return sceneSession;
}
```

#### 5.2.4 StandaloneSession - 核心实现

```cpp
// standalone_session.cpp

WSError StandaloneSession::Show(sptr<WindowSessionProperty> property)
{
    // 独立窗口：无需检查父窗状态
    // 直接调用基类实现
    return SceneSession::Show(property);
}

WSError StandaloneSession::SetZOrder(uint32_t zOrder)
{
    // 独立窗口：完全自由的z-order设置
    return SceneSession::SetZOrder(zOrder);
}

void StandaloneSession::SetAssociatedMainSession(const sptr<SceneSession>& mainSession)
{
    associatedMainSession_ = mainSession;
    TLOGI(WmsLogInfo::DEFAULT, "StandaloneSession: associated with main session");
}
```

### 5.3 编译配置

**文件**: `window_scene/session/host/BUILD.gn`

```python
ohos_shared_library("window_scene_session_host") {
  sources = [
    "src/scene_session.cpp",
    "src/main_session.cpp",
    "src/sub_session.cpp",
    "src/standalone_session.cpp",  # [NEW] 新增源文件
    # ... 其他文件 ...
  ]

  include_dirs = [
    "include",
    # ... 其他目录 ...
  ]

  # ... 其他配置 ...
}
```

---

## 6. 测试方案

### 6.1 功能测试用例

#### 6.1.1 基础功能测试

| 测试项 | 测试步骤 | 预期结果 |
|-------|---------|---------|
| 创建独立窗口 | 调用createWindow({windowType: TYPE_STANDALONE}) | 成功创建，类型为StandaloneSession |
| 显示独立窗口 | 调用show() | 成功显示 |
| 隐藏独立窗口 | 调用hide() | 成功隐藏 |
| 销毁独立窗口 | 调用destroy() | 成功销毁 |

#### 6.1.2 生命周期测试

| 测试项 | 测试步骤 | 预期结果 |
|-------|---------|---------|
| 主窗隐藏时 | 1. 创建主窗和独立窗<br>2. 隐藏主窗 | 独立窗保持可见 |
| 主窗销毁时 | 1. 创建主窗和独立窗<br>2. 销毁主窗 | 独立窗跟随销毁（可配置） |
| 独立窗独立销毁 | 1. 创建主窗和独立窗<br>2. 销毁独立窗 | 主窗不受影响 |

#### 6.1.3 层级测试

| 测试项 | 测试步骤 | 预期结果 |
|-------|---------|---------|
| 设置低层级 | 创建独立窗，设置z-order=5（主窗=10） | 成功，独立窗在主窗之下 |
| 设置高层级 | 创建独立窗，设置z-order=15（主窗=10） | 成功，独立窗在主窗之上 |
| 层级切换 | 多次调用setZOrder() | 每次都成功，层级正确变化 |

### 6.2 兼容性测试

#### 6.2.1 向后兼容

| 测试项 | 测试内容 | 预期结果 |
|-------|---------|---------|
| 旧版应用 | API 11应用创建子窗 | 行为不变，使用SubSession |
| 缺少参数 | 创建窗口时不传windowType | 默认为主窗或子窗 |
| 未知类型 | 传入未定义的windowType | 降级为默认类型 |

#### 6.2.2 多版本测试

```
测试矩阵：
┌─────────────┬──────────────┬──────────────┬──────────────┐
│             │ System API 11│ System API 12│ System API 13│
├─────────────┼──────────────┼──────────────┼──────────────┤
│ App API 11  │ 子窗正常      │ 子窗正常      │ 子窗正常      │
│ App API 12  │ N/A          │ 独立窗支持    │ 独立窗支持    │
│ App API 13  │ N/A          │ N/A          │ 独立窗+增强   │
└─────────────┴──────────────┴──────────────┴──────────────┘
```

### 6.3 性能测试

| 测试项 | 测试内容 | 性能指标 |
|-------|---------|---------|
| 创建性能 | 创建100个独立窗口 | < 500ms |
| 显示性能 | 显示/隐藏1000次 | < 100ms/次 |
| 内存占用 | 10个独立窗口 | < 50MB |
| 层级切换 | 设置z-order 1000次 | < 50ms/次 |

---

## 7. 风险评估与缓解

### 7.1 技术风险

| 风险 | 影响 | 概率 | 缓解措施 |
|-----|------|------|---------|
| 新Session类引入bug | 高 | 中 | 充分单元测试，代码审查 |
| 窗口类型冲突 | 中 | 低 | 使用未占用编号范围(1500-1599) |
| 性能下降 | 中 | 低 | 性能测试，优化关键路径 |
| 兼容性问题 | 高 | 中 | 多版本测试，降级策略 |

### 7.2 生态风险

| 风险 | 影响 | 概率 | 缓解措施 |
|-----|------|------|---------|
| 开发者混淆 | 中 | 中 | 清晰文档，示例代码 |
| 滥用独立窗口 | 高 | 中 | 权限控制，数量限制 |
| 生态碎片化 | 高 | 低 | 渐进式发布，保持兼容 |

### 7.3 缓解措施详情

#### 7.3.1 数量限制

```cpp
// standalone_session.cpp

WSError StandaloneSession::Show(sptr<WindowSessionProperty> property)
{
    // 检查独立窗口数量
    auto sessionManager = GetSessionManager();
    int32_t standaloneCount = sessionManager->GetStandaloneSessionCount();
    if (standaloneCount >= MAX_STANDALONE_COUNT) {  // 限制为10个
        TLOGE(WmsLogInfo::DEFAULT, "Too many standalone windows");
        return WSError::WS_ERROR_INVALID_OPERATION;
    }

    return SceneSession::Show(property);
}
```

#### 7.3.2 权限控制

```cpp
// standalone_session.cpp

WSError StandaloneSession::Show(sptr<WindowSessionProperty> property)
{
    // 检查应用权限
    if (!HasStandaloneWindowPermission()) {
        TLOGE(WmsLogInfo::DEFAULT, "No permission for standalone window");
        return WSError::WS_ERROR_NO_PERMISSION;
    }

    return SceneSession::Show(property);
}
```

---

## 8. V1 vs V2 对比

### 8.1 核心差异

| 维度 | V1方案 | V2方案 |
|-----|--------|--------|
| **设计思想** | 在现有窗口类型上增加运行时属性 | 新增独立的窗口类型 |
| **实现方式** | WindowAttachmentMode枚举 | TYPE_APP_STANDALONE窗口类型 |
| **Session类** | 修改SubSession | 新增StandaloneSession |
| **接口变更** | 新增setAttachmentMode()等方法 | 只增加windowType参数 |
| **代码侵入** | 高（修改现有类） | 低（新增独立类） |
| **兼容性** | 需要处理模式切换 | 完全向后兼容 |
| **类型安全** | 运行时检查 | 编译期类型检查 |
| **语义清晰度** | 中（属性模式） | 高（类型模式） |

### 8.2 代码对比

#### 8.2.1 JS API使用

```typescript
// ===== V1方案 =====
const toolPanel = await window.createSubWindow('ToolPanel');
await toolPanel.setAttachmentMode(WindowAttachmentMode.LOSE);

// ===== V2方案 =====
const toolPanel = await window.createWindow({
  name: 'ToolPanel',
  windowType: window.WindowType.TYPE_STANDALONE
});
```

#### 8.2.2 C++实现

```cpp
// ===== V1方案：修改SubSession =====
WSError SubSession::Show(sptr<WindowSessionProperty> property)
{
    if (attachmentMode_ == WindowAttachmentMode::STRICT) {
        // 检查父窗状态
        if (parentSession && !parentSession->IsVisible()) {
            return WSError::WS_ERROR_INVALID_OPERATION;
        }
    }
    // LOOSE/INDEPENDENT模式：不检查
    return SceneSession::Show(property);
}

// ===== V2方案：新增StandaloneSession =====
WSError StandaloneSession::Show(sptr<WindowSessionProperty> property)
{
    // 独立窗口：无需任何检查
    return SceneSession::Show(property);
}
```

### 8.3 优缺点分析

#### V1方案

**优点**：
- 统一的子窗概念
- 运行时灵活切换

**缺点**：
- 修改现有代码，风险高
- 状态管理复杂
- 接口变更影响兼容性
- 语义不清晰

#### V2方案

**优点**：
- 新增独立类，不影响现有代码
- 类型语义清晰
- 接口稳定，兼容性好
- 易于理解和维护

**缺点**：
- 增加一个新的窗口类型
- 需要开发者理解不同类型的差异

---

## 9. 实施路线图

### 9.1 分阶段实施

#### Phase 1: 基础实现（4周）

**目标**：实现基本的独立窗口功能

- [ ] 新增`WINDOW_TYPE_APP_STANDALONE`枚举
- [ ] 实现`StandaloneSession`类
- [ ] 修改`SceneSessionManager`创建逻辑
- [ ] NAPI接口支持`windowType`参数
- [ ] 单元测试覆盖

#### Phase 2: 功能完善（3周）

**目标**：完善独立窗口的生命周期和关联管理

- [ ] 实现关联管理API
- [ ] 主窗销毁时的处理逻辑
- [ ] 数量和权限限制
- [ ] 事件通知机制
- [ ] 集成测试

#### Phase 3: 测试与优化（2周）

**目标**：充分测试，优化性能

- [ ] 兼容性测试
- [ ] 性能测试
- [ ] 稳定性测试
- [ ] 性能优化
- [ ] 文档编写

#### Phase 4: 生态建设（持续）

**目标**：完善生态，推广使用

- [ ] 开发者指南
- [ ] 最佳实践
- [ ] 示例代码
- [ ] 迁移工具
- [ ] 生态应用适配

### 9.2 里程碑

```
┌─────────────────────────────────────────────────────────────────────┐
│  M1: 基础功能完成     │  M2: 功能完善       │  M3: 发布准备         │
│  ─────────────────   │  ────────────────   │  ─────────────────    │
│  - 独立窗口可创建    │  - 生命周期完善     │  - 测试通过           │
│  - 显示/隐藏正常     │  - 层级管理完善     │  - 文档齐全           │
│  - 基本测试通过      │  - 兼容性验证       │  - 准备发布           │
│                      │                      │                      │
│  Week 4              │  Week 7              │  Week 9               │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 10. 总结

### 10.1 V2方案核心价值

1. **类型安全**
   - 通过窗口类型在编译期确定行为
   - 避免运行时状态判断

2. **接口稳定**
   - JS接口完全不变
   - 通过参数扩展，向后兼容

3. **代码隔离**
   - 新增独立类，不影响现有代码
   - 降低回归风险

4. **语义清晰**
   - 独立窗口是一种固有的窗口类型
   - 开发者易于理解和使用

5. **平滑演进**
   - 渐进式实现，逐步完善
   - 生态应用可以按需迁移

### 10.2 技术亮点

| 亮点 | 说明 |
|-----|------|
| **类型设计** | 通过窗口类型而非运行时属性来表达语义 |
| **类继承** | 新增StandaloneSession，保持现有类不变 |
| **接口兼容** | JS接口保持稳定，通过参数扩展 |
| **生命周期** | 真正独立的窗口生命周期，不受主窗影响 |
| **层级管理** | 完全自由的z-order设置 |

### 10.3 与PC生态的契合

V2方案完美满足PC生态对独立窗口的需求：

| PC需求 | V2实现 |
|-------|--------|
| 主窗最小化时子窗独立显示 | ✓ 独立窗口生命周期独立 |
| 子窗与主窗同层级混排 | ✓ 完全自由的z-order管理 |
| 工具面板独立显示 | ✓ TYPE_APP_STANDALONE类型 |
| 平滑演进 | ✓ 渐进式实施，向后兼容 |

### 10.4 后续展望

基于V2方案，未来可以扩展：

1. **多屏支持**：独立窗口可以在不同屏幕显示
2. **持久化**：独立窗口状态可以保存和恢复
3. **高级布局**：提供更丰富的布局选项
4. **动画效果**：独立的窗口动画系统
5. **性能优化**：针对独立窗口的特殊优化

---

## 附录

### A. 窗口类型完整列表

```cpp
enum class WindowType : uint32_t {
    // App Main Windows (1-999)
    APP_WINDOW_BASE = 1,
    WINDOW_TYPE_APP_MAIN_WINDOW = APP_WINDOW_BASE,

    // App Sub Windows (1000-1499)
    APP_SUB_WINDOW_BASE = 1000,
    WINDOW_TYPE_MEDIA = APP_SUB_WINDOW_BASE,
    WINDOW_TYPE_APP_SUB_WINDOW,
    WINDOW_TYPE_APP_COMPONENT,

    // App Standalone Windows (1500-1599) [V2 NEW]
    APP_STANDALONE_BASE = 1500,
    WINDOW_TYPE_APP_STANDALONE = APP_STANDALONE_BASE,

    // System Windows (2000+)
    SYSTEM_WINDOW_BASE = 2000,
    // ...
};
```

### B. API变更清单

#### 新增API
- `WindowType.TYPE_STANDALONE`
- `WindowConfig.windowType`
- `WindowConfig.associatedMainWindowId`

#### 修改API
- `window.createWindow(config)` - 支持windowType参数

#### 保持不变
- 所有现有Window方法
- `window.createSubWindow()`
- 所有现有WindowType值

### C. 参考资料

- [V1架构设计文档](./independent_subwindow_design.md)
- [窗口管理器代码结构](../code_structure.md)
- [PC生态需求文档](../requirements/pc_ecology.md)

---

**文档版本**: v2.0
**创建日期**: 2026-02-06
**作者**: Window Manager Team
**状态**: 设计评审中
