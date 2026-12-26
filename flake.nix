{
  description = "Header-only C++ math utility library";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
    cpp-core-utils = {
      url = "github:bigmat18/cpp-core-utils";
      inputs.nixpkgs.follows = "nixpkgs";
      inputs.flake-utils.follows = "flake-utils";
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
      cpp-core-utils,
    }:
    flake-utils.lib.eachSystem
      [
        "x86_64-linux"
        "i686-linux"
        "aarch64-linux"
        "x86_64-darwin"
      ]
      (
        system:
        let
          pkgs = import nixpkgs {
            inherit system;
            overlays = [ ];
          };
          coreUtils = cpp-core-utils.packages.${system}.default;
          bigmath = pkgs.callPackage ./package.nix {
            cpp-core-utils = coreUtils;
          };
        in
        {
          packages = {
            default = bigmath;
            bigmath = bigmath;
          };

          devShells.default = pkgs.mkShell rec {
            name = "bigmath";

            packages = with pkgs; [
              gcc
              cmake
              ninja
              clang-tools
            ];

            buildInputs = [
              coreUtils
            ];

            shellHook = ''
              exec zsh
              echo "bigmath env ready"
            '';
          };
        }
      );
}
