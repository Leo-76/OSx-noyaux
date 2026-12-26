/* read, numéro 0 */
#include "../autre/appel_brut.h"

long lire(int fd, void *b, long n)
{
    return appel3(0, fd, b, n);
}
