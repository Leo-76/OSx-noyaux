/* exit_group, numéro 231 : termine tous les threads du processus */
#include "../autre/appel_brut.h"

void quitter(int code)
{
    appel3(231, code, 0, 0);
    __builtin_unreachable();
}
