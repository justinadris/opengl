#version 330 core

layout (location = 0) in vec3 aPos;

uniform float angle;

void main() {
    float c = cos(angle);
    float s = sin(angle);

    vec2 rotated = vec2(c * aPos.x - s * aPos.y, s * aPos.x + c * aPos.y);

    gl_Position = vec4(rotated, aPos.z, 1.0);

    vec2 v1 = vec2(1.0, 2.0);
}