/* Démarrage façon Linux : une suite d'initialisations, puis le programme init (PID 1). */
#include "../autre/noyau.h"

void memoire_init(void);
void interruptions_init(void);
void ordonnanceur_init(void);
void temps_init(void);
void disque_init(void);
int  executer_init(const char *chemin);
void attendre_interruption(void);

void demarrer_noyau(void)
{
    interruptions_init();
    memoire_init();
    ordonnanceur_init();
    temps_init();
    disque_init();
    executer_init("/sbin/init");
    for (;;) attendre_interruption();   /* la tâche 0 devient « idle » */
}
