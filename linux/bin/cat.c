/* cat pour Linux : recopie un fichier (ou l'entrée) vers la sortie */
#include "../autre/appel_brut.h"

int main(int argc, char **argv)
{
    char tampon[512];
    long fd = argc > 1 ? appel3(2, argv[1], 0, 0) : 0;
    if (fd < 0) return 1;
    long n;
    while ((n = appel3(0, fd, tampon, sizeof tampon)) > 0)
        if (appel3(1, 1, tampon, n) != n) return 1;
    if (fd) appel3(3, fd, 0, 0);
    return n < 0;
}
