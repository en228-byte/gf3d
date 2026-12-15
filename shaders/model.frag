#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec4 inNormal;
layout(location = 2) in vec4 inColorMod;

layout(location = 0) out vec4 outColor;

void main()
{
    vec4 texColor = texture(texSampler, inUV);

    // Direction the light is coming from
    vec3 lightDir = normalize(vec3(-1.0, -1.0, -2.0));

    // Surface normal
    vec3 normal = normalize(inNormal.xyz);

    // Calculate diffuse lighting
    float diffuse = max(dot(normal, -lightDir), 0.0);

    // Ambient lighting prevents completely black surfaces
    float ambient = 0.2;

    float lighting = ambient + (diffuse * 0.8);

    outColor = texColor * inColorMod * vec4(vec3(lighting), 1.0);
}