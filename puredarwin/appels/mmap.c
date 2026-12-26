/* mmap, appel BSD 197 : six arguments */
#include "../autre/appel_brut.h"

long reserver(long taille)
{
    /* lecture+écriture (3), privé+anonyme (0x0002 | 0x1000) */
    return appel_bsd(197, 0, taille, 3, 0x1002, -1, 0, 0);
}
