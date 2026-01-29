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

        mkFirmware = { targetBoardName, nativeBuildInputs }: pkgs.stdenv.mkDerivation {
          name = "firmware-${targetBoardName}";
          src = ./.;

          inherit nativeBuildInputs;

          buildPhase = ''
            make TARGET_BOARD_NAME=${targetBoardName}
          '';

          installPhase = ''
            mkdir -p $out/bin
            cp build/* $out/bin/
          '';
        };
      in {
        packages = {
          atmega328p = mkFirmware {
            targetBoardName = "atmega328p";
            nativeBuildInputs = [ gcc-arm ];
          };
          stm32f030f4 = mkFirmware {
            targetBoardName = "stm32f030f4";
            nativeBuildInputs = [ pkgs.pkgsCross.avr.buildPackages.gcc ];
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
