cmake_minimum_required(VERSION 3.20)
project(Lone-EFT-DMA-Radar-CPP VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source and Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# --- Dependencies ---

include(FetchContent)

# 1. ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui
    GIT_TAG        docking
)
FetchContent_MakeAvailable(imgui)

# 2. JSON (for config/data if needed)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG        v3.11.2
)
FetchContent_MakeAvailable(json)

# --- Sources ---

# Gather ImGui Sources (Manually because ImGui doesn't have a CMakeLists by default that builds a lib easily in all configs)
set(IMGUI_DIR ${imgui_SOURCE_DIR})
file(GLOB IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
)

# Main Sources
file(GLOB_RECURSE SOURCES "src/*.cpp")

# --- Executable ---

add_executable(${PROJECT_NAME} ${SOURCES} ${IMGUI_SOURCES})

# Include Paths
target_include_directories(${PROJECT_NAME} PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${json_SOURCE_DIR}/include
)

# Libraries
# Link against Direct3D 11, Direct3D Compiler, and standard Windows libs
target_link_libraries(${PROJECT_NAME} PRIVATE d3d11 d3dcompiler dwmapi)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /MP)
    # Use Unicode
    target_compile_definitions(${PROJECT_NAME} PRIVATE UNICODE _UNICODE)
endif()
