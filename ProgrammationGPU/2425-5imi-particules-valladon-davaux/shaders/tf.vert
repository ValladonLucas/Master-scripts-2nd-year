#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 vitesse;

float random(float x) {
    return fract(sin(x) * 43758.5453123);
};

out vec3 pos;
out vec3 vit;

uniform float gravity = -9.81;
uniform float m = 0.01;
uniform float dt;

void main()
{

	// pos = position - vec3(0.0, 0.01, 0.0);
    // gl_Position = vec4(pos, 1.0);

	vit = vitesse + m * vec3(0.0, gravity, 0.0) * dt;
	pos = position + vit * dt;
	gl_Position = vec4(pos, 1.0);


	if (pos.y < -0.3*2) {
		pos = vec3(0.0, 0.0, 0.0);
		vit.y = 0.3 * random(vit.y);
	}
}