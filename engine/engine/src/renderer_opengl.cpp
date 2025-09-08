#include "nyanchu/renderer_opengl.h"
#include <iostream>
#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h> // For macOS OpenGL headers

namespace nyanchu {

RendererOpenGL::RendererOpenGL() {
    std::cout << "Initializing OpenGL Renderer" << std::endl;
}

RendererOpenGL::~RendererOpenGL() {
    std::cout << "Shutting down OpenGL Renderer" << std::endl;
}

bool RendererOpenGL::initialize(GLFWwindow* window, uint32_t width, uint32_t height) {
    // Make the window's context current
    glfwMakeContextCurrent(window);

    // Set the viewport
    glViewport(0, 0, width, height);

    // Set clear color
    glClearColor(0.3f, 0.3f, 0.3f, 1.0f);

    std::cout << "OpenGL Renderer initialized" << std::endl;
    return true;
}

void RendererOpenGL::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Drawing commands will go here
}

void RendererOpenGL::shutdown() {
    // No specific shutdown for basic OpenGL
}

void RendererOpenGL::drawMesh(const char* meshName) {
    // For now, draw a simple triangle
    glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.0f, 0.0f); // Red
        glVertex3f(-0.5f, -0.5f, 0.0f);
        glColor3f(0.0f, 1.0f, 0.0f); // Green
        glVertex3f(0.5f, -0.5f, 0.0f);
        glColor3f(0.0f, 0.0f, 1.0f); // Blue
        glVertex3f(0.0f, 0.5f, 0.0f);
    glEnd();
    std::cout << "OpenGL Drawing mesh: " << meshName << std::endl;
}

} // namespace nyanchu