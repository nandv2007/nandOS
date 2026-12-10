/* scheduler.s - nandOS Preemptive Scheduler */

.code32

.global irq0_timer_entry

.extern current_process
.extern schedule_round_robin


/* IRQ 0: Programmable Interval Timer handler */

irq0_timer_entry:

    /* Save general-purpose registers */
    pushal

    /* Save segment registers */

    movw %ds, %ax
    movzwl %ax, %eax
    pushl %eax

    movw %es, %ax
    movzwl %ax, %eax
    pushl %eax

    movw %fs, %ax
    movzwl %ax, %eax
    pushl %eax

    movw %gs, %ax
    movzwl %ax, %eax
    pushl %eax

    /* Ensure kernel data segments */
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es

    /* Clear direction flag */
    cld

    /* Send End Of Interrupt to PIC */
    movb $0x20, %al
    outb %al, $0x20

    /* Save current process stack pointer */

    movl current_process, %eax
    testl %eax, %eax
    jz scheduler_halt

    movl %esp, 8(%eax)

    /* Execute Round-Robin scheduler */
    call schedule_round_robin

    /* Obtain next process stack pointer */

    movl current_process, %eax
    movl 8(%eax), %esp

    /* Restore segment registers */

    popl %eax
    movw %ax, %gs

    popl %eax
    movw %ax, %fs

    popl %eax
    movw %ax, %es

    popl %eax
    movw %ax, %ds

    /* Restore general-purpose registers */
    popal

    /* Restore CPU interrupt frame */
    iret


scheduler_halt:
    cli
    hlt
    jmp scheduler_halt

