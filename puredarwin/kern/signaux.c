/* XNU : les signaux sont BSD ; les fautes passent d'abord par une « exception Mach ». */
#include "../autre/noyau.h"

int envoyer(int pid, int sig)
{
    if (sig < 1 || sig >= 32) return EINVAL;
    for (int i = 0; i < NPROC; i++)
        if (procs[i].etat != LIBRE && procs[i].pid == pid) {
            procs[i].signaux |= 1u << (sig - 1);
            return 0;
        }
    return ESRCH;
}

/* Si un débogueur écoute le port d'exception, il est prévenu ; sinon signal. */
int exception_mach(struct proc *p, int a_un_port_exception, int sig)
{
    if (a_un_port_exception) return KERN_SUCCESS;
    return envoyer(p->pid, sig);
}
