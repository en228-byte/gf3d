#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 0) uniform UniformBufferObject
{
    mat4    model;
    mat4    view;
    mat4    proj;
    vec4    color;
} ubo;

out gl_PerVertex
{
    vec4 gl_Position;
};

const vec3 lightColor = vec3(1,1,1);
const vec3 lightPos = vec3(-10,10,10);

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inUV;

layout(location = 0) out vec2 outUV;
layout(location = 1) out vec3 outNormal;
layout(location = 2) out vec4 outColor;
layout(location = 3) out vec3 FragPos;


void main()
{
    gl_Position = ubo.proj * ubo.view * ubo.model * vec4(inPosition, 1.0);
    FragPos = vec3(ubo.model * vec4(inPosition,1.0));

    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    vec3 norm = normalize(inNormal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir),0.0);
    vec3 diffuse = diff * lightColor;

    outUV = inUV;
    outNormal = inNormal;

    vec3 result = (ambient + diffuse) * ubo.color.rgb;
    outColor = vec4(result,ubo.color.a);
}