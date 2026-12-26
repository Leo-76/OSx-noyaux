/* Linux : deux fichiers en mémoire et un seul dossier, « / ». */
#include "../autre/noyau.h"

static const struct { const char *nom, *texte; } contenu[] = {
    { "bonjour.txt", "Bonjour depuis le noyau facon Linux.\n" },
    { "LISEZMOI",    "Exercice : ce disque est un tableau en memoire.\n" },
};
#define NB (int)(sizeof contenu / sizeof *contenu)
static struct ouvert { const char *texte; size_t pos; struct fichier f; } ouverts[NFD];

static long lire(struct fichier *f, char *d, size_t n)
{
    struct ouvert *o = f->donnees;
    size_t i = 0;
    while (i < n && o->texte[o->pos]) d[i++] = o->texte[o->pos++];
    return (long)i;
}
static const struct operations ops_texte = { lire, 0 }, ops_dossier = { 0, 0 };

static int meme(const char *a, const char *b)
{
    while (*a && *a == *b) a++, b++;
    return *a == *b;
}

static int ouvrir_chemin(struct fichier **table, const char *chemin)
{
    const struct operations *op = 0;
    const char *texte = "";
    if (meme(chemin, ".")) op = &ops_dossier;
    for (int i = 0; i < NB; i++)
        if (meme(chemin, contenu[i].nom)) op = &ops_texte, texte = contenu[i].texte;
    if (!op) return -ENOENT;
    for (int fd = 3; fd < NFD; fd++)
        if (!table[fd]) {
            ouverts[fd] = (struct ouvert){ texte, 0, { op, &ouverts[fd], 1 } };
            table[fd] = &ouverts[fd].f;
            return fd;
        }
    return -ENOMEM;
}

/* Écrit les entrées du dossier, chacune alignée sur 8 octets.
 * « debut » : taille de l'en-tête avant le nom (dépend du système). */
static long lister(struct fichier *f, unsigned char *d, size_t max, int debut)
{
    struct ouvert *o = f->donnees;
    size_t ecrit = 0;
    while (o->pos < NB) {
        const char *nom = contenu[o->pos].nom;
        int l = 0;
        while (nom[l]) l++;
        unsigned short t = (unsigned short)((debut + l + 1 + 7) & ~7);
        if (ecrit + t > max) break;
        unsigned char *e = d + ecrit;
        for (int i = 0; i < t; i++) e[i] = 0;
        e[0] = (unsigned char)(o->pos + 1);     /* numéro d'inode */
        e[16] = (unsigned char)t;               /* taille de l'entrée */
        if (debut == 21) e[18] = (unsigned char)l;
        for (int i = 0; i < l; i++) e[debut + i] = (unsigned char)nom[i];
        ecrit += t;
        o->pos++;
    }
    return (long)ecrit;
}

long sys_open(long chemin, long b, long c)
{
    (void)b; (void)c;
    return ouvrir_chemin(courante->fd, (const char *)chemin);
}
long sys_close(long fd, long b, long c)
{
    (void)b; (void)c;
    if (fd < 3 || fd >= NFD || !courante->fd[fd]) return -EBADF;
    courante->fd[fd] = 0;
    return 0;
}
long sys_getdents64(long fd, long tampon, long n)
{
    if (fd < 0 || fd >= NFD || !courante->fd[fd]) return -EBADF;
    return lister(courante->fd[fd], (unsigned char *)tampon, (size_t)n, 19);
}
long sys_getcwd(long tampon, long n, long c)
{
    (void)c;
    if (n < 2) return -EINVAL;
    ((char *)tampon)[0] = '/';
    ((char *)tampon)[1] = 0;
    return 2;
}
