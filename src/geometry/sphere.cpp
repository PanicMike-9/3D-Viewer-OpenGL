#include "sphere.hpp"
#include <cmath>

constexpr float PI = 3.14159265358979323846f;

Sphere::Sphere()
{
    intialize(48);
}

Sphere::Sphere(int precision)
{
    intialize(precision);
}

float Sphere::deg_to_rad(float degrees)
{
    return (degrees * (2.0f * PI)) / 360.0f;
}