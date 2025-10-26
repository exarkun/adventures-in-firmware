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
            src = ./src;

            nativeBuildInputs = [ gcc-arm ];

            buildPhase = ''
              mkdir $out

              # Compile startup code
              arm-none-eabi-gcc -c -mcpu=cortex-m0 -mthumb -O2 -g \
                -Wall -Wextra \
                $src/startup.c -o $out/startup.o

              # Compile main application
              arm-none-eabi-gcc -c -mcpu=cortex-m0 -mthumb -O2 -g \
                -Wall -Wextra \
                $src/main.c -o $OUT/main.o

              # Link
              arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb \
                -T linker.ld \
                -nostartfiles \
                -Wl,-Map=firmware.map \
                -o $out/firmware.elf \
                $out/startup.o $out/main.o

              # Generate binary
              arm-none-eabi-objcopy -O binary $out/firmware.elf $out/firmware.bin

              # Generate hex file
              arm-none-eabi-objcopy -O ihex $out/firmware.elf $out/firmware.hex

              # Generate disassembly for debugging
              arm-none-eabi-objdump -d $out/firmware.elf > $out/firmware.dis

              # Print size information
              arm-none-eabi-size $out/firmware.elf
            '';

            installPhase = ''
              mkdir -p $out/bin
              cp firmware.bin $out/bin/
              cp firmware.hex $out/bin/
              cp firmware.elf $out/bin/
              cp firmware.map $out/bin/
              cp firmware.dis $out/bin/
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
