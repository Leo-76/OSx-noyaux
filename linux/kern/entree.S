/* Entrée des appels système, façon Linux x86_64 (réduite, un seul processeur).
 * « syscall » ne change pas de pile : on le fait à la main. */
.text
.globl entree_appel
entree_appel:
    movq %rsp, pile_programme(%rip)
    leaq pile_appel_haut(%rip), %rsp
    pushq pile_programme(%rip)
    pushq %rcx              /* adresse de retour */
    pushq %r11              /* drapeaux */
    pushq %rdi              /* le programme retrouve ses registres */
    pushq %rsi
    pushq %rdx
    pushq %r10
    pushq %r8
    pushq %r9
    subq  $8, %rsp
    movq  %rdx, %rcx        /* repartir(numéro, a, b, c) */
    movq  %rsi, %rdx
    movq  %rdi, %rsi
    movq  %rax, %rdi
    call  repartir
    addq  $8, %rsp
    popq  %r9
    popq  %r8
    popq  %r10
    popq  %rdx
    popq  %rsi
    popq  %rdi
    popq  %r11
    popq  %rcx
    popq  %rsp
    sysretq

.bss
.align 8
pile_programme: .quad 0
