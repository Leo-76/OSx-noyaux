/* wait4, appel BSD 7 */
#include "../autre/appel_brut.h"

long attendre(int pid, int *etat)
{
    return appel3(7, pid, etat, 0);
}
