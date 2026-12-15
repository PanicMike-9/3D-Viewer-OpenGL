#include "scene_light.hpp"

namespace scene
{

void managed_point_light(LightManager& light_manager)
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

void managed_spot_light(LightManager& light_manager)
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

void init_lights(LightManager& light_manager)
{
    managed_point_light(light_manager);
    managed_spot_light(light_manager);
}

} // namespace scene