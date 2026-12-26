/* exit, appel BSD 1 */
#include "../autre/appel_brut.h"

void quitter(int code)
{
    appel3(1, code, 0, 0);
    __builtin_unreachable();
}
