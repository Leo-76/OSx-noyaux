/* execve, appel BSD 59 */
#include "../autre/appel_brut.h"

long executer(const char *c, char *const *a, char *const *e)
{
    return appel3(59, c, a, e);
}
