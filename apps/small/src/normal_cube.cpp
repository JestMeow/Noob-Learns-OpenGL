#include <iostream>
#include <vector>
#include <string>


// #define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


/*
const std::string vertex_shader_source = "#version 330 core\n"
    "layout (location = 0) in vec3 Position;\n"
    "uniform mat4 model;\n"
    "uniform mat4 view;\n"
    "uniform mat4 projection;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = projection * view * model * vec4(Position, 1.0);\n"
   "}";
*/ 
const std::string vertex_shader_source = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aNormal;\n"
    "out vec3 Normal;\n"
    "uniform mat4 model;\n"
    "uniform mat4 projection;\n"
    "void main()\n"
    "{\n"
    "   mat3 normal_matrix = mat3(transpose(inverse(model)));\n"
    "   Normal = normal_matrix * aNormal;\n"
    "   gl_Position = projection * model * vec4(aPos, 1.0);\n"
    "}";
/*
const std::string fragment_shader_source = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(0.0f, 1.0f, 0.0f, 1.0f);\n"
    "}\n";
*/
const std::string fragment_shader_source = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 Normal;\n" // This must match the 'out vec3 Normal' from your vertex shader!
    "void main()\n"
    "{\n"
    "   // Map normal coordinates from [-1, 1] to [0, 1] for visual colors\n"
    "   vec3 visualNormal = Normal * 0.5 + 0.5;\n"
    "   FragColor = vec4(visualNormal, 1.0f);\n"
    "}\n";



void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    int vp_width = width;
    int vp_height = height;

    if (height > width) {
        vp_height = width;
    } else {
        vp_width = height;
    }


    glViewport((width - vp_width) / 2, (height - vp_height) / 2, vp_width, vp_height);
}

void process_input(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}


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




int main() {
    // std::cout << "Works!" << "\n";
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    const int width = 600;
    const int height = width;


    GLFWwindow* window = glfwCreateWindow(width, height, "Tryna Learn OpenGL", nullptr, nullptr);
    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << "\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << "\n";
        return -1;
    }

    glViewport(0, 0, width, height);

    //glfwSetWindowAspectRatio(window, 1, 1);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


    // Declare Vertex Shader
    unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    // Attach shader source code to shader object
    const char* vertex_shader_source_c_str = vertex_shader_source.c_str();
    glShaderSource(vertex_shader, 1, &vertex_shader_source_c_str, nullptr);
    glCompileShader(vertex_shader);

    // Error message for shader compilation
    int success;
    char info_log[512];
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(vertex_shader, 512, nullptr, info_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << info_log << std::endl;
        return -1;
    }

    // Declare Fragment Shader
    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    // Attach shader source code to shader object
    const char* fragment_shader_source_c_str = fragment_shader_source.c_str();
    glShaderSource(fragment_shader, 1, &fragment_shader_source_c_str, nullptr);
    glCompileShader(fragment_shader);

    // Error message for shader compilation
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(fragment_shader, 512, nullptr, info_log);
        std::cout << "ERROR:SHADER::FRAGMENT::COMPILATION_FAILED\n" << info_log << std::endl;
        return -1;
    }

    // Declare Shader Program
    unsigned int shader_program = glCreateProgram();

    // Attach shaders and link program
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);

    // Error message for linking program
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shader_program, 512, nullptr, info_log);
        std::cout << "ERROR:PROGRAM::LINKING_FAILED\n" << info_log << std::endl;
        return -1;
    }

    // Delete shaders after linking
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // Setup vertex data and buffers
    Cube cube;
    std::vector<Vertex> gpu_vertices = cube.gpu_vertices;



    // Declare Vertex Buffer Object and Vertex Array Object
    unsigned int VBO, VAO, EBO;

    // Generate Vertex array and Buffer
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
        // glGenBuffers(1, &EBO);

    // Bind vertex array first
    glBindVertexArray(VAO);
    // Bind Buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
        // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    // Set vertex buffer(s)
    const auto buffer_size = static_cast<GLsizeiptr>(gpu_vertices.size() * sizeof(Vertex));
    glBufferData(
            GL_ARRAY_BUFFER,
            buffer_size,
            gpu_vertices.data(),
            GL_STATIC_DRAW
       );
    /*  
    const auto EBO_SIZE = static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, EBO_SIZE, indices.data(), GL_STATIC_DRAW);
    */    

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

        // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    
    
    // Set Polygon Mode so we have Wireframe view.
        // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    // Set Polygon Mode so we have solid colors.
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    

    // Turns on Hiding Faces
    glEnable(GL_CULL_FACE);
    // Hide back-facing triangles
    glCullFace(GL_BACK);
    // Counter clockwise triangles are front
    glFrontFace(GL_CCW);


    while (!glfwWindowShouldClose(window)) {
        process_input(window);

        // Color Background
        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Use program
        glUseProgram(shader_program);

        
        // Model Translation
        glm::mat4 model = glm::mat4(1.0f);

        model= glm::translate(
            glm::mat4(1.0f),
            glm::vec3(0.0, 0.0f, -2.5f)
        );

        model = glm::rotate(model, static_cast<float>(glfwGetTime()), glm::vec3(0.0f, 1.0f, 1.0f));

        GLint model_location = glGetUniformLocation(shader_program, "model");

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
            static_cast<float>(width) / static_cast<float>(height),
            0.1f,
            100.0f
            
        );

        GLint projection_location = glGetUniformLocation(shader_program, "projection");

        glUniformMatrix4fv(
            projection_location,
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );



        glBindVertexArray(VAO);

        //glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        glDrawArrays(GL_TRIANGLES, 0, gpu_vertices.size());
        
        //glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Some optional stuff
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
        // glDeleteBuffers(1, &EBO);
    glDeleteProgram(shader_program);

    // Termintate
    glfwTerminate();
    std::cout << "Done" << "\n";
    return 0;
}



