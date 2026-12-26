/* XNU/Mach : liste de pages libres ; une « carte » (vm_map) décrit l'espace d'une tâche. */
#include "../autre/noyau.h"

#define NPAGES 256
struct page   { struct page *suivante; };
struct zone   { long debut, fin; int droits; };       /* vm_map_entry */
struct carte  { struct zone zones[8]; int n; };       /* vm_map */

static struct page pages[NPAGES], *libres;

void memoire_init(void)
{
    libres = 0;
    for (int i = 0; i < NPAGES; i++) {
        pages[i].suivante = libres;
        libres = &pages[i];
    }
}

/* vm_allocate ne fait que réserver : la page arrive à la première faute. */
int reserver_zone(struct carte *c, long debut, long taille, int droits)
{
    if (c->n >= 8 || taille <= 0) return KERN_INVALID_ARGUMENT;
    c->zones[c->n++] = (struct zone){ debut, debut + taille, droits };
    return KERN_SUCCESS;
}

struct page *faute_de_page(struct carte *c, long adresse)
{
    for (int i = 0; i < c->n; i++)
        if (adresse >= c->zones[i].debut && adresse < c->zones[i].fin) {
            struct page *p = libres;
            if (p) libres = p->suivante;
            return p;
        }
    return 0;
}
