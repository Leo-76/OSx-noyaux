/* pipe, appel BSD 42 : les deux fd reviennent dans rax et rdx */
#include "../autre/appel_brut.h"

long tube(int fd[2])
{
    long ecriture;
    long r = appel_bsd(42, 0, 0, 0, 0, 0, 0, &ecriture);
    if (r < 0) return r;
    fd[0] = (int)r;
    fd[1] = (int)ecriture;
    return 0;
}
