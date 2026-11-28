#pragma once

#include <memory>

#include <vox/graphics/GraphicsAPI.hpp>

namespace vox::graphics {

struct GraphicsBackendInfo final {
    GraphicsAPI api;
    const char* name;
    unsigned int majorVersion;
    unsigned int minorVersion;
};

class GraphicsBackend {
public:
    virtual ~GraphicsBackend() = default;

    [[nodiscard]] virtual const GraphicsBackendInfo& GetInfo() const noexcept = 0;
};

[[nodiscard]] std::unique_ptr<GraphicsBackend> CreateGraphicsBackend(GraphicsAPI api);

} // namespace vox::graphics
