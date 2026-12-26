/* Linux : un pilote enregistre une fonction sur une ligne d'IRQ. */
#include "../autre/noyau.h"

typedef void (*traitant_t)(void *);
static struct { traitant_t f; void *donnee; } lignes[32];

void interruptions_init(void)
{
    for (int i = 0; i < 32; i++) lignes[i].f = 0;
}

int demander_irq(int n, traitant_t f, void *donnee)
{
    if (n < 0 || n >= 32 || !f || lignes[n].f) return -EINVAL;
    lignes[n].f = f;
    lignes[n].donnee = donnee;
    return 0;
}

void interruption(int n)
{
    if (n >= 0 && n < 32 && lignes[n].f) lignes[n].f(lignes[n].donnee);
}
