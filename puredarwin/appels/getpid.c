/* getpid, appel BSD 20 */
#include "../autre/appel_brut.h"

long mon_pid(void)
{
    return appel3(20, 0, 0, 0);
}
