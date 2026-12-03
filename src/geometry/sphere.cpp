#include "sphere.hpp"
#include <cmath>

Sphere::Sphere()
{
    draw(48);
}

Sphere::Sphere(int precision)
{
    draw(precision);
}

void Sphere::draw(int precision)
{
    num_vertices = precision + 1 * precision + 1;
    num_indices  = precision * precision * 6;

    for (int i {}; i < num_vertices; ++i)
    {
        vertices.emplace_back(glm::vec3());
    }

    for (int i {}; i < num_vertices; ++i)
    {
        tex_coords.emplace_back(glm::vec2());
    }

    for (int i {}; i < num_vertices; ++i)
    {
        normals.emplace_back(glm::vec3());
    }

    for (int i {}; i < num_indices; ++i)
    {
        indices.emplace_back(0);
    }

    // triangle vertices
    for (int i {}; i <= precision; ++i)
    {
        for (int j {}; j <= precision; ++j)
        {
            float y = glm::cos(glm::radians(180.0f - i * 180.0f / precision));
            float x = -glm::cos(glm::radians(j * 360.0f / precision)) * glm::abs(glm::cos(glm::asin(y)));
            float z = glm::sin(glm::radians(j * 360.0f / precision)) * glm::abs(glm::cos(glm::asin(y)));

            vertices[i * (precision + 1) + j] = glm::vec3(x, y, z);
            tex_coords[i * (precision + 1) + j] = glm::vec2(static_cast<float>(j / precision), 
                                                            static_cast<float>(i / precision));
            normals[i * (precision + 1) + j] = glm::vec3(x, y, z);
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

std::vector<std::int32_t> Sphere::get_indices()
{
    return indices;
}


std::vector<glm::vec3> Sphere::get_vertices()
{
    return vertices;
}


std::vector<glm::vec2> Sphere::get_tex_coords()
{
    return tex_coords;
}

std::vector<glm::vec3> Sphere::get_normals()
{
    return normals;
}