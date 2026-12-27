# BigMath (`bmath`)

A lightweight, header-only C++ math utility library providing fixed-size tensors, matrices, vectors, and RGBA colors. Built on top of [`cpp-core-utils`](https://github.com/bigmat18/cpp-core-utils) using modern **C++23/C++26** features.

- **Header-Only & Constexpr-Friendly**: Fixed-size, stack-allocated math types (`Tensor`, `Matrix`, `Vector`, `Color`) with zero dynamic allocations.
- **Safe Diagnostics & Error Handling**: Leverages `cpp-core-utils` (`massert` and `core::Result`) for bounds checking and fallible linear algebra operations like matrix inversion.
- **Nix-First Workflow**: First-class support for Nix (Flakes & Derivations), providing hermetic builds, reproducible development shells, and automatic dependency propagation into downstream CMake projects.
- **Modern C++**: Uses C++23/C++26 features such as concepts/`requires` clauses, deducing `this`, recursive `TensorView` chained `operator[]` (`m[r][c]`), and `std::expected`-based results.
- **UNIX Focused**: Tailored for Linux and macOS environments (Windows compatibility is not guaranteed).

## Features

All headers live in [`bmath/`](bmath/) under the `bmath` namespace and are installed under `<bmath/...>`:

| Header | Description | Example |
| :--- | :--- | :--- |
| [`bmath.hpp`](bmath/bmath.hpp) | Umbrella header including all `bmath` modules (`#include <bmath/bmath.hpp>`). | — |
| [`common.hpp`](bmath/common.hpp) | Common math utilities: `random<T>()`, `radians()`, and `degrees()`. | [`examples/transform/`](examples/transform/) |
| [`tensor.hpp`](bmath/tensor.hpp) | Compile-time N-dimensional `Tensor<T, Ds...>` with chained `operator[]` (`TensorView`), type-preserving arithmetic, Hadamard product (`^`), scalar ops, `.data()`, `random()`, and `near_zero()`. | [`examples/tensor/`](examples/tensor/) |
| [`matrix.hpp`](bmath/matrix.hpp) | Fixed-size `Matrix<T, N, M>` built on `Tensor` with multiplication, `transpose()`, `determinant()`, `inverse()` (`core::Result`), and `Mat{2,3,4}{f,d,i,u}` aliases. | [`examples/matrix/`](examples/matrix/) |
| [`vector.hpp`](bmath/vector.hpp) | Column `Vector<T, N>` built on `Matrix` with `.x()/.y()/.z()/.w()`, `dot()`, `cross()`, `length()`, `normalize()`, `distance()`, and `Vec{1..4}{f,d,i,u}` aliases. | [`examples/vector/`](examples/vector/) |
| [`transform.hpp`](bmath/transform.hpp) | 2D/3D affine and camera transforms: `translate()`, `scale()`, `rotate()`, `view()`, `perspective()`, and `ortho()`. | [`examples/transform/`](examples/transform/) |
| [`color.hpp`](bmath/color.hpp) | Packed 32-bit RGBA `Color` with `uint8_t`, clamped `int`, normalized `float` `[0.0, 1.0]` constructors/accessors, and predefined colors. | [`examples/color/`](examples/color/) |

> For complete, runnable code examples for each module, refer to the [`examples/`](examples/) directory.

### Quick Glance

```cpp
#include <bmath/bmath.hpp> // Or include individual headers like <bmath/vector.hpp>

using namespace bmath;

// 1. Vectors & geometric operations
Vec3f a{1.0f, 2.0f, 3.0f};
Vec3f b{4.0f, 5.0f, 6.0f};
float d = dot(a, b);
Vec3f n = normalize(cross(a, b));

// 2. Matrices, determinant & monadic inverse (core::Result)
Mat3f m{
    {2.0f, 1.0f, 0.0f},
    {0.0f, 3.0f, 1.0f},
    {1.0f, 0.0f, 2.0f}
};
Mat3f inv_m = UNWRAP(inverse(m));
Vec3f transformed = m * a;

// 3. Packed RGBA Color
constexpr Color accent(0.2f, 0.4f, 0.6f, 1.0f);
uint32_t raw = accent.rgba();
```

## Building and Integration

### Prerequisites

- **Nix** *(recommended workflow)*: Nix with Flakes enabled. Provides the compiler, tools, and `cpp-core-utils` automatically.
- **Manual / Standalone Toolchain** *(classic fallback)*:
  - **Compiler**: GCC 16+ supporting C++26 (`-freflection`) and `stdc++exp`.
  - **CMake**: 3.28 or newer.
  - **Build System**: [Ninja](https://ninja-build.org/) (recommended) or Make.
  - **Dependency**: [`cpp-core-utils`](https://github.com/bigmat18/cpp-core-utils) installed and discoverable via `CMAKE_PREFIX_PATH`.

---

### 1. Nix (Primary Workflow)

#### Development Environment
Enter a reproducible development shell with GCC, CMake, Ninja, Clang tools, and `cpp-core-utils`:
```bash
nix develop
```

#### Building the Package
Build the library package using Nix:
```bash
nix build
```
This installs headers into `$out/include/bmath/` and CMake package files into `$out/lib/cmake/bigmath/`, automatically propagating `cpp-core-utils`.

#### Integrating into Downstream Projects via Flakes
Add `bigmath` to your project's `flake.nix`:

```nix
{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    bigmath.url = "github:bigmat18/bigmath";
  };

  outputs = { self, nixpkgs, bigmath, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
      bmath = bigmath.packages.${system}.default;
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [ gcc cmake ninja ];
        # Propagates both bigmath and cpp-core-utils into CMAKE_PREFIX_PATH
        buildInputs = [ bmath ];
      };
    };
}
```

In your downstream `CMakeLists.txt`:
```cmake
find_package(bigmath CONFIG REQUIRED)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE bigmath::bigmath)
```

In your C++ code:
```cpp
#include <bmath/vector.hpp>
```

---

### 2. CMake (Alternative / Classic Workflow)

#### Building Examples
Inside `nix develop` (or with `cpp-core-utils` on your `CMAKE_PREFIX_PATH`):
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Run any of the generated examples:
```bash
./build/examples/tensor
./build/examples/matrix
./build/examples/vector
./build/examples/transform
./build/examples/color
```

#### Configuration Options

| Option | Default | Description |
| :--- | :--- | :--- |
| `BIGMATH_BUILD_EXAMPLES` | `ON` | Build example executables in [`examples/`](examples/). |
| `BIGMATH_INCLUDE_NAME` | `"bmath"` | Subdirectory name where headers are installed (e.g. `<bmath/...>`). |
| `BIGMATH_CUSTOM_INSTALL_DIR` | `""` | Optional direct destination directory to copy header files during install. |

#### Installation and `find_package`
```bash
cmake -B build -G Ninja -DBIGMATH_BUILD_EXAMPLES=OFF
cmake --install build --prefix /path/to/install/dir
```

In your downstream `CMakeLists.txt`:
```cmake
find_package(bigmath CONFIG REQUIRED)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE bigmath::bigmath)
```
