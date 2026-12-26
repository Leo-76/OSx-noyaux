/* Démarrage façon XNU : la couche Mach d'abord, puis la couche BSD, puis launchd. */
#include "../autre/noyau.h"

void memoire_init(void);
void interruptions_init(void);
void ordonnanceur_init(void);
void temps_init(void);
void ipc_init(void);
void disque_init(void);
int  executer_init(const char *chemin);

static void demarrer_bsd(void)
{
    disque_init();
    executer_init("/sbin/launchd");     /* le PID 1 de Darwin */
}

void demarrer_noyau(void)
{
    interruptions_init();
    memoire_init();          /* Mach : pages et cartes mémoire */
    ordonnanceur_init();     /* Mach : fils */
    temps_init();
    ipc_init();              /* Mach : ports */
    demarrer_bsd();          /* BSD : processus, fichiers, pilotes */
}
