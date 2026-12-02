cmake_minimum_required(VERSION 3.10)
project(MinecraftCpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

# Собираем все .cpp файлы из src/
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Добавляем файлы ImGui (они лежат в external/imgui)
set(IMGUI_SOURCES
    "external/imgui/imgui.cpp"
    "external/imgui/imgui_draw.cpp"
    "external/imgui/imgui_tables.cpp"
    "external/imgui/imgui_widgets.cpp"
    "external/imgui/backends/imgui_impl_glfw.cpp"
    "external/imgui/backends/imgui_impl_opengl3.cpp"
)

add_executable(MinecraftCpp ${SOURCES} ${IMGUI_SOURCES})

target_include_directories(MinecraftCpp PRIVATE
    ${GLFW_INCLUDE_DIRS}
    ${GLEW_INCLUDE_DIRS}
    ${OPENGL_INCLUDE_DIRS}
    ${GLM_INCLUDE_DIRS}
    "external"               # для stb_image.h
    "external/imgui"         # для заголовков ImGui
    "external/imgui/backends" # для бекендов
)

target_link_libraries(MinecraftCpp PRIVATE
    glfw
    GLEW::GLEW
    ${OPENGL_LIBRARIES}
    glm::glm
)

target_compile_definitions(MinecraftCpp PRIVATE GLEW_STATIC)

# Копирование ассетов
add_custom_command(TARGET MinecraftCpp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    ${CMAKE_BINARY_DIR}/assets)