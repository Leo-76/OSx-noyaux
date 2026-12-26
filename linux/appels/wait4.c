/* wait4, numéro 61 */
#include "../autre/appel_brut.h"

long attendre(int pid, int *etat)
{
    return appel3(61, pid, etat, 0);
}
