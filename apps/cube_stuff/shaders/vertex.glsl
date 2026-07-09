#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 Normal;

uniform mat4 model;
uniform mat4 projection;

void main() {
    mat3 normal_matrix = mat3(transpose(inverse(model)));
    Normal = normal_matrix * aNormal;
    gl_Position = projection * model * vec4(aPos, 1.0);
}


