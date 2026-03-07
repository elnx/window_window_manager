---
name: window_manager_ut
description: OpenHarmony窗口管理器单元测试开发辅助技能。提供窗口管理模块UT用例实现的完整指导，包括代码理解、测试设计、Mock配置和最佳实践。
version: 1.0
author: OpenHarmony Window Manager Team
---

# Window Manager UT Development Skill

## Overview
本技能为 OpenHarmony 窗口管理器（window_manager）模块的单元测试开发提供完整指导，涵盖：
- 代码上下文理解和功能分析
- 测试用例设计和边界条件识别
- Mock 对象配置和依赖管理
- 测试用例实现和验证
- 代码提交和质量保证

## Trigger Phrases
- "为窗口管理功能编写单元测试"
- "理解窗口管理代码的实现逻辑"
- "分析函数分支和入参边界"
- "设计UT测试用例覆盖所有场景"
- "配置Mock对象模拟系统服务"
- "验证测试用例的完整性和正确性"
- "提交UT代码到远程仓库"

## Quick Start

### 环境准备
```bash
# 确认测试框架
# C++: GTest
# TS/JS: @ohos/hypium

# 确认模块路径
# wm/ (应用进程)
# window_scene/ (系统进程)

# 确认用例存放路径
# 模块路径/test/unittest/xxx_test.cpp
```

### 基础测试模板
```cpp
// 文件: 模块路径/test/unittest/xxx_test.cpp
#include <gtest/gtest.h>
#include "mock_xxx.h"
#include "xxx.h"

using namespace testing;
using namespace OHOS::Rosen;

class XxxTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    sptr<MockXxx> mockXxx_;
    std::shared_ptr<Xxx> xxx_;
};

void XxxTest::SetUpTestCase()
{
    // 全局初始化
}

void XxxTest::TearDownTestCase()
{
    // 全局清理
}

void XxxTest::SetUp()
{
    // 每个用例前的初始化
    mockXxx_ = new MockXxx();
    xxx_ = std::make_shared<Xxx>(mockXxx_);
}

void XxxTest::TearDown()
{
    // 每个用例后的清理
    mockXxx_ = nullptr;
    xxx_ = nullptr;
}

// 测试用例示例
HWTEST_F(XxxTest, TestFunction_NormalCase, TestSize.Level1)
{
    /**
     * @tc.name: TestFunction_NormalCase
     * @tc.desc: 测试正常场景下的功能
     * @tc.type: FUNC
     * @tc.require: AR0000000
     */
    // Given - 准备测试数据
    EXPECT_CALL(*mockXxx_, MockMethod(_))
        .WillOnce(Return(true));

    // When - 执行被测函数
    auto result = xxx_->TestFunction(1);

    // Then - 验证结果
    EXPECT_EQ(result, true);
}
```

## Step 1: Understand Code Context

### 1.1 环境确认
- **被测模块路径**
  - `wm/` - 应用进程侧窗口管理
  - `window_scene/` - 系统进程侧窗口场景管理

- **用例存放路径**
  - `模块路径/test/unittest/xxx_test.cpp`

- **测试框架**
  - C++: GTest
  - TS/JS: @ohos/hypium

- **依赖处理原则**
  - MMI 服务：使用 Mock
  - Display 服务：使用 Mock
  - Binder 通信：使用 Mock
  - 不依赖真实服务和设备

 - **编译配置**
    - 修改 `test/unittest/BUILD.gn`
    - 添加测试用例源文件
    - 添加 Mock 依赖
    - **重要：根据被测函数使用的类和方法，正确添加 external_deps**
      - 参考同模块其他测试用例的 `external_deps` 配置
      - 例如：使用 `MMI::PointerEvent` 需要 `input:libmmi-client`
      - 例如：使用 Display 相关类需要 `display:libdisplay_client`
      - 不要猜测依赖名称，必须参考实际存在的依赖

 - **头文件包含**
    - **重要：根据测试用例中使用的类，正确添加头文件**
      - 参考同模块其他测试用例的头文件包含方式
      - 例如：使用 `MMI::PointerEvent` 需要添加 `#include <pointer_event.h>`
      - 例如：使用 `MMI::KeyEvent` 需要添加 `#include <key_event.h>`
      - 不要猜测头文件名称，必须参考实际存在的头文件
      - 检查方法：查看同模块其他测试用例的 `#include` 语句

### 1.2 代码理解要点
- **函数功能理解**
  - 阅读函数注释和文档
  - 分析输入输出参数
  - 理解业务逻辑和数据流
  - 识别关键算法和状态转换

- **分支分析**
  - 识别所有 if/else 分支
  - 识别 switch/case 分支
  - 识别循环条件和退出条件
  - 识别异常处理路径

 - **依赖识别**
   - 识别外部服务调用
   - 识别成员变量访问
   - 识别回调函数
   - 识别线程相关操作
   - **重要：根据被测函数使用的类和方法，参考现有测试用例的 BUILD.gn 配置，添加正确的依赖**
     - 例如：使用 `MMI::PointerEvent` 需要添加 `input:libmmi-client`
     - 例如：使用 Display 相关类需要添加 `display:libdisplay_client`
     - 查看同模块其他测试用例的 `external_deps` 配置作为参考
     - 不要猜测依赖名称，必须参考实际存在的依赖

## Step 2: Design Test Cases

### 2.1 测试场景覆盖

#### 正常场景
- 合法的窗口 ID
- 合法的事件类型
- 正常的业务流程
- 典型的输入参数组合

#### 边界场景
- ID = 0
- ID = MAX_VALUE
- 屏幕边界坐标 (0, 0, width-1, height-1)
- 空窗口列表
- 首次调用场景
- 最大并发数场景

#### 异常场景
- 负数 ID
- 空指针参数
- 非法事件类型
- 无效句柄
- 超出范围的数值
- 格式错误的字符串

#### 错误码场景
- `OH_OS_OK` - 成功返回
- `OH_OS_ERROR_INVALID_PARAM` - 无效参数
- `OH_OS_ERROR_INVALID_OPERATION` - 无效操作
- `OH_OS_ERROR_NO_MEMORY` - 内存不足
- 其他业务特定错误码

#### 多模事件覆盖
- 触摸事件 (TOUCH)
- 键盘事件 (KEY)
- 鼠标事件 (MOUSE)
- 手势事件 (GESTURE)
- 组合事件

#### 跨进程场景
- Binder 通信成功
- Binder 通信失败
- Binder 通信超时
- Binder 死亡通知

### 2.2 测试用例命名规范
- 格式：`TestFunction_Scenario`
- 示例：
  - `FlushDisplayInfoToMMI_Success`
  - `CreateWindow_NullParam`
  - `HandleTouchEvent_InvalidWindowId`
  - `UpdateLayout_BoundaryCoordinates`

### 2.3 测试用例结构
```cpp
HWTEST_F(XxxTest, TestFunction_Scenario, TestSize.Level1)
{
    /**
     * @tc.name: TestFunction_Scenario
     * @tc.desc: 测试场景描述
     * @tc.type: FUNC
     * @tc.require: AR0000000
     */
    // 1. Given - 准备测试数据和Mock对象
    // 2. When - 执行被测函数
    // 3. Then - 验证结果和副作用
}
```

## Step 3: Mock Configuration

### 3.1 Mock 原则和限制

**重要原则：**
- **只有虚函数（virtual）才能被 Mock**
- 静态方法、普通方法无法直接 Mock
- 如果方法不是虚函数，需要考虑其他测试策略（如真实环境测试、依赖注入等）

**判断是否需要 Mock：**
1. 查看被测函数调用的外部服务
2. 检查这些服务的类定义
3. 确认需要 Mock 的方法是否为虚函数
4. 如果不是虚函数，考虑：
   - 是否可以在真实环境中测试
   - 是否可以通过接口抽象来支持 Mock
   - 是否需要重构代码以支持测试

### 3.2 必须Mock的系统模块

#### MMI 服务 Mock
```cpp
class MockMMIService : public IMSA::IInputManager {
public:
    MOCK_METHOD(int32_t, SendInputEvent, (const MMI::InputEvent& event), (override));
    MOCK_METHOD(int32_t, SyncDisplayInfo, (const MMI::DisplayInfo& info), (override));
    MOCK_METHOD(int32_t, SetDisplayInfo, (const MMI::DisplayInfo& info), (override));
};
```

#### Display 服务 Mock
```cpp
class MockDisplayService : public IDisplayManager {
public:
    MOCK_METHOD(sptr<DisplayInfo>, GetDisplayInfo, (DisplayId id), (override));
    MOCK_METHOD(sptr<ScreenInfo>, GetScreenInfo, (ScreenId id), (override));
    MOCK_METHOD(int32_t, SetDisplayMode, (DisplayId id, int32_t mode), (override));
};
```

#### WindowSession Mock
```cpp
class MockWindowSession : public IWindowSession {
public:
    MOCK_METHOD(int32_t, Connect, (const sptr<IRemoteObject>& token), (override));
    MOCK_METHOD(int32_t, Disconnect, (), (override));
    MOCK_METHOD(int32_t, UpdateWindowRect, (const Rect& rect), (override));
};
```

#### 事件监听器 Mock
```cpp
class MockEventListener : public IInputEventConsumer {
public:
    MOCK_METHOD(void, OnTouchEvent, (const MMI::PointerEvent& event), (override));
    MOCK_METHOD(void, OnKeyEvent, (const MMI::KeyEvent& event), (override));
    MOCK_METHOD(void, OnInputEvent, (const MMI::InputEvent& event), (override));
};
```

### 3.3 Mock 使用示例
```cpp
// 设置Mock预期
EXPECT_CALL(*mockMMI_, SendInputEvent(_))
    .Times(1)
    .WillOnce(Return(OH_OS_OK));

EXPECT_CALL(*mockDisplay_, GetDisplayInfo(_))
    .WillOnce(Return(mockDisplayInfo));

EXPECT_CALL(*mockSession_, UpdateWindowRect(_))
    .WillOnce(Return(true));

// 执行被测函数
auto result = xxx_->HandleEvent(event);

// 验证Mock被调用
Mock::VerifyAndClearExpectations(mockMMI_.GetRefPtr());
```

### 3.4 Mock 注意事项
- 禁止依赖真实 wmserver
- 禁止依赖真实设备/屏幕
- 禁止启动真实的系统服务
- 所有外部调用都必须Mock
- 使用 `EXPECT_CALL` 设置预期行为
- 使用 `Mock::VerifyAndClearExpectations` 验证调用

## Step 4: Test Implementation

### 4.1 测试类结构
```cpp
class XxxTest : public testing::Test {
public:
    static void SetUpTestCase();   // 全局初始化（只执行一次）
    static void TearDownTestCase(); // 全局清理（只执行一次）
    void SetUp() override;         // 每个用例前初始化
    void TearDown() override;      // 每个用例后清理

    // Mock对象
    sptr<MockMMIService> mockMMI_;
    sptr<MockMockDisplayService> mockDisplay_;
    sptr<MockWindowSession> mockSession_;

    // 被测对象
    std::shared_ptr<Xxx> xxx_;
};
```

### 4.2 断言使用规范
```cpp
// 关键断言 - 失败则终止测试
ASSERT_NE(ptr, nullptr);
ASSERT_EQ(result, OH_OS_OK);
ASSERT_TRUE(condition);

// 非关键断言 - 失败继续执行
EXPECT_EQ(value, expected);
EXPECT_TRUE(flag);
EXPECT_FALSE(error);
EXPECT_STREQ(str1, str2);

// 浮点数比较
EXPECT_FLOAT_EQ(float1, float2);
EXPECT_NEAR(double1, double2, 0.001);

// 容器比较
EXPECT_EQ(vector1, vector2);
EXPECT_THAT(vector, Contains(expected));
```

### 4.3 测试用例编写原则
- 用例内不写业务逻辑，只做「调用 + 断言」
- 每条用例只测试一个功能点
- 用例之间相互独立，不依赖执行顺序
- 添加清晰的注释说明测试点和预期结果
- 使用有意义的变量名和测试数据

### 4.4 测试数据准备
```cpp
// 创建测试数据
WindowConfig config;
config.windowId = 1;
config.width = 1920;
config.height = 1080;
config.title = "TestWindow";

// 创建Mock对象
auto mockDisplayInfo = new DisplayInfo();
mockDisplayInfo->id = 0;
mockDisplayInfo->width = 1920;
mockDisplayInfo->height = 1080;

// 创建测试事件
auto pointerEvent = MMI::PointerEvent::Create();
pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_DOWN);
pointerEvent->SetPointerId(0);
```

## Step 5: Execution and Verification

### 5.1 编译测试
```bash
# 编译所有测试
./build.sh --product-name rk3568 --build-target unittest --ccache

# 编译特定测试
./build.sh --product-name rk3568 --build-target window_manager_window_scene_event_distribution_unittest --ccache

# 清理编译产物
./build.sh --product-name rk3568 --clean

# 强制重新编译
./build.sh --product-name rk3568 --build-target unittest --no-ccache
```

### 5.2 运行测试
```bash
# 运行所有测试
./test.sh --product-name rk3568

# 运行特定测试套件
./test.sh --product-name rk3568 --test-name window_manager_window_scene_event_distribution_unittest

# 运行特定测试用例（支持通配符）
./test.sh --product-name rk3568 --test-name window_manager_window_scene_event_distribution_unittest --test-filter "SceneSessionDirtyManagerTest.CalTransform*"

# 运行详细输出
./test.sh --product-name rk3568 --test-name window_manager_window_scene_event_distribution_unittest --test-filter "SceneSessionDirtyManagerTest.CalTransform*" --verbose
```

### 5.3 验证清单
- [ ] 单用例可独立运行，不依赖其他用例
- [ ] 连续运行 10 遍结果一致（可重复性）
- [ ] 覆盖所有分支：if/else/switch/异常/返回值全覆盖
- [ ] 所有用例执行 PASS，无 FAIL、无 SKIP
- [ ] 测试权限配置正确：`test_args = [ "--uid=root" ]`
- [ ] 编译通过：`./build.sh --test` 无报错
- [ ] 代码符合规范：通过 lint 检查
- [ ] 测试覆盖率达标：代码行覆盖率 > 80%

### 5.4 覆盖率检查
```bash
# 生成覆盖率报告
./test.sh --product-name rk3568 --coverage

# 查看覆盖率报告
cat out/rk3568/tests/coverage/index.html

# 检查特定文件的覆盖率
lcov --summary coverage.info
```

## Step 6: Code Submission

### 6.1 提交前检查
```bash
# 运行完整测试
./test.sh --product-name rk3568

# 运行代码检查
./build.sh --product-name rk3568 --lint

# 检查修改内容
git diff
git status
```

### 6.2 提交代码
```bash
# 添加修改的文件
git add 模块路径/test/unittest/xxx_test.cpp
git add test/unittest/BUILD.gn

# 提交（必须使用 -s 参数添加 Signed-off-by 信息）
git commit -s -m "test: 添加窗口管理功能单元测试

- 添加 XxxTest 测试套件
- 覆盖正常场景、边界场景和异常场景
- 配置必要的Mock对象
- 测试用例通过验证

Co-Authored-By: Agent"

# 推送到远程仓库
git push origin HEAD:refs/for/master
```

### 6.3 Commit Message 规范
- **必须使用 `-s` 参数**：`git commit -s -m "message"`，添加 Signed-off-by 信息
- **必须添加 Co-Authored-By**：在 commit message 末尾添加 `Co-Authored-By: Agent`
- 格式：`type: subject`
- Type: `test`, `feat`, `fix`, `refactor`, `docs` 等
- Subject: 简洁描述（不超过 50 字符）
- Body: 详细说明修改内容
- 引用相关 Issue 或需求编号

**完整示例：**
```bash
git commit -s -m "test: 为 SendTouchEvent 函数添加单元测试

- 添加 MockInputManager 类用于模拟输入管理器
- 创建 scene_session_manager_event_test.cpp 测试文件
- 覆盖正常场景、空指针场景、边界值测试等 8 个测试用例
- 更新 BUILD.gn 添加测试编译配置

Co-Authored-By: Agent"
```

**注意事项：**
- 每次提交都必须使用 `-s` 参数
- 每次提交都必须包含 `Co-Authored-By: Agent`
- 确保提交信息符合 DCO（Developer Certificate of Origin）规范

## Best Practices

### 1. 测试设计原则
- **FIRST 原则**
  - F - Fast: 快速执行
  - I - Independent: 相互独立
  - R - Repeatable: 可重复执行
  - S - Self-validating: 自我验证
  - T - Timely: 及时编写

### 2. Mock 使用原则
- 只Mock外部依赖，不Mock被测类
- Mock行为要符合真实场景
- 验证Mock调用次数和参数
- 及时清理Mock预期

### 3. 断言使用原则
- 优先使用 `EXPECT_*`，避免过早失败
- 关键检查使用 `ASSERT_*`
- 断言信息要清晰明确
- 避免在断言中执行复杂逻辑

### 4. 代码组织原则
- 一个测试类对应一个被测类
- 相关测试用例放在同一个测试类
- 使用辅助函数减少重复代码
- 保持测试代码简洁易读

### 5. 性能考虑
- 避免在SetUp中做耗时操作
- 重用测试数据对象
- 避免不必要的日志输出
- 合理使用测试超时设置

## Common Issues

### Issue 1: Mock对象未被调用
**症状**: 测试失败，提示Mock对象预期未被满足

**解决方案**:
```cpp
// 检查Mock对象是否正确注入
ASSERT_NE(mockMMI_, nullptr);

// 检查预期设置是否正确
EXPECT_CALL(*mockMMI_, SendInputEvent(_))
    .Times(1);  // 明确指定调用次数

// 验证Mock调用
Mock::VerifyAndClearExpectations(mockMMI_.GetRefPtr());
```

### Issue 2: 测试用例依赖执行顺序
**症状**: 单独运行通过，批量运行失败

**解决方案**:
- 确保每个用例独立初始化和清理
- 不依赖静态变量状态
- 使用SetUp/TearDown重置状态
- 避免共享全局状态

### Issue 3: 内存泄漏
**症状**: 测试通过但有内存泄漏警告

**解决方案**:
```cpp
void TearDown() override {
    // 释放所有资源
    mockMMI_ = nullptr;
    mockDisplay_ = nullptr;
    mockSession_ = nullptr;
    xxx_ = nullptr;
}
```

### Issue 4: 编译错误 - 找不到Mock类
**症状**: 编译时报错找不到Mock类定义

**解决方案**:
- 检查BUILD.gn中是否添加Mock依赖
- 检查Mock头文件是否正确包含
- 确认Mock类命名空间正确
- 重新编译（使用--no-ccache）

## Examples

### Example 0: BUILD.gn 依赖配置
```gn
# 示例：测试使用 MMI::PointerEvent 的函数
ohos_unittest("ws_scene_session_manager_event_test") {
  module_out_path = module_out_path

  include_dirs = [
    "${window_base_path}/test/common/utils/include/",
    "${window_base_path}/window_scene/test/mock",
  ]

  sources = [
    "${window_base_path}/window_scene/test/mock/mock_accesstoken_kit.cpp",
    "scene_session_manager_event_test.cpp",
  ]

  cflags_cc = [ "-Wno-thread-safety" ]

  deps = [ ":ws_unittest_common" ]

  external_deps = test_external_deps
  external_deps += [
    "ability_base:configuration",
    "ability_base:session_info",
    "ability_runtime:ability_context_native",
    "ability_runtime:ability_manager",
    "ability_runtime:app_context",
    "ability_runtime:mission_info",
    "bundle_framework:appexecfwk_base",
    "bundle_framework:appexecfwk_core",
    "eventhandler:libeventhandler",
    "input:libmmi-client",  # 使用 MMI::PointerEvent 等类需要此依赖
    "safwk:system_ability_fwk",
  ]
}
```

**依赖配置注意事项：**
1. 查看被测函数使用的类和方法
2. 参考同模块其他测试用例的 `external_deps` 配置
3. 常见依赖映射：
   - `MMI::PointerEvent` → `input:libmmi-client`
   - `DisplayInfo` → `display:libdisplay_client`
   - `WindowLayoutProperty` → `window_manager:libwindow`
4. 不要猜测依赖名称，必须参考实际存在的依赖

### Example 1: 头文件包含
```cpp
// 测试文件头部包含示例
#include <gtest/gtest.h>
#include <pointer_event.h>  // 使用 MMI::PointerEvent 需要
#include <key_event.h>      // 使用 MMI::KeyEvent 需要
#include "session_manager/include/scene_session_manager.h"

// 注意：
// 1. 系统头文件使用 <> 包含，如 <pointer_event.h>
// 2. 项目头文件使用 "" 包含，如 "session_manager/include/scene_session_manager.h"
// 3. 参考同模块其他测试用例的头文件包含方式
// 4. 不要猜测头文件名称，必须参考实际存在的头文件
```

**头文件包含注意事项：**
1. 查看测试用例中使用的类和方法
2. 参考同模块其他测试用例的 `#include` 语句
3. 常见头文件映射：
   - `MMI::PointerEvent` → `#include <pointer_event.h>`
   - `MMI::KeyEvent` → `#include <key_event.h>`
   - `MMI::AxisEvent` → `#include <axis_event.h>`
4. 不要猜测头文件名称，必须参考实际存在的头文件

### Example 2: 窗口创建测试
```cpp
HWTEST_F(WindowManagerTest, CreateWindow_Success, TestSize.Level1)
{
    /**
     * @tc.name: CreateWindow_Success
     * @tc.desc: 测试成功创建窗口
     * @tc.type: FUNC
     */
    // Given
    WindowConfig config;
    config.windowId = 1;
    config.width = 1920;
    config.height = 1080;

    EXPECT_CALL(*mockSession_, Connect(_))
        .WillOnce(Return(OH_OS_OK));

    // When
    auto window = windowManager_->CreateWindow(config);

    // Then
    ASSERT_NE(window, nullptr);
    EXPECT_EQ(window->GetWindowId(), 1);
}
```

### Example 3: 事件处理测试
```cpp
HWTEST_F(WindowManagerTest, HandleTouchEvent_InvalidWindowId, TestSize.Level1)
{
    /**
     * @tc.name: HandleTouchEvent_InvalidWindowId
     * @tc.desc: 测试处理无效窗口ID的触摸事件
     * @tc.type: FUNC
     */
    // Given
    auto event = MMI::PointerEvent::Create();
    event->SetWindowId(-1);

    // When
    auto result = windowManager_->HandleTouchEvent(event);

    // Then
    EXPECT_EQ(result, OH_OS_ERROR_INVALID_PARAM);
}
```

### Example 4: 边界条件测试
```cpp
HWTEST_F(WindowManagerTest, UpdateLayout_BoundaryCoordinates, TestSize.Level1)
{
    /**
     * @tc.name: UpdateLayout_BoundaryCoordinates
     * @tc.desc: 测试边界坐标的布局更新
     * @tc.type: FUNC
     */
    // Given
    Rect rect;
    rect.posX = 0;
    rect.posY = 0;
    rect.width = 1920;
    rect.height = 1080;

    EXPECT_CALL(*mockSession_, UpdateWindowRect(_))
        .WillOnce(Return(true));

    // When
    auto result = windowManager_->UpdateLayout(1, rect);

    // Then
    EXPECT_TRUE(result);
}
```

## Resources

### 相关文档
- [GTest 官方文档](https://google.github.io/googletest/)
- [OpenHarmony 测试指南](https://gitee.com/openharmony/docs/blob/master/zh-cn/application-dev/testing/README.md)
- [Window Manager 架构文档](./docs/architecture.md)

### 代码示例
- 参考现有测试用例：`wm/test/unittest/`
- Mock 示例：`wm/test/mock/`

### 联系方式
- 技术支持：window_manager@openharmony.org
- 问题反馈：[Issue Tracker](https://gitee.com/openharmony/window_window_manager/issues)
