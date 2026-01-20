#version 330 core

in vec2 uv;
out vec4 FragColor;

uniform sampler2D texture1;
uniform float texelWidth;
uniform float texelHeight;

const float pi = atan(1.0) * 4.0;
const int samples = 35;
const float sigma = float(samples) * 0.25;

float pow2(float x) {
    return x * x;
}

float gaussian(vec2 i) {
    return 1.0 / (2.0 * pi * pow2(sigma)) * exp(-((pow2(i.x) + pow2(i.y)) / (2.0 * pow2(sigma))));
}

vec3 blur(sampler2D sp, vec2 uv, vec2 scale) {
    vec3 col = vec3(0.0);
    float accum = 0.0;
    float weight;
    vec2 offset;
    
    for (int x = -samples / 2; x < samples / 2; ++x) {
        for (int y = -samples / 2; y < samples / 2; ++y) {
            offset = vec2(x, y);
            weight = gaussian(offset);
            col += texture(sp, uv + scale * offset).rgb * weight;
            accum += weight;
        }
    }
    
    return col / accum;
}

void main()
{
    vec2 scale = vec2(texelWidth, texelHeight);
    vec3 color = blur(texture1, uv, scale);
    FragColor = vec4(color, 1.0);
}