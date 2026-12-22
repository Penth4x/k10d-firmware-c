ENTRY(_start)

MEMORY {
    ROM   (rx)  : ORIGIN = 0x10000000, LENGTH = 1M
    SDRAM (rwx) : ORIGIN = 0x80010000, LENGTH = 2M
}

SECTIONS {
    .text : {
        *(.text.start)
        *(.text*)
        *(.rodata*)
    } > ROM

    __data_load_start = LOADADDR(.data);

    .data : {
        __data_start = .;
        *(.data*)
        . = ALIGN(4);
        __data_end = .;
    } > SDRAM AT > ROM

    .bss (NOLOAD) : {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > SDRAM
}
