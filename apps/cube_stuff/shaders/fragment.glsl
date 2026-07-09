#version 330 core

out vec4 FragColor;

in vec3 Normal;

void main() {
    vec3 visualNormal = Normal * 0.5 + 0.5;
    FragColor = vec4(visualNormal, 1.0f);
}


