#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUv;

uniform mat4 view;
uniform mat4 model;
uniform mat4 projection;

out vec3 normal;
out vec3 FragPos;
out vec2 TexCoord;
out vec2 uv;

void main()
{
    normal = transpose(inverse(mat3(model))) * aNorm;

    FragPos = vec3(model * vec4(aPos, 1.0));

    uv = aUv;
    TexCoord = aUv.xy;

    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
