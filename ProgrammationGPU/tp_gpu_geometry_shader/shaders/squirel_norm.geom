#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 MVP;
uniform float time;

in vec3 v_pos[];
in vec2 TexCoord[];
in vec3 Normal[];

out vec2 TexCoordGeom;
out vec3 NormalGeom;

void main(void)
{
    vec3 normal = cross(v_pos[1] - v_pos[0], v_pos[2] - v_pos[0]);
    for (int i = 0; i < 3; i++)
    {
        gl_Position = MVP * vec4(v_pos[i] , 1.0);
        TexCoordGeom = TexCoord[i];
        NormalGeom = normalize(normal);
        EmitVertex();
    }
    EndPrimitive();
}