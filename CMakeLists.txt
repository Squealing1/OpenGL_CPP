cmake_minimum_required(VERSION 3.28)

project(OpenGL_CPP VERSION 1.0)
add_library(compiler_flags INTERFACE)
target_compile_features(compiler_flags INTERFACE cxx_std_11)
add_library(glad SHARED glad/src/glad.c)
target_include_directories(glad PRIVATE glad/include/)
add_library(stb SHARED src/stb_image.cpp)
target_include_directories(stb PRIVATE headers)
add_executable(OpenGL_CPP src/main.cpp
    headers/shader_s.h
    headers/camera.h
    src/camera.cpp)
target_include_directories(OpenGL_CPP PUBLIC glad/include/ headers/ headers/glm/ headers/glm/gtc/)
target_link_libraries(OpenGL_CPP PUBLIC glfw GL glad compiler_flags stb)
