/* Linux : un bit par signal, livré au retour vers le programme. */
#include "../autre/noyau.h"

int envoyer(int pid, int sig)
{
    if (sig < 1 || sig > 64) return -EINVAL;
    for (int i = 0; i < NPROC; i++)
        if (taches[i].etat != LIBRE && taches[i].tgid == pid) {
            taches[i].signaux |= 1ULL << (sig - 1);
            if (taches[i].etat == ENDORMIE) taches[i].etat = PRETE;
            return 0;
        }
    return -ESRCH;
}

int prochain_signal(struct tache *t)
{
    if (!t->signaux) return 0;
    int s = __builtin_ctzll(t->signaux);
    t->signaux &= t->signaux - 1;
    return s + 1;
}
