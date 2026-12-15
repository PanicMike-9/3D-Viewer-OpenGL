#pragma once

#include <array>
#include "light_manager.hpp"

namespace scene
{

constexpr std::size_t MAX_POINT_LIGHTS {4};
constexpr std::array<glm::vec3, MAX_POINT_LIGHTS> point_lights_pos 
{    
    glm::vec3{ 4.0f,  3.0f, 0.0f},
    glm::vec3{-4.0f,  3.0f, 0.0f},
    glm::vec3{ 4.0f,  3.0f, 1.0f},
    glm::vec3{-4.0f,  3.0f, 1.0f},
};

constexpr std::size_t MAX_SPOT_LIGHTS {2};
constexpr std::array<glm::vec3, MAX_SPOT_LIGHTS> spot_lights_pos
{
    glm::vec3{ 2.0f, 6.0f, 0.0f},
    glm::vec3{-2.0f, 6.0f, 0.0f},
};

void init_lights(LightManager& light_manager);

} // namespace scene