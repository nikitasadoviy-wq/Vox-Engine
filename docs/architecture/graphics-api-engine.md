# Vox Graphical API Engine (Vox GAE)

Vox GAE is the graphics API boundary inside Vox Engine. It keeps the renderer
independent from a specific graphics API implementation.

## Initial backends

- **Vulkan 1.3** — primary backend.
- **OpenGL 4.6** — secondary compatibility and development backend.

## Current foundation

This change introduces the public API selection type, backend metadata
interface, concrete backend descriptors, a backend factory, and the CMake
library target.

The backend classes are intentionally metadata-only at this stage. They do
not create a Vulkan instance, OpenGL context, device, swapchain, or render
commands yet. Those capabilities will be added in later implementation steps.

## Intended layering

```text
Vox Renderer
    |
    v
Vox GAE
    |
    +-- Graphics API abstraction
    |
    +-- Vulkan backend
    |
    +-- OpenGL backend
```

The abstraction must not pretend that every API exposes identical features.
Backend capabilities will be queried explicitly as real API integration is
implemented.
