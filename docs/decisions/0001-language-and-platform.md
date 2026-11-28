# ADR 0001: Language and initial platform

- Status: Accepted
- Date: 2026-11-28

## Context

Vox Engine is a new 3D game engine project. The initial development target is Windows desktop, with a deliberate C/C++/Rust language split.

## Decisions

- Target Windows 10/11 x64 first.
- Use C++20 for the engine and runtime.
- Use C17 only for focused low-level modules with C-compatible interfaces.
- Use Rust for standalone tools, beginning with asset-pipeline utilities.
- Use CMake and Ninja for the build system.
- Keep the runtime independent from the editor.

## Consequences

The first release is Windows-specific. Platform-specific code is isolated under engine/platform. Additional platforms can be considered after the Windows foundation is stable. Rust is not introduced into the engine runtime without a demonstrated need.
