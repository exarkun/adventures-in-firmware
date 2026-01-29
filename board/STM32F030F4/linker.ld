/* Linker script for STM32F030F4 */
/* 16KB Flash, 4KB RAM */

ENTRY(Reset_Handler)

/* Memory layout for STM32F030F4 */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 16K
    RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 4K
}

/* Stack size - conservative for 4KB RAM */
_stack_size = 0x300;  /* 768 bytes */

SECTIONS
{
    /* Vector table and code go in FLASH */
    .text :
    {
        KEEP(*(.isr_vector))  /* Vector table must be first */
        *(.text)              /* Program code */
        *(.text*)
        *(.rodata)            /* Read-only data */
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;           /* End of code section */
    } > FLASH

    /* Initialized data - stored in FLASH, copied to RAM at startup */
    .data :
    {
        _sdata = .;           /* Start of data in RAM */
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;           /* End of data in RAM */
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);  /* Start of data in FLASH */

    /* Uninitialized data - zero-initialized at startup */
    .bss :
    {
        _sbss = .;            /* Start of BSS */
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;            /* End of BSS */
    } > RAM

    /* Stack grows down from top of RAM */
    .stack :
    {
        . = ALIGN(8);
        _sstack = .;
        . = . + _stack_size;
        . = ALIGN(8);
        _estack = .;
    } > RAM

    /* Heap (if needed) comes after BSS */
    _heap_start = _ebss;
    _heap_end = _sstack;
}
