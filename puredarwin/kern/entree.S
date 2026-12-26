/* Entrée des appels système, façon XNU x86_64 (réduite, un seul processeur).
 * La classe (bits 24 à 31 de rax) choisit Mach ou BSD. Les arguments BSD sont
 * rangés dans un tableau ; l'erreur est signalée par la retenue. */
.text
.globl entree_appel
entree_appel:
    movq %rsp, pile_programme(%rip)
    leaq pile_appel_haut(%rip), %rsp
    pushq pile_programme(%rip)
    pushq %rcx
    pushq %r11
    subq  $8, %rsp          /* alignement de la pile */
    pushq %r9               /* args[5] ... */
    pushq %r8
    pushq %r10
    pushq %rdx
    pushq %rsi
    pushq %rdi              /* ... args[0] */
    movq  %rax, %rcx
    shrq  $24, %rcx         /* classe */
    andq  $0xffffff, %rax
    cmpq  $1, %rcx
    je    3f
    movq  %rax, %rdi        /* appel_unix(numéro, args) */
    movq  %rsp, %rsi
    call  appel_unix        /* rax = valeur, rdx = retenue */
    andq  $~1, 56(%rsp)     /* 56(%rsp) : drapeaux sauvés */
    testl %edx, %edx
    jz    4f
    orq   $1, 56(%rsp)
    jmp   4f
3:  movq  (%rsp), %rsi      /* appel_mach(numéro, argument) */
    movq  %rax, %rdi
    call  appel_mach
4:  popq  %rdi
    popq  %rsi
    addq  $8, %rsp          /* rdx : seconde valeur, ici 0 */
    xorl  %edx, %edx
    popq  %r10
    popq  %r8
    popq  %r9
    addq  $8, %rsp
    popq  %r11
    popq  %rcx
    popq  %rsp
    sysretq

.bss
.align 8
pile_programme: .quad 0
