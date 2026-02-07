# 子窗独立显示 - API参考与迁移指南

## 1. API参考手册

### 1.1 C++ Native API

#### 1.1.1 枚举类型

```cpp
/**
 * @brief 窗口依附模式
 * @details 定义子窗口相对于主窗口的依附程度
 */
enum class WindowAttachmentMode : uint32_t {
    /** 严格依附模式（默认） */
    STRICT = 0,

    /** 松散依附模式 */
    LOOSE = 1,

    /** 独立模式（需要特殊权限） */
    INDEPENDENT = 2
};
```

#### 1.1.2 SceneSession类

```cpp
class SceneSession : public Session {
public:
    /**
     * @brief 设置窗口依附模式
     * @param mode 目标依附模式
     * @return WSError
     *   - WS_OK: 成功
     *   - WS_ERROR_INVALID_PERMISSION: 权限不足（INDEPENDENT模式）
     *   - WS_ERROR_INVALID_OPERATION: 不允许的模式切换
     *
     * @code
     * auto ret = session->SetAttachmentMode(WindowAttachmentMode::LOOSE);
     * if (ret == WSError::WS_OK) {
     *     // 模式设置成功
     * }
     * @endcode
     *
     * @note 只能从STRICT切换到LOOSE，不能反向切换
     * @note INDEPENDENT模式需要系统级权限
     * @since 12
     */
    virtual WSError SetAttachmentMode(WindowAttachmentMode mode);

    /**
     * @brief 获取当前窗口依附模式
     * @return WindowAttachmentMode 当前模式
     *
     * @code
     * auto mode = session->GetAttachmentMode();
     * if (mode == WindowAttachmentMode::LOOSE) {
     *     // 当前是松散依附模式
     * }
     * @endcode
     * @since 12
     */
    virtual WindowAttachmentMode GetAttachmentMode() const;

    /**
     * @brief 检查窗口是否可以独立显示
     * @return true-可以独立显示, false-必须跟随父窗口
     *
     * @code
     * if (session->CanShowIndependently()) {
     *     // 可以在父窗口隐藏时独立显示
     * }
     * @endcode
     * @since 12
     */
    virtual bool CanShowIndependently() const;

    /**
     * @brief 处理父窗口隐藏事件
     * @note 由MainSession在隐藏时自动调用
     * @since 12
     */
    virtual void HandleParentHidden();

    /**
     * @brief 处理父窗口显示事件
     * @note 由MainSession在显示时自动调用
     * @since 12
     */
    virtual void HandleParentShown();

protected:
    /**
     * @brief 检查是否有使用INDEPENDENT模式的权限
     * @return true-有权限, false-无权限
     * @since 12
     */
    virtual bool CheckIndependentPermission() const;
};
```

#### 1.1.3 SubSession类

```cpp
class SubSession : public SceneSession {
public:
    /**
     * @brief 显示子窗口
     * @param property 窗口属性
     * @return WSError
     *
     * @note STRICT模式：父窗口隐藏时无法显示
     * @note LOOSE/INDEPENDENT模式：可独立显示
     * @since 12
     */
    WSError Show(sptr<WindowSessionProperty> property) override;

    /**
     * @brief 隐藏子窗口
     * @return WSError
     * @since 12
     */
    WSError Hide() override;

    /**
     * @brief 设置独立的z-order
     * @param zOrder z-order值
     * @return WSError
     *   - WS_OK: 成功
     *   - WS_ERROR_INVALID_OPERATION: 不允许的操作（STRICT模式）
     *
     * @code
     * auto ret = subSession->SetIndependentZOrder(5);
     * if (ret == WSError::WS_OK) {
     *     // z-order设置成功
     * }
     * @endcode
     *
     * @note 仅LOOSE/INDEPENDENT模式有效
     * @note STRICT模式调用会返回WS_ERROR_INVALID_OPERATION
     * @since 12
     */
    WSError SetIndependentZOrder(uint32_t zOrder);

    /**
     * @brief 获取独立的z-order
     * @return z-order值，0表示未设置
     *
     * @code
     * uint32_t zOrder = subSession->GetIndependentZOrder();
     * if (zOrder != 0) {
     *     // 已设置独立z-order
     * }
     * @endcode
     * @since 12
     */
    uint32_t GetIndependentZOrder() const;

    /**
     * @brief 检查是否可以独立显示
     * @return true-LOOSE/INDEPENDENT模式, false-STRICT模式
     * @since 12
     */
    bool CanShowIndependently() const override;
};
```

#### 1.1.4 MainSession类

```cpp
class MainSession : public SceneSession {
public:
    /**
     * @brief 主窗口进入后台
     * @param isFromClient 是否来自客户端调用
     * @param identityToken 身份令牌
     * @return WSError
     *
     * @note 会通知所有子窗口处理父窗口隐藏事件
     * @note STRICT模式子窗跟随隐藏
     * @note LOOSE/INDEPENDENT模式子窗保持可见
     * @since 12
     */
    WSError Background(bool isFromClient = false,
                      const std::string& identityToken = "") override;

    /**
     * @brief 获取所有独立显示的子窗口
     * @return 子窗口列表
     *
     * @code
     * auto independentSubWindows = mainSession->GetIndependentSubSessions();
     * for (auto& sub : independentSubWindows) {
     *     // 处理独立子窗口
     * }
     * @endcode
     * @since 12
     */
    std::vector<sptr<SceneSession>> GetIndependentSubSessions() const;

    /**
     * @brief 获取严格依附的子窗口
     * @return 子窗口列表
     * @since 12
     */
    std::vector<sptr<SceneSession>> GetStrictSubSessions() const;
};
```

#### 1.1.5 WindowSessionProperty类

```cpp
class WindowSessionProperty : public Parcelable {
public:
    /**
     * @brief 设置窗口依附模式
     * @param mode 依附模式
     *
     * @code
     * auto property = new WindowSessionProperty();
     * property->SetAttachmentMode(WindowAttachmentMode::LOOSE);
     * @endcode
     * @since 12
     */
    void SetAttachmentMode(WindowAttachmentMode mode);

    /**
     * @brief 获取窗口依附模式
     * @return WindowAttachmentMode
     * @since 12
     */
    WindowAttachmentMode GetAttachmentMode() const;
};
```

### 1.2 TypeScript/JS API

#### 1.2.1 枚举定义

```typescript
/**
 * 窗口依附模式枚举
 * @since 12
 */
enum WindowAttachmentMode {
  /** 严格依附模式（默认） */
  STRICT = 0,

  /** 松散依附模式 */
  LOOSE = 1,

  /** 独立模式（需要特殊权限） */
  INDEPENDENT = 2
}
```

#### 1.2.2 Window接口扩展

```typescript
/**
 * 窗口接口
 * @since 9
 */
interface Window {
  // ========== 现有方法（保持兼容） ==========

  /**
   * 显示窗口
   * @since 9
   */
  show(callback: AsyncCallback<void>): void;
  show(): Promise<void>;

  /**
   * 隐藏窗口
   * @since 9
   */
  hide(callback: AsyncCallback<void>): void;
  hide(): Promise<void>;

  // ========== 新增方法（API 12+） ==========

  /**
   * 设置窗口依附模式
   * @param mode 依附模式
   * @returns Promise<void>
   *
   * @example
   * ```typescript
   * await window.setAttachmentMode(WindowAttachmentMode.LOOSE);
   * ```
   * @since 12
   */
  setAttachmentMode(mode: WindowAttachmentMode): Promise<void>;

  /**
   * 设置窗口依附模式（回调版本）
   * @param mode 依附模式
   * @param callback 回调函数
   *
   * @example
   * ```typescript
   * window.setAttachmentMode(WindowAttachmentMode.LOOSE, (err) => {
   *   if (err.code === 0) {
   *     console.log('Mode set successfully');
   *   }
   * });
   * ```
   * @since 12
   */
  setAttachmentMode(mode: WindowAttachmentMode, callback: AsyncCallback<void>): void;

  /**
   * 获取窗口依附模式
   * @returns WindowAttachmentMode
   *
   * @example
   * ```typescript
   * const mode = window.getAttachmentMode();
   * if (mode === WindowAttachmentMode.LOOSE) {
   *   console.log('This is a LOOSE mode window');
   * }
   * ```
   * @since 12
   */
  getAttachmentMode(): WindowAttachmentMode;

  /**
   * 设置独立的z-order层级
   * @param zOrder z-order值
   * @returns Promise<void>
   *
   * @example
   * ```typescript
   * // 仅LOOSE/INDEPENDENT模式有效
   * await window.setIndependentZOrder(5);
   * ```
   * @since 12
   */
  setIndependentZOrder(zOrder: number): Promise<void>;

  /**
   * 设置独立的z-order层级（回调版本）
   * @param zOrder z-order值
   * @param callback 回调函数
   * @since 12
   */
  setIndependentZOrder(zOrder: number, callback: AsyncCallback<void>): void;

  /**
   * 检查是否可以独立显示
   * @returns boolean
   *
   * @example
   * ```typescript
   * if (window.canShowIndependently()) {
   *   console.log('This window can show independently');
   * }
   * ```
   * @since 12
   */
  canShowIndependently(): boolean;
}
```

#### 1.2.3 WindowConfig接口扩展

```typescript
/**
 * 窗口配置接口
 * @since 9
 */
interface WindowConfig {
  // ========== 现有属性（保持兼容） ==========
  name?: string;
  windowType?: WindowType;
  area?: [number, number, number, number];

  // ========== 新增属性（API 12+） ==========

  /**
   * 窗口依附模式
   * @default WindowAttachmentMode.STRICT
   *
   * @example
   * ```typescript
   * const config: WindowConfig = {
   *   name: 'myWindow',
   *   attachmentMode: WindowAttachmentMode.LOOSE
   * };
   * ```
   * @since 12
   */
  attachmentMode?: WindowAttachmentMode;

  /**
   * 是否允许独立显示
   * @default false
   *
   * @example
   * ```typescript
   * const config: WindowConfig = {
   *   name: 'myWindow',
   *   allowIndependentShow: true
   * };
   * ```
   * @since 12
   */
  allowIndependentShow?: boolean;

  /**
   * 独立z-order值
   * @since 12
   */
  independentZOrder?: number;
}
```

### 1.3 错误码

```cpp
/**
 * @brief 窗口管理错误码扩展
 */
enum class WMError : int32_t {
    // ... 现有错误码 ...

    /**
     * @brief 无权限使用INDEPENDENT模式
     * @since 12
     */
    WM_ERROR_NO_PERMISSION_FOR_INDEPENDENT_MODE = 5001,

    /**
     * @brief 不允许的模式切换
     * @since 12
     */
    WM_ERROR_INVALID_MODE_SWITCH = 5002,

    /**
     * @brief 独立子窗数量超限
     * @since 12
     */
    WM_ERROR_TOO_MANY_INDEPENDENT_SUBWINDOWS = 5003,

    /**
     * @brief 不支持的操作（当前模式）
     * @since 12
     */
    WM_ERROR_OPERATION_NOT_SUPPORTED_IN_MODE = 5004
};
```

## 2. 迁移指南

### 2.1 从API 11迁移到API 12

#### 2.1.1 概述

API 12引入了窗口依附模式功能，允许子窗在主窗隐藏时保持显示。这是一个**向后兼容**的更新，现有代码无需修改即可继续工作。

#### 2.1.2 默认行为（无需修改）

**现有代码（API 11）**：
```typescript
import window from '@ohos.window';

// 创建子窗口（默认行为）
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
});

// 主窗隐藏时，子窗自动隐藏（STRICT模式，默认行为）
await mainWindow.hide();
// 子窗也会隐藏
```

**迁移后（API 12）**：
```typescript
import window from '@ohos.window';

// 代码完全相同，默认行为保持不变
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
  // attachmentMode 默认为 WindowAttachmentMode.STRICT
});

await mainWindow.hide();
// 子窗仍然跟随隐藏（向后兼容）
```

#### 2.1.3 启用LOOSE模式（新功能）

**场景**：需要子窗在主窗隐藏时保持显示

```typescript
import window from '@ohos.window';

// 方式1：创建时指定模式
const subWindow = await window.createSubWindow('toolPanel', {
  name: 'Tool Panel',
  attachmentMode: WindowAttachmentMode.LOOSE  // 新增配置
});

// 方式2：运行时切换模式
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
});

// 运行时切换到LOOSE模式
await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);

// 现在主窗隐藏时，子窗保持可见
await mainWindow.hide();
// 子窗仍然可见！
```

### 2.2 使用场景示例

#### 2.2.1 场景1：PC工具应用

**需求**：
- 主窗是文档编辑器
- 工具面板是子窗
- 用户最小化主窗时，工具面板保持显示以便快速访问

**实现**：
```typescript
import window from '@ohos.window';

class DocumentEditor {
  private mainWindow: window.Window;
  private toolPanel: window.Window;

  async initialize() {
    // 创建主窗
    this.mainWindow = await window.createWindow('documentEditor', {
      name: 'Document Editor',
      windowType: window.WindowType.TYPE_APP_MAIN_WINDOW
    });

    // 创建LOOSE模式的工具面板
    this.toolPanel = await window.createSubWindow('toolPanel', {
      name: 'Tool Panel',
      attachmentMode: WindowAttachmentMode.LOOSE  // 关键配置
    });

    await this.mainWindow.show();
    await this.toolPanel.show();
  }

  async minimizeMainWindow() {
    // 最小化主窗
    await this.mainWindow.hide();

    // 工具面板保持可见！
    console.log('Tool panel is still visible');
  }

  async restoreMainWindow() {
    // 恢复主窗
    await this.mainWindow.show();
  }
}
```

#### 2.2.2 场景2：绘图应用

**需求**：
- 主窗是画布
- 多个子窗（工具栏、图层面板、颜色面板）
- 子窗可以独立管理z-order
- 主窗隐藏时，子窗继续显示

**实现**：
```typescript
import window from '@ohos.window';

class DrawingApp {
  private canvasWindow: window.Window;
  private toolBar: window.Window;
  private layerPanel: window.Window;
  private colorPanel: window.Window;

  async initialize() {
    // 创建主窗（画布）
    this.canvasWindow = await window.createWindow('canvas', {
      name: 'Canvas',
      windowType: window.WindowType.TYPE_APP_MAIN_WINDOW
    });

    // 创建LOOSE模式的工具栏
    this.toolBar = await window.createSubWindow('toolBar', {
      name: 'Tool Bar',
      attachmentMode: WindowAttachmentMode.LOOSE
    });

    // 创建LOOSE模式的图层面板
    this.layerPanel = await window.createSubWindow('layerPanel', {
      name: 'Layer Panel',
      attachmentMode: WindowAttachmentMode.LOOSE
    });

    // 创建LOOSE模式的颜色面板
    this.colorPanel = await window.createSubWindow('colorPanel', {
      name: 'Color Panel',
      attachmentMode: WindowAttachmentMode.LOOSE
    });

    // 设置独立的z-order
    await this.toolBar.setIndependentZOrder(10);
    await this.layerPanel.setIndependentZOrder(9);
    await this.colorPanel.setIndependentZOrder(8);

    // 显示所有窗口
    await this.canvasWindow.show();
    await this.toolBar.show();
    await this.layerPanel.show();
    await this.colorPanel.show();
  }

  async bringLayerPanelToFront() {
    // 提升图层面板的z-order
    await this.layerPanel.setIndependentZOrder(11);
  }

  async minimizeCanvas() {
    // 最小化画布，工具面板继续显示
    await this.canvasWindow.hide();
  }
}
```

#### 2.2.3 场景3：对话框（保持STRICT模式）

**需求**：
- 模态对话框必须跟随主窗
- 主窗隐藏时对话框也应该隐藏

**实现**：
```typescript
import window from '@ohos.window';

class AppWithDialog {
  private mainWindow: window.Window;
  private dialog: window.Window;

  async showConfirmDialog() {
    // 创建对话框（默认STRICT模式）
    this.dialog = await window.createSubWindow('confirmDialog', {
      name: 'Confirm Dialog',
      // 不指定attachmentMode，默认为STRICT
    });

    await this.dialog.show();

    // 用户点击主窗最小化
    await this.mainWindow.hide();
    // 对话框自动跟随隐藏
  }
}
```

#### 2.2.4 场景4：混合模式应用

**需求**：
- 有些子窗需要跟随主窗（对话框）
- 有些子窗需要独立显示（工具面板）

**实现**：
```typescript
import window from '@ohos.window';

class MixedModeApp {
  private mainWindow: window.Window;
  private toolPanel: window.Window;        // LOOSE模式
  private settingsDialog: window.Window;   // STRICT模式

  async initialize() {
    this.mainWindow = await window.createWindow('main', {
      name: 'Main Window'
    });

    // LOOSE模式的工具面板
    this.toolPanel = await window.createSubWindow('toolPanel', {
      name: 'Tool Panel',
      attachmentMode: WindowAttachmentMode.LOOSE
    });

    // STRICT模式的设置对话框
    this.settingsDialog = await window.createSubWindow('settings', {
      name: 'Settings',
      // 不指定attachmentMode，默认为STRICT
    });

    await this.mainWindow.show();
    await this.toolPanel.show();
  }

  async showSettings() {
    await this.settingsDialog.show();
  }

  async minimizeMain() {
    await this.mainWindow.hide();
    // 工具面板保持可见
    // 设置对话框被隐藏
  }
}
```

### 2.3 最佳实践

#### 2.3.1 何时使用LOOSE模式

**适合使用LOOSE模式的场景**：
- 工具面板、辅助窗口
- 需要频繁切换的应用
- PC生产力应用
- 用户可能需要同时访问多个窗口的场景

**示例**：
```typescript
// ✅ 推荐：工具面板使用LOOSE模式
const toolPanel = await window.createSubWindow('toolPanel', {
  name: 'Tool Panel',
  attachmentMode: WindowAttachmentMode.LOOSE
});
```

#### 2.3.2 何时保持STRICT模式

**适合保持STRICT模式的场景**：
- 模态对话框
- 临时弹窗
- 与主窗紧密关联的子窗
- 逻辑上不应该独立存在的窗口

**示例**：
```typescript
// ✅ 推荐：对话框保持STRICT模式（默认）
const dialog = await window.createSubWindow('dialog', {
  name: 'Dialog'
  // 不指定attachmentMode，使用默认的STRICT模式
});
```

#### 2.3.3 模式切换注意事项

**规则**：
- 只能从STRICT切换到LOOSE
- 不能从LOOSE切换回STRICT
- INDEPENDENT模式需要特殊权限

**示例**：
```typescript
// ✅ 允许：从STRICT切换到LOOSE
await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);

// ❌ 不允许：从LOOSE切换回STRICT
await subWindow.setAttachmentMode(WindowAttachmentMode.STRICT);
// 抛出异常：WM_ERROR_INVALID_MODE_SWITCH

// ✅ 允许：从LOOSE切换到INDEPENDENT（如果有权限）
if (hasSystemPermission()) {
  await subWindow.setAttachmentMode(WindowAttachmentMode.INDEPENDENT);
}
```

#### 2.3.4 资源管理

**建议**：
- LOOSE模式子窗数量不宜过多
- 不再使用时及时销毁
- 注意内存占用

**示例**：
```typescript
class WindowManager {
  private subWindows: window.Window[] = [];

  async createLooseSubWindow(name: string): Promise<window.Window> {
    // 检查数量限制
    if (this.subWindows.length >= 10) {
      throw new Error('Too many sub windows');
    }

    const subWindow = await window.createSubWindow(name, {
      name: name,
      attachmentMode: WindowAttachmentMode.LOOSE
    });

    this.subWindows.push(subWindow);
    return subWindow;
  }

  async destroySubWindow(subWindow: window.Window) {
    await subWindow.destroy();
    this.subWindows = this.subWindows.filter(w => w !== subWindow);
  }

  async destroyAll() {
    await Promise.all(this.subWindows.map(w => w.destroy()));
    this.subWindows = [];
  }
}
```

### 2.4 常见问题

#### 2.4.1 Q: 如何判断当前是否可以独立显示？

```typescript
const canShow = window.canShowIndependently();
if (canShow) {
  console.log('This window can show independently');
} else {
  console.log('This window follows parent window');
}
```

#### 2.4.2 Q: LOOSE模式的子窗会占用额外资源吗？

答：会占用少量额外资源（主要是状态管理），但影响很小。建议：
- 限制LOOSE模式子窗数量在10个以内
- 不使用时及时销毁
- 避免频繁创建和销毁

#### 2.4.3 Q: 如何在运行时动态切换模式？

```typescript
// 创建时使用默认模式
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'My Sub Window'
});

// 稍后根据用户需求切换到LOOSE模式
if (userRequestedIndependent) {
  await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);
}
```

#### 2.4.4 Q: 主窗销毁时，LOOSE模式子窗会怎样？

答：无论什么模式，主窗销毁时所有子窗都会被销毁。这是不可协商的，用于保证资源正确释放。

```typescript
await mainWindow.destroy();
// 所有子窗（STRICT/LOOSE/INDEPENDENT）都会被销毁
```

#### 2.4.5 Q: 如何获取所有独立显示的子窗？

```typescript
const mainSession = getMainSession(); // 获取MainSession实例
const independentSubWindows = mainSession.GetIndependentSubSessions();

for (const subWindow of independentSubWindows) {
  console.log('Independent sub window:', subWindow->GetWindowName());
}
```

### 2.5 版本兼容性

#### 2.5.1 API版本检查

```typescript
function checkIndependentSupport(): boolean {
  // 方式1：检查API版本
  const apiVersion = parseFloat(requireVersion().toString());
  if (apiVersion < 12) {
    console.log('Independent subwindow not supported');
    return false;
  }

  // 方式2：检查API是否存在
  if (typeof window.setAttachmentMode !== 'function') {
    console.log('Independent subwindow not supported');
    return false;
  }

  return true;
}

// 使用示例
if (checkIndependentSupport()) {
  await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);
} else {
  console.log('Falling back to STRICT mode');
}
```

#### 2.5.2 降级策略

```typescript
async function createLooseSubWindow(name: string): Promise<window.Window> {
  try {
    // 尝试创建LOOSE模式子窗
    const subWindow = await window.createSubWindow(name, {
      name: name,
      attachmentMode: WindowAttachmentMode.LOOSE
    });
    return subWindow;
  } catch (error) {
    if (error.code === WM_ERROR_INVALID_OPERATION) {
      // 不支持LOOSE模式，降级为默认模式
      console.log('LOOSE mode not supported, using STRICT mode');
      return await window.createSubWindow(name, {
        name: name
        // 不指定attachmentMode，使用默认的STRICT模式
      });
    }
    throw error;
  }
}
```

---

*文档版本: v1.0*
*创建日期: 2026-02-04*
*作者: Window Manager Team*
