#include <vox/graphics/VulkanBackend.hpp>

namespace vox::graphics {

const GraphicsBackendInfo& VulkanBackend::GetInfo() const noexcept {
    static constexpr GraphicsBackendInfo info{
        GraphicsAPI::Vulkan,
        "Vulkan",
        1,
        3
    };
    return info;
}

} // namespace vox::graphics
