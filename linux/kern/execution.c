/* Linux exécute des fichiers ELF. */
#include "../autre/noyau.h"

#include "../../commun/materiel.h"

int format_reconnu(const unsigned char *e)
{
    if (e[0] == 0x7f && e[1] == 'E' && e[2] == 'L' && e[3] == 'F') return 1;
    if (e[0] == '#' && e[1] == '!') return 2;       /* script */
    return -EINVAL;
}

/* Aucun disque : « init » est le shell déjà présent dans le noyau. */
int executer_init(const char *chemin)
{
    void essais_noyau(void);
    if (!chemin || chemin[0] != '/') return -ENOENT;
    essais_noyau();
    lancer_utilisateur();
}
