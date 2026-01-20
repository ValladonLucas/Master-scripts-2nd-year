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
    for (int i = 0; i < 3; i++)
    {
        // Calculate the new position by moving along the normal
        vec3 newPos = v_pos[i] + Normal[i] * abs(sin(time)) * 0.1; // Adjust the factor as needed

        // Emit the modified vertex
        gl_Position = MVP * vec4(newPos, 1.0);
        TexCoordGeom = TexCoord[i];
        NormalGeom = Normal[i];
        EmitVertex();
    }
    EndPrimitive();
}