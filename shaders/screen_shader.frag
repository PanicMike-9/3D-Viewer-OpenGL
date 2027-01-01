#version 410 core

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture;

void regular_pass()
{
    FragColor = texture(screenTexture, TexCoords); // normally passing
}

void inversion_filter()
{
    FragColor = vec4(vec3(1.0 - texture(screenTexture, TexCoords)), 1.0); // inversion
}

void main()
{
    //regular_pass();
    inversion_filter();
}