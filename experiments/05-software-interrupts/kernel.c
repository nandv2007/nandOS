/* =========================================
   nandOS - Experiment 3
   Software Interrupts & First System Call
   ========================================= */

struct idt_entry {
    unsigned short base_low;
    unsigned short selector;
    unsigned char zero;
    unsigned char flags;
    unsigned short base_high;
} __attribute__((packed));

struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

/* Interrupt Descriptor Table */
struct idt_entry idt[256];
struct idt_ptr idt_p;

/* Assembly functions */
extern void load_idt(unsigned int pointer);
extern void syscall_isr_stub(void);


/* Display text on the screen */
void print_string(const char* str, int row, int col) {

    volatile unsigned char* video_memory =
        (volatile unsigned char*)0xB8000;

    int offset = (row * 80 + col) * 2;

    for (int i = 0; str[i] != '\0'; i++) {
        video_memory[offset++] = str[i];
        video_memory[offset++] = 0x0A;
    }
}


/* Configure an IDT gate */
void set_idt_gate(
    unsigned char vector,
    unsigned int base,
    unsigned short selector,
    unsigned char flags
) {

    idt[vector].base_low = base & 0xFFFF;
    idt[vector].selector = selector;
    idt[vector].zero = 0;
    idt[vector].flags = flags;
    idt[vector].base_high = (base >> 16) & 0xFFFF;
}


/* Initialize the Interrupt Descriptor Table */
void init_idt() {

    /* Clear all 256 IDT entries */
    for (int i = 0; i < 256; i++) {
        idt[i].base_low = 0;
        idt[i].selector = 0;
        idt[i].zero = 0;
        idt[i].flags = 0;
        idt[i].base_high = 0;
    }

    /* Configure the IDT pointer */
    idt_p.limit = sizeof(idt) - 1;
    idt_p.base = (unsigned int)&idt;

    /* Install software interrupt 0x80 */
    set_idt_gate(
        0x80,
        (unsigned int)syscall_isr_stub,
        0x08,
        0xEE
    );

    /* Load the IDT */
    load_idt((unsigned int)&idt_p);
}


/* C system call handler */
void c_sys_handler() {

    print_string(
        "SUCCESS: nandOS System Call 0x80 Intercepted!",
        10,
        10
    );
}


/* Main kernel function */
void kernel_main() {

    volatile unsigned char* video_memory =
        (volatile unsigned char*)0xB8000;

    /* Clear the screen */
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = 0x07;
    }

    print_string(
        "Welcome to nandOS!",
        2,
        5
    );

    print_string(
        "Initializing Interrupt Descriptor Table...",
        4,
        5
    );

    /* Initialize IDT */
    init_idt();

    print_string(
        "Triggering Software Interrupt 0x80...",
        6,
        5
    );

    /* Trigger first system call */
    __asm__ __volatile__("int $0x80");

    print_string(
        "System Call Completed Successfully!",
        12,
        5
    );

    while (1) {
        __asm__ __volatile__("cli; hlt");
    }
}
