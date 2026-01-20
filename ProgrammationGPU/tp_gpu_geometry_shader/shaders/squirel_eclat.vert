#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 MVP;
uniform float time;
out vec3 v_pos;
out vec2 TexCoord;

void main()
{
    gl_Position = MVP * vec4(aPos + sin(time) * 0.1, 1.0);
    TexCoord = aTexCoord;
    v_pos = aPos;
}