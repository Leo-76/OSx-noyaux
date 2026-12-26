/* echo pour Linux : écrit ses arguments */
#include "../autre/appel_brut.h"

static long longueur(const char *s) { long n = 0; while (s[n]) n++; return n; }

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (i > 1) appel3(1, 1, " ", 1);
        appel3(1, 1, argv[i], longueur(argv[i]));
    }
    appel3(1, 1, "\n", 1);
    return 0;
}
