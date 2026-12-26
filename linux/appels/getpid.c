/* getpid, numéro 39 : renvoie le tgid du noyau */
#include "../autre/appel_brut.h"

long mon_pid(void)
{
    return appel3(39, 0, 0, 0);
}
