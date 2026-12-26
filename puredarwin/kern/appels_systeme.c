/* XNU : deux tables. Appels BSD (errno + retenue) et traps Mach (résultat direct). */
#include "../autre/noyau.h"

struct resultat { long valeur; int retenue; };

int unix_read(long arg, long *valeur);
int unix_write(long arg, long *valeur);
int unix_getpid(long arg, long *valeur);
int unix_open(long arg, long *valeur);
int unix_close(long arg, long *valeur);
int unix_fcntl(long arg, long *valeur);
int unix_getdirentries64(long arg, long *valeur);
long mach_reply_port(long);
long mach_task_self(long);

static int (*const sysent[])(long, long *) = {
    [3]  = unix_read,
    [4]   = unix_write,
    [5]   = unix_open,
    [6]   = unix_close,
    [20]  = unix_getpid,
    [92]  = unix_fcntl,
    [344] = unix_getdirentries64,
};
static long (*const traps_mach[])(long) = {
    [26] = mach_reply_port,
    [28] = mach_task_self,
};
#define TAILLE(t) (long)(sizeof t / sizeof *t)

struct resultat appel_unix(long n, long arg)
{
    long v = 0;
    int err = ENOSYS;
    if (n >= 0 && n < TAILLE(sysent) && sysent[n])
        err = sysent[n](arg, &v);
    return (struct resultat){ err ? err : v, err != 0 };
}

long appel_mach(long n, long arg)
{
    if (n < 0 || n >= TAILLE(traps_mach) || !traps_mach[n])
        return KERN_INVALID_ARGUMENT;
    return traps_mach[n](arg);
}
