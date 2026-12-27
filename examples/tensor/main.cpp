#include <bmath/tensor.hpp>
#include <iostream>
#include <print>

using namespace bmath;

template<typename T, std::size_t... Ds>
void print_tensor2D(const char* label, const Tensor<T, Ds...>& t) {
    std::print("{}: [", label);
    for (std::size_t i = 0; i < t.Dims[0]; ++i) {
        for (std::size_t j = 0; j < t.Dims[1]; ++j) {
            std::print("{}{}", t[i][j], (i * t.Dims[1] + j + 1 < Tensor<T, Ds...>::TotalSize ? ", " : ""));
        }
    }
    std::println("]");
}

int main() {
    std::println("=== Tensor Example ===");

    // Construction: variadic, fill value, std::array
    Tensor<float, 2, 2> a(1.0f, 2.0f, 3.0f, 4.0f);
    Tensor<float, 2, 2> b(2.0f); // fill with 2.0f

    print_tensor2D("a", a);
    print_tensor2D("b (filled)", b);

    // Element-wise Tensor x Tensor operations
    print_tensor2D("a + b", a + b);
    print_tensor2D("a - b", a - b);
    print_tensor2D("a ^ b (Hadamard)", a ^ b);
    print_tensor2D("a / b", a / b);
    print_tensor2D("-a", -a);

    // Tensor x Scalar operations
    print_tensor2D("a * 10", a * 10.0f);
    print_tensor2D("10 - a", 10.0f - a);
    print_tensor2D("12 / a", 12.0f / a);

    // 3D Tensor & near_zero check
    Tensor<double, 2, 2, 2> tiny(1e-10);
    std::println("tiny (2x2x2, TotalSize={}) near_zero: {}", decltype(tiny)::TotalSize, tiny.near_zero());

    // Random tensors (floating-point and integer)
    auto rand_f = Tensor<float, 2, 3>::random(-1.0f, 1.0f);
    auto rand_i = Tensor<int, 2, 3>::random(0, 100);
    print_tensor2D("random float (2x3)", rand_f);
    print_tensor2D("random int (2x3)", rand_i);

    return 0;
}
