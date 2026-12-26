/* Linux : pour s'attendre entre tâches, le futex (un mot en mémoire partagée). */
#include "noyau.h"

int futex_attendre(int *mot, int attendu)
{
    if (*mot != attendu) return -EAGAIN;    /* la valeur a déjà changé */
    courante->etat = ENDORMIE;
    return 0;
}

void futex_reveiller(void)                  /* modèle : réveille tout le monde */
{
    for (int i = 0; i < NPROC; i++)
        if (taches[i].etat == ENDORMIE) taches[i].etat = PRETE;
}
