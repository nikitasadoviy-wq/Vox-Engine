# Vox IDE

Vox IDE is the standalone game-development desktop application for Vox Engine.

## Requirements

- Windows 10/11 x64
- Visual Studio 2022 C++ Build Tools (MSVC)
- CMake 3.25+
- Ninja
- Qt 6.6+ with Core, Gui and Widgets modules

The engine-only build does not require Qt. Qt is required only when `VOX_BUILD_IDE=ON`.

## Configure and build

Run from a Visual Studio Developer PowerShell where CMake, Ninja and MSVC are available. Make Qt discoverable through `CMAKE_PREFIX_PATH` or `Qt6_DIR`.

```powershell
cmake --preset windows-msvc-ide-debug
cmake --build --preset ide-debug
```

The executable is produced under:

```text
out/build/windows-msvc-ide-debug/editor/VoxIDE.exe
```

## Language servers

The initial shell can launch `clangd` when it is available on `PATH`. The current LSP implementation provides process management and JSON-RPC Content-Length framing. The LSP initialize handshake, document synchronization, diagnostics and completion are not implemented yet.

Rust language support through `rust-analyzer` is planned after the C/C++ LSP workflow is established.

## Current foundation

- Dockable workspace shell.
- Project Explorer, Scene Hierarchy, Inspector, Content Browser, Output, Problems and Console panels.
- Tabbed text documents with open/save and unsaved-change prompts when closing a tab.
- Persisted main-window geometry and dock layout.
- LSP child-process lifecycle and JSON-RPC message framing.

The current text view is a temporary editing surface. Syntax highlighting, project management, language intelligence, build/run orchestration, DAP debugging and the renderer-backed viewport are future milestones.
