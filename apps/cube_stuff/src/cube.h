#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
};


class Cube {
private:
    std::vector<Vertex> generate(
            std::vector<float>  &vertices,
            std::vector<int>    &vertex_indices,
            std::vector<float>  &normals,
            std::vector<int>    &normal_indices
        ) {
        std::vector<Vertex>         vertex_output;
        Vertex                      vertex;
        glm::vec3                   coordinates;
        std::vector<glm::vec3>      positions;

        for (size_t i = 0; i < vertices.size(); i += 3) {
            coordinates = glm::vec3(
                vertices[i + 0],
                vertices[i + 1],
                vertices[i + 2]
            );
            positions.push_back(coordinates);
        }

        for (size_t i = 0; i < vertex_indices.size(); i++) {
            int position_index = vertex_indices[i];
            int normal_index = normal_indices[i];

            vertex.position = glm::make_vec3(positions[position_index]);
            vertex.normal = glm::vec3(
                    normals[3 * normal_index + 0],
                    normals[3 * normal_index + 1],
                    normals[3 * normal_index + 2]
                );

            vertex_output.push_back(vertex);
        }

        return vertex_output;
    }

public:
    std::vector<float> vertices = {
        -0.5f, 0.5f, 0.5f,
        -0.5f, -0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,

        -0.5f, 0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, -0.5f, -0.5f
    };

    std::vector<int> vertex_indices = {
        // Front
        0, 1, 2,
        2, 1, 3,
        
        // Back
        6, 5, 4,
        7, 5, 6,

        // Left
        4, 5, 0,
        0, 5, 1,

        // Right
        2, 3, 6,
        6, 3, 7,

        // Top
        4, 0, 6,
        6, 0, 2,

        // Bottom
        1, 5, 3,
        3, 5, 7
    };


    std::vector<float> normals = {
        1, 0, 0,
        0, 1, 0,
        0, 0, 1,
        -1, 0, 0,
        0, -1, 0,
        0, 0, -1
    };

    std::vector<int> normal_indices = {
        // Front
        2, 2, 2,
        2, 2, 2,

        // Back
        5, 5, 5,
        5, 5, 5,

        // Left
        3, 3, 3,
        3, 3, 3,

        // Right
        0, 0, 0,
        0, 0, 0,

        // Top
        1, 1, 1,
        1, 1, 1,

        // Bottom
        4, 4, 4,
        4, 4, 4
    };

    std::vector<Vertex> gpu_vertices = generate(
            vertices,
            vertex_indices,
            normals,
            normal_indices
        );
};


