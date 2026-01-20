#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 MVP;
uniform float time;
uniform sampler2D texture1;

in vec3 v_pos[];
in vec2 TexCoord[];

out vec2 TexCoordGeom;

void main(void)
{
    vec3 normal = cross(v_pos[1] - v_pos[0], v_pos[2] - v_pos[0]);
    for (int i = 0; i < 3; i++)
        {
            vec3 newPos = v_pos[i] + normal * abs(sin(time)) * 10.0;
            gl_Position = MVP * vec4(newPos, 1.0);
            TexCoordGeom = TexCoord[i];
            EmitVertex();
        }
        EndPrimitive();
}
