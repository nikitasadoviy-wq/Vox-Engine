cmake_minimum_required(VERSION 3.25)

project(VoxEngine
    VERSION 0.1.0
    DESCRIPTION "A custom Windows-first 3D game engine"
    LANGUAGES C CXX
)

if(NOT WIN32)
    message(FATAL_ERROR "Vox Engine currently supports Windows only.")
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(VOX_BUILD_SANDBOX "Build the Vox Engine sandbox application" ON)
option(VOX_BUILD_IDE "Build the Vox IDE desktop application (requires Qt 6)" OFF)

add_subdirectory(engine/core)
add_subdirectory(engine/platform)
add_subdirectory(engine/graphics)

if(VOX_BUILD_SANDBOX)
    add_subdirectory(sandbox)
endif()

if(VOX_BUILD_IDE)
    add_subdirectory(editor)
endif()
