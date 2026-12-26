/* Table des appels Linux : un seul numéro, une seule table, erreurs négatives. */
#include "../autre/noyau.h"

long sys_read(long, long, long);
long sys_write(long, long, long);
long sys_getpid(long, long, long);
long sys_open(long, long, long);
long sys_close(long, long, long);
long sys_getdents64(long, long, long);
long sys_getcwd(long, long, long);

typedef long (*appel_t)(long, long, long);

static const appel_t table[] = {
    [0]  = sys_read,
    [1]   = sys_write,
    [2]   = sys_open,
    [3]   = sys_close,
    [39]  = sys_getpid,
    [79]  = sys_getcwd,
    [217] = sys_getdents64,
};

long repartir(long numero, long a, long b, long c)
{
    if (numero < 0 || numero >= (long)(sizeof table / sizeof *table)
        || !table[numero])
        return -ENOSYS;
    return table[numero](a, b, c);
}
