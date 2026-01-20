#version 330 core

layout(triangles) in;
layout(line_strip, max_vertices = 6) out;

uniform mat4 MVP;
uniform float time;

in vec3 v_pos[];
in vec2 TexCoord[];
in vec3 Normal[];

void main(void)
{
    vec3 normal = cross(v_pos[1] - v_pos[0], v_pos[2] - v_pos[0]);

    vec3 p = (v_pos[0] + v_pos[1] + v_pos[2])/3.0;
    gl_Position = MVP * vec4(p, 1.0);
    EmitVertex();

    gl_Position = MVP * vec4(p+normalize(normal)*0.01, 1.0);
    EmitVertex();

    EndPrimitive();
}