/* XNU : fork crée un proc BSD ET une tâche Mach avec un fil. */
#include "../autre/noyau.h"

struct proc procs[NPROC];
struct proc *proc_courant = &procs[0];
struct tache taches[NPROC];
struct fil fils[NFIL];
static int prochain_pid = 1;

static struct fil *creer_fil(struct tache *t)          /* côté Mach */
{
    for (int i = 0; i < NFIL; i++)
        if (!fils[i].tache) {
            fils[i] = (struct fil){ t, PRETE, 31 };
            t->nb_fils++;
            return &fils[i];
        }
    return 0;
}

int faire_fork(int *pid)                               /* côté BSD */
{
    for (int i = 1; i < NPROC; i++) {
        if (procs[i].etat != LIBRE) continue;
        taches[i] = (struct tache){ 1, 0 };
        if (!creer_fil(&taches[i])) return EAGAIN;
        procs[i] = *proc_courant;
        procs[i].pid = *pid = prochain_pid++;
        procs[i].tache = &taches[i];
        procs[i].parent = proc_courant;
        procs[i].etat = PRETE;
        procs[i].signaux = 0;
        for (int f = 0; f < NFD; f++)
            if (procs[i].fd[f]) procs[i].fd[f]->refs++;
        return 0;
    }
    return EAGAIN;
}

void faire_exit(int code)
{
    for (int i = 0; i < NFIL; i++)                     /* finir les fils */
        if (fils[i].tache == proc_courant->tache) fils[i].tache = 0;
    if (proc_courant->tache) proc_courant->tache->active = 0;
    proc_courant->code_sortie = code;
    proc_courant->etat = ZOMBIE;
}

int faire_wait(int *pid, int *code)
{
    int enfants = 0;
    for (int i = 1; i < NPROC; i++) {
        struct proc *p = &procs[i];
        if (p->etat == LIBRE || p->parent != proc_courant) continue;
        enfants++;
        if (p->etat == ZOMBIE) {
            *pid = p->pid;
            *code = p->code_sortie;
            p->etat = LIBRE;
            return 0;
        }
    }
    return enfants ? EAGAIN : ECHILD;
}

int unix_getpid(long arg, long *valeur)
{
    (void)arg;
    *valeur = proc_courant->pid;
    return 0;
}
