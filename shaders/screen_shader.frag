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

void grey_scale_filter()
{
    FragColor = texture(screenTexture, TexCoords);
    float color_avg = (FragColor.r * 0.2126) + (FragColor.g * 0.7152) + (FragColor.b * 0.0722);
    FragColor = vec4(color_avg, color_avg, color_avg, 1.0);
}

void main()
{
    //regular_pass();
    //inversion_filter();
    grey_scale_filter();
}