/* XNU (BSD) : même idée ; les arguments arrivent en structure, l'erreur est le retour. */
#include "../autre/noyau.h"

struct args_rw { int fd; char *tampon; size_t n; };

static struct fichier *chercher(int fd)
{
    return fd >= 0 && fd < NFD ? proc_courant->fd[fd] : 0;
}

int unix_read(long arg, long *valeur)
{
    struct args_rw *a = (struct args_rw *)arg;
    struct fichier *f = chercher(a->fd);
    if (!f || !f->op->lire) return EBADF;
    return f->op->lire(f, a->tampon, a->n, valeur);
}

int unix_write(long arg, long *valeur)
{
    struct args_rw *a = (struct args_rw *)arg;
    struct fichier *f = chercher(a->fd);
    if (!f || !f->op->ecrire) return EBADF;
    return f->op->ecrire(f, a->tampon, a->n, valeur);
}
