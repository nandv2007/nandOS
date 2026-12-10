/* kernel.c - Process Fork and System Calls for nandOS */

#include "pcb.h"

/* Global process management structures */
pcb_t process_table[MAX_PROCESSES];
int current_pid = 0;

/* VGA display configuration */
#define VGA_MEMORY 0xB8000
#define SCREEN_WIDTH 80

/* --------------------------------------------------
   INTERRUPT AND IDT DEFINITIONS
   -------------------------------------------------- */

/* Register layout saved by the PUSHA instruction */
typedef struct
{
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int original_esp;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
} interrupt_frame_t;

/* IDT entry */
typedef struct
{
    unsigned short offset_low;
    unsigned short selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short offset_high;
} __attribute__((packed)) idt_entry_t;

/* IDT pointer */
typedef struct
{
    unsigned short limit;
    unsigned int base;
} __attribute__((packed)) idt_pointer_t;

idt_entry_t idt[256];
idt_pointer_t idt_ptr;

extern void isr80_stub(void);

/* --------------------------------------------------
   VGA DISPLAY FUNCTIONS
   -------------------------------------------------- */

void print_string(const char *str, int row, int col, char color)
{
    unsigned short *video_memory =
        (unsigned short *)VGA_MEMORY;

    int offset = row * SCREEN_WIDTH + col;

    while (*str)
    {
        video_memory[offset++] =
            (*str++ & 0xFF) | (color << 8);
    }
}

void print_number(int num, int row, int col, char color)
{
    char buffer[12];
    int i = 10;

    buffer[11] = '\0';

    if (num == 0)
    {
        buffer[i--] = '0';
    }
    else
    {
        while (num > 0 && i >= 0)
        {
            buffer[i--] = (num % 10) + '0';
            num /= 10;
        }
    }

    print_string(&buffer[i + 1], row, col, color);
}

/* --------------------------------------------------
   PROCESS MANAGEMENT
   -------------------------------------------------- */

void init_process_table(void)
{
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        process_table[i].pid = -1;
        process_table[i].parent_pid = -1;
        process_table[i].state = UNUSED;

        for (int j = 0; j < STACK_SIZE; j++)
        {
            process_table[i].kernel_stack[j] = 0;
        }
    }

    /* Initialize parent process */
    process_table[0].pid = 0;
    process_table[0].parent_pid = -1;
    process_table[0].state = RUNNING;

    current_pid = 0;
}

/* Create a child process */
int sys_fork(void)
{
    int child_pid = -1;

    pcb_t *parent = &process_table[current_pid];

    /* Find an unused PCB */
    for (int i = 1; i < MAX_PROCESSES; i++)
    {
        if (process_table[i].state == UNUSED)
        {
            child_pid = i;
            break;
        }
    }

    /* No available process slot */
    if (child_pid == -1)
    {
        return -1;
    }

    pcb_t *child = &process_table[child_pid];

    /* Copy process information */
    child->pid = child_pid;
    child->parent_pid = parent->pid;

    /* Copy register context */
    child->context = parent->context;

    /* Copy kernel stack */
    for (int i = 0; i < STACK_SIZE; i++)
    {
        child->kernel_stack[i] =
            parent->kernel_stack[i];
    }

    /* Set fork return values */
    parent->context.eax = child_pid;
    child->context.eax = 0;

    /* Mark child as ready */
    child->state = READY;

    return child_pid;
}

/* --------------------------------------------------
   INTERRUPT DESCRIPTOR TABLE
   -------------------------------------------------- */

void set_idt_gate(int vector, unsigned int handler)
{
    idt[vector].offset_low = handler & 0xFFFF;
    idt[vector].selector = 0x08;
    idt[vector].zero = 0;
    idt[vector].type_attr = 0x8E;
    idt[vector].offset_high = (handler >> 16) & 0xFFFF;
}

void init_idt(void)
{
    /* Clear IDT entries */
    for (int i = 0; i < 256; i++)
    {
        idt[i].offset_low = 0;
        idt[i].selector = 0;
        idt[i].zero = 0;
        idt[i].type_attr = 0;
        idt[i].offset_high = 0;
    }

    /* Register software interrupt 0x80 */
    set_idt_gate(0x80, (unsigned int)isr80_stub);

    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = (unsigned int)&idt;

    /* Load IDT register */
    __asm__ __volatile__(
        "lidt %0"
        :
        : "m"(idt_ptr)
    );
}

/* --------------------------------------------------
   SYSTEM CALL HANDLER
   -------------------------------------------------- */

void syscall_handler(interrupt_frame_t *frame)
{
    /* System call number 2 = fork */
    if (frame->eax == 2)
    {
        frame->eax = sys_fork();
    }
    else
    {
        frame->eax = (unsigned int)-1;
    }
}

/* --------------------------------------------------
   KERNEL ENTRY POINT
   -------------------------------------------------- */

void kernel_main(void)
{
    /* Initialize process management */
    init_process_table();

    /* Initialize interrupt handling */
    init_idt();

    /* Display kernel title */
    print_string(
        "nandOS - Process Fork Experiment",
        1, 20, 0x0F
    );

    print_string(
        "----------------------------------------",
        2, 20, 0x07
    );

    /* Display parent information */
    print_string(
        "[Parent] Initial process created. PID: ",
        4, 5, 0x0A
    );

    print_number(
        process_table[0].pid,
        4, 46, 0x0A
    );

    /* Invoke fork using software interrupt 0x80 */
    int result;

    __asm__ __volatile__(
        "int $0x80"
        : "=a"(result)
        : "0"(2)
        : "memory", "cc"
    );

    /* Display fork result */
    if (result > 0)
    {
        print_string(
            "[Parent] Child process created. PID: ",
            6, 5, 0x0E
        );

        print_number(
            result, 6, 45, 0x0E
        );

        print_string(
            "[Parent] Saved EAX value: ",
            7, 5, 0x0E
        );

        print_number(
            process_table[0].context.eax,
            7, 34, 0x0E
        );

        /* Display child information */
        print_string(
            "[Child] Child process initialized. PID: ",
            9, 5, 0x0B
        );

        print_number(
            process_table[result].pid,
            9, 48, 0x0B
        );

        print_string(
            "[Child] Parent PID: ",
            10, 5, 0x0B
        );

        print_number(
            process_table[result].parent_pid,
            10, 26, 0x0B
        );

        print_string(
            "[Child] Saved EAX value: ",
            11, 5, 0x0B
        );

        print_number(
            process_table[result].context.eax,
            11, 33, 0x0B
        );

        print_string(
            "Child state: READY",
            13, 5, 0x0A
        );

        print_string(
            "System call int 0x80 completed!",
            15, 15, 0x0F
        );
    }
    else
    {
        print_string(
            "Fork operation failed!",
            6, 5, 0x0C
        );
    }

    /* Halt CPU */
    while (1)
    {
        __asm__ __volatile__("hlt");
    }
}
