{
  description = "Cortex M0 Baremetal Firmware";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
    nrf24 = {
      url = "github:ebrezadev/nRF24L01-C-Driver";
      flake = false;
    };
  };

  outputs = { self, nixpkgs, flake-utils, nrf24 }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs {
          inherit system;
          config = {
            allowUnfree = true;
            permittedInsecurePackages = [
              "segger-jlink-qt4-874"
            ];
            segger-jlink.acceptLicense = true;
          };
        };

        # ARM bare-metal toolchain
        gcc-arm = pkgs.gcc-arm-embedded;

        mkFirmware = { targetBoardName, nativeBuildInputs, app }: pkgs.stdenv.mkDerivation {
          name = "firmware-${targetBoardName}";
          src = ./.;

          inherit nativeBuildInputs;

          buildPhase = ''
            make TARGET_BOARD_NAME=${targetBoardName} APP=${app} NRF24=${nrf24}
          '';

          installPhase = ''
            mkdir -p $out/bin
            cp build/* $out/bin/
          '';
        };
      in {
        packages = {
          copilot-experiment = pkgs.haskell.packages.ghc910.callCabal2nix "copilot-experiment" ./copilot-experiment {};

          blink_atmega644pa = mkFirmware {
            targetBoardName = "ATMEGA644PA";
            nativeBuildInputs = [ pkgs.pkgsCross.avr.buildPackages.gcc ];
            app = "blink";
          };
          blink_stm32f030f4 = mkFirmware {
            targetBoardName = "STM32F030F4";
            nativeBuildInputs = [ gcc-arm ];
            app = "blink";
          };
          blink_x86_64-linux = mkFirmware {
            targetBoardName = "x86_64-linux";
            nativeBuildInputs = [ pkgs.clang ];
            app = "blink";
          };

          pin_tool_atmega644pa = mkFirmware {
            targetBoardName = "ATMEGA644PA";
            nativeBuildInputs = [ pkgs.pkgsCross.avr.buildPackages.gcc ];
            app = "pin_tool";
          };
        };

        devShells.copilot = pkgs.haskell.packages.ghc910.shellFor {
          packages = _: [];
          nativeBuildInputs = [ pkgs.cabal-install pkgs.zlib pkgs.haskell-language-server ];
        };

        devShells.default = pkgs.mkShell {
          buildInputs = [
            # Various compiler toolchains
            pkgs.clang
            gcc-arm
            pkgs.pkgsCross.avr.buildPackages.gcc

            # And flashing tools
            pkgs.openocd # For flashing stm32f030f4
            pkgs.avrdude # For flashing atmega328p
            pkgs.segger-jlink # For flashing stuff
          ];
          # JLinkExe -device atmega328p -if SWD -speed 4000 -autoconnect 1

          shellHook = ''
            echo "Firmware Development Environment"

            mkdir -p deps
            ln -s ${nrf24} deps/nrf24
            echo "Dependencies sym-linked in deps/"

            echo "Available commands:"
            echo "  nix build           - Build firmware"
            echo "  arm-none-eabi-gcc   - ARM GCC compiler"
            echo "  openocd             - On-chip debugger"
          '';
        };
      }
    );
}
