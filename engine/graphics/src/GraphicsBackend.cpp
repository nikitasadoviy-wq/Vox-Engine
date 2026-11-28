#include <vox/graphics/GraphicsBackend.hpp>

#include <vox/graphics/OpenGLBackend.hpp>
#include <vox/graphics/VulkanBackend.hpp>

namespace vox::graphics {

std::unique_ptr<GraphicsBackend> CreateGraphicsBackend(GraphicsAPI api) {
    switch (api) {
    case GraphicsAPI::Vulkan:
        return std::make_unique<VulkanBackend>();
    case GraphicsAPI::OpenGL:
        return std::make_unique<OpenGLBackend>();
    }

    return nullptr;
}

} // namespace vox::graphics
