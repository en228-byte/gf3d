#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec3 FragPos;
layout(location = 3) in vec4 colorMod;

layout(location = 0) out vec4 outColor;

const vec3 lightColor = vec3(1,1,1);
const vec3 lightPos = vec3(-10,-30,30);
float toonMap;
void main()
{
    vec4 texColor = texture(texSampler, inUV);

    vec3 norm = normalize(inNormal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir),0.0);
    float ambient = 10;

    float specular = pow(diff,128.0);

    float result = (specular + diff) * ambient;

    if (result < 0.256){
        toonMap = 0.19;
    } else if (result < 0.56){
        toonMap = 0.45;
    } else {
        toonMap = 0.900;
    }
    vec3 color = vec3(toonMap) * texColor.rgb * (colorMod.rgb * vec3(0.5, 0.5, 0.5));
    outColor = vec4(color, texColor.a);
}