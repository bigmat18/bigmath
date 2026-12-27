#include <bmath/matrix.hpp>
#include <iostream>
#include <print>

using namespace bmath;

int main() {
    std::println("=== Matrix Example ===");

    // Factory methods & nested initializer list
    auto id = Mat3f::identity();
    auto ones = Mat2f::ones();
    Mat3f m{
        {2.0f, 1.0f, 0.0f},
        {0.0f, 3.0f, 1.0f},
        {1.0f, 0.0f, 2.0f}
    };

    std::println("Matrix:\n{}", m);

    std::cout << "Identity 3x3:\n" << id << "\n\n";
    std::cout << "Ones 2x2:\n" << ones << "\n\n";
    std::cout << "Matrix m:\n" << m << "\n\n";

    // Multidimensional subscript operator[][]
    std::println("m[0][1] = {}, m[2][2] = {}", m[0][1], m[2][2]);

    // Arithmetic preserves Matrix type & raw data pointer access
    auto m_sum = m + id;
    auto m_scaled = 2.0f * m;
    static_assert(std::is_same_v<decltype(m_sum), Mat3f>);
    static_assert(std::is_same_v<decltype(m_scaled), Mat3f>);
    static_assert(std::is_same_v<decltype(-m), Mat3f>);
    std::println("m.data()[0] = {}, m_scaled.data()[0] = {}", m.data()[0], m_scaled.data()[0]);

    // Unsigned matrix alias
    Mat2u u_mat{{1u, 2u}, {3u, 4u}};
    std::cout << "Mat2u:\n" << u_mat << "\n";

    // Transpose & Matrix multiplication
    Matrix<float, 2, 3> rect{
        {1.0f, 2.0f, 3.0f},
        {4.0f, 5.0f, 6.0f}
    };
    auto rect_t = transpose(rect);
    auto prod = rect * rect_t; // 2x3 * 3x2 = 2x2

    std::cout << "\nrect (2x3):\n" << rect << "\n";
    std::cout << "transpose(rect) (3x2):\n" << rect_t << "\n";
    std::cout << "rect * transpose(rect) (2x2):\n" << prod << "\n\n";

    // Determinant & Inverse (returning core::Result)
    std::println("det(m) = {}", determinant(m));

    Mat3f inv_m = UNWRAP(inverse(m));
    std::cout << "inverse(m):\n" << inv_m << "\n";
    std::cout << "m * inverse(m):\n" << (m * inv_m) << "\n\n";

    // Singular matrix error handling via core::Result
    Mat2f singular{
        {1.0f, 2.0f},
        {2.0f, 4.0f}
    };
    auto singular_inv = inverse(singular);
    if (!singular_inv.has_value()) {
        std::println("Singular matrix inverse failed as expected (code {}): {}",
                     singular_inv.error().error_code,
                     singular_inv.error().message);
    }

    // Larger matrix (>4x4 uses Gaussian elimination)
    auto m5 = Matrix<double, 5, 5>::identity();
    m5[0][4] = 2.0;
    m5[1][3] = -1.0;
    std::println("5x5 det = {}", m5.determinant());
    auto m5_inv = UNWRAP(m5.inverse());
    std::println("5x5 inverse [0][4] = {}", m5_inv[0][4]);

    return 0;
}
