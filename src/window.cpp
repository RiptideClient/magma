#include "window.h"
#include <GLFW/glfw3.h>
#include <stdexcept>
#include <string>

namespace magma {

namespace {

GLFWwindow *create_window(int width, int height, const std::string &title,
    GLFWmonitor *monitor = nullptr, GLFWwindow *share = nullptr)
{
    auto window = glfwCreateWindow(width, height, title.c_str(), monitor, share);
    if (!window)
        throw std::runtime_error("could not create window");
    return window;
}

} // namespace

Window::Window(int width, int height, const std::string &title)
    : window_(create_window(width, height, title))
{}

Window::~Window()
{}

void Window::focus(int interval) const
{
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(interval);
}

void Window::poll_events() const
{
    glfwPollEvents();
}

bool Window::is_open() const
{
    return !glfwWindowShouldClose(window_);
}

void Window::swap_buffers()
{
    glfwSwapBuffers(window_);
}

void Window::set_title(const std::string &title)
{
    glfwSetWindowTitle(window_, title.c_str());
}

} // namespace magma