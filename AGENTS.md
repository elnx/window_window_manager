# Repository Guidelines

## Project Structure & Module Organization

The window_manager project follows a modular architecture with client-server separation:

- `wm/` - Window Manager Client implementation (include/, src/, test/)
- `wmserver/` - Window Manager Service implementation (include/, src/, test/)
- `dm/` - Display Manager Client implementation (include/, src/, test/)
- `dmserver/` - Display Manager Service implementation (include/, src/, test/)
- `interfaces/` - Public API definitions (innerkits/ for native, kits/ for JS/NAPI)
- `extension/` - Ability Component window integration code
- `previewer/` - IDE preview simulator window code
- `test/` - Fuzz tests, system tests, and demos
- `utils/` - Utility classes (include/, src/, test/)
- `resources/` - Framework resource files

## Build, Test, and Development Commands

This project uses the GN build system (OpenHarmony):

- Build: `hb build -f` - Full build of the component
- Unit tests: Located in each module's `test/unittest/` directory
- Fuzz tests: `test/fuzztest/` directory
- System tests: `test/systemtest/` directory

## Coding Style & Naming Conventions

- Language: C++11 or later
- Formatting: Uses `.clang-format` (LLVM-based style)
- Indentation: 4 spaces, no tabs
- Line limit: 120 characters
- Pointer alignment: Left (`int* ptr`)
- Brace style: Custom (functions open brace on new line, control statements on same line)
- Case labels: Indented
- Include sorting: Enabled

Format code with: `clang-format -i <file>`

## Testing Guidelines

- Testing framework: Google Test (gtest)
- Test locations: Each module has a `test/` subdirectory
- Test naming: Follow gtest conventions (TEST_F, TEST_P)
- Fuzz testing: Available in `test/fuzztest/`
- System testing: Available in `test/systemtest/`

## Commit & Pull Request Guidelines

- Commit messages: Use conventional format (e.g., `fix_tdd`, `DMS test code`)
- Branch naming: Pattern `!<issue_number> merge <branch> into master`
- Pull requests should include:
  - Clear description of changes
  - Linked issue numbers
  - Test coverage for new features

## Architecture Overview

This is the OpenHarmony Window Manager subsystem providing:
- Window layout, dragging, and animation
- Display management (screenshots, brightness)
- Window tree structure and focus management
- Multi-screen support and Display-to-Screen mapping

Key dependencies: graphic_graphic_2d, arkui_ace_engine, ability_ability_runtime, multimodalinput_input
