{
  description = "Cortex M0 Baremetal Firmware";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
        
        # ARM bare-metal toolchain
        gcc-arm = pkgs.gcc-arm-embedded;
        
      in {
        packages = {
          default = pkgs.stdenv.mkDerivation {
            name = "cortex-m0-firmware";
            src = ./.;

            nativeBuildInputs = [ gcc-arm ];

            buildPhase = ''
              make
            '';

            installPhase = ''
              mkdir -p $out/bin
              cp build/* $out/bin/
            '';
          };
        };

        devShells.default = pkgs.mkShell {
          buildInputs = [ 
            gcc-arm
            pkgs.openocd  # For flashing
          ];
          
          shellHook = ''
            echo "Cortex M0 Development Environment"
            echo "Available commands:"
            echo "  nix build           - Build firmware"
            echo "  arm-none-eabi-gcc   - ARM GCC compiler"
            echo "  openocd             - On-chip debugger"
          '';
        };
      }
    );
}
