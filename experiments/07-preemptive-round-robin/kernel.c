/* kernel.c - nandOS Preemptive Round-Robin Scheduler */

#include "pcb.h"

/* ---------------- GLOBAL VARIABLES ---------------- */

pcb_t process_table[MAX_PROCESSES];

pcb_t* current_process;

volatile unsigned int timer_ticks = 0;

extern void irq0_timer_entry(void);


/* ---------------- PORT I/O ---------------- */

static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ __volatile__(
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}

static inline void io_wait(void)
{
    outb(0x80, 0);
}


/* ---------------- VGA OUTPUT ---------------- */

void print_string(const char* str, int row, int col)
{
    volatile char* video_memory =
        (volatile char*)0xB8000;

    int offset = (row * 80 + col) * 2;

    while (*str)
    {
        video_memory[offset] = *str;
        video_memory[offset + 1] = 0x0F;

        str++;
        offset += 2;
    }
}


/* ---------------- IDT ---------------- */

struct idt_entry
{
    unsigned short offset_low;
    unsigned short selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short offset_high;
} __attribute__((packed));


struct idt_pointer
{
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));


struct idt_entry idt[256];

struct idt_pointer idtr;


void set_idt_gate(int vector, void* handler)
{
    unsigned int address = (unsigned int)handler;

    idt[vector].offset_low = address & 0xFFFF;
    idt[vector].selector = 0x08;
    idt[vector].zero = 0;
    idt[vector].type_attr = 0x8E;
    idt[vector].offset_high = address >> 16;
}


void init_idt(void)
{
    int i;

    for (i = 0; i < 256; i++)
    {
        idt[i].offset_low = 0;
        idt[i].selector = 0;
        idt[i].zero = 0;
        idt[i].type_attr = 0;
        idt[i].offset_high = 0;
    }

    set_idt_gate(32, irq0_timer_entry);

    idtr.limit = sizeof(idt) - 1;
    idtr.base = (unsigned int)idt;

    __asm__ __volatile__("lidt %0" : : "m"(idtr));
}


/* ---------------- PIC INITIALIZATION ---------------- */

void init_pic(void)
{
    /* Start PIC initialization */

    outb(0x20, 0x11);
    io_wait();

    outb(0xA0, 0x11);
    io_wait();

    /* Remap master and slave PIC */

    outb(0x21, 0x20);
    io_wait();

    outb(0xA1, 0x28);
    io_wait();

    /* Configure cascading */

    outb(0x21, 0x04);
    io_wait();

    outb(0xA1, 0x02);
    io_wait();

    /* Set 8086 mode */

    outb(0x21, 0x01);
    io_wait();

    outb(0xA1, 0x01);
    io_wait();

    /* Enable only IRQ 0 */

    outb(0x21, 0xFE);
    outb(0xA1, 0xFF);
}


/* ---------------- PIT INITIALIZATION ---------------- */

void init_pit(void)
{
    unsigned int divisor = 11932;

    /* Channel 0, square wave, low/high byte */

    outb(0x43, 0x36);

    outb(0x40, divisor & 0xFF);

    outb(0x40, (divisor >> 8) & 0xFF);
}


/* ---------------- PROCESS CREATION ---------------- */

void create_process(int pid, void (*entry_point)(void))
{
    pcb_t* p = &process_table[pid];

    p->pid = pid;
    p->state = READY;

    switch_frame_t* frame =
        (switch_frame_t*)(
            &p->stack[STACK_SIZE] - sizeof(switch_frame_t)
        );

    /* Initialize saved CPU context */

    frame->gs = 0x10;
    frame->fs = 0x10;
    frame->es = 0x10;
    frame->ds = 0x10;

    frame->edi = 0;
    frame->esi = 0;
    frame->ebp = 0;
    frame->esp_dummy = 0;
    frame->ebx = 0;
    frame->edx = 0;
    frame->ecx = 0;
    frame->eax = 0;

    frame->eip = (unsigned int)entry_point;
    frame->cs = 0x08;
    frame->eflags = 0x202;

    p->kernel_esp = frame;
}


/* ---------------- ROUND-ROBIN SCHEDULER ---------------- */

void schedule_round_robin(void)
{
    timer_ticks++;

    int current_index =
        current_process - process_table;

    /* Current process becomes READY */

    current_process->state = READY;

    /* Find next READY process */

    int next_index =
        (current_index + 1) % MAX_PROCESSES;

    int checked = 0;

    while (checked < MAX_PROCESSES)
    {
        if (process_table[next_index].state == READY)
        {
            current_process = &process_table[next_index];

            current_process->state = RUNNING;

            return;
        }

        next_index =
            (next_index + 1) % MAX_PROCESSES;

        checked++;
    }

    /* No READY process found */
}


/* ---------------- TASK A ---------------- */

void process_a(void)
{
    unsigned int count = 0;

    while (1)
    {
        print_string("[TASK A] Running", 10, 10);

        count++;

        for (volatile unsigned int i = 0;
             i < 100000;
             i++);
    }
}


/* ---------------- TASK B ---------------- */

void process_b(void)
{
    unsigned int count = 0;

    while (1)
    {
        print_string("[TASK B] Running", 12, 10);

        count++;

        for (volatile unsigned int i = 0;
             i < 100000;
             i++);
    }
}


/* ---------------- KERNEL ENTRY ---------------- */

void kernel_main(void)
{
    __asm__ __volatile__("cli");

    /* Initialize process table */

    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        process_table[i].pid = i;
        process_table[i].state = UNUSED;
        process_table[i].kernel_esp = 0;
    }

    /* Initialize idle/kernel process */

    process_table[0].pid = 0;
    process_table[0].state = RUNNING;

    current_process = &process_table[0];

    /* Create two user tasks */

    create_process(1, process_a);
    create_process(2, process_b);

    /* Initialize interrupt hardware */

    init_idt();

    init_pic();

    init_pit();

    print_string(
        "nandOS Preemptive Scheduler Active",
        5,
        10
    );

    print_string(
        "Round-Robin Scheduling: 100 Hz",
        7,
        10
    );

    /* Enable CPU interrupts */

    __asm__ __volatile__("sti");

    /* Kernel idle loop */

    while (1)
    {
        __asm__ __volatile__("hlt");
    }
}
