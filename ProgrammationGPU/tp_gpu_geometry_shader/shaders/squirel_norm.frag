#version 330 core

in vec2 TexCoordGeom;
in vec3 NormalGeom;

uniform sampler2D texture1;

out vec4 color;

void main()
{
    vec3 normalColor = normalize(NormalGeom) * 0.5 + 0.5; // Convertir les normales de [-1, 1] à [0, 1]
    color = vec4(normalColor, 1.0);
}