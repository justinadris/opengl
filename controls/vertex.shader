
#version 330 core

layout (location = 0) in vec2 aPos;

uniform float xOffset;
uniform float yOffset;
uniform float rotationAngle;

void main() {
    float c = cos(rotationAngle);
    float s = sin(rotationAngle);

    // 2D rotation matrix
    vec2 rotatedPos = vec2(c * aPos.x - s * aPos.y, s * aPos.x + c * aPos.y);

    gl_Position = vec4(rotatedPos.x + xOffset, rotatedPos.y + yOffset, 0.0, 1.0);
}
