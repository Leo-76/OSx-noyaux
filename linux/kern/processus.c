/* Linux : fork copie une « tâche » ; exit la laisse zombie jusqu'à wait. */
#include "../autre/noyau.h"

struct tache taches[NPROC];
struct tache *courante = &taches[0];
static int prochain_pid = 1;

int faire_fork(void)
{
    for (int i = 1; i < NPROC; i++) {
        if (taches[i].etat != LIBRE) continue;
        taches[i] = *courante;                /* copie, puis on ajuste */
        taches[i].pid = taches[i].tgid = prochain_pid++;
        taches[i].parent = courante;
        taches[i].etat = PRETE;
        taches[i].signaux = 0;
        for (int f = 0; f < NFD; f++)
            if (taches[i].fd[f]) taches[i].fd[f]->refs++;
        return taches[i].pid;
    }
    return -EAGAIN;
}

void faire_exit(int code)
{
    courante->code_sortie = code;
    courante->etat = ZOMBIE;
}

int faire_wait(int *code)
{
    int enfants = 0;
    for (int i = 1; i < NPROC; i++) {
        struct tache *t = &taches[i];
        if (t->etat == LIBRE || t->parent != courante) continue;
        enfants++;
        if (t->etat == ZOMBIE) {
            *code = t->code_sortie;
            t->etat = LIBRE;
            return t->pid;
        }
    }
    return enfants ? -EAGAIN : -ECHILD;
}

long sys_getpid(long a, long b, long c)
{
    (void)a; (void)b; (void)c;
    return courante->tgid;
}
