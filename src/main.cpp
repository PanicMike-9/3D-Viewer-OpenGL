// glad and glfw libraries
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// OpenGL math or glm
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// basic C++ libs
// #include <iostream>
#include <print>
#include <array>

// header files
#include "shader.hpp"
#include "camera.hpp"
#include "model.hpp"
#include "mesh.hpp"
#include "light_manager.hpp"
#include "input_callbacks.hpp"
#include "editor_ui.hpp"
#include "geometry/sphere.hpp"

// ImGui header files
#include "imgui.h"

// window height, width and aspect ratio values
constexpr int WIN_WIDTH = 1280;
constexpr int WIN_HEIGHT = 720;
constexpr float WIN_ASPECT = static_cast<float>(WIN_WIDTH) / static_cast<float>(WIN_HEIGHT);

constexpr std::size_t MAX_POINT_LIGHTS {4};
constexpr std::array<glm::vec3, MAX_POINT_LIGHTS> point_lights_pos 
{    
    glm::vec3{ 4.0f,  3.0f, 0.0f},
    glm::vec3{-4.0f,  3.0f, 0.0f},
    glm::vec3{ 4.0f,  3.0f, 1.0f},
    glm::vec3{-4.0f,  3.0f, 1.0f},
};

inline void managed_point_light(LightManager& light_manager)
{
    // point light colors
    constexpr glm::vec3 neon_cyan     {0.0f, 0.9f, 1.0f};
    constexpr glm::vec3 hot_magenta   {1.0f, 0.0f, 0.6f};
    constexpr glm::vec3 sunset_orange {1.0f, 0.35f, 0.1f};
    constexpr glm::vec3 royal_purple  {0.45f, 0.2f, 0.7f};

    // for grey monochromatic ambient light
    // constexpr glm::vec3 pl_ambient {0.02f, 0.02f, 0.02f};

    constexpr float pl_constant  {1.0f};
    constexpr float pl_linear    {0.09f};
    constexpr float pl_quadratic {0.032f};

    constexpr std::array<glm::vec3, MAX_POINT_LIGHTS> point_lights_colors 
    {
        neon_cyan, hot_magenta, sunset_orange, royal_purple
    };

    // running the loop 4 times, for 4 point lights and 4 colors
    for (std::size_t i {0}; i < MAX_POINT_LIGHTS; ++i)
    {
        PointLight light;

        light.position = point_lights_pos[i];

        // light.ambient  = pl_ambient; // monochrome, no tint
        light.ambient  = point_lights_colors[i] * 0.05f;
        light.diffuse  = point_lights_colors[i];
        light.specular = point_lights_colors[i];

        light.constant  = pl_constant;
        light.linear    = pl_linear;
        light.quadratic = pl_quadratic;

        light_manager.add_point_light(light);
    }
}

constexpr std::size_t MAX_SPOT_LIGHTS {2};
constexpr std::array<glm::vec3, MAX_SPOT_LIGHTS> spot_lights_pos
{
    glm::vec3{ 2.0f, 6.0f, 0.0f},
    glm::vec3{-2.0f, 6.0f, 0.0f},
};

inline void managed_spot_light(LightManager& light_manager)
{
    constexpr glm::vec3 royal_purple {0.45f, 0.2f, 0.7f};
    constexpr glm::vec3 gold_amber   {1.0f, 0.6f, 0.2f};

    // for grey monochromatic ambient light
    // constexpr glm::vec3 sl_ambient   {0.0f, 0.0f, 0.0f};

    constexpr glm::vec3 sl_direction {0.0f, -1.0f, 0.0f};

    constexpr float sl_constant  {1.0f};
    constexpr float sl_linear    {0.09f};
    constexpr float sl_quadratic {0.032f};

    float sl_cut_off       {glm::cos(glm::radians(12.5f))};
    float sl_outer_cut_off {glm::cos(glm::radians(17.5f))};

    constexpr std::array<glm::vec3, MAX_SPOT_LIGHTS> spot_lights_colors {royal_purple, gold_amber};

    for (std::size_t i {0}; i < MAX_SPOT_LIGHTS; ++i)
    {
        SpotLight light;
        light.position  = spot_lights_pos[i];
        light.direction = sl_direction;

        // light.ambient  = sl_ambient;
        light.ambient  = spot_lights_colors[i] * 0.05f;
        light.diffuse  = spot_lights_colors[i];
        light.specular = spot_lights_colors[i];

        light.constant  = sl_constant;
        light.linear    = sl_linear;
        light.quadratic = sl_quadratic;

        light.cut_off       = sl_cut_off;
        light.outer_cut_off = sl_outer_cut_off;

        light_manager.add_spot_light(light);
    }
}

inline void window_background_color()
{
    // rgb phases
    constexpr float red_bgc   {0.1f};
    constexpr float green_bgc {0.1f};
    constexpr float blue_bgc  {0.12f};
    glClearColor(red_bgc, green_bgc, blue_bgc, 1.0f); 
}    

constexpr float cube_vertices[] = 
{
   -0.5f, -0.5f, -0.5f, 
    0.5f, -0.5f, -0.5f,  
    0.5f,  0.5f, -0.5f,  
    0.5f,  0.5f, -0.5f,  
   -0.5f,  0.5f, -0.5f, 
   -0.5f, -0.5f, -0.5f, 

   -0.5f, -0.5f,  0.5f, 
    0.5f, -0.5f,  0.5f,  
    0.5f,  0.5f,  0.5f,  
    0.5f,  0.5f,  0.5f,  
   -0.5f,  0.5f,  0.5f, 
   -0.5f, -0.5f,  0.5f, 

   -0.5f,  0.5f,  0.5f, 
   -0.5f,  0.5f, -0.5f, 
   -0.5f, -0.5f, -0.5f, 
   -0.5f, -0.5f, -0.5f, 
   -0.5f, -0.5f,  0.5f, 
   -0.5f,  0.5f,  0.5f, 

    0.5f,  0.5f,  0.5f,  
    0.5f,  0.5f, -0.5f,  
    0.5f, -0.5f, -0.5f,  
    0.5f, -0.5f, -0.5f,  
    0.5f, -0.5f,  0.5f,  
    0.5f,  0.5f,  0.5f,  

   -0.5f, -0.5f, -0.5f, 
    0.5f, -0.5f, -0.5f,  
    0.5f, -0.5f,  0.5f,  
    0.5f, -0.5f,  0.5f,  
   -0.5f, -0.5f,  0.5f, 
   -0.5f, -0.5f, -0.5f, 

   -0.5f,  0.5f, -0.5f, 
    0.5f,  0.5f, -0.5f,  
    0.5f,  0.5f,  0.5f,  
    0.5f,  0.5f,  0.5f,  
   -0.5f,  0.5f,  0.5f, 
   -0.5f,  0.5f, -0.5f, 
};

inline void create_light_gizmo(LightManager& light_manager, Shader& gizmo_shader)
{
    // cube gizmo configuration (temporary)
    unsigned int cube_vao, cube_vbo;
    glGenVertexArrays(1, &cube_vao);
    glGenBuffers(1, &cube_vbo);

    glBindBuffer(GL_ARRAY_BUFFER, cube_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);

    glBindVertexArray(cube_vao);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(cube_vao);

    // auto deduces to: const ManagedPointLight&
    // [id, light], structure creates
    // id    -> ManagedPointLight::id
    // light -> ManagedPointLight::light
    for (const auto& [id, light] : light_manager.get_all_point_lights())
    {
        glm::mat4 gizmo_model = glm::mat4(1.0f);
        gizmo_shader.set_mat4("model", gizmo_model);

        gizmo_model = glm::mat4(1.0f);
        gizmo_model = glm::translate(gizmo_model, light.position);
        gizmo_model = glm::scale(gizmo_model, glm::vec3(0.2f));
        gizmo_shader.set_mat4("model", gizmo_model);

        gizmo_shader.set_vec3("lightColor", light.diffuse);

        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    // auto deduces to: const ManagedSpotLight&
    // [id, light], structure creates
    // id    -> ManagedSpotLight::id
    // light -> ManagedSpotLight::light
    for (const auto& [id, light] : light_manager.get_all_spot_lights())
    {
        glm::mat4 gizmo_model = glm::mat4(1.0f);
        gizmo_shader.set_mat4("model", gizmo_model);

        gizmo_model = glm::mat4(1.0f);
        gizmo_model = glm::translate(gizmo_model, light.position);
        gizmo_model = glm::scale(gizmo_model, glm::vec3(0.5f));
        gizmo_shader.set_mat4("model", gizmo_model);

        gizmo_shader.set_vec3("lightColor", light.diffuse);

        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    glBindVertexArray(0);
}

inline void toggle_cursor(GLFWwindow* window)
{
    static bool gui_mode {true};
    static bool p_key_was_pressed {false};

    bool p_key_is_pressed {glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS};

    if (p_key_is_pressed && !p_key_was_pressed)
    {
        gui_mode = !gui_mode;

        if (gui_mode)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            std::println("Cursor Normal");
        }
        else
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            std::println("Cursor Disabled");
        }
    }
    p_key_was_pressed = p_key_is_pressed;
}

void begin_stencil_write()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilMask(0xFF);
}

void begin_stencil_outline(Shader& outline_shader, glm::mat4& model, glm::mat4& view, glm::mat4& projection,
                           glm::vec3& outline_color)
{
    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    glStencilMask(0x00);
    glDisable(GL_DEPTH_TEST);

    outline_shader.use();
    outline_shader.set_mat4("model", model);
    outline_shader.set_mat4("view", view);
    outline_shader.set_mat4("projection", projection);
    outline_shader.set_vec3("outline_color", outline_color);

    outline_shader.set_float("outline_thickness", 0.015f);

}

void end_stencil_outline()
{
    glStencilFunc(GL_ALWAYS, 0, 0xFF);
    glEnable(GL_DEPTH_TEST);
    glStencilMask(0xFF);
}

void create_sphere(Shader& sphere_shader, Mesh& sphere_mesh, glm::mat4& projection, glm::mat4& view)
{
    sphere_shader.use();

    glm::mat4 sphere_model = glm::mat4(1.0f);
    sphere_model = glm::translate(sphere_model, glm::vec3(0.0f, 3.0f, 0.0f));

    sphere_shader.set_mat4("projection", projection);
    sphere_shader.set_mat4("view", view);
    sphere_shader.set_mat4("model", sphere_model);

    sphere_mesh.draw(sphere_shader);
}

LightManager light_manager;

int main()
{
    glfwInit();

    GLFWwindow* main_window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, "Testing Sphere Class", nullptr, nullptr);

    if (!main_window)   
    {
        std::println("COULD NOT CREATE WINDOW!");
        glfwTerminate();
        return -1;
    }

    std::println("WINDOW CREATED!");

    // create window
    glfwMakeContextCurrent(main_window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::println("COULD NOT INITIALIZE GLAD");
        return -1;
    }

    std::println("GLAD LOADED!");

    // for consistent frame-rate 
    float delta_time {0.0f};
    float last_frame {0.0f};

    // camera class obj
    Camera camera;

    glfwSetWindowUserPointer(main_window, &camera);

    // set cursor position and call the mouse_callback
    glfwSetCursorPosCallback(main_window, mouse_callback);

    // set scroll wheel callback for zoom
    glfwSetScrollCallback(main_window, scroll_callback);

    // enable depth test to view in 3d
    glEnable(GL_DEPTH_TEST);

    window_background_color();

    // shader code files
    Shader shader("shaders/v_shader.vert", "shaders/f_shader.frag");
    Shader gizmo_shader("shaders/gizmo.vert", "shaders/gizmo.frag");

    Shader outline_shader("shaders/obj_outline.vert", "shaders/obj_outline.frag");

    // load assets
    Model hum_model_1("assets/models/low_poly_human/scene.gltf");
    Model hum_model_2("assets/models/low_poly_human/scene.gltf");
    Model floor("assets/models/checkered_tile_floor/scene.gltf");

    ui::init_gui_window(main_window);
    glm::vec3 border_color {};

    // sphere testing
    Shader sphere_shader("shaders/sphere.vert", "shaders/sphere.frag");
    Sphere sphere(48);
    Mesh sphere_mesh(sphere.get_vertices(), sphere.get_indices());

    // main render loop
    while (!glfwWindowShouldClose(main_window))
    {
        glfwPollEvents();

        ui::start_gui_window_frame();
        toggle_cursor(main_window);

        // calculate delta time 
        float current_frame {static_cast<float>(glfwGetTime())}; 
        delta_time = current_frame - last_frame;
        last_frame = current_frame;

        exit_window(main_window); 

        // clear screen's color memory to background color
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        // main view and projection, used everywhere
        glm::mat4 view = camera.get_view_matrix();
        glm::mat4 projection = camera.get_projection_matrix(WIN_ASPECT);

        // call all primitive shapes on top (just for testing)
        create_sphere(sphere_shader, sphere_mesh, projection, view);

        // shader code (make sure to call at the top)
        shader.use(); 

        camera_controller(main_window, camera, delta_time);

        shader.set_mat4("view", view);
        shader.set_mat4("projection", projection);

        shader.set_vec3("view_pos", camera.position);

        // set-up gizmo cube using light shader
        gizmo_shader.use();

        gizmo_shader.set_mat4("projection", projection);
        gizmo_shader.set_mat4("view", view);

        create_light_gizmo(light_manager, gizmo_shader);

        // directional light (disabled in LightManager)
        light_manager.update_shader_uniforms(shader);

        // manage light casters
        managed_point_light(light_manager);
        managed_spot_light(light_manager);


        // create GUI window
        ui::create_gui_window("Border Color", border_color);

        // material properties
        constexpr int mat_diffuse  {0};
        constexpr int mat_specular {1};
        constexpr float shininess  {128.0f};

        shader.set_int("material.texture_diffuse1", mat_diffuse);
        shader.set_int("material.texture_specular1", mat_specular);
        shader.set_float("material.shine", shininess);

        // floor flat plane texture
        glm::mat4 floor_plane = glm::mat4(1.0f);
        floor_plane = glm::translate(floor_plane, glm::vec3(0.0f));
        floor_plane = glm::scale(floor_plane, glm::vec3(0.25f));

        // rotate the plane -90 radians on x axis
        floor_plane = glm::rotate(floor_plane, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

        shader.set_mat4("model", floor_plane);
        floor.draw(shader);

        // render the model poly-human 1
        begin_stencil_write();

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(-2.0f, 0.0f, 0.0f)); 
        model = glm::scale(model, glm::vec3(0.2f)); // model size/scale

        // model rotation speed
        float rotate_by {static_cast<float>(glfwGetTime()) * 0.8f};

        // rotate the model on y-axis, for presentation 
        model = glm::rotate(model, rotate_by, glm::vec3(0.0f, 1.0f, 0.0f));

        shader.set_mat4("model", model);
        hum_model_1.draw(shader); // main shader

        // render the model poly-human 2
        glm::mat4 model_2 = glm::mat4(1.0f);
        model_2 = glm::translate(model_2, glm::vec3(2.0f, 0.0f, 0.0f)); 
        model_2 = glm::scale(model_2, glm::vec3(0.2f)); 

        // rotate the model on y-axis, for presentation
        model_2 = glm::rotate(model_2, rotate_by, glm::vec3(0.0f, 1.0f, 0.0f));

        shader.set_mat4("model", model_2);
        hum_model_2.draw(shader); // main shader

        #if 0 
        // higher FPS when disabled temporarily (for testing)
        begin_stencil_outline(outline_shader, model, view, projection, border_color);
        hum_model_1.draw(outline_shader);

        begin_stencil_outline(outline_shader, model_2, view, projection, border_color);
        hum_model_2.draw(outline_shader);
        #endif

        end_stencil_outline();

        ui::render_gui_window();

        framebuffer_size_callback(main_window, WIN_WIDTH, WIN_HEIGHT);
        glfwSwapBuffers(main_window);
    }

    ui::shutdown_gui_window();

    // destroy window & terminate
    glfwDestroyWindow(main_window);
    std::println("glfwDestroyWindow(window) EXECUTED");

    glfwTerminate();
    std::println("glfwTerminate() EXECUTED");

    return 0;
}