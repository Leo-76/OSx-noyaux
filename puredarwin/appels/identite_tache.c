/* task_self_trap, trap Mach 28 : l'identité d'une tâche est un « port » */
#include "../autre/appel_brut.h"

long identite_tache(void)
{
    return trap_mach(28);
}
