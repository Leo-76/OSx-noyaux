/* ls pour Linux : getdents64 (217) */
#include "../autre/appel_brut.h"

struct entree {                 /* format choisi par le noyau Linux */
    unsigned long long inode;
    long long position;
    unsigned short taille;
    unsigned char type;
    char nom[];
};

int main(void)
{
    static char tampon[4096] __attribute__((aligned(8)));
    long fd = appel3(2, ".", 0, 0), n;
    if (fd < 0) return 1;
    while ((n = appel3(217, fd, tampon, sizeof tampon)) > 0)
        for (long i = 0; i < n; ) {
            struct entree *e = (struct entree *)(tampon + i);
            long l = 0;
            while (e->nom[l]) l++;
            if (e->nom[0] != '.') {
                appel3(1, 1, e->nom, l);
                appel3(1, 1, "\n", 1);
            }
            i += e->taille;
        }
    return n < 0;
}
