#pragma once 

#include <vector>
#include <glm/glm.hpp>

#include "src/mesh.hpp"

#if 0
struct ShapeData
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};
#endif

class Sphere
{
    public:
        Sphere();
        Sphere(int precision);

        int get_num_vertices();
        int get_num_indices();

        const std::vector<unsigned int>& get_indices() const noexcept;
        const std::vector<Vertex>& get_vertices() const noexcept;


    private:
        void init_sphere(int precision);

        int num_vertices {};
        int num_indices {};

        std::vector<unsigned int> indices;
        std::vector<Vertex> vertices;
};
