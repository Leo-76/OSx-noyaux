/* Portes d'interruption, changement de contexte, passage en mode utilisateur. */
.text
.altmacro
.macro porte n
porte_\n:
    pushq %rax
    movq $\n, %rax
    jmp commune
.endm
.set i, 0
.rept 48
    porte %i
    .set i, i+1
.endr

commune:
    pushq %rcx
    pushq %rdx
    pushq %rsi
    pushq %rdi
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    movq %rax, %rdi
    cld
    call trappe
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rdi
    popq %rsi
    popq %rdx
    popq %rcx
    popq %rax
    iretq               /* les exceptions (0-31) ne reviennent jamais */

/* basculer(&ancienne_pile, nouvelle_pile) */
.globl basculer
basculer:
    pushq %rbx
    pushq %rbp
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq %rsp, (%rdi)
    movq %rsi, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbp
    popq %rbx
    ret

/* aller_utilisateur(fonction, pile) : « retour » vers l'anneau 3 */
.globl aller_utilisateur
aller_utilisateur:
    pushq $0x23         /* SS */
    pushq %rsi          /* RSP */
    pushq $0x202        /* drapeaux : interruptions permises */
    pushq $0x2B         /* CS */
    pushq %rdi          /* RIP */
    iretq

.data
.globl portes
.align 8
portes:
.macro adresse n
    .quad porte_\n
.endm
.set i, 0
.rept 48
    adresse %i
    .set i, i+1
.endr
