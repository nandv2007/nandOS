ENTRY(_start)

SECTIONS
{
    /* Bootloader starts at 0x7C00 */
    . = 0x7C00;

    .boot :
    {
        boot.o(.text)
    }

    /* Kernel starts at the second sector */
    . = 0x7C00 + 512;

    .text :
    {
        *(.text)
    }

    .rodata :
    {
        *(.rodata)
    }

    .data :
    {
        *(.data)
    }

    .bss :
    {
        *(.bss)
    }
}

