#version 330 core

in vec2 TexCoordGeom;
in vec3 NormalGeom;

uniform sampler2D texture1;

out vec4 color;

void main()
{
    color = texture(texture1, TexCoordGeom);
}