/* pipe, numéro 22 : le noyau écrit les deux fd en mémoire */
#include "../autre/appel_brut.h"

long tube(int fd[2])
{
    return appel3(22, fd, 0, 0);
}
