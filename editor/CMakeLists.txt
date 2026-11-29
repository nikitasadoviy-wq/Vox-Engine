find_package(Qt6 6.6 REQUIRED COMPONENTS Core Gui Widgets)

qt_add_executable(VoxIDE WIN32
    src/main.cpp
    src/MainWindow.cpp
    src/Lsp/LspClient.cpp
    include/vox/ide/MainWindow.hpp
    include/vox/ide/Lsp/LspClient.hpp
)

add_executable(Vox::IDE ALIAS VoxIDE)

set_target_properties(VoxIDE PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

target_include_directories(VoxIDE
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(VoxIDE
    PRIVATE
        Vox::Core
        Vox::Platform
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

target_compile_features(VoxIDE PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(VoxIDE PRIVATE /W4 /permissive-)
endif()
