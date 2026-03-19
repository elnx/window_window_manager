# AGENTS.md — Window Manager (OpenHarmony)

This file guides AI coding agents working in the `window_window_manager` repository.
The project is an OpenHarmony subsystem providing window and display management.

## Repository Layout

```
.
├─AppDemo
├─dm
├─dmserver
├─dm_lite
├─docs
├─edidparse
├─etc
├─extension
│  ├─extension_connection
│  ├─modal_system_ui_extension
│  └─window_extension
├─figures
├─interfaces
│  ├─innerkits # inner api between different OpenHarmony parts. 'bundle.json' declares a part.
│  └─kits # SDK(JSSDK/NDK, public/system) for APP, base on framework in './wm'.
├─previewer # previewer
├─product
├─resources
├─sa_profile # window manager service/scene session manager service profile.
├─setresolution
├─snapshot
├─test
├─utils
├─window_scene # next generation WMS core service, now called scene session management.
│  ├─common
│  ├─intention_event
│  ├─interfaces # inertfaces contains inner api, and private napi layer for SceneBoard.
│  ├─screen_session_manager # screen session management
│  ├─screen_session_manager_client
│  ├─session # screen and window scene sessions
│  ├─session_manager # window scene session manager
│  ├─session_manager_service
│  └─test
├─wm # framework layer of wms subsystem
└─wmserver # previous generation WMS service, now deprecated but still can run.
```

## Testing
[Testing](./docs/Testing.md)

## CodeStyle
[CodeStyle](./docs/CodeStyle.md)
