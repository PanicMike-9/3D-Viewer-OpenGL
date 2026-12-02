#pragma once 

#include <vector>
#include <glm/glm.hpp>

class Sphere
{
    public:
        Sphere();
        Sphere(int precision);

        int get_num_vertices();
        int get_num_indices();

        std::vector<int> get_indices;
        std::vector<glm::vec3> get_vertices;
        std::vector<glm::vec2> get_tex_coords;
        std::vector<glm::vec3> get_normals;

        void intialize(int precision);

    private:
        int num_vertices {};
        int num_indices {};

        std::vector<int> indices;
        std::vector<glm::vec3> vertices;
        std::vector<glm::vec2> tex_coords;
        std::vector<glm::vec3> normals;

        float deg_to_rad(float degrees);
};
