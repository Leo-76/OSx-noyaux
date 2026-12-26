/* gettid, numéro 186 : l'identité d'une tâche est un simple entier */
#include "../autre/appel_brut.h"

long identite_tache(void)
{
    return appel3(186, 0, 0, 0);
}
