#pragma once

#include <GLFW/glfw3.h>
#include <string>

namespace magma {

class Window {
public:
    Window(int width, int height, const std::string &title);

    ~Window();

    void focus(int interval = 0) const;
    void poll_events() const;

    bool is_open() const;

    void swap_buffers();
    void set_title(const std::string &title);

    const auto handle() const {
        return window_;
    }

private:
    GLFWwindow *window_ = nullptr;
};

} // namespace magma