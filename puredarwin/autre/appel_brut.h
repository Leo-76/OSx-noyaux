/* Appel système XNU x86_64 sans bibliothèque C.
 * rax = (classe << 24) | numéro : classe 1 = trap Mach, classe 2 = appel BSD.
 * Erreur BSD : le drapeau « retenue » est levé et rax contient errno (positif).
 * On le transforme ici en -errno pour écrire les mêmes tests que Linux.
 * Certains appels (fork, pipe) rendent une deuxième valeur dans rdx. */
#ifndef APPEL_BRUT_H
#define APPEL_BRUT_H
#define BSD(n)  (0x2000000L | (n))
#define MACH(n) (0x1000000L | (n))

static inline long appel_bsd(long n, long a, long b, long c,
                             long d, long e, long f, long *second)
{
    register long r10 __asm__("r10") = d;
    register long r8  __asm__("r8")  = e;
    register long r9  __asm__("r9")  = f;
    long r = BSD(n), x = c;
    __asm__ volatile("syscall\n\t"
                     "jnc 1f\n\t"
                     "negq %%rax\n"
                     "1:"
        : "+a"(r), "+d"(x)
        : "D"(a), "S"(b), "r"(r10), "r"(r8), "r"(r9)
        : "rcx", "r11", "cc", "memory");
    if (second) *second = x;
    return r;
}
#define appel3(n, a, b, c) \
    appel_bsd(n, (long)(a), (long)(b), (long)(c), 0, 0, 0, 0)

/* Trap Mach sans argument : le résultat est directement dans rax. */
static inline long trap_mach(long n)
{
    long r = MACH(n);
    __asm__ volatile("syscall" : "+a"(r) : : "rcx", "rdx", "r11", "cc", "memory");
    return r;
}
#endif
