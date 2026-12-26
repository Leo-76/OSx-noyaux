/* Linux : un spinlock, pour les sections très courtes. */
#include "noyau.h"

typedef struct { volatile int pris; } verrou_t;

void verrouiller(verrou_t *v)
{
    while (__atomic_exchange_n(&v->pris, 1, __ATOMIC_ACQUIRE))
        __builtin_ia32_pause();
}

void deverrouiller(verrou_t *v) { __atomic_store_n(&v->pris, 0, __ATOMIC_RELEASE); }
