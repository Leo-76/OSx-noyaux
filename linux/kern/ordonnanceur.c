/* Linux (idée de CFS/EEVDF, très réduite) : choisir la tâche qui a le moins tourné. */
#include "../autre/noyau.h"

void changer_contexte(struct tache *de, struct tache *vers);

void ordonnanceur_init(void) { courante->etat = PRETE; }

void ordonnancer(void)
{
    struct tache *choix = 0;
    for (int i = 0; i < NPROC; i++) {
        struct tache *t = &taches[i];
        if (t->etat == PRETE &&
            (!choix || t->temps_virtuel < choix->temps_virtuel))
            choix = t;
    }
    if (choix && choix != courante) {
        struct tache *ancienne = courante;
        courante = choix;
        changer_contexte(ancienne, choix);
    }
}

void tic_ordonnanceur(void)
{
    courante->temps_virtuel++;
    ordonnancer();
}
