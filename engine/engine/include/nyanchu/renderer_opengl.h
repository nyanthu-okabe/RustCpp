#pragma once

#include "renderer.h" // Include the IRenderer interface

// Forward declare GLFWwindow
struct GLFWwindow;

namespace nyanchu {

// Concrete BGFX implementation
class RendererOpenGL : public IRenderer
{
public:
    RendererOpenGL();
    ~RendererOpenGL() override;

    bool initialize(GLFWwindow* window, uint32_t width, uint32_t height) override;
    void render() override;
    void shutdown() override;

    void drawMesh(const char* meshName) override;

private:
};

} // namespace nyanchu