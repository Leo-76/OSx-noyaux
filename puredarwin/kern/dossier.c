/* XNU : deux fichiers en mémoire et un seul dossier, « / ». */
#include "../autre/noyau.h"

static const struct { const char *nom, *texte; } contenu[] = {
    { "bonjour.txt", "Bonjour depuis le noyau facon XNU.\n" },
    { "LISEZMOI",    "Exercice : ce disque est un tableau en memoire.\n" },
};
#define NB (int)(sizeof contenu / sizeof *contenu)
static struct ouvert { const char *texte; size_t pos; struct fichier f; } ouverts[NFD];

static int lire(struct fichier *f, char *d, size_t n, long *fait)
{
    struct ouvert *o = f->donnees;
    size_t i = 0;
    while (i < n && o->texte[o->pos]) d[i++] = o->texte[o->pos++];
    *fait = (long)i;
    return 0;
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

/* Les arguments arrivent dans un tableau, comme dans XNU. */
int unix_open(long arg, long *valeur)
{
    int fd = ouvrir_chemin(proc_courant->fd, (const char *)((long *)arg)[0]);
    if (fd < 0) return -fd;
    *valeur = fd;
    return 0;
}
int unix_close(long arg, long *valeur)
{
    long fd = ((long *)arg)[0];
    (void)valeur;
    if (fd < 3 || fd >= NFD || !proc_courant->fd[fd]) return EBADF;
    proc_courant->fd[fd] = 0;
    return 0;
}
int unix_getdirentries64(long arg, long *valeur)
{
    long *a = (long *)arg;
    if (a[0] < 0 || a[0] >= NFD || !proc_courant->fd[a[0]]) return EBADF;
    *valeur = lister(proc_courant->fd[a[0]], (unsigned char *)a[1], (size_t)a[2], 21);
    return 0;
}
int unix_fcntl(long arg, long *valeur)          /* seulement F_GETPATH */
{
    long *a = (long *)arg;
    if (a[1] != 50) return EINVAL;
    ((char *)a[2])[0] = '/';
    ((char *)a[2])[1] = 0;
    *valeur = 0;
    return 0;
}
