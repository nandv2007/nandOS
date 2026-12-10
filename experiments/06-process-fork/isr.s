/* isr.s - Software interrupt 0x80 handler stub */

.section .text
.code32

.global isr80_stub
.extern syscall_handler

isr80_stub:
    pusha                   /* Save general-purpose registers */

    pushl %esp              /* Pass saved-register frame to C */
    call syscall_handler
    addl $4, %esp           /* Remove function argument */

    popa                    /* Restore general-purpose registers */
    iret                    /* Return from interrupt */
