/* Tube BSD : un tampon circulaire derrière deux fichiers. */
#include "../autre/noyau.h"

#define TAILLE 512
struct tube { char octets[TAILLE]; unsigned tete, queue; };

static int lire(struct fichier *f, char *d, size_t n, long *fait)
{
    struct tube *t = f->donnees;
    size_t i = 0;
    while (i < n && t->queue != t->tete) d[i++] = t->octets[t->queue++ % TAILLE];
    *fait = i;
    return i || !n ? 0 : EAGAIN;
}

static int ecrire(struct fichier *f, const char *s, size_t n, long *fait)
{
    struct tube *t = f->donnees;
    size_t i = 0;
    while (i < n && t->tete - t->queue < TAILLE) t->octets[t->tete++ % TAILLE] = s[i++];
    *fait = i;
    return i || !n ? 0 : EAGAIN;
}

const struct operations operations_tube = { lire, ecrire };
