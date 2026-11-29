# Vox Engine

A custom Windows-first 3D game engine and game-development IDE built with C++20, C17, and Rust.

> Status: early development. The repository currently contains the initial project foundation only.

## Goals

- Windows 10/11 x64 as the initial target.
- C++20 engine core and runtime.
- C17 for focused low-level platform components where a C ABI is useful.
- Rust for standalone asset-pipeline tools.
- Vulkan 1.3 renderer.
- Custom ECS, scene system, memory infrastructure, and renderer.
- Vox IDE: a standalone Qt 6 desktop environment with an integrated code editor and LSP client.

## Repository layout

```text
engine/       Engine libraries (core, platform, renderer, ...)
editor/       Editor application
runtime/      Game runtime
sandbox/      Development and integration executable
tools/        Asset and build tools
 tests/       Automated tests
third_party/  Pinned external dependencies
docs/         Architecture and design decisions
assets/       Small development assets
```

## Build status

The engine foundation targets MSVC x64 with CMake and Ninja. Vox IDE is an optional target and requires Qt 6.6 or newer. From a Visual Studio Developer PowerShell with Qt available through CMAKE_PREFIX_PATH or Qt6_DIR, configure and build the IDE with:\n\n```powershell\ncmake --preset windows-msvc-ide-debug\ncmake --build --preset ide-debug\n```\n\nEngine-only builds do not require Qt.

## Development principles

- Keep the runtime independent from the editor.
- Give each subsystem a clear CMake target and public interface.
- Prefer RAII and explicit ownership in C++.
- Keep C and Rust boundaries narrow and documented.
- Add tests alongside foundational systems.
- Avoid introducing dependencies before their need is established.

## License

Vox Engine is licensed under the [Apache License 2.0](LICENSE).
