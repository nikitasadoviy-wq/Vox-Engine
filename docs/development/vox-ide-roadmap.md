# Vox IDE Development Roadmap

The architecture is described in [vox-ide.md](../architecture/vox-ide.md). Work is delivered in small buildable milestones.

| Milestone | Deliverable | Exit criteria |
|---|---|---|
| IDE-01 | Qt shell and dockable panels | Application opens, panels dock/undock, document opens/saves |
| IDE-02 | Project manifest and workspace | Create/open project and restore recent workspace |
| IDE-03 | Code editor foundation | Tabs, dirty state, syntax highlighting, find/replace |
| IDE-04 | LSP transport | JSON-RPC framing, child process lifecycle, fake-server tests |
| IDE-05 | C++ language features | clangd diagnostics, completion, hover and navigation |
| IDE-06 | Build and run | CMake/Ninja builds a sample game and streams output |
| IDE-07 | Debugger | DAP adapter session, breakpoints and variable inspection |
| IDE-08 | Scene tools | Hierarchy, inspector, selection, undo/redo |
| IDE-09 | Renderer viewport | Vulkan scene viewport and play-mode viewport |
| IDE-10 | Assets and profiling | Import pipeline, content browser and profiler |
| IDE-11 | Packaging | Reproducible project/game package |

A milestone is complete only after implementation, build validation on Windows/MSVC, and appropriate automated tests. Documentation-only progress does not count as a completed implementation milestone.
