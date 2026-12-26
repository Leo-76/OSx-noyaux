/* write, appel BSD 4 */
#include "../autre/appel_brut.h"

long ecrire(int fd, const void *b, long n)
{
    return appel3(4, fd, b, n);
}
