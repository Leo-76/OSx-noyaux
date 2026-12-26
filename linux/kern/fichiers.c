/* Linux (VFS) : le descripteur mène à un fichier et à sa table file_operations. */
#include "../autre/noyau.h"

static struct fichier *chercher(long fd)
{
    return fd >= 0 && fd < NFD ? courante->fd[fd] : 0;
}

long sys_read(long fd, long tampon, long n)
{
    struct fichier *f = chercher(fd);
    if (!f || !f->op->lire) return -EBADF;
    return f->op->lire(f, (char *)tampon, n);
}

long sys_write(long fd, long tampon, long n)
{
    struct fichier *f = chercher(fd);
    if (!f || !f->op->ecrire) return -EBADF;
    return f->op->ecrire(f, (const char *)tampon, n);
}
