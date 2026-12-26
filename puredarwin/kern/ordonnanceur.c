/* XNU/Mach : des priorités (0 à 127) ; on ordonnance des fils, pas des processus. */
#include "../autre/noyau.h"

void changer_contexte(struct fil *de, struct fil *vers);
static struct fil *fil_courant = &fils[0];

void ordonnanceur_init(void) { fil_courant->etat = PRETE; }

void ordonnancer(void)
{
    struct fil *choix = 0;
    for (int i = 0; i < NFIL; i++)
        if (fils[i].tache && fils[i].etat == PRETE &&
            (!choix || fils[i].priorite > choix->priorite))
            choix = &fils[i];
    if (choix && choix != fil_courant) {
        struct fil *ancien = fil_courant;
        fil_courant = choix;
        changer_contexte(ancien, choix);
    }
}

/* Un fil qui consomme son temps perd un peu de priorité. */
void tic_ordonnanceur(void)
{
    if (fil_courant->priorite > 0) fil_courant->priorite--;
    ordonnancer();
}
