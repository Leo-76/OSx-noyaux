/* XNU (tty BSD) : une file « brute » puis une file « canonique ». */
#include "../autre/noyau.h"

struct file_car { char c[256]; int n; };
static struct file_car brute, canonique;
void afficher(char c);

void touche_recue(char c)                   /* rôle de ttyinput */
{
    if (c == 3) return;                     /* Ctrl-C : envoyer SIGINT */
    if (c == 127) {
        if (brute.n) { brute.n--; afficher('\b'); }
        return;
    }
    if (brute.n < 255) brute.c[brute.n++] = c;
    afficher(c);
    if (c == '\n') {                        /* la ligne change de file */
        canonique = brute;
        brute.n = 0;
    }
}

int lire_ligne(char *d, int n, int *fait)
{
    if (!canonique.n) return EAGAIN;
    int i = 0;
    while (i < n && i < canonique.n) { d[i] = canonique.c[i]; i++; }
    canonique.n = 0;
    *fait = i;
    return 0;
}
