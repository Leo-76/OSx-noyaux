/* XNU : IOKit (en C++ dans la réalité) donne une note à chaque pilote et garde le meilleur. */
#include "noyau.h"

struct pilote { const char *nom; int (*sonder)(int materiel); };  /* probe : note */

const char *associer(const struct pilote *p, int n, int materiel)
{
    const char *choisi = 0;
    int meilleure = 0;
    for (int i = 0; i < n; i++) {
        int note = p[i].sonder(materiel);
        if (note > meilleure) { meilleure = note; choisi = p[i].nom; }
    }
    return choisi;
}
