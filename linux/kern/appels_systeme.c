/* Table des appels Linux : un seul numéro, une seule table, erreurs négatives. */
#include "../autre/noyau.h"

long sys_read(long, long, long);
long sys_write(long, long, long);
long sys_getpid(long, long, long);

typedef long (*appel_t)(long, long, long);

static const appel_t table[] = {
    [0]  = sys_read,
    [1]  = sys_write,
    [39] = sys_getpid,
};

long repartir(long numero, long a, long b, long c)
{
    if (numero < 0 || numero >= (long)(sizeof table / sizeof *table)
        || !table[numero])
        return -ENOSYS;
    return table[numero](a, b, c);
}
