/* ls pour XNU : getdirentries64 (344) */
#include "../autre/appel_brut.h"

struct entree {                 /* format choisi par le noyau XNU */
    unsigned long long inode;
    unsigned long long position;
    unsigned short taille;
    unsigned short longueur_nom;
    unsigned char type;
    char nom[];
};

int main(void)
{
    static char tampon[4096] __attribute__((aligned(8)));
    long long base = 0;
    long fd = appel3(5, ".", 0, 0), n;
    if (fd < 0) return 1;
    while ((n = appel_bsd(344, fd, (long)tampon, sizeof tampon,
                          (long)&base, 0, 0, 0)) > 0)
        for (long i = 0; i < n; ) {
            struct entree *e = (struct entree *)(tampon + i);
            if (e->nom[0] != '.') {
                appel3(4, 1, e->nom, e->longueur_nom);
                appel3(4, 1, "\n", 1);
            }
            i += e->taille;
        }
    return n < 0;
}
