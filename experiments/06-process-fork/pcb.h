/* pcb.h - Process Control Block definitions for nandOS */

#ifndef PCB_H
#define PCB_H

#define MAX_PROCESSES 8
#define STACK_SIZE 2048

/* Process execution states */
typedef enum {
    UNUSED = 0,
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
} process_state_t;

/* CPU register context */
typedef struct {
    unsigned int eax;
    unsigned int ebx;
    unsigned int ecx;
    unsigned int edx;

    unsigned int esi;
    unsigned int edi;
    unsigned int esp;
    unsigned int ebp;

    unsigned int eip;
    unsigned int eflags;

    unsigned int cs;
    unsigned int ds;
    unsigned int ss;
    unsigned int es;
    unsigned int fs;
    unsigned int gs;

} register_context_t;

/* Process Control Block */
typedef struct {
    int pid;
    int parent_pid;

    process_state_t state;

    register_context_t context;

    unsigned char kernel_stack[STACK_SIZE];

} pcb_t;

/* Global process management variables */
extern pcb_t process_table[MAX_PROCESSES];
extern int current_pid;

#endif
