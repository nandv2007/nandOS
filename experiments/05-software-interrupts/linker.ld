OUTPUT_FORMAT(binary)
ENTRY(_start)

SECTIONS
{
    /* Bootloader: first sector */
    . = 0x7C00;

    .boot :
    {
        boot.o(.text)
    }

    /* Kernel begins at second sector */
    . = 0x7E00;

    .text :
    {
        *(.text)
        *(.text.*)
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
        *(COMMON)
        *(.bss)
    }
}

