ENTRY(_start)

SECTIONS
{
    /* Bootloader location */
    . = 0x7C00;

    .boot :
    {
        KEEP(boot.o(.boot))
    }

    /* Kernel location */
    . = 0x7E00;

    .text :
    {
        *(.text*)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data*)
    }

    .bss :
    {
        *(COMMON)
        *(.bss*)
    }
}
