#pragma once

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>


class Shader {
public:
    // Program ID
    unsigned int ID;

    // Constructor reads and builds Shader
    Shader(const char* vertex_path, const char* fragment_path) { 
        std::string vertex_code;
        std::string fragment_code;
        std::fstream v_shader_file;
        std::fstream f_shader_file;

        v_shader_file.exceptions(std::fstream::failbit | std::fstream::badbit);
        f_shader_file.exceptions(std::fstream::failbit | std::fstream::badbit);

        try {
            // Open the shader paths
            v_shader_file.open(vertex_path);
            f_shader_file.open(fragment_path);
            std::stringstream v_shader_stream, f_shader_stream;

            // Read file's buffer contents into streams
            v_shader_stream << v_shader_file.rdbuf();
            f_shader_stream << f_shader_file.rdbuf();

            // Close file handlers
            v_shader_file.close();
            f_shader_file.close();

            // Convert stream to string
            vertex_code = v_shader_stream.str();
            fragment_code = f_shader_stream.str();
            
        } catch(std::fstream::failure e) {
            std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ\n";
        }

        const char* v_shader_code = vertex_code.c_str();
        const char* f_shader_code = fragment_code.c_str();







        unsigned int vertex, fragment;
        int success;
        char info_log[512];

        // Vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &v_shader_code, nullptr);
        glCompileShader(vertex);

        // Error handling
        glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vertex, 512, nullptr, info_log);
            std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << info_log;
        }


        // Fragment shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &f_shader_code, nullptr);
        glCompileShader(fragment);

        // Error handling
        glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(fragment, 512, nullptr, info_log);
            std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << info_log;
        }


        // Shader Program
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        // Print errors for linking
        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(ID, 512, nullptr, info_log);
            std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << info_log;
        }
        // Delete shaders
        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }
    // use
    void use() {
        glUseProgram(ID);   
    }

    // Utility uniform functions.
    void set_bool(const std::string &name, bool value) const;
    

};
