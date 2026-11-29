#pragma once

#include <vox/graphics/GraphicsBackend.hpp>

namespace vox::graphics {

class OpenGLBackend final : public GraphicsBackend {
public:
    [[nodiscard]] const GraphicsBackendInfo& GetInfo() const noexcept override;
};

} // namespace vox::graphics
