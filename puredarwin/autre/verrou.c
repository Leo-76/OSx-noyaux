/* XNU : le mutex (lck_mtx) note son propriétaire. */
#include "noyau.h"

typedef struct { struct fil *proprietaire; } verrou_t;

void verrouiller(verrou_t *v, struct fil *moi)
{
    struct fil *vide = 0;
    while (!__atomic_compare_exchange_n(&v->proprietaire, &vide, moi, 0,
                                        __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) {
        vide = 0;
        __builtin_ia32_pause();     /* un vrai noyau endort le fil */
    }
}

void deverrouiller(verrou_t *v) { __atomic_store_n(&v->proprietaire, 0, __ATOMIC_RELEASE); }
