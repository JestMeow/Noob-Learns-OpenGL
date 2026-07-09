#include "window.h"
#include "shader.h"
#include "cube.h"

#include <filesystem>

int main() {
    // For debugging
    std::cout << "Working directory: " << std::filesystem::current_path() << "\n";

    // Window initialization
    Window window;

    if (!window.init()) {
        return -1;
    }

    // Shader paths
    Shader shader(
        "apps/cube_stuff/shaders/vertex.glsl",
        "apps/cube_stuff/shaders/fragment.glsl"
    );

    // ===================================================================================================
    // // These are basically then same as apps/small/normal_cube.cpp
    
    // Setup vertex data and buffers
    Cube cube;
    std::vector<Vertex> gpu_vertices = cube.gpu_vertices;



    // Declare Vertex Buffer Object and Vertex Array Object
    unsigned int VBO, VAO;

    // Generate Vertex array and Buffer
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind vertex array first
    glBindVertexArray(VAO);

    // Bind Buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Set vertex buffer(s)
    const auto buffer_size = static_cast<GLsizeiptr>(gpu_vertices.size() * sizeof(Vertex));
    glBufferData(
            GL_ARRAY_BUFFER,
            buffer_size,
            gpu_vertices.data(),
            GL_STATIC_DRAW
       );

    //configure vertex attribute
    glVertexAttribPointer(
            0,
            3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            static_cast<void *>(nullptr)
        );

    glVertexAttribPointer(
            1,
            3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            (void *)(offsetof(Vertex, normal))
        );


    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);


    // Bind buffer and vertex array
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
   
    // Set Polygon Mode so we have solid colors.
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    

    // Turns on Hiding Faces
    glEnable(GL_CULL_FACE);
    // Hide back-facing triangles
    glCullFace(GL_BACK);
    // Counter clockwise triangles are front
    glFrontFace(GL_CCW);



    window.main_loop([&window, &shader, &gpu_vertices, &VAO] {
        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();
        
        // Model Translation
        glm::mat4 model = glm::mat4(1.0f);

        model = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(0.0, 0.0f, -2.5f)
        );

        model = glm::rotate(model, static_cast<float>(glfwGetTime()), glm::vec3(0.0f, 1.0f, 1.0f));

        GLint model_location = glGetUniformLocation(shader.ID, "model");

        glUniformMatrix4fv(
            model_location,
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );


        // Projection Translation
        glm::mat4 projection = glm::mat4(1.0f);

        projection = glm::perspective(
            glm::radians(45.0f),
            static_cast<float>(window.get_dimensions().width) / static_cast<float>(window.get_dimensions().height),
            0.1f,
            100.0f
            
        );

        GLint projection_location = glGetUniformLocation(shader.ID, "projection");

        glUniformMatrix4fv(
            projection_location,
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );

        // Bind VAO and draw stuff
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, gpu_vertices.size());
    });

    std::cout << "Done\n";
    return 0;
}
