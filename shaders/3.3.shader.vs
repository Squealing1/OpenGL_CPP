
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vec3 viewPosW = vec3(view[3][0],view[3][1],view[3][2]);
    vec3 objectPosV = aPos-viewPosW;
    FragPos = vec3(model * vec4(objectPosV, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
}
