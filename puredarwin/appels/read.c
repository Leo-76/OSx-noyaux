/* read, appel BSD 3 */
#include "../autre/appel_brut.h"

long lire(int fd, void *b, long n)
{
    return appel3(3, fd, b, n);
}
