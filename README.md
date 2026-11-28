# Vox Engine

A custom Windows-first 3D game engine built with C++20, C17, and Rust.

> Status: early development. The repository currently contains the initial project foundation only.

## Goals

- Windows 10/11 x64 as the initial target.
- C++20 engine core and runtime.
- C17 for focused low-level platform components where a C ABI is useful.
- Rust for standalone asset-pipeline tools.
- Vulkan 1.3 renderer.
- Custom ECS, scene system, memory infrastructure, and editor.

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

Build instructions will be added with the first buildable Foundation milestone. The initial target is MSVC x64 with CMake and Ninja.

## Development principles

- Keep the runtime independent from the editor.
- Give each subsystem a clear CMake target and public interface.
- Prefer RAII and explicit ownership in C++.
- Keep C and Rust boundaries narrow and documented.
- Add tests alongside foundational systems.
- Avoid introducing dependencies before their need is established.

## License

Not yet selected. All rights reserved until a license is added.
