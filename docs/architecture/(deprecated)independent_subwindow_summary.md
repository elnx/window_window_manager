# PC生态子窗独立显示 - 架构设计总结

## 📋 文档索引

本架构设计方案包含以下文档：

1. **[独立子窗设计文档](./independent_subwindow_design.md)** - 主设计文档
   - 问题背景分析
   - 架构设计方案
   - 核心概念设计
   - 类图和修改点
   - 规格约束
   - 风险分析

2. **[序列图和详细技术规范](./independent_subwindow_sequence.md)** - 技术实现细节
   - 关键场景序列图
   - 详细技术规范
   - 核心类接口定义
   - 实现细节
   - 测试用例规范
   - 性能优化要点

3. **[API参考与迁移指南](./independent_subwindow_api.md)** - 开发者指南
   - 完整API参考（C++/TypeScript）
   - 迁移指南
   - 使用场景示例
   - 最佳实践
   - 常见问题解答

## 🎯 核心设计理念

### 1. 核心概念：窗口依附模式

引入**窗口依附模式（Window Attachment Mode）**概念，将子窗对主窗的依附程度分为三个层次：

```
┌─────────────────────────────────────────────────────────────┐
│                    窗口依附模式层级                          │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  STRICT（严格依附）─────────── 默认行为                     │
│  ├─ 主窗隐藏 → 子窗隐藏                                     │
│  ├─ 层级固定：子窗 > 主窗                                   │
│  └─ 主窗销毁 → 子窗销毁                                     │
│                                                             │
│  LOOSE（松散依附）─────────── 新增功能                      │
│  ├─ 主窗隐藏 → 子窗保持可见  ⭐                            │
│  ├─ 层级可独立调整            ⭐                            │
│  └─ 主窗销毁 → 子窗销毁                                     │
│                                                             │
│  INDEPENDENT（独立模式）───── 特殊场景                      │
│  ├─ 完全独立，仅逻辑关联                                    │
│  ├─ 需要系统级权限                                          │
│  └─ 主窗销毁 → 子窗销毁                                     │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### 2. 关键设计决策

#### 2.1 生命周期策略

**决策**：主窗销毁时，无论什么模式，子窗都必须跟随销毁。

**原因**：
- 保证资源正确释放
- 避免孤儿窗口
- 简化状态管理
- 防止内存泄漏

**实现**：
```cpp
WSError MainSession::Disconnect()
{
    // 1. 销毁所有子窗（无论模式）
    for (auto& subSession : subSessions_) {
        subSession->Disconnect();
    }

    // 2. 清理自身资源
    // ...

    return WSError::WS_OK;
}
```

#### 2.2 可见性解耦策略

**决策**：通过HandleParentHidden()机制实现可见性解耦。

**实现**：
```cpp
// 主窗隐藏时
void MainSession::HandleSubSessionsOnHide()
{
    for (auto& subSession : subSessions_) {
        if (subSession->CanShowIndependently()) {
            // LOOSE/INDEPENDENT：保持可见
            continue;
        }
        // STRICT：跟随隐藏
        subSession->HandleParentHidden();
    }
}

// 子窗处理
void SubSession::HandleParentHidden()
{
    if (!CanShowIndependently()) {
        UpdateVisibilityInner(false);  // STRICT：隐藏
    }
    // LOOSE/INDEPENDENT：保持当前状态
}
```

#### 2.3 层级解耦策略

**决策**：LOOSE/INDEPENDENT模式允许独立设置z-order。

**实现**：
```cpp
WSError SubSession::SetIndependentZOrder(uint32_t zOrder)
{
    if (!CanShowIndependently()) {
        return WSError::WS_ERROR_INVALID_OPERATION;
    }
    independentZOrder_ = zOrder;
    SetZOrder(zOrder);  // 应用z-order
    return WSError::WS_OK;
}
```

#### 2.4 向后兼容策略

**决策**：默认行为保持不变，通过API扩展提供新功能。

**实现**：
- 默认模式为STRICT
- 新增API从API Version 12开始
- 低版本自动降级为STRICT模式
- 严格的错误处理

## 🏗️ 架构亮点

### 1. 分层设计

```
┌─────────────────────────────────────────────────────────┐
│                    应用层                                │
│  - 普通应用：STRICT + LOOSE                              │
│  - 系统应用：全部模式                                    │
├─────────────────────────────────────────────────────────┤
│                    API层                                 │
│  - C++ Native API                                        │
│  - TypeScript/JS API                                     │
│  - 版本控制和降级策略                                    │
├─────────────────────────────────────────────────────────┤
│                    框架层                                │
│  - SceneSession（基类）                                  │
│  - MainSession（主窗）                                   │
│  - SubSession（子窗）                                    │
│  - WindowSessionProperty（属性）                        │
├─────────────────────────────────────────────────────────┤
│                    服务层                                │
│  - SceneSessionManager                                   │
│  - 生命周期管理                                          │
│  - Z-order管理                                           │
│  - 权限检查                                              │
├─────────────────────────────────────────────────────────┤
│                    渲染层                                │
│  - RSSurfaceNode                                         │
│  - RenderService                                         │
└─────────────────────────────────────────────────────────┘
```

### 2. 状态机设计

```
                    ┌──────────────┐
                    │   CREATED    │
                    └──────┬───────┘
                           │
                    ┌──────▼───────┐
                    │    SHOWN     │
                    │ (STRICT)     │
                    └──────┬───────┘
                           │
                    ┌──────▼───────┐
                    │   HIDDEN     │
                    │ (跟随主窗)   │
                    └──────┬───────┘
                           │
                    ┌──────▼───────┐
                    │  DESTROYED   │
                    └──────────────┘


                    ┌──────────────┐
                    │   CREATED    │
                    └──────┬───────┘
                           │
                    ┌──────▼───────┐
                    │    SHOWN     │
                    │  (LOOSE)     │
                    └──────┬───────┘
                           │
           ┌───────────────┼───────────────┐
           │                               │
    ┌──────▼───────┐                 ┌────▼─────┐
    │   VISIBLE    │                 │  HIDDEN  │
    │ (独立显示)   │                 │(独立隐藏) │
    └──────┬───────┘                 └────┬─────┘
           │                               │
           └───────────────┬───────────────┘
                           │
                    ┌──────▼───────┐
                    │  DESTROYED   │
                    │ (主窗销毁)   │
                    └──────────────┘
```

### 3. API设计原则

1. **渐进增强**
   - 默认行为不变
   - 新API为可选扩展
   - 低版本自动降级

2. **类型安全**
   - 强类型枚举
   - 编译时检查
   - 运行时验证

3. **错误处理**
   - 明确的错误码
   - 详细的错误信息
   - 合理的错误恢复

4. **文档完善**
   - 详细的注释
   - 丰富的示例
   - 清晰的指南

## 📊 技术规格摘要

### 核心数据结构

```cpp
// 枚举定义
enum class WindowAttachmentMode : uint32_t {
    STRICT = 0,      // 严格依附
    LOOSE = 1,       // 松散依附
    INDEPENDENT = 2  // 独立模式
};

// 扩展属性
struct ExtendedWindowProperty {
    WindowAttachmentMode attachmentMode;
    bool allowIndependentShow;
    uint32_t independentZOrder;
    bool hasIndependentZOrder;
};
```

### 核心API

| API | 描述 | 模式限制 |
|-----|------|---------|
| `SetAttachmentMode(mode)` | 设置依附模式 | 不能从LOOSE切回STRICT |
| `GetAttachmentMode()` | 获取依附模式 | 无 |
| `CanShowIndependently()` | 是否可独立显示 | 无 |
| `SetIndependentZOrder(z)` | 设置独立z-order | 仅LOOSE/INDEPENDENT |
| `HandleParentHidden()` | 处理父窗隐藏 | 内部使用 |

### 关键限制

1. **模式切换限制**
   - STRICT → LOOSE: ✅ 允许
   - LOOSE → STRICT: ❌ 禁止
   - LOOSE → INDEPENDENT: ✅ 允许（需要权限）
   - INDEPENDENT → LOOSE: ✅ 允许

2. **数量限制**
   - 单个主窗下LOOSE/INDEPENDENT子窗总数：≤ 10个

3. **权限限制**
   - STRICT/LOOSE: 所有应用可用
   - INDEPENDENT: 仅系统应用

## 🔄 实现路线图

### Phase 1: 基础实现（2周）
- [ ] 定义WindowAttachmentMode枚举
- [ ] 扩展WindowSessionProperty
- [ ] 实现SceneSession基础方法
- [ ] 实现模式切换逻辑

### Phase 2: LOOSE模式实现（3周）
- [ ] 实现SubSession的LOOSE模式行为
- [ ] 实现MainSession的子窗通知机制
- [ ] 实现HandleParentHidden逻辑
- [ ] 实现独立z-order设置

### Phase 3: API开发（2周）
- [ ] C++ Native API实现
- [ ] TypeScript/JS API实现
- [ ] NAPI绑定
- [ ] API文档编写

### Phase 4: 测试（2周）
- [ ] 单元测试
- [ ] 集成测试
- [ ] 兼容性测试
- [ ] 性能测试

### Phase 5: 文档和发布（1周）
- [ ] 开发指南编写
- [ ] API文档完善
- [ ] 示例代码编写
- [ ] 发布准备

**总计**: 约10周

## ✅ 验收标准

### 功能验收

1. **STRICT模式（默认）**
   - [ ] 主窗隐藏时子窗跟随隐藏
   - [ ] 子窗z-order固定高于主窗
   - [ ] 主窗销毁时子窗跟随销毁
   - [ ] 与现有行为完全一致

2. **LOOSE模式**
   - [ ] 主窗隐藏时子窗保持可见
   - [ ] 子窗可独立设置z-order
   - [ ] 主窗销毁时子窗跟随销毁
   - [ ] 子窗可独立显示/隐藏

3. **INDEPENDENT模式**
   - [ ] 完全独立的行为验证
   - [ ] 权限检查验证
   - [ ] 特殊场景支持

### 性能验收

1. **资源消耗**
   - [ ] 多个独立子窗的内存占用在合理范围
   - [ ] z-order管理性能无明显下降
   - [ ] 10个LOOSE子窗无明显卡顿

2. **稳定性**
   - [ ] 长时间运行无内存泄漏
   - [ ] 频繁显示/隐藏无崩溃
   - [ ] 压力测试通过

### 兼容性验收

1. **向后兼容**
   - [ ] 旧应用无需修改正常运行
   - [ ] 默认行为保持不变
   - [ ] 无回归问题

2. **跨版本**
   - [ ] 高版本系统运行低版本应用
   - [ ] 低版本系统运行高版本应用（降级）
   - [ ] API版本检查正确

## 🎓 使用示例汇总

### TypeScript示例

```typescript
// 1. 默认行为（STRICT模式）
const subWindow = await window.createSubWindow('mySubWindow', {
  name: 'Sub Window'
});
// 主窗隐藏时，子窗自动隐藏

// 2. LOOSE模式
const toolPanel = await window.createSubWindow('toolPanel', {
  name: 'Tool Panel',
  attachmentMode: WindowAttachmentMode.LOOSE
});
// 主窗隐藏时，子窗保持可见

// 3. 运行时切换模式
await subWindow.setAttachmentMode(WindowAttachmentMode.LOOSE);

// 4. 独立z-order
await toolPanel.setIndependentZOrder(5);

// 5. 检查能力
if (subWindow.canShowIndependently()) {
  console.log('Can show independently');
}
```

### C++示例

```cpp
// 1. 创建LOOSE模式子窗
sptr<WindowSessionProperty> property = new WindowSessionProperty();
property->SetAttachmentMode(WindowAttachmentMode::LOOSE);

// 2. 设置独立z-order
subSession->SetIndependentZOrder(5);

// 3. 检查能力
if (subSession->CanShowIndependently()) {
    // 可以独立显示
}

// 4. 处理父窗隐藏
subSession->HandleParentHidden();
```

## 🚀 下一步行动

### 立即行动
1. 组织技术评审会议
2. 确认需求和技术细节
3. 分配开发任务
4. 建立开发分支

### 短期目标（1个月）
1. 完成Phase 1-2实现
2. 通过单元测试
3. 提供Demo示例

### 中期目标（2个月）
1. 完成所有开发任务
2. 通过所有测试
3. 完成文档编写

### 长期目标（3个月）
1. 发布API 12
2. 收集用户反馈
3. 持续优化改进

## 📚 参考资料

### 内部文档
- SceneSession框架设计文档
- Window Manager架构文档
- 生命周期管理规范
- Z-order管理规范

### 外部参考
- Windows窗口管理机制
- macOS窗口管理机制
- Linux窗口管理机制（X11/Wayland）

---

*文档版本: v1.0*
*创建日期: 2026-02-04*
*最后更新: 2026-02-04*
*作者: Window Manager Team*
*审核状态: 待审核*

## 🔗 快速链接

- [设计文档](./independent_subwindow_design.md)
- [序列图与技术规范](./independent_subwindow_sequence.md)
- [API参考与迁移指南](./independent_subwindow_api.md)
