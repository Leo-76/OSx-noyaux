/* XNU exécute des fichiers Mach-O, parfois « fat » (plusieurs processeurs). */
#include "../autre/noyau.h"

#include "../../commun/materiel.h"

int format_reconnu(const unsigned char *e)
{
    uint32_t m = e[0] | e[1] << 8 | e[2] << 16 | (uint32_t)e[3] << 24;
    if (m == 0xfeedfacf) return 1;                  /* Mach-O 64 bits */
    if (m == 0xbebafeca) return 3;                  /* fat : CA FE BA BE */
    if (e[0] == '#' && e[1] == '!') return 2;
    return -1;
}

/* Aucun disque : « init » est le shell déjà présent dans le noyau. */
int executer_init(const char *chemin)
{
    void essais_noyau(void);
    if (!chemin || chemin[0] != '/') return ENOENT;
    essais_noyau();
    lancer_utilisateur();
}
