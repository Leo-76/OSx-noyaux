/* XNU/Mach : des messages envoyés à des « ports ». */
#include "noyau.h"

struct message { uint32_t taille, identifiant; char corps[64]; };
struct port { struct message file[4]; unsigned tete, queue; int actif; };

static struct port ports[16];

void ipc_init(void) { for (int i = 0; i < 16; i++) ports[i].actif = 0; }

long mach_reply_port(long inutile)
{
    (void)inutile;
    for (int i = 1; i < 16; i++)
        if (!ports[i].actif) {
            ports[i] = (struct port){ .actif = 1 };
            return i;
        }
    return 0;                                /* MACH_PORT_NULL */
}

long mach_task_self(long inutile) { (void)inutile; return 1 + (proc_courant - procs); }

int envoyer_message(int p, const struct message *m)
{
    if (p < 1 || p >= 16 || !ports[p].actif || ports[p].tete - ports[p].queue >= 4)
        return KERN_INVALID_ARGUMENT;
    ports[p].file[ports[p].tete++ % 4] = *m;
    return KERN_SUCCESS;
}

int recevoir_message(int p, struct message *m)
{
    if (p < 1 || p >= 16 || !ports[p].actif || ports[p].tete == ports[p].queue)
        return KERN_INVALID_ARGUMENT;
    *m = ports[p].file[ports[p].queue++ % 4];
    return KERN_SUCCESS;
}
