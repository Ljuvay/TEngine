#version 450 core

const float PI = 3.14159265358979323846;

out vec4 FragColor;

in vec3 normal;
in vec3 FragPos;
in vec2 TexCoord;
in vec2 uv;
in mat3 TBN;

uniform vec3 viewPos;
uniform mat4 view;
uniform sampler2D texture0; //Color
uniform sampler2D texture1; //Roughness
uniform sampler2D texture2; //NormalDX
uniform sampler2D texture3; //Displacement
uniform sampler2D texture4; //AmbientOcclusion

uniform bool hasTexture;

//Cook-Torrance from LearnOpenGL.com and mysimulator.uk
//Cook-Torrance Formula
//fspec = Normal Distribution Function * Geometry term * Fresnel term * normalization factor

//N = surface normal
//V = direction to camera
//L = direction to light
//H = half vector

//NdotL = how direction light hits
//NdotV = same from camera side
//NdotH = how aligned the surface is with H

//Material inputs
//albedo: base texture color
//roughness: 0 is mirror, 1 is matte
//metalness: 0 for plastic, 1 for raw metal
//radiance: incoming light

float distributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float denom = (NdotH * NdotH * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return a2 / max(denom, 0.00000001);
}

float geometrySchlickGGX(float NdotX, float k)
{
    return NdotX / (NdotX * (1.0 - k) + k);
}

float geometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;
    float ggx1 = geometrySchlickGGX(max(dot(N,V),0.0),k);
    float ggx2 = geometrySchlickGGX(max(dot(N,L),0.0),k);
    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (vec3(1.0) - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

vec3 cookTorrance(vec3 N, vec3 V, vec3 L, vec3 albedo, float roughness, float metalness, vec3 radiance)
{
    vec3 H = normalize(V + L);
    vec3 F0 = mix(vec3(0.04), albedo, metalness);

    float D = distributionGGX(N, H, roughness);
    float G = geometrySmith(N, V, L, roughness);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metalness);

    float NdotL = max(dot(N, L), 0.0);
    float NdotV = max(dot(N, V), 0.0);
    vec3 numerator = D * G * F;
    float denominator = 4.0 * NdotV * NdotL + 0.0001;
    vec3 specular = numerator / denominator;

    return (kD * albedo / PI + specular) * radiance * NdotL;
}

float metallic = 0.0;
const vec3 radiance = vec3(10.0);
const vec3 ambient = vec3(0.03);

void main()
{
    vec3 albedo = texture(texture0, TexCoord).rgb;
    float roughness = texture(texture1, TexCoord).r;

    vec3 norm = texture(texture2, TexCoord).rgb;
    norm = norm * 2.0 - 1.0;
    norm = normalize(TBN * norm);
    
    vec3 L = normalize(vec3(5.0) - FragPos);
    vec3 V = normalize(viewPos - FragPos);

    vec3 cook = cookTorrance(norm, V, L, albedo, roughness, metallic, radiance);
    float ao = texture(texture4, TexCoord).r;

    vec3 result = ambient * albedo * ao + cook;

    result = result / (result + vec3(1.0));
    result = pow(result, vec3(1.0/2.2));
    FragColor = vec4(result, 1.0);
}
