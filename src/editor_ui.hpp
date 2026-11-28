#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "imgui.h"

namespace ui
{

void init_gui_window(GLFWwindow* main_window);
void start_gui_window_frame();
void create_gui_window(const char* gui_win_name, glm::vec3& stencil_border_color_1);
void render_gui_window();
void shutdown_gui_window();

} // namespace ui