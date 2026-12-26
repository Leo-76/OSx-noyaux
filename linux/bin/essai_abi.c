/* essais de la convention « facon Linux » */
#include <stdio.h>
#include <unistd.h>
#include "abi.h"
#include "appel.h"
static int bons, total;
static void v(const char *nom, int ok) { total++; bons += ok; printf("%s %s\n", ok ? "OK   " : "ECHEC", nom); }
int main(void)
{
    v("linux : getpid = 39", __appel(39, 0, 0, 0, 0, 0) == getpid());
    v("linux : erreur negative (-EBADF)", __appel(SYS_close, 99, 0, 0, 0, 0) == -EBADF);
    v("linux : appel inconnu = -ENOSYS", __appel(9999, 0, 0, 0, 0, 0) == -ENOSYS);
    printf("ABI %d/%d\n", bons, total);
    return bons != total;
}
