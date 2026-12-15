cmake_minimum_required(VERSION 3.10)

project(3dViewerOpenGL)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# all required project files
add_executable(app src/main.cpp 
                   src/glad.c 
                   src/shader.cpp 
                   src/camera.cpp
                   src/mesh.cpp
                   src/model.cpp
                   src/light_manager.cpp
                   src/input_callbacks.cpp
                   src/editor_ui.cpp
                   src/geometry/sphere.cpp
                   src/scene_light.cpp
              )

# final app.exe
target_include_directories(app PRIVATE 
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/vendor/imgui
)

include(FetchContent)
FetchContent_Declare( 
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.0
)
FetchContent_MakeAvailable(glm)

# GLM itegration
target_include_directories(app PRIVATE ${glm_SOURCE_DIR})

# Assimp integration
add_subdirectory(assimp)
target_link_libraries(app PRIVATE assimp)

target_link_libraries(app
PRIVATE 
opengl32
${CMAKE_SOURCE_DIR}/lib/glfw3.lib
)

# ImGUI integration
# target_include_directories(${3dViewerOpenGL} PRIVATE vendor/imgui)
target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR}/vendor/imgui)

set(IMGUI_SOURCES
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui_impl_glfw.cpp
    ${CMAKE_SOURCE_DIR}/vendor/imgui/imgui_impl_opengl3.cpp
)

target_sources(app PRIVATE ${IMGUI_SOURCES})

# Automatically copy .dll dependencies
if(WIN32)
    add_custom_command(TARGET app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:assimp>
            $<TARGET_FILE_DIR:app>
)
endif()
