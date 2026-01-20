#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 vitesse;

uniform mat4 MVP;

out float vitesse_out;

void main()
{
    gl_Position = MVP * vec4(position, 1.0);
    vitesse_out = clamp(length(vitesse)*2,0.0,1.0);
    // vitesse_out = 1.0;
}
