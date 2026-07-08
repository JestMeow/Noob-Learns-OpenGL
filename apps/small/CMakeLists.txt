cmake_minimum_required(VERSION 3.3)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(VENDOR_PATH "../../vendor")
set(EXEC "" CACHE STRING "Path as main source")


project(opengl_test)

add_executable(${PROJECT_NAME}
    src/${EXEC}.cpp
)



set(GLFW_ROOT "" CACHE PATH "Path to glfw")

add_library(glfw STATIC IMPORTED)

set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${GLFW_ROOT}/build/src/libglfw3.a" 
)

target_include_directories(glfw INTERFACE
    ${GLFW_ROOT}/include
)



add_library(glad STATIC
    ${VENDOR_PATH}/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    ${VENDOR_PATH}/glad/include
)



set(GLM_ROOT "" CACHE PATH "Path to glm")

add_library(glm STATIC IMPORTED)

set_target_properties(glm PROPERTIES
    IMPORTED_LOCATION ${GLM_ROOT}/build/glm/libglm.a
)

target_include_directories(glm INTERFACE
    ${GLM_ROOT}
)


target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glad
    glm
)

