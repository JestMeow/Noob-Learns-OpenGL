#pragma once

#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>


class Window {
private:
    GLsizei _width = 800;
    GLsizei _height = 600;
    GLsizei _vp_width = _width;
    GLsizei _vp_height = _height;
    GLFWwindow* _window = nullptr;
    
    struct Dimensions {
        GLsizei width;
        GLsizei height;
    };

    Dimensions _dimensions;
public:
    Window() = default;

    ~Window() {
        if (_window) {
            glfwDestroyWindow(_window);
            glfwTerminate();
        }
    }

    Window(const Window&) = delete;

    Window& operator=(const Window&) = delete;

    Dimensions get_dimensions() {
        return _dimensions;
    }

    bool init() {
        if (!glfwInit()) {
            std::cerr << "Failed to initialize GLFW...\n";

            return false;
        }
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR ,3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        _window = glfwCreateWindow(_width, _height, "Some Testing", nullptr, nullptr);

        if (_window == nullptr) {
            std::cerr << "Failed to create window...\n";
            glfwTerminate();

            return false;
        }

        glfwMakeContextCurrent(_window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to initialize GLAD...\n";

            glfwDestroyWindow(_window);
            _window = nullptr;
            glfwTerminate();

            return false;
        }
        
        glfwSetWindowUserPointer(_window, this);

        glfwSetFramebufferSizeCallback(_window, framebuffer_size_callback);

        update_viewport();
        
        _dimensions.height = _vp_height;
        _dimensions.width = _vp_width;

        return true;
    }

    template<class F>
    void main_loop(F&& render) {
        if (!_window) {
            return;
        }

        while (!glfwWindowShouldClose(_window)) {
            process_input();

            render();
            
            glfwSwapBuffers(_window);
            glfwPollEvents();
        }
    }

private:
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

        if (!self) {
            return;
        }
        
        self->_width = width;
        self->_height = height;

        self->update_viewport();
        
        self->_dimensions.width = self->_vp_width;
        self->_dimensions.height = self->_vp_height;
    }

    void update_viewport() {
        if (_height > _width) {
            _vp_width = _width;
            _vp_height = _width;
        } else {
            _vp_width = _height;
            _vp_height = _height;
        }

        glViewport(
            (_width - _vp_width) / 2,
            (_height - _vp_height) / 2,
            _vp_width,
            _vp_height
        );
    }


    void process_input() {
        if (glfwGetKey(_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(_window, true);
        }
    }
};
