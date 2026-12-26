/* XNU : des échéances en temps absolu ; on programme la prochaine (timer_call). */
#include "../autre/noyau.h"

struct appel_differe { uint64_t echeance; void (*f)(void); };
static struct appel_differe appels[8];

void temps_init(void) { for (int i = 0; i < 8; i++) appels[i].f = 0; }

int differer(uint64_t echeance, void (*f)(void))
{
    for (int i = 0; i < 8; i++)
        if (!appels[i].f) {
            appels[i] = (struct appel_differe){ echeance, f };
            return 0;
        }
    return ENOMEM;
}

/* Exécute ce qui est dû et rend la prochaine échéance (0 : aucune). */
uint64_t expirer(uint64_t maintenant)
{
    uint64_t prochaine = 0;
    for (int i = 0; i < 8; i++) {
        if (!appels[i].f) continue;
        if (appels[i].echeance <= maintenant) {
            void (*f)(void) = appels[i].f;
            appels[i].f = 0;
            f();
        } else if (!prochaine || appels[i].echeance < prochaine)
            prochaine = appels[i].echeance;
    }
    return prochaine;
}
