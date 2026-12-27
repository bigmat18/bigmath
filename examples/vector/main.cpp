#include <bmath/vector.hpp>
#include <iostream>
#include <print>

using namespace bmath;

int main() {
    std::println("=== Vector Example ===");

    Vec3f a{1.0f, 2.0f, 3.0f};
    Vec3f b{4.0f, 5.0f, 6.0f};

    std::println("Vector A: {}", a);

    std::cout << "a = " << a << ", b = " << b << "\n";
    std::println("a components: x={}, y={}, z={}", a.x(), a.y(), a.z());

    // Arithmetic preserves derived Vector type (no casts needed for template deduction)
    auto sum = a + b;
    auto diff = b - a;
    auto scaled = a * 2.5f;
    auto neg = -a;
    static_assert(std::is_same_v<decltype(sum), Vec3f>);
    static_assert(std::is_same_v<decltype(diff), Vec3f>);
    static_assert(std::is_same_v<decltype(scaled), Vec3f>);
    static_assert(std::is_same_v<decltype(2.5f * a), Vec3f>);
    static_assert(std::is_same_v<decltype(neg), Vec3f>);

    std::cout << "a + b = " << sum << "\n";
    std::cout << "b - a = " << diff << "\n";
    std::cout << "a * 2.5 = " << scaled << "\n";
    std::cout << "-a = " << neg << "\n";

    // Direct expression passing to vector template functions (e.g. Gram-Schmidt)
    Vec3f tangent{1.0f, 1.0f, 0.0f};
    Vec3f normal{0.0f, 1.0f, 0.0f};
    Vec3f ortho_t = normalize(tangent - normal * dot(normal, tangent));
    std::cout << "Gram-Schmidt ortho tangent = " << ortho_t << "\n";

    // Raw data pointer access (.data())
    const float* raw_a = a.data();
    const float* ptr_b = b.data();
    std::println("a.data()[0] = {}, b.data()[2] = {}", raw_a[0], ptr_b[2]);

    // Unsigned vector aliases
    Vec3u indices{0u, 1u, 2u};
    std::cout << "Vec3u indices = " << indices << "\n";

    // Geometric operations
    std::println("dot(a, b) = {}", dot(a, b));
    std::cout << "cross(a, b) = " << cross(a, b) << "\n";
    std::println("length_squared(a) = {}, length(a) = {}", length_squared(a), length(a));
    std::println("distance(a, b) = {}", distance(a, b));

    Vec3f dir = normalize(a);
    std::cout << "normalize(a) = " << dir << " (length = " << dir.length() << ")\n";

    // Matrix * Vector multiplication
    Mat3f scale_mat{
        {2.0f, 0.0f, 0.0f},
        {0.0f, 3.0f, 0.0f},
        {0.0f, 0.0f, 4.0f}
    };
    Vec3f transformed = scale_mat * a;
    std::cout << "scale_mat * a = " << transformed << "\n";

    // 4D and 1D vectors & near_zero
    Vec4d v4{1.0, 2.0, 3.0, 4.0};
    std::println("v4.w() = {}", v4.w());

    Vec1f v1(42.0f);
    std::cout << "v1 = " << v1 << "\n";

    Vec3f eps{1e-10f, -1e-10f, 0.0f};
    std::println("eps near_zero: {}", near_zero(eps));

    return 0;
}
