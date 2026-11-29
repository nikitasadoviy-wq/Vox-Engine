# ADR 0002: Vox IDE desktop and language tooling

- Status: Accepted for the initial implementation
- Date: 2026-11-28

## Context

Vox IDE is a game-development environment with an integrated code editor and language intelligence. The engine runtime must remain independent from editor UI dependencies.

## Decisions

1. Build Vox IDE as a separate C++20 desktop executable.
2. Use Qt 6 Widgets for the initial dockable Windows desktop shell.
3. Keep Qt dependencies confined to editor targets.
4. Implement the IDE-owned code editor UI behind document/editor interfaces.
5. Implement LSP client transport in the IDE and run language servers as child processes.
6. Start with clangd for C/C++; add rust-analyzer after the initial LSP lifecycle is stable.
7. Use DAP as the debugger integration boundary; validate concrete Windows adapters separately.
8. Use CMake + Ninja + MSVC as the initial build backend.
9. Keep the scene viewport renderer integration behind an interface; use a placeholder in the first shell milestone.
10. Make IDE building optional in CMake so engine-only builds do not require Qt.

## Consequences

Qt 6 becomes a development dependency for Vox IDE, but not for game runtime builds. Language-server executables must be installed/configured separately. The initial editor shell can be built and tested independently of Vulkan. Full scene rendering, LSP feature coverage, debugging and asset workflows will arrive in subsequent milestones.
