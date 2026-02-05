# Adventures in Firmware

## Goals & State

1. Have fun.
   1. Fun is being had.
2. Make some marginally useful gadgets.
   1. Several apps have been implemented and work on the Microduino Core+ board.
3. Prototype a firmware architecture that is simple, flexible, and easy to maintain.
   1. Boards and apps are orthogonal to each other enabled by a simple HAL.
      "Products" compose the two into something executable.
   2. The build system is just a very basic Makefile.
      There is a Nix flake for reproducibility.
   3. There is a very basic "library" providing drivers and other functionality that is neither an app nor a board.
   4. Configuration is handled as regular C program data.
      There is no "device tree".
      There are just values and functions that operate on them.

## Things To Fix

1. By convention apps use some global state that isn't strictly necessary (configuration).
   This should be replaced.
2. There is an artificial `app_init` / `app_loop` separation that should go away.
   Just have `app_main` and let the app split things up however it wants.
   _Maybe_ introduce an additional abstraction layer inside that.
3. x86_64-linux builds fail if there are shell-special characters in the directory name. :(
4. The "board" abstraction is mistakenly in terms of MCU.
   Introduce an MCU abstraction and allow it to be composed with the board abstraction?

## Repository Layout

* `/board`:
  Children are directories containing hardware-specific definitions.
  These are *only* responsible for implementing the HAL.
  
* `/src/apps`:
  Children are directories containing individual applications.
  These are *only* responsible for implementing some useful feature without regard to specific hardware.
  _Some_ hardware is required but applications use the HAL so they are portable to any board providing the required capabilities.
  
* `/src/library`:
  Children are "drivers".
  Drivers are one level up from HAL and one level down from applications.
  They're probably reusable across applications.
  They're probably reusable across boards.
  They might be specific to a particular piece of hardware that can be connected to many different boards.

* `/products`:
  Children are targets for building real executables.
  They supply all of the board-specific information needed by a particular application and pass it to the application's main function.
  This makes porting an application to a new board as simple as finding the details of the new board and calling a function.
