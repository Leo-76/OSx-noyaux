/* Démarrage PC, identique pour les deux : GRUB (multiboot) nous laisse en
 * 32 bits ; on prépare la pagination et on passe en 64 bits. */
.section .multiboot, "a"
.align 4
.long 0x1BADB002, 0, -(0x1BADB002)

.text
.code32
.globl debut
debut:
    cli
    movl $pile_haut, %esp
    /* 1 Gio en pages de 2 Mio, adresse = adresse physique.
     * Bit « utilisateur » partout : AUCUNE protection (exercice). */
    movl $pdpt + 7, pml4
    movl $pd + 7, pdpt
    xorl %ecx, %ecx
1:  movl %ecx, %eax
    shll $21, %eax
    orl  $0x87, %eax
    movl %eax, pd(,%ecx,8)
    incl %ecx
    cmpl $512, %ecx
    jne  1b
    movl $pml4, %eax
    movl %eax, %cr3
    movl %cr4, %eax
    orl  $0x20, %eax            /* PAE */
    movl %eax, %cr4
    movl $0xC0000080, %ecx      /* EFER */
    rdmsr
    orl  $0x101, %eax           /* SCE (syscall) + LME (64 bits) */
    wrmsr
    movl %cr0, %eax
    orl  $0x80000000, %eax
    movl %eax, %cr0
    lgdt descripteur_gdt
    ljmp $0x08, $long64

.code64
long64:
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    leaq pile_haut(%rip), %rsp
    call principal
2:  hlt
    jmp 2b

.data
.align 8
.globl gdt
gdt:
    .quad 0
    .quad 0x00AF9A000000FFFF    /* 0x08 code noyau      */
    .quad 0x00CF92000000FFFF    /* 0x10 données noyau   */
    .quad 0                     /* 0x18 (réservé sysret)*/
    .quad 0x00CFF2000000FFFF    /* 0x20 données utilisateur */
    .quad 0x00AFFA000000FFFF    /* 0x28 code utilisateur    */
    .quad 0, 0                  /* 0x30 TSS, rempli en C */
descripteur_gdt:
    .word descripteur_gdt - gdt - 1
    .quad gdt

.bss
.align 4096
pml4: .skip 4096
pdpt: .skip 4096
pd:   .skip 4096
.skip 16384
pile_haut:
.skip 16384
.globl pile_appel_haut
pile_appel_haut:
.skip 16384
.globl pile_irq_haut
pile_irq_haut:
