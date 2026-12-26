#version 450 core

const float PI = 3.14159265358979323846;

out vec4 FragColor;

in vec3 normal;
in vec3 FragPos;
in vec2 TexCoord;
in vec2 uv;

uniform vec3 viewPos;
uniform mat4 view;

uniform bool hasTexture;

const float resolution = 5.0;

void main()
{
    vec3 color1 = vec3(1.0, 0.0, 1.0);
    vec3 result = vec3(0.0);

    if(mod(floor(uv.x * resolution), 2.0) == mod(floor(uv.y * resolution), 2.0))
    {
        result = color1;
    }

    FragColor = vec4(result, 1.0);
}
