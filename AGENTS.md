# AGENTS.md - Window Manager Development Guide

This document provides guidelines for agentic coding agents working in the OpenHarmony Window Manager repository.

## Build System

This project uses the GN (Generate Ninja) build system with OpenHarmony build extensions.

### Essential Commands

#### Building the Project
```bash
# Build the entire window manager
gn gen out --args="target_os=\"ohos\" target_cpu=\"arm64\""
ninja -C out

# Build specific components
ninja -C out libwms          # Window Manager Server
ninja -C out libwm           # Window Manager Client
ninja -C out libdms          # Display Manager Server
ninja -C out libdm           # Display Manager Client
```

#### Testing
```bash
# Run all unit tests
ninja -C out window_manager_test

# Run specific unit tests
ninja -C out wmserver_window_manager_service_test
ninja -C out wmserver_window_controller_test
ninja -C out wmserver_window_layout_policy_test

# Individual test execution (example)
./out/window_manager/window_manager/wmserver/wmserver_window_manager_service_test
```

#### Linting and Formatting
```bash
# Format code using clang-format
find . -name "*.cpp" -o -name "*.h" | xargs clang-format -i

# Check code style
./tools/check_cpplint.sh
```

## Code Style Guidelines

### Formatting
- Use clang-format with `.clang-format` configuration (LLVM-based)
- Line limit: 120 characters
- Indentation: 4 spaces (no tabs)
- Brace style: Custom - function braces on new line, control statements on same line
- Pointer/Reference alignment: Left (`int* ptr`)

### File Organization

#### Copyright Header
All files must include the Apache 2.0 license header:
```cpp
/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
```

#### Include Order
1. System headers (e.g., `<thread>`, `<memory>`)
2. OpenHarmony system headers (e.g., `<hilog/libhilog.h>`)
3. Local headers (`"window_manager_service.h"`)
4. Project headers (`"window_helper.h"`)

### Naming Conventions

#### Classes and Structs
- PascalCase for class and struct names
- Use descriptive names: `WindowController`, `DisplayGroupInfo`
- Interface suffix for pure interfaces: `IWindowManagerInterface`

#### Functions and Methods
- PascalCase for public methods: `CreateWindow()`, `UpdateLayout()`
- camelCase for private methods: `updateInternalState()`
- Use verb-noun pattern for action methods

#### Variables and Members
- camelCase for variables: `windowId`, `displayInfo`
- m_ prefix for member variables: `m_windowId`, `m_displayInfo`
- const static variables: UPPER_SNAKE_CASE: `MAX_WINDOW_COUNT`

#### Constants and Enums
- UPPER_SNAKE_CASE for constants: `WINDOW_MANAGER_SERVICE_ID`
- PascalCase for enum types, PascalCase for enum values:
```cpp
enum class WindowType {
    APP,
    LAUNCHER,
    INPUT_METHOD
};
```

### Coding Patterns

#### Error Handling
- Use return codes (WS_ERROR, WS_OK) rather than exceptions
- Log errors using HiLog with appropriate domain and tag:
```cpp
HIVIEW_LOGE(LABEL, "Failed to create window, error: %{public}d", errorCode);
```

#### Smart Pointers
- Prefer `sptr<T>` for OpenHarmony smart pointers
- Use `std::shared_ptr<T>` for standard library objects
- Use `std::unique_ptr<T>` for exclusive ownership

#### Logging
- Use HiLog for all logging: `HIVIEW_LOGD`, `HIVIEW_LOGI`, `HIVIEW_LOGW`, `HIVIEW_LOGE`
- Log domain: `HILOG_DOMAIN_WINDOW`
- Log tag: Component-specific (e.g., "WMS", "WM", "DMS")

### Memory Management
- Follow RAII principles
- Use smart pointers to manage heap allocations
- Minimize manual `new`/`delete` operations
- Use `WM_IMPLEMENT_SINGLE_INSTANCE` for singleton classes

### Threading
- Use `std::thread` for background operations
- Protect shared data with mutexes: `std::mutex`, `std::lock_guard`
- Use OpenHarmony's `EventRunner` and `EventHandler` for event handling

### Testing Guidelines
- Use Google Test framework
- Test file naming: `{component}_test.cpp`
- Use `TEST_F` for fixture-based tests
- Mock external dependencies using `sptr<MockClassName>`

## Project Structure

### Key Directories
- `wmserver/` - Window Manager Server implementation
- `wm/` - Window Manager Client implementation
- `dmserver/` - Display Manager Server implementation
- `dm/` - Display Manager Client implementation
- `interfaces/` - Public APIs and interfaces
- `utils/` - Shared utilities and helpers

### Important Files
- `window_manager_service.h/cpp` - Main window manager service
- `window_root.h/cpp` - Window tree management
- `window_controller.h/cpp` - Window control logic
- `display_manager_service.h/cpp` - Display management

## Development Workflow

1. Before making changes, run existing tests to ensure baseline
2. Make changes following the code style guidelines
3. Add or update unit tests for new functionality
4. Run clang-format to ensure consistent formatting
5. Run the full test suite
6. Check for any build warnings or errors

## Debugging Tips

- Use `hdc shell hilog` to view runtime logs
- Component log filters: `WMSTag`, `WMS::ClassName`
- Enable debug logging by setting `persist.window.debug.enabled=1`

## Common Patterns

#### Service Registration
```cpp
namespace OHOS::Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "WMS"};
}
WM_IMPLEMENT_SINGLE_INSTANCE(WindowManagerService)
}
```

#### IPC Interface Implementation
- Use IDL for interface definition
- Implement stub classes for server-side
- Generate proxy classes for client-side

#### Event Handling
```cpp
class MyClass {
public:
    void HandleEvent(Event event) {
        // Handle event
    }
private:
    EventCallback callback_ = [this](Event e) { HandleEvent(e); };
};
```

## Performance Considerations

- Minimize IPC calls between client and server
- Use efficient data structures for window management
- Cache frequently accessed data
- Profile with `hitrace` when performance issues occur