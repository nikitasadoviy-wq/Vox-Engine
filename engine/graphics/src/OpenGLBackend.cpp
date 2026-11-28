#include <vox/graphics/OpenGLBackend.hpp>

namespace vox::graphics {

const GraphicsBackendInfo& OpenGLBackend::GetInfo() const noexcept {
    static constexpr GraphicsBackendInfo info{
        GraphicsAPI::OpenGL,
        "OpenGL",
        4,
        6
    };
    return info;
}

} // namespace vox::graphics
