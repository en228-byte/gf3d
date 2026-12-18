#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec3 FragPos;

layout(location = 0) out vec4 outColor;

const vec3 lightColor = vec3(1,1,1);
const vec3 lightPos = vec3(-10,10,10);
float toonMap;
void main()
{
    vec4 texColor = texture(texSampler, inUV);

    vec3 norm = normalize(inNormal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir),0.0);

    float specular = pow(diff,128.0);

    float result = specular + diff;

    if (result < 0.33){
        toonMap = 0.15;
    } else if (result < 0.66){
        toonMap = 0.5;
    } else {
        toonMap = 0.900;
    }
    vec3 color = vec3(toonMap) * texColor.rgb;
    outColor = vec4(color, texColor.a);
}