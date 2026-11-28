#include "editor_ui.hpp"

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

namespace ui
{

void init_gui_window(GLFWwindow* main_window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    // disable imgui.ini file generation
    io.IniFilename = nullptr;

    ImGui_ImplGlfw_InitForOpenGL(main_window, true);
    ImGui_ImplOpenGL3_Init("#version 410 core");
}

void start_gui_window_frame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

// implement light on and off using the gui window
void create_gui_window(const char* gui_win_name, glm::vec3& stencil_border_color_1)
{
    ImGuiIO& io = ImGui::GetIO();

    ImGui::Begin(gui_win_name);
    ImGui::Text("FPS %.1f", io.Framerate);
    ImGui::ColorEdit3("B1", (float*)&stencil_border_color_1);

    ImGui::End();
}

void render_gui_window()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void shutdown_gui_window()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

} // namespace ui