#ifndef PCB_H
#define PCB_H

#define MAX_PROCESSES 4
#define STACK_SIZE 4096

typedef enum {
    UNUSED,
    READY,
    RUNNING
} process_state_t;

/*
 * CPU context saved by scheduler.s.
 *
 * The order matches the stack layout:
 * segment registers, pushal registers,
 * and the CPU interrupt frame.
 */

typedef struct {
    unsigned int gs;
    unsigned int fs;
    unsigned int es;
    unsigned int ds;

    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int esp_dummy;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;

    unsigned int eip;
    unsigned int cs;
    unsigned int eflags;

} __attribute__((packed)) switch_frame_t;


/* Process Control Block */

typedef struct {
    int pid;

    process_state_t state;

    void* kernel_esp;

    unsigned char stack[STACK_SIZE];

} pcb_t;

#endif

