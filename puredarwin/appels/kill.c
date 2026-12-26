/* kill, appel BSD 37 ; 3e argument : comportement POSIX */
#include "../autre/appel_brut.h"

long envoyer_signal(int pid, int sig)
{
    return appel3(37, pid, sig, 1);
}
