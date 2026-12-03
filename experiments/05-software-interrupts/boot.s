.code16
.global _start

_start:
    # Disable interrupts
    cli

    # Save BIOS boot drive
    movb %dl, boot_drive

    # Initialize segment registers
    xorw %ax, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw $0x7C00, %sp

    # Load kernel from second disk sector
    movw $0x7E00, %bx
    movb $0x02, %ah
    movb $2, %al
    movb $0, %ch
    movb $0, %dh
    movb $2, %cl
    movb boot_drive, %dl
    int $0x13
    jc disk_error

    # Enable A20
    inb $0x92, %al
    orb $2, %al
    outb %al, $0x92

    # Load GDT
    lgdt gdt_descriptor

    # Enable Protected Mode
    movl %cr0, %eax
    orl $1, %eax
    movl %eax, %cr0

    # Jump into 32-bit Protected Mode
    ljmp $0x08, $init_protected_mode

disk_error:
    jmp disk_error

.code32

init_protected_mode:

    # Initialize data segment selectors
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    # Initialize stack
    movl $0x90000, %esp

    # Call C kernel
    call kernel_main

hang:
    cli
    hlt
    jmp hang

boot_drive:
    .byte 0

.align 8

gdt_start:

    # Null descriptor
    .long 0x00000000
    .long 0x00000000

    # Code segment descriptor
    .word 0xFFFF
    .word 0x0000
    .byte 0x00
    .byte 0x9A
    .byte 0xCF
    .byte 0x00

    # Data segment descriptor
    .word 0xFFFF
    .word 0x0000
    .byte 0x00
    .byte 0x92
    .byte 0xCF
    .byte 0x00

gdt_end:

gdt_descriptor:
    .word gdt_end - gdt_start - 1
    .long gdt_start

# Boot sector padding and signature
.org 510
.word 0xAA55
# =====================================
# Experiment 3: Software Interrupts
# =====================================

.section .text.syscalls,"ax"
.code32

.global load_idt

load_idt:
    movl 4(%esp), %eax
    lidt (%eax)
    ret


.global syscall_isr_stub
.align 4

syscall_isr_stub:
    pushal
    cld
    call c_sys_handler
    popal
    iret
