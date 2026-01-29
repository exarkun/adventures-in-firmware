/* AVR doesn't need a vector table in C - it's handled by the linker */
/* The chip automatically jumps to address 0 on reset */
/* We just need to provide main() which is called after AVR's built-in startup */

/* Nothing needed here - AVR toolchain provides all startup code */
