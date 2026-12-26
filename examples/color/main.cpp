#include <bmath/color.hpp>
#include <iostream>
#include <print>

using namespace bmath;

int main() {
    std::println("=== Color Example ===");

    // Predefined colors
    constexpr Color red = Color::red();
    constexpr Color green = Color::green();
    constexpr Color blue = Color::blue();
    std::cout << "Red:   " << red   << "\n";
    std::cout << "Green: " << green << "\n";
    std::cout << "Blue:  " << blue  << "\n";

    // Construct from uint8_t, int (with clamping), float [0.0, 1.0], and raw RGBA hex
    Color from_u8(uint8_t{128}, uint8_t{64}, uint8_t{255}, uint8_t{200});
    Color clamped(300, -50, 128, 255);
    Color from_float(0.5f, 0.25f, 1.0f, 1.0f);
    Color from_hex(0x336699FFu);

    std::cout << "from_u8:    " << from_u8 << "\n";
    std::cout << "clamped:    " << clamped << "\n";
    std::cout << "from_float: " << from_float << "\n";
    std::cout << "from_hex:   " << from_hex << "\n";

    // Inspect raw value and normalized float channels
    std::println("from_hex raw RGBA: 0x{:08X}", from_hex.rgba());
    std::println("from_hex normalized: r={:.3f}, g={:.3f}, b={:.3f}, a={:.3f}",
                 from_hex.rf(), from_hex.gf(), from_hex.bf(), from_hex.af());

    // Mutate channels
    Color custom = Color::black();
    custom.r(255);
    custom.gf(0.5f);
    custom.b(64);
    custom.af(0.8f);
    std::cout << "custom after mutation: " << custom << "\n";

    // Equality comparison
    std::println("Color::red() == Color(255, 0, 0, 255): {}", Color::red() == Color(255, 0, 0, 255));

    return 0;
}
