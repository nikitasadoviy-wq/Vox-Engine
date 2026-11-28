# Vox Engine Architecture

## Current milestone

Foundation v0.1 establishes the build, logging, Win32 window lifecycle, and a C-compatible monotonic timer. It is not yet a renderer or a complete game engine.

## Language boundaries

- C++20: engine runtime, ownership-oriented APIs, and most engine subsystems.
- C17: focused low-level platform primitives with C-compatible interfaces.
- Rust: standalone developer tools, beginning with asset-pipeline utilities.

Rust tools initially communicate through files or command-line interfaces. A C ABI will be introduced only when a concrete integration requirement exists.

## Target layering

VoxSandbox and future game executables depend on Vox::Platform and Vox::Core. Vox::PlatformC provides C-compatible platform primitives. The editor will be a separate executable and will depend on engine-facing public APIs; the runtime will never require the editor.

## Planned subsystem boundaries

- Core: logging, assertions, diagnostics, common types, application services.
- Platform: Windows windowing, input, filesystem integration, timing, OS services.
- Memory: allocators and allocation diagnostics.
- Jobs: task scheduling and worker threads.
- ECS: entities, components, systems, queries.
- Scene: transforms, hierarchy, scene serialization.
- Renderer: graphics abstraction and render orchestration.
- Renderer/Vulkan: Vulkan implementation details.
- Assets: runtime resource handles and asset metadata.
- Physics and Audio: independent runtime subsystems.

## Dependency rules

1. Core must not depend on Platform, Renderer, or Editor.
2. Platform may depend on Core, but Core must not depend on Platform.
3. Renderer may depend on Core and Platform interfaces; Vulkan details stay behind renderer implementation boundaries.
4. Editor depends on engine-facing public APIs, never the reverse.
5. Rust tools remain standalone until a concrete integration contract is designed.

## Initial build environment

- Windows 10/11 x64
- Visual Studio 2022 Build Tools (MSVC)
- CMake 3.25 or newer
- Ninja
- C17 and C++20 support

Run the CMake presets from a Visual Studio Developer PowerShell or another shell with MSVC configured.
