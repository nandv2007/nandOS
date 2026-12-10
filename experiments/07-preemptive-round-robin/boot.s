/* boot.s - nandOS Fork Experiment Bootloader */

.section .boot,"ax"
.code16

.global _start

_start:
    cli

    /* Initialize real-mode segments */
    xorw %ax, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw $0x7C00, %sp

    /* Save BIOS boot drive */
    movb %dl, boot_drive

    /* Load kernel from disk (starting at sector 2) */
    movw $0x07E0, %ax
    movw %ax, %es
    xorw %bx, %bx

    movb $0x02, %ah
    movb $16, %al
    movb $0x00, %ch
    movb $0x02, %cl
    movb $0x00, %dh
    movb boot_drive, %dl

    int $0x13
    jc disk_error

    /* Load Global Descriptor Table */
    lgdt gdt_descriptor

    /* Enable protected mode */
    movl %cr0, %eax
    orl $1, %eax
    movl %eax, %cr0

    /* Jump into 32-bit protected mode */
    ljmp $0x08, $protected_mode

disk_error:
    hlt
    jmp disk_error

.code32

protected_mode:
    /* Initialize protected-mode segments */
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw %ax, %fs
    movw %ax, %gs

    /* Initialize stack */
    movl $0x90000, %esp

    /* Transfer control to the actual kernel entry point */
    call kernel_main

halt:
    cli
    hlt
    jmp halt

/* Boot drive storage */
.code16
boot_drive:
    .byte 0

/* Global Descriptor Table */
.align 8

gdt_start:

gdt_null:
    .quad 0x0000000000000000

gdt_code:
    .quad 0x00CF9A000000FFFF

gdt_data:
    .quad 0x00CF92000000FFFF

gdt_end:

gdt_descriptor:
    .word gdt_end - gdt_start - 1
    .long gdt_start

/* Boot signature */
.org 510
.word 0xAA55
