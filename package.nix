{
  lib,
  stdenv,
  cmake,
  ninja,
  cpp-core-utils,
}:

stdenv.mkDerivation {
  pname = "bigmath";
  version = "1.0.0";

  nativeBuildInputs = [
    cmake
    ninja
  ];

  src = lib.cleanSourceWith {
    src = ./.;
    filter = path: type:
      let base = baseNameOf (toString path);
      in !(base == "build" || base == ".cache");
  };

  propagatedBuildInputs = [
    cpp-core-utils
  ];

  cmakeFlags = [
    "-DBIGMATH_BUILD_EXAMPLES=OFF"
  ];

  meta = with lib; {
    description = "Header-only C++ math utility library";
    homepage = "https://github.com/bigmat18/bigmath";
    license = licenses.mit;
    maintainers = [ "bigmat18" ];
    platforms = platforms.unix;
  };
}
