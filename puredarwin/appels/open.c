/* open, appel BSD 5 */
#include "../autre/appel_brut.h"

long ouvrir(const char *c, int f, int m)
{
    return appel3(5, c, f, m);
}
