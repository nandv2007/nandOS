# Experiment 1: The Bare-Metal Bootloader (GAS Syntax)

## Objective
To develop a minimal 16-bit real-mode bootloader using GNU Assembler (GAS) and execute it using the QEMU emulator.

## Software Requirements
- Ubuntu 26.04.1 LTS
- GNU Assembler (GAS)
- GNU Linker (LD)
- QEMU 10.2.1
- Git

## Implementation
1. Created the bootloader source file `boot.s`.
2. Initialised CPU registers and segments.
3. Implemented BIOS video interrupt INT 10h.
4. Implemented a string-printing routine.
5. Added padding to produce a 512-byte boot sector.
6. Added the boot signature 0xAA55.
7. Generated the raw binary using GNU LD.
8. Executed the bootloader using QEMU.

## Compilation Commands

```bash
as --32 boot.s -o boot.o

ld -m elf_i386 -Ttext 0x7C00 --oformat binary -e _start boot.o -o boot.bin
```

## Verification

- Binary size: 512 bytes
- Boot signature: 55 AA
- QEMU execution: Successful

## Expected Output

Welcome to nandOS! Bootloader executed successfully via GAS...

## Result

Successfully developed, compiled and executed a 16-bit bare-metal bootloader using GNU Assembler and QEMU.
