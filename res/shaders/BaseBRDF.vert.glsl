#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUv;
layout(location = 3) in vec4 aTan;

uniform mat4 view;
uniform mat4 model;
uniform mat4 projection;

out vec3 normal;
out vec3 FragPos;
out vec2 TexCoord;
out vec2 uv;
out mat3 TBN;

void main()
{
    normal = transpose(inverse(mat3(model))) * aNorm;

    vec3 T = normalize(vec3(model * vec4(aTan.xyz,  0.0)));
    vec3 N = normalize(normal);
    T = normalize(T - dot(T,N) * N);
    vec3 B = cross(N, T) * aTan.w;

    FragPos = vec3(model * vec4(aPos, 1.0));

    TBN = mat3(T, B, N);

    uv = aUv;
    TexCoord = aUv.xy;

    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
