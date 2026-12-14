#version 410 core

out vec4 FragColor;
uniform vec4 sphereColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);

void main()
{
    FragColor = sphereColor;
}