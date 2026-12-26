#pragma once

#include <cmath>

#include "matrix.hpp"
#include "vector.hpp"

namespace bmath {

template <typename T, std::size_t N>
Matrix<T, N + 1, N + 1> translate(const Vector<T, N>& vec) {
    auto id = Matrix<T, N + 1, N + 1>::identity();
    for (std::size_t i = 0; i < N; ++i) {
        id(i, N) = vec[i];
    }
    return id;
}

template <typename T, std::size_t N>
Matrix<T, N + 1, N + 1> scale(const Vector<T, N>& vec) {
    auto id = Matrix<T, N + 1, N + 1>::identity();
    for (std::size_t i = 0; i < N; ++i) {
        id(i, i) = vec[i];
    }
    return id;
}

template <typename T>
Matrix<T, 3, 3> rotate(T angleRad) {
    T c = std::cos(angleRad);
    T s = std::sin(angleRad);

    Matrix<T, 3, 3> r = Matrix<T, 3, 3>::identity();
    r(0, 0) = c;  r(0, 1) = -s;
    r(1, 0) = s;  r(1, 1) = c;
    return r;
}

template <typename T>
Matrix<T, 4, 4> rotate(T angleRad, const Vector<T, 3>& vec) {
    T c = std::cos(angleRad);
    T s = std::sin(angleRad);
    Vector<T, 3> u = normalize(vec);
    T omc = static_cast<T>(1) - c;

    Matrix<T, 4, 4> r = Matrix<T, 4, 4>::identity();
    r(0, 0) = c + u[0] * u[0] * omc;
    r(0, 1) = u[0] * u[1] * omc - u[2] * s;
    r(0, 2) = u[0] * u[2] * omc + u[1] * s;

    r(1, 0) = u[1] * u[0] * omc + u[2] * s;
    r(1, 1) = c + u[1] * u[1] * omc;
    r(1, 2) = u[1] * u[2] * omc - u[0] * s;

    r(2, 0) = u[2] * u[0] * omc - u[1] * s;
    r(2, 1) = u[2] * u[1] * omc + u[0] * s;
    r(2, 2) = c + u[2] * u[2] * omc;
    return r;
}

template <typename T>
Matrix<T, 4, 4> view(const Vector<T, 3>& eye,
                     const Vector<T, 3>& center,
                     const Vector<T, 3>& up) 
{
    Vector<T, 3> f = normalize(Vector<T, 3>(center - eye)); // Forward
    Vector<T, 3> s = normalize(cross(f, up));      // Right
    Vector<T, 3> u = cross(s, f);                  // True Up

    Matrix<T, 4, 4> m = Matrix<T, 4, 4>::identity();
    m(0, 0) = s[0];  m(0, 1) = s[1];  m(0, 2) = s[2];  m(0, 3) = -dot(s, eye);
    m(1, 0) = u[0];  m(1, 1) = u[1];  m(1, 2) = u[2];  m(1, 3) = -dot(u, eye);
    m(2, 0) = -f[0]; m(2, 1) = -f[1]; m(2, 2) = -f[2]; m(2, 3) =  dot(f, eye);
    return m;
}

template <typename T>
Matrix<T, 4, 4> perspective(T fovYRad, T aspect, T zNear, T zFar) {
    T tanHalfFovy = std::tan(fovYRad / static_cast<T>(2));

    Matrix<T, 4, 4> m = Matrix<T, 4, 4>::zeros();
    m(0, 0) = static_cast<T>(1) / (aspect * tanHalfFovy);
    m(1, 1) = static_cast<T>(1) / tanHalfFovy;
    m(2, 2) = -(zFar + zNear) / (zFar - zNear);
    m(2, 3) = -(static_cast<T>(2) * zFar * zNear) / (zFar - zNear);
    m(3, 2) = -static_cast<T>(1);
    return m;
}

template <typename T>
Matrix<T, 4, 4> ortho(T left, T right, T bottom, T top, T zNear, T zFar) {
    Matrix<T, 4, 4> m = Matrix<T, 4, 4>::identity();
    m(0, 0) = static_cast<T>(2) / (right - left);
    m(1, 1) = static_cast<T>(2) / (top - bottom);
    m(2, 2) = -static_cast<T>(2) / (zFar - zNear);

    m(0, 3) = -(right + left) / (right - left);
    m(1, 3) = -(top + bottom) / (top - bottom);
    m(2, 3) = -(zFar + zNear) / (zFar - zNear);
    return m;
}

template <typename T>
Matrix<T, 4, 4> ortho(T left, T right, T bottom, T top) {
    return ortho(left, right, bottom, top, static_cast<T>(-1), static_cast<T>(1));
}

}
