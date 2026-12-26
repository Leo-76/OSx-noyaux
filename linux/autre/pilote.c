/* Linux : un pilote est une structure de fonctions que l'on enregistre. */
#include "noyau.h"

struct pilote { const char *nom; int (*sonder)(int materiel); };
static const struct pilote *pilotes[8];

int enregistrer(const struct pilote *p)
{
    for (int i = 0; i < 8; i++)
        if (!pilotes[i]) { pilotes[i] = p; return 0; }
    return -ENOMEM;
}

const char *associer(int materiel)
{
    for (int i = 0; i < 8; i++)
        if (pilotes[i] && pilotes[i]->sonder(materiel) == 0) return pilotes[i]->nom;
    return 0;
}
