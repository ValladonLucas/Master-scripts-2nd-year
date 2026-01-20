#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec3 aNormal;

out vec3 v_pos;
out vec2 TexCoord;
out vec3 Normal;

void main()
{
    v_pos = aPos;
    TexCoord = aTexCoord;
    Normal = aNormal;
    gl_Position = vec4(aPos, 1.0);
}