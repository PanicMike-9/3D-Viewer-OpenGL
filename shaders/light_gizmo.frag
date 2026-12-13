#version 410 core

out vec4 FragColor;

// default white color for sphere
uniform vec3 lightColor = vec3(1.0f, 1.0f, 1.0f);

void main()
{
    FragColor = vec4(lightColor, 1.0);
}