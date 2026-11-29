add_library(VoxGraphics STATIC
    src/GraphicsBackend.cpp
    src/VulkanBackend.cpp
    src/OpenGLBackend.cpp
)

add_library(Vox::Graphics ALIAS VoxGraphics)

target_include_directories(VoxGraphics
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(VoxGraphics PUBLIC cxx_std_20)
target_link_libraries(VoxGraphics PUBLIC Vox::Core)

if(MSVC)
    target_compile_options(VoxGraphics PRIVATE /W4 /permissive-)
endif()
