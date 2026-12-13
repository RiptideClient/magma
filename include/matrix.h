#pragma once

#include <math.h>

namespace magma {

template<typename T = float>
struct Matrix4 {
	T x11, x21, x31, x41;
    T x12, x22, x32, x42;
	T x13, x23, x33, x43;
	T x14, x24, x34, x44;

    constexpr const T *format_gl() const
    {
        return &x11;
    }

    constexpr Matrix4<T> operator *(const Matrix4<T> &other)
    {
        return {
            x11 * other.x11 + x12 * other.x21 + x13 * other.x31 + x14 * other.x41,
            x21 * other.x11 + x22 * other.x21 + x23 * other.x31 + x24 * other.x41,
            x31 * other.x11 + x32 * other.x21 + x33 * other.x31 + x34 * other.x41,
            x41 * other.x11 + x42 * other.x21 + x43 * other.x31 + x44 * other.x41,

            x11 * other.x12 + x12 * other.x22 + x13 * other.x32 + x14 * other.x42,
            x21 * other.x12 + x22 * other.x22 + x23 * other.x32 + x24 * other.x42,
            x31 * other.x12 + x32 * other.x22 + x33 * other.x32 + x34 * other.x42,
            x41 * other.x12 + x42 * other.x22 + x43 * other.x32 + x44 * other.x42,

            x11 * other.x13 + x12 * other.x23 + x13 * other.x33 + x14 * other.x43,
            x21 * other.x13 + x22 * other.x23 + x23 * other.x33 + x24 * other.x43,
            x31 * other.x13 + x32 * other.x23 + x33 * other.x33 + x34 * other.x43,
            x41 * other.x13 + x42 * other.x23 + x43 * other.x33 + x44 * other.x43,

            x11 * other.x14 + x12 * other.x24 + x13 * other.x34 + x14 * other.x44,
            x21 * other.x14 + x22 * other.x24 + x23 * other.x34 + x24 * other.x44,
            x31 * other.x14 + x32 * other.x24 + x33 * other.x34 + x34 * other.x44,
            x41 * other.x14 + x42 * other.x24 + x43 * other.x34 + x44 * other.x44,
        };
    }

    constexpr Matrix4<T> scale(T x, T y, T z) const
    {
        return Matrix4<T>{
            x, 0, 0, 0,
            0, y, 0, 0,
            0, 0, z, 0,
            0, 0, 0, 1,
        };
    }

    constexpr Matrix4<T> translation(T x, T y, T z) const
    {
        return Matrix4<T>{
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            x, y, z, 1,
        };
    }

    constexpr Matrix4<T> rotate_z(T theta) const
    {
        return {
            std::cos(theta), sin(theta), 0, 0,
            -sin(theta), cos(theta), 0, 0,
                    0,          0, 1, 0,
                    0,          0, 0, 1,
        };
    }

    constexpr Matrix4<T> rotate_y(T theta) const
    {
        return {
            cos(theta), 0, -sin(theta), 0,
                    0, 1,           0, 0,
            sin(theta), 0,  cos(theta), 0,
                    0, 0,           0, 1,
        };
    }

    constexpr Matrix4<T> rotate_x(T theta) const
    {
        return {
            1, 0, 0, 0,
            0, cos(theta), sin(theta), 0,
            0, -sin(theta), cos(theta), 0,
            0, 0, 0, 1,
        };
    }
};


inline constexpr const Matrix4<> matrix4_identity = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1,
};

constexpr Matrix4<> matrix4_perspective()
{
    const float r = 0.5;
    const float t = 0.5;
    const float n = 1;
    const float f = 5;

    return {
        n / r, 0, 0, 0,
        0, n / t, 0, 0,
        0, 0, (-f - n) / (f - n), -1,
        0, 0, (2 * f * n) / (n - f), 0,
    };
}

} // namespace magma