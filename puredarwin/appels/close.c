/* close, appel BSD 6 */
#include "../autre/appel_brut.h"

long fermer(int fd)
{
    return appel3(6, fd, 0, 0);
}
