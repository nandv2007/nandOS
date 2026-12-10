# Experiment 7: Preemptive Round-Robin Context Switching Scheduler

## Aim

To implement a preemptive Round-Robin CPU scheduling mechanism in nandOS using timer interrupts and context switching. The scheduler allocates CPU time to multiple processes in a cyclic order, allowing them to execute concurrently.

## Objectives

- Understand preemptive CPU scheduling.
- Configure the Programmable Interval Timer (PIT).
- Handle hardware timer interrupts through the Interrupt Descriptor Table (IDT).
- Implement Process Control Blocks (PCBs).
- Save and restore CPU contexts during process switching.
- Implement Round-Robin scheduling.
- Execute multiple tasks using QEMU.

## Tools and Technologies

- Ubuntu Linux
- GNU Assembler (GAS)
- GCC compiler
- GNU Linker
- GNU objcopy
- QEMU emulator
- x86 32-bit protected mode

## Project Structure

```text
07-preemptive-round-robin/
│
├── boot.s
├── kernel.c
├── pcb.h
├── scheduler.s
├── linker.ld
├── README.md
│
├── nandOS_sched.elf
├── nandOS_sched.bin
├── nandOS_sched.img
│
└── screenshots/
    └── round-robin-execution.png
```

## Implementation Details

### 1. Bootloader (boot.s)

The bootloader performs the initial system setup.

- Initializes the CPU registers and stack.
- Stores the BIOS boot drive number.
- Loads the kernel from disk using BIOS interrupt `0x13`.
- Loads the Global Descriptor Table (GDT).
- Switches the processor from real mode to protected mode.
- Initializes the segment registers.
- Sets up the kernel stack.
- Transfers control to `kernel_main()`.

### 2. Process Control Block (pcb.h)

The Process Control Block stores the information required to manage each process.

Each PCB contains:

- Process ID (PID)
- Process state
- Saved kernel stack pointer
- Private process stack

The scheduler supports a maximum of four processes, with a stack size of 4096 bytes per process.

The process states are:

| State | Description |
|---|---|
| UNUSED | Process is not active |
| READY | Process is ready for execution |
| RUNNING | Process is currently executing |

### 3. Timer Interrupt and Context Switching (scheduler.s)

The timer interrupt handler performs the context-switching operation.

When the timer interrupt occurs:

1. CPU registers are saved onto the current process's stack.
2. Segment registers are saved.
3. The current process's stack pointer is stored in its PCB.
4. The Round-Robin scheduler is invoked.
5. The next process's saved stack pointer is loaded.
6. The previous CPU context of the selected process is restored.
7. The `iret` instruction resumes execution of that process.

The timer interrupt is connected to interrupt vector 32 (IRQ0).

### 4. Kernel and Scheduler (kernel.c)

The kernel implements:

- IDT initialization.
- Programmable Interrupt Controller (PIC) initialization.
- PIT configuration.
- Process creation.
- Round-Robin scheduling.
- Task execution.

The PIT is configured with a divisor of 11932, producing approximately 100 timer interrupts per second.

The scheduler selects the next READY process in circular order.

Three processes participate in scheduling:

- PID 0: Kernel idle process.
- PID 1: Task A.
- PID 2: Task B.

Task A and Task B execute continuously and display their respective messages on the screen.

### 5. Linker Script (linker.ld)

The linker script organizes the kernel memory layout.

- Bootloader is placed at physical address `0x7C00`.
- Kernel code begins at `0x7E00`.
- Read-only data, initialized data, and uninitialized data sections are placed after the kernel code.

## Compilation and Build Instructions

Navigate to the experiment directory:

```bash
cd ~/nandOS/experiments/07-preemptive-round-robin
```

### Step 1: Assemble the bootloader

```bash
as --32 boot.s -o boot.o
```

### Step 2: Assemble the scheduler

```bash
as --32 scheduler.s -o scheduler.o
```

### Step 3: Compile the kernel

```bash
gcc -m32 -ffreestanding -fno-pie -fno-pic \
-fno-stack-protector -fno-asynchronous-unwind-tables \
-mstackrealign -O0 -c kernel.c -o kernel.o
```

### Step 4: Link the object files

```bash
ld -m elf_i386 -T linker.ld \
-Map=nandOS_sched.map \
boot.o scheduler.o kernel.o \
-o nandOS_sched.elf
```

### Step 5: Generate the flat binary

```bash
objcopy -O binary nandOS_sched.elf nandOS_sched.bin
```

### Step 6: Create the disk image

```bash
cp nandOS_sched.bin nandOS_sched.img
truncate -s 8704 nandOS_sched.img
```

The image is extended to 17 sectors: one boot sector and 16 sectors reserved for loading the kernel.

## Execution Using QEMU

Run the operating system using:

```bash
qemu-system-x86_64 \
-drive format=raw,file=nandOS_sched.img \
-no-reboot \
-no-shutdown
```

## Expected Output

The QEMU display should show:

```text
nandOS Preemptive Scheduler Active

Round-Robin Scheduling: 100 Hz

[TASK A] Running

[TASK B] Running
```

The timer interrupt periodically transfers CPU execution between the kernel idle process, Task A, and Task B.

## Result

The Preemptive Round-Robin Context Switching Scheduler was successfully implemented in nandOS.

The kernel booted successfully in QEMU, initialized the timer interrupt mechanism, and executed Task A and Task B through preemptive context switching.

The successful execution demonstrates timer-driven scheduling and CPU context preservation and restoration.

## Screenshot Evidence

The successful QEMU execution screenshot is available in:

```text
screenshots/round-robin-execution.png
```

---
**Project:** nandOS  
**Experiment:** 07 – Preemptive Round-Robin Context Switching Scheduler
