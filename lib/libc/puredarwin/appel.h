/* Appel systeme « facon XNU » : rax = classe et numero, erreur signalee par la
   retenue, seconde valeur dans rdx (fork, pipe). Rend -errno a la libc. */
#ifndef APPEL_H
#define APPEL_H
#include "numeros.h"
static inline long __xnu(long code, long a, long b, long c, long d, long e, long *second, int *retenue)
{
    register long r10 __asm__("r10") = d;
    register long r8 __asm__("r8") = e;
    long r = code, x = c;
    unsigned char cf;
    __asm__ volatile("syscall; setc %1" : "+a"(r), "=qm"(cf), "+d"(x)
                     : "D"(a), "S"(b), "r"(r10), "r"(r8) : "rcx", "r11", "cc", "memory");
    *second = x;
    *retenue = cf;
    return r;
}
static inline long __appel(long n, long a, long b, long c, long d, long e)
{
    long second;
    int retenue;
    long r = __xnu(code_xnu(n), a, b, c, d, e, &second, &retenue);
    if (retenue) return -errno_interne(r);
    if (n == SYS_fork) return second ? 0 : r;           /* rdx = 1 chez l'enfant */
    if (n == SYS_pipe) {
        ((int *)a)[0] = (int)r;
        ((int *)a)[1] = (int)second;
        return 0;
    }
    return r;
}
#endif
