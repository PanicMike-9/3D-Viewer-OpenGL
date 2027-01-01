// glad and glfw libraries
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// OpenGL math or glm
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// basic C++ libs
#include <print>
#include <array>

// header files
#include "shader.hpp"
#include "camera.hpp"
#include "model.hpp"
#include "mesh.hpp"
//#include "light_manager.hpp"
#include "input_callbacks.hpp"
#include "editor_ui.hpp"
#include "geometry/sphere.hpp"
#include "scene_light.hpp"

// ImGui header files
#include "imgui.h"

// window height, width and aspect ratio values
constexpr int WIN_WIDTH  {1280};
constexpr int WIN_HEIGHT {720};

constexpr float WIN_ASPECT {static_cast<float>(WIN_WIDTH) / static_cast<float>(WIN_HEIGHT)};

inline void window_background_color()
{
    // rgb phases
    constexpr float red   {0.1f};
    constexpr float green {0.1f};
    constexpr float blue  {0.12f};

    glClearColor(red, green, blue, 1.0f); 
}    

inline void create_light_gizmo(LightManager& light_manager, Shader& gizmo_shader, Mesh& gizmo_mesh, 
                               const glm::mat4& projection, const glm::mat4& view)
{
    gizmo_shader.use();
    gizmo_shader.set_mat4("projection", projection);
    gizmo_shader.set_mat4("view", view);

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

        gizmo_mesh.draw(gizmo_shader);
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

        gizmo_mesh.draw(gizmo_shader);
    }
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

struct ShapeParams
{
    glm::vec3 pos      {0.0f};
    glm::vec3 scale    {1.0f};
    glm::vec3 rotation {0.0f};
    glm::vec4 color    {1.0f};
};

void create_sphere(Shader& sphere_shader, Mesh& sphere_mesh, 
    const glm::mat4& projection, const glm::mat4& view, const ShapeParams& param = {})
{
    sphere_shader.use();

    glm::mat4 sphere_model = glm::mat4(1.0f);
    sphere_model = glm::translate(sphere_model, param.pos);
    sphere_model = glm::scale(sphere_model, param.scale);

    sphere_shader.set_mat4("projection", projection);
    sphere_shader.set_mat4("view", view);
    sphere_shader.set_mat4("model", sphere_model);

    sphere_shader.set_vec4("sphereColor", param.color);

    sphere_mesh.draw(sphere_shader);
}

bool window_debug_msg(GLFWwindow* main_window)
{
    if (!main_window)   
    {
        std::println("COULD NOT CREATE WINDOW!");
        glfwTerminate();
        return false;
    }

    std::println("WINDOW CREATED!");

    // create window
    glfwMakeContextCurrent(main_window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::println("COULD NOT INITIALIZE GLAD!");
        return false;
    }

    std::println("GLAD LOADED!");

    return true;
}

void destroy_terminate_window(GLFWwindow* main_window)
{
    // destroy window & terminate
    glfwDestroyWindow(main_window);
    std::println("WINDOW DESTROYED!");

    glfwTerminate();
    std::println("WINDOW TERMINATED!");
}

float quad_vert[] =
{
    -1.0f,  1.0f, 0.0f, 1.0f,
    -1.0f, -1.0f, 0.0f, 0.0f,
     1.0f, -1.0f, 1.0f, 0.0f,

    -1.0f,  1.0f, 0.0f, 1.0f,
     1.0f, -1.0f, 1.0f, 0.0f,
     1.0f,  1.0f, 1.0f, 1.0f
};

void setup_filter_quad()
{
    unsigned int quad_vbo, quad_vao;
    glGenVertexArrays(1, &quad_vao);
    glGenBuffers(1, &quad_vbo);

    glBindVertexArray(quad_vao);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vert), &quad_vert, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);
}

LightManager light_manager;

int main()
{
    glfwInit();

    GLFWwindow* main_window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, "Testing Frame buffers", nullptr, nullptr);

    if (!window_debug_msg(main_window))
    {
        return -1;
    }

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

    //setup_filter_quad();

    // shader code files
    Shader shader("shaders/lighting_shader.vert", "shaders/lighting_shader.frag");

    Shader outline_shader("shaders/obj_outline.vert", "shaders/obj_outline.frag");

    Shader screen_shader("shaders/screen_shader.vert", "shaders/screen_shader.frag");

    // third-party 3D assets
    Model hum_model_1("assets/models/low_poly_human/scene.gltf");
    Model hum_model_2("assets/models/low_poly_human/scene.gltf");
    Model floor("assets/models/checkered_tile_floor/scene.gltf");

    ui::init_gui_window(main_window);
    glm::vec3 border_color {};

    // sphere testing
    Shader sphere_shader("shaders/light_gizmo.vert", "shaders/light_gizmo.frag");
    Sphere sphere(36);
    Mesh sphere_mesh(sphere.get_vertices(), sphere.get_indices());

    Shader blending_shader("shaders/unlit_shape.vert", "shaders/unlit_shape.frag");

    // framebuffer skeleton
    unsigned int frame_buffer {};
    glGenFramebuffers(1, &frame_buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, frame_buffer);

    unsigned int tex_color_buffer {};
    glGenTextures(1, &tex_color_buffer);
    glBindTexture(GL_TEXTURE_2D, tex_color_buffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, WIN_WIDTH, WIN_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex_color_buffer, 0);

    unsigned int render_buffer {};
    glGenRenderbuffers(1, &render_buffer);
    glBindRenderbuffer(GL_RENDERBUFFER, render_buffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, WIN_WIDTH, WIN_HEIGHT);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, render_buffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::println("ERROR::FRAMEBUFFER:: framebuffer is not complete!");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // screen quad setup
    unsigned int quad_vbo, quad_vao;
    glGenVertexArrays(1, &quad_vao);
    glGenBuffers(1, &quad_vbo);

    glBindVertexArray(quad_vao);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vert), &quad_vert, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);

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
        
        // framebuffer pass beginning
        glBindFramebuffer(GL_FRAMEBUFFER, frame_buffer);
        glClearColor(0.1f, 0.1f, 0.1f, 0.1f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        // main view and projection, used everywhere
        glm::mat4 view = camera.get_view_matrix();
        glm::mat4 projection = camera.get_projection_matrix(WIN_ASPECT);

        // shader code (make sure to call at the top)
        shader.use(); 

        camera_controller(main_window, camera, delta_time);

        shader.set_mat4("view", view);
        shader.set_mat4("projection", projection);
        shader.set_vec3("view_pos", camera.position);

        // gizmo
        create_light_gizmo(light_manager, sphere_shader, sphere_mesh, projection, view);

        // directional light (disabled in LightManager)
        light_manager.update_shader_uniforms(shader);

        // manage light casters
        scene::init_lights(light_manager);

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

        // semi-transparent sphere using blend function
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // default (simply enabling GL_CULL_FACE globally should be enough)
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);

        #if 0
        // custom 
        glCullFace(GL_FRONT);
        glFrontFace(GL_CW);
        #endif

        create_sphere(blending_shader, sphere_mesh, projection, view, 
                     {
                        .pos = {0.0f, 3.0f, 0.0f},
                        .scale = {1.0f, 1.0f, 1.0f},
                        .color = {0.2f, 0.75f, 0.5f, 0.50f},
                     });

        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);

        // framebuffer second pass
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClearColor(0.1f, 0.1f, 0.1f, 0.1f);
        glClear(GL_COLOR_BUFFER_BIT);

        // enabling screen shader on the quad
        screen_shader.use();
        glBindVertexArray(quad_vao);
        glDisable(GL_DEPTH_TEST);
        glBindTexture(GL_TEXTURE_2D, tex_color_buffer);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        ui::render_gui_window();

        framebuffer_size_callback(main_window, WIN_WIDTH, WIN_HEIGHT);
        glfwSwapBuffers(main_window);
    }

    ui::shutdown_gui_window();

    destroy_terminate_window(main_window);

    return 0;
}