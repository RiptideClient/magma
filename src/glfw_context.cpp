#include "glfw_context.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

namespace magma {

GLFWContext::GLFWContext()
{
    if (!glfwInit())
        throw std::runtime_error("failed to initialize GLFW");
}

GLFWContext::~GLFWContext()
{
    glfwTerminate();
}

} // namespace magma