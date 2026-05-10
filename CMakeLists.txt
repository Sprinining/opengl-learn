cmake_minimum_required(VERSION 3.10)
project(OpenGLDemo)

set(CMAKE_CXX_STANDARD 17)

add_executable(app
    src/main.cpp
    glad/src/glad.c
)

target_include_directories(app PRIVATE include)

target_link_libraries(app
    glfw
    GL
    dl
)
