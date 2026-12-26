/* write, numéro 1 */
#include "../autre/appel_brut.h"

long ecrire(int fd, const void *b, long n)
{
    return appel3(1, fd, b, n);
}
