/* open, numéro 2 (les programmes modernes passent par openat) */
#include "../autre/appel_brut.h"

long ouvrir(const char *c, int f, int m)
{
    return appel3(2, c, f, m);
}
