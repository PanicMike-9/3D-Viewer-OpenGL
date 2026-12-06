#include "sphere.hpp"
#include <cmath>

Sphere::Sphere()
{
    init_sphere(48);
}

Sphere::Sphere(int precision)
{
    init_sphere(precision);
}

void Sphere::init_sphere(int precision)
{
    num_vertices = (precision + 1) * (precision + 1);
    num_indices  = precision * precision * 6;

    vertices.reserve(num_indices);
     indices.resize(num_indices);

    // triangle vertices
    for (int i {}; i <= precision; ++i)
    {
        for (int j {}; j <= precision; ++j)
        {
            float phi         = glm::radians(180.0f - i * 180.0f / precision);
            float theta       = glm::radians(j * 360.0f / precision);
            float ring_radius = glm::sin(phi);

            float y =  glm::cos(phi);
            float x = -glm::cos(theta) * ring_radius;
            float z =  glm::sin(theta) * ring_radius;

            vertices.emplace_back
            (
                glm::vec3(x, y, z),
                glm::vec3(x, y, z),
                glm::vec2(static_cast<float>(j) / precision, static_cast<float>(i) / precision)
            );
        }
    }

    // triangle indices
    for (int i {}; i < precision; ++i)
    {
        for (int j {}; j < precision; ++j)
        {
            indices[6 * (i * precision + j) + 0] = i * (precision + 1) + j;
            indices[6 * (i * precision + j) + 1] = i * (precision + 1) + j + 1;
            indices[6 * (i * precision + j) + 2] = (i + 1) * (precision + 1) + j;
            indices[6 * (i * precision + j) + 3] = i * (precision + 1) + j + 1;
            indices[6 * (i * precision + j) + 4] = (i + 1) * (precision + 1) + j + 1;
            indices[6 * (i * precision + j) + 5] = (i + 1) * (precision + 1) + j;
        }
    }
}

int Sphere::get_num_vertices()
{
    return num_vertices;
}

int Sphere::get_num_indices()
{
    return num_indices;
}

const std::vector<unsigned int>& Sphere::get_indices() const noexcept
{
    return indices;
}

const std::vector<Vertex>& Sphere::get_vertices() const noexcept
{
    return vertices;
}