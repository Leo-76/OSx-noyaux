/* mmap, numéro 9 : six arguments */
#include "../autre/appel_brut.h"

long reserver(long taille)
{
    /* lecture+écriture (3), privé+anonyme (0x02 | 0x20) */
    return appel6(9, 0, taille, 3, 0x22, -1, 0);
}
