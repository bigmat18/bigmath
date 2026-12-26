#pragma once 

#include <random>
#include <numbers>
#include <type_traits>

namespace bmath {

template <typename T = float>
inline T random(T min = static_cast<T>(0), T max = static_cast<T>(1)) {
    static_assert(std::is_arithmetic_v<T>, "T must be a numerical type");
    static thread_local std::mt19937 gen{ std::random_device{}() };

    using Dist = std::conditional_t<
        std::is_floating_point_v<T>,
        std::uniform_real_distribution<T>,
        std::uniform_int_distribution<T>
    >;

    return Dist(min, max)(gen);
}

template <typename T>
constexpr T radians(T degrees) {
    static_assert(std::is_floating_point_v<T>, "T must be a floating-point type");
    return degrees * (std::numbers::pi_v<T> / static_cast<T>(180));
}

template <typename T>
constexpr T degrees(T radians) {
    static_assert(std::is_floating_point_v<T>, "T must be a floating-point type");
    return radians * (static_cast<T>(180) / std::numbers::pi_v<T>);
}

}
