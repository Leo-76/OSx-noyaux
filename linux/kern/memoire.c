/* Linux : allocateur « buddy » (blocs de 2^ordre pages) ; ici une carte simplifiée. */
#include "../autre/noyau.h"

#define NPAGES 256
static unsigned char prise[NPAGES];

void memoire_init(void)
{
    for (int i = 0; i < NPAGES; i++) prise[i] = 0;
}

/* Un bloc de 2^ordre pages commence toujours sur un multiple de sa taille. */
long allouer_pages(int ordre)
{
    if (ordre < 0 || ordre > 8) return -EINVAL;
    int taille = 1 << ordre;
    for (int d = 0; d + taille <= NPAGES; d += taille) {
        int libre = 1;
        for (int i = d; i < d + taille; i++) libre &= !prise[i];
        if (!libre) continue;
        for (int i = d; i < d + taille; i++) prise[i] = 1;
        return d;
    }
    return -ENOMEM;
}

void liberer_pages(long debut, int ordre)
{
    for (long i = debut; i < debut + (1L << ordre) && i < NPAGES; i++)
        prise[i] = 0;
}
