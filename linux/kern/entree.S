/* Entrée des appels système, façon Linux x86_64 (modèle très réduit).
 * Ne sauve pas tout et ne change pas de pile : un vrai noyau le doit. */
.text
.globl entree_appel
entree_appel:
    pushq %rcx              /* adresse de retour */
    pushq %r11              /* drapeaux */
    movq  %r10, %rcx        /* 4e argument : convention C */
    pushq %r9               /* 7e argument C : le 6e de l'appel */
    movq  %r8, %r9
    movq  %rcx, %r8
    movq  %rdx, %rcx
    movq  %rsi, %rdx
    movq  %rdi, %rsi
    movq  %rax, %rdi        /* 1er argument C : le numéro */
    call  repartir
    addq  $8, %rsp
    popq  %r11
    popq  %rcx
    sysretq
