#pragma once

namespace magma {

struct GLFWContext {
    GLFWContext();

    ~GLFWContext();

    GLFWContext(const GLFWContext &) = delete;
    GLFWContext(GLFWContext &&) = delete;
    GLFWContext &operator =(const GLFWContext &) = delete;
    GLFWContext &operator =(GLFWContext &&) = delete;
};

} // namespace magma