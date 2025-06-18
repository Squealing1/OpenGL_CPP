
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 lightPosW;

out vec3 FragPosV;
out vec3 NormalV;
out vec3 LightPosV;

void main()
{

    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vec3 FragPosW = vec3(model * vec4(aPos, 1.0));
    FragPosV = vec3(view * model * vec4(aPos, 1.0));
    NormalV = mat3(transpose(inverse(view * model))) * aNormal;
    LightPosV = vec3(view * vec4(lightPosW,1.0));

}
/*
    vec3 lightPosV = lightPosW - viewPosW;
    vec3 FragPosV = FragPos - viewPosW;
    vec3 NormalHeadV = (FragPos + Normal) - viewPosW;
    vec3 NormalV = NormalHeadV-FragPosV;
    */
