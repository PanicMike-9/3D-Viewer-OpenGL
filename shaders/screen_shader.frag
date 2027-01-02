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

const float offset = 1.0 / 300.0;
void kernel_effect_filter()
{
    const int arr_size = 9;

    vec2 offsets[arr_size] = vec2[arr_size](
        vec2(-offset,    offset),
        vec2( 0.0,       offset),
        vec2( offset,    offset),
        vec2(-offset,       0.0),
        vec2( 0.0,          0.0),
        vec2( offset,       0.0),
        vec2(-offset,   -offset),
        vec2( 0.0,      -offset),
        vec2( offset,   -offset)
    );

    float kernel[arr_size] = float[arr_size](
        -1.0, -1.0, -1.0,
        -1.0,  9.0, -1.0,
        -1.0, -1.0, -1.0
    );

    vec3 sampleTex[arr_size];

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        sampleTex[i] = vec3(texture(screenTexture, TexCoords.st + offsets[i]));
    }

    vec3 col = vec3(0.0);

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        col += sampleTex[i] * kernel[i];
    }

    FragColor = vec4(col, 1.0);
}

void blur_filter()
{
    const int arr_size = 9;

    vec2 offsets[arr_size] = vec2[arr_size](
        vec2(-offset,    offset),
        vec2( 0.0,       offset),
        vec2( offset,    offset),
        vec2(-offset,       0.0),
        vec2( 0.0,          0.0),
        vec2( offset,       0.0),
        vec2(-offset,   -offset),
        vec2( 0.0,      -offset),
        vec2( offset,   -offset)
    );

    #if 1
    float kernel[arr_size] = float[arr_size](
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0,
        2.0 / 16.0, 4.0 / 16.0, 2.0 / 16.0,
        1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0
    );
    #endif

    #if 0
    // higher value division, will lead to darker colors
    float kernel[arr_size] = float[arr_size](
        1.0 / 32.0, 2.0 / 32.0, 1.0 / 32.0,
        2.0 / 32.0, 4.0 / 32.0, 2.0 / 32.0,
        1.0 / 32.0, 2.0 / 32.0, 1.0 / 32.0
    );
    #endif

    vec3 sampleTex[arr_size];

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        sampleTex[i] = vec3(texture(screenTexture, TexCoords.st + offsets[i]));
    }

    vec3 col = vec3(0.0);

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        col += sampleTex[i] * kernel[i];
    }

    FragColor = vec4(col, 1.0);
}

void edge_detection_filter()
{
    const int arr_size = 9;

    vec2 offsets[arr_size] = vec2[arr_size](
        vec2(-offset,    offset),
        vec2( 0.0,       offset),
        vec2( offset,    offset),
        vec2(-offset,       0.0),
        vec2( 0.0,          0.0),
        vec2( offset,       0.0),
        vec2(-offset,   -offset),
        vec2( 0.0,      -offset),
        vec2( offset,   -offset)
    );

    float kernel[arr_size] = float[arr_size](
        1.0,  1.0, 1.0,
        1.0, -8.0, 1.0,
        1.0,  1.0, 1.0
    );

    vec3 sampleTex[arr_size];

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        sampleTex[i] = vec3(texture(screenTexture, TexCoords.st + offsets[i]));
    }

    vec3 col = vec3(0.0);

    for (int i = 0; i < sampleTex.length(); ++i)
    {
        col += sampleTex[i] * kernel[i];
    }

    FragColor = vec4(col, 1.0);
}

void main()
{
    //regular_pass();
    //inversion_filter();
    //grey_scale_filter();
    //kernel_effect_filter();
    //blur_filter();
    edge_detection_filter();
}