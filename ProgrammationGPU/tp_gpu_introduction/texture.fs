#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;

void main()
{
    // Calculate the distance from the center
    vec2 center = vec2(0.5, 0.5);
    float distance = length(TexCoord - center);

    // Set the radius of the circle
    float radius = 0.2;

    if (distance > radius)
    {
        FragColor = texture(texture1, TexCoord);
    }
    else
    {
        FragColor = vec4(0.0, 1.0, 0.0, 1.0);
    }
}