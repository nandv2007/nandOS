.code16
.global _start

_start:
    # Normalize code segment
    ljmp $0x0000, $int_start

int_start:
    # Initialize CPU registers
    xorw %ax, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw $0x7C00, %sp

    # Display welcome message
    movw $msg_welcome, %si
    call print_string

halt_execution:
    cli
    hlt
    jmp halt_execution

# String printing function
print_string:
    movb $0x0E, %ah
    movb $0x00, %bh

next_char:
    lodsb
    cmpb $0, %al
    je done_print
    int $0x10
    jmp next_char

done_print:
    ret

# Welcome message
msg_welcome:
    .ascii "Welcome to nandOS! Bootloader executed successfully via GAS...\r\n\0"

# Pad bootloader to 510 bytes
.org 510

# Boot signature
.word 0xAA55
