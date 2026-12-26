/* XNU : un filtre court dans l'interruption, puis le travail dans un fil (modèle IOKit). */
#include "../autre/noyau.h"

struct source {
    int (*filtre)(void *);      /* court : « est-ce pour moi ? » */
    void (*action)(void *);     /* plus tard, dans la boucle de travail */
    void *cible;
    int en_attente;
};
static struct source sources[32];

void interruptions_init(void)
{
    for (int i = 0; i < 32; i++) sources[i] = (struct source){0};
}

int ajouter_source(int n, struct source s)
{
    if (n < 0 || n >= 32 || sources[n].action) return EINVAL;
    sources[n] = s;
    return 0;
}

void interruption(int n)
{
    if (n < 0 || n >= 32 || !sources[n].action) return;
    if (!sources[n].filtre || sources[n].filtre(sources[n].cible))
        sources[n].en_attente++;
}

void boucle_de_travail(void)
{
    for (int i = 0; i < 32; i++)
        for (; sources[i].en_attente; sources[i].en_attente--)
            sources[i].action(sources[i].cible);
}
