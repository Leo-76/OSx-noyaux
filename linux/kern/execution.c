/* Linux exécute des fichiers ELF. */
#include "../autre/noyau.h"

int executer_init(const char *chemin);

int format_reconnu(const unsigned char *e)
{
    if (e[0] == 0x7f && e[1] == 'E' && e[2] == 'L' && e[3] == 'F') return 1;
    if (e[0] == '#' && e[1] == '!') return 2;       /* script */
    return -EINVAL;
}

int executer_init(const char *chemin)
{
    return chemin && chemin[0] == '/' ? 0 : -ENOENT;   /* chargement non écrit */
}
