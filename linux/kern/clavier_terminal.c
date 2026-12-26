/* Linux : le clavier alimente une « discipline de ligne » (N_TTY). */
#include "../autre/noyau.h"

static char ligne[256];
static int longueur, prete;
void afficher(char c);

void touche_recue(char c)
{
    if (c == 3) return;                     /* Ctrl-C : envoyer SIGINT */
    if (c == 127) {                         /* effacer */
        if (longueur) { longueur--; afficher('\b'); }
        return;
    }
    if (longueur < 255) ligne[longueur++] = c;
    afficher(c);                            /* écho */
    if (c == '\n') prete = 1;
}

int lire_ligne(char *d, int n)
{
    if (!prete) return -EAGAIN;
    int i = 0;
    while (i < n && i < longueur) { d[i] = ligne[i]; i++; }
    longueur = prete = 0;
    return i;
}
