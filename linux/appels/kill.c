/* kill, numéro 62 */
#include "../autre/appel_brut.h"

long envoyer_signal(int pid, int sig)
{
    return appel3(62, pid, sig, 0);
}
