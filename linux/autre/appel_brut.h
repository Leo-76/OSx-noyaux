/* Appel système Linux x86_64 sans bibliothèque C.
 * Numéro dans rax ; arguments dans rdi, rsi, rdx, r10, r8, r9.
 * Erreur : la valeur renvoyée est négative (-errno). */
#ifndef APPEL_BRUT_H
#define APPEL_BRUT_H
static inline long appel6(long n, long a, long b, long c, long d, long e, long f)
{
    register long r10 __asm__("r10") = d;
    register long r8  __asm__("r8")  = e;
    register long r9  __asm__("r9")  = f;
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(n), "D"(a), "S"(b), "d"(c), "r"(r10), "r"(r8), "r"(r9)
        : "rcx", "r11", "memory");
    return r;
}
#define appel3(n, a, b, c) appel6(n, (long)(a), (long)(b), (long)(c), 0, 0, 0)
#endif
