# Vox IDE Architecture

- Status: Proposed architecture; foundation implementation in progress.
- Product: Game-development IDE for Vox Engine projects.
- Initial platform: Windows 10/11 x64.
- UI stack: Qt 6 Widgets (dockable desktop workspace).
- Core implementation: C++20.
- Language intelligence: Language Server Protocol (LSP).
- Debugging protocol: Debug Adapter Protocol (DAP), adapter-driven.

## 1. Product boundaries

Vox IDE is a standalone desktop application. It consumes the engine through stable public APIs and project/build interfaces. Engine runtime code must not depend on editor code or Qt.

The IDE is not a general-purpose replacement for every programming environment. Its primary workflow is creating, editing, running, debugging, and packaging games built with Vox Engine.

## 2. High-level architecture

```text
+------------------------------------------------------------------+
|                           Vox IDE                                |
|                                                                  |
|  Workspace Shell                                                 |
|  +-----------+ +-----------+ +-----------+ +------------------+  |
|  | Project   | | Scene     | | Inspector | | Content Browser   |  |
|  | Explorer  | | Hierarchy | |           | |                  |  |
|  +-----------+ +-----------+ +-----------+ +------------------+  |
|  +-------------------------------+ +--------------------------+  |
|  | Code Workspace                | | Game / Scene Viewport     |  |
|  | tabs, navigation, diagnostics  | | Vox Renderer integration |  |
|  +-------------------------------+ +--------------------------+  |
|  +-------------------------------------------------------------+ |
|  | Output | Problems | Debug | Console | Build | Profiler       | |
|  +-------------------------------------------------------------+ |
|                                                                  |
|  Application Services                                            |
|  Project | Documents | Commands | Layout | Settings | Sessions   |
|                                                                  |
|  Tooling Services                                                |
|  LSP Client | DAP Client | Build Orchestrator | Asset Importer    |
+-------------------------------+----------------------------------+
                                |
                    Public Engine / Tool APIs
                                |
+-------------------------------v----------------------------------+
| Vox Engine                                                        |
| Core | Platform | ECS | Scene | Renderer | Assets | Physics | ... |
+------------------------------------------------------------------+
```

## 3. Application and UI layer

### 3.1 Workspace shell

Owns the main window, menu/command routing, toolbars, dock layout, status bar, workspace sessions, and keyboard shortcut registry. Panels are independently dockable and their layout is persisted per workspace.

### 3.2 Primary panels

- **Project Explorer:** project files, source tree, filters, context actions.
- **Scene Hierarchy:** entity tree, selection, parent/child operations.
- **Inspector:** component properties, editable fields, reset-to-default, multi-selection.
- **Scene Viewport:** renderer-backed scene view, camera controls, selection and transform gizmos.
- **Game Viewport:** play-mode output from the runtime.
- **Content Browser:** asset folders, metadata, thumbnails, import status.
- **Code Workspace:** tabbed documents, split views, navigation, diagnostics, symbol outline.
- **Output:** build output, engine logs, task output.
- **Problems:** compiler and language-server diagnostics.
- **Debug:** call stack, locals, watches, breakpoints, threads.
- **Profiler:** frame timing, CPU/GPU markers, memory and asset statistics.
- **Console:** searchable runtime/editor log stream.

### 3.3 UI technology

Qt 6 Widgets is the initial desktop shell because it provides native Windows integration, dockable panels, menus, actions, accessibility and mature model/view APIs. The UI toolkit is confined to the editor target; it is not linked into Vox Engine runtime libraries.

The initial code editing surface is a replaceable widget behind a document/editor interface. Syntax coloring, completion popups, diagnostics, semantic tokens, code folding and symbol navigation are added incrementally. The first foundation uses Qt text widgets only as a temporary editing surface; it is not presented as a finished code editor.

The scene viewport will eventually host the engine's renderer through a dedicated native-surface integration. Renderer implementation remains independent of Qt.

## 4. Code editing and language intelligence

### 4.1 Document model

A document service owns open documents, file identity, dirty state, encoding, line endings, save/reload operations, tab lifetime and workspace recovery. Views are separate from document storage so one document can appear in multiple split views.

### 4.2 Editor components

- Text buffer and document/view abstraction.
- Language-aware lexical highlighting.
- Completion and signature-help UI.
- Diagnostics gutter and inline markers.
- Find/replace and project-wide search.
- Go to definition/declaration, references, rename and symbol outline.
- Formatting and code actions.
- Per-language configuration and toolchain discovery.

### 4.3 LSP client

The IDE implements the Language Server Protocol client transport and lifecycle. Language servers remain separate child processes, not libraries linked into the IDE.

Initial language servers:
- C/C++: clangd.
- Rust: rust-analyzer (later milestone).

The LSP subsystem is split into:
- JSON-RPC message model and Content-Length framing.
- Process manager using QProcess.
- Request/notification dispatcher with request IDs.
- Initialize/shutdown lifecycle and capability negotiation.
- Workspace/document synchronization.
- Diagnostics, completion, hover, navigation, references, rename and code actions.
- Server configuration, restart and crash reporting.

The IDE owns the UI and client. clangd/rust-analyzer provide language intelligence. No server is assumed to be installed; missing servers are surfaced as actionable setup diagnostics.

## 5. Project system

A Vox project is described by a versioned `.voxproj` manifest. The project service validates the manifest, resolves project-relative paths, discovers source/assets, manages startup scene, build configurations and toolchain settings.

The project format must be:
- Human-readable and versioned.
- Stable across IDE versions.
- Independent from absolute machine-specific paths where possible.
- Safe to load with explicit validation and migration.
- Usable by command-line tools without launching the IDE.

Initial project data includes project name, schema version, engine version requirement, source roots, asset roots, startup scene, target platforms and build profiles.

## 6. Scene and asset workflows

Scene editing operates on engine-facing scene documents, not UI-owned copies of runtime objects. The editor uses commands/transactions for undo and redo. Selection, hierarchy and inspector views subscribe to scene model changes.

Asset import is handled by standalone tools and engine asset services. The Content Browser displays source assets, imported artifacts, metadata, dependencies and import errors. Asset processing must be deterministic and suitable for command-line/CI use.

## 7. Build, run and package

The Build Orchestrator coordinates CMake configure/build, selected toolchain, build profile, diagnostics parsing, cancellation, progress and output capture. It must not shell-concatenate untrusted paths or arguments; processes are launched with explicit argument lists.

Initial build backend: CMake + Ninja + MSVC. Later backends may be added behind an interface.

Run/Play launches the game runtime as a separate process with a project/build configuration. The IDE can attach a debugger, stream logs and stop the process. Packaging creates reproducible output bundles from explicit build artifacts and asset manifests.

## 8. Debugging

The debugger UI is based on the Debug Adapter Protocol (DAP). A DAP client handles initialize, launch/attach, breakpoints, continue/step, stack traces, scopes, variables, watches, threads and output events.

Debug adapters are configured per toolchain. The IDE must not hard-code a single compiler debugger into its UI. Adapter discovery and actual Windows/MSVC support will be validated in a dedicated milestone before promising a specific adapter.

## 9. Renderer and play mode

The editor and runtime share engine libraries, not editor state. Scene Viewport uses an editor camera and editor-only overlays. Game Viewport displays the running game's output. Play mode uses a controlled runtime session with explicit enter/exit behavior and a clear policy for applying or discarding runtime changes.

Vulkan renderer integration is staged after the desktop shell and engine rendering foundation exist. The initial IDE shell uses a placeholder viewport.

## 10. Internal module boundaries

```text
editor/
  app/             startup, application lifetime
  shell/           main window, menus, dock layout, commands
  project/         manifest, workspace, project discovery
  documents/       document model, file operations, sessions
  code/            editor views, language UI, navigation
  lsp/             JSON-RPC, process, LSP client and features
  debug/           DAP transport, sessions, breakpoints, views
  scene/           scene document bridge, hierarchy, inspector
  viewport/        scene/game viewport integration
  assets/           content browser and import workflow
  build/            CMake/Ninja orchestration and diagnostics
  panels/           output, problems, console, profiler
  settings/         preferences, keymaps, toolchain discovery
  resources/        icons, themes, default layouts
```

Dependency direction:
- UI panels depend on application services and domain interfaces.
- Domain services do not depend on concrete widgets.
- LSP/DAP/build process services are isolated from the UI.
- Editor may depend on engine public APIs; engine never depends on editor.
- Qt is linked only by VoxIDE and editor-specific libraries.

## 11. Threading and reliability

UI work stays on the Qt main thread. LSP/DAP process I/O and build execution are asynchronous. Long-running imports/builds must report progress and support cancellation where the underlying operation permits it. All process output is bounded and streamed; crashes and malformed protocol messages are reported without freezing the UI.

## 12. Security and project loading

Projects and language-server commands can execute external tools. The IDE must display resolved tool paths and launch configurations, avoid silently executing arbitrary project hooks, and keep process arguments separate. Workspace trust and confirmation for first-time build/debug commands will be added before automatic task execution is enabled.

## 13. Testing strategy

- Unit tests: JSON-RPC framing, LSP request routing, project manifest parsing, document state, command routing.
- Integration tests: fake language server, fake debug adapter, CMake build fixture, process crash/restart.
- UI tests: startup, panel layout, open/save document, project load.
- End-to-end: open sample project, launch clangd, build, run and capture logs.

## 14. Delivery milestones

1. **IDE Foundation:** Qt application, dockable shell, project explorer, scene hierarchy, inspector, content browser, output panel, document tabs, open/save, settings/layout persistence.
2. **Project System:** `.voxproj` schema, project creation/open/recent projects, workspace state.
3. **Code Editor:** editor abstraction, syntax highlighting, diagnostics gutter, find/replace, split views.
4. **LSP Foundation:** JSON-RPC framing, process lifecycle, initialize/shutdown, clangd diagnostics and completion.
5. **LSP Features:** navigation, references, rename, formatting, code actions and rust-analyzer.
6. **Build & Run:** CMake/Ninja/MSVC orchestration, diagnostics, runtime launch and log streaming.
7. **Debugger:** DAP client, adapter configuration, breakpoints, stack/locals/watches.
8. **Scene Editor:** engine scene bridge, hierarchy/inspector editing, undo/redo, selection.
9. **Renderer Viewports:** Vulkan scene/game viewport, camera and gizmos.
10. **Assets & Profiling:** import pipeline, content thumbnails, dependency view, profiler.
11. **Packaging & Release:** project packaging, installer, crash reporting and stable release process.

## 15. Non-goals for the first foundation

The first IDE milestone is not a complete engine editor, not a finished code editor, and not a working debugger. It establishes a maintainable application shell and clear subsystem contracts so later capabilities can be added without coupling everything into one main-window class.
