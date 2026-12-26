#include <bmath/common.hpp>
#include <bmath/transform.hpp>
#include <iostream>
#include <print>

using namespace bmath;

int main() {
    std::println("=== Common & Transform Example ===");

    // Angle conversions & random utilities (common.hpp)
    float angle_deg = 90.0f;
    float angle_rad = radians(angle_deg);
    std::println("{} deg = {:.5f} rad -> {:.1f} deg", angle_deg, angle_rad, degrees(angle_rad));
    std::println("random<float>(0, 1) = {:.4f}, random<int>(1, 100) = {}",
                 bmath::random<float>(0.0f, 1.0f),
                 bmath::random<int>(1, 100));

    // 2D & 3D translation and scale (dimensions deduced automatically)
    Mat3f t2d = translate(Vec2f{5.0f, -3.0f});
    Mat4f t3d = translate(Vec3f{1.0f, 2.0f, 3.0f});
    Mat4f s3d = scale(Vec3f{2.0f, 3.0f, 4.0f});

    std::cout << "\n2D translate(5, -3):\n" << t2d << "\n";
    std::cout << "3D translate(1, 2, 3):\n" << t3d << "\n";
    std::cout << "3D scale(2, 3, 4):\n" << s3d << "\n";

    // Applying transform to a homogeneous point
    Vec4f point{1.0f, 0.0f, 0.0f, 1.0f};
    Mat4f rot_z = rotate(radians(90.0f), Vec3f{0.0f, 0.0f, 1.0f});
    Vec4f transformed = (t3d * rot_z * s3d) * point;
    std::cout << "\n(T * Rz(90deg) * S) * (1, 0, 0, 1) = " << transformed << "\n";

    // 2D rotation
    Mat3f rot2d = rotate(radians(90.0f));
    std::cout << "2D rotate(90deg) * (1, 0, 1) = " << (rot2d * Vec3f{1.0f, 0.0f, 1.0f}) << "\n";

    // Camera view (with vector expression directly passed), perspective, and orthographic projections
    Vec3f cam_pos{0.0f, 0.0f, 5.0f};
    Vec3f cam_front{0.0f, 0.0f, -1.0f};
    Mat4f view_mat = view(
        cam_pos,                  // eye
        cam_pos + cam_front,      // center (expression deduced directly as Vec3f)
        Vec3f{0.0f, 1.0f, 0.0f}   // up
    );
    Mat4f proj_persp = perspective(radians(60.0f), 16.0f / 9.0f, 0.1f, 100.0f);
    Mat4f proj_ortho = ortho(-10.0f, 10.0f, -10.0f, 10.0f);

    std::cout << "\nview matrix:\n" << view_mat << "\n";
    std::cout << "perspective matrix:\n" << proj_persp << "\n";
    std::cout << "ortho matrix:\n" << proj_ortho << "\n";

    return 0;
}
