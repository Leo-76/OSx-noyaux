/* Entrée des appels système, façon XNU x86_64 (modèle très réduit).
 * La classe (octet 24 à 31 de rax) choisit Mach ou BSD.
 * Ne sauve pas tout et ne change pas de pile : un vrai noyau le doit. */
.text
.globl _entree_appel
_entree_appel:
    pushq %rcx
    pushq %r11
    movq  %rax, %r11
    shrq  $24, %r11         /* classe */
    andq  $0xffffff, %rax   /* numéro */
    movq  %rdi, %rsi        /* arg 1 */
    movq  %rax, %rdi        /* numéro */
    cmpq  $1, %r11
    je    1f
    call  _appel_unix       /* (numéro, argument) */
    jmp   2f
1:  call  _appel_mach
2:  popq  %r11
    popq  %rcx
    sysretq
