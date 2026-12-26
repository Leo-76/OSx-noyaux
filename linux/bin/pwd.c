/* pwd pour Linux : un appel dédié, getcwd (79) */
#include "../autre/appel_brut.h"

int main(void)
{
    char chemin[4096];
    long n = appel3(79, chemin, sizeof chemin, 0);  /* n compte le zéro final */
    if (n < 0) return 1;
    chemin[n - 1] = '\n';
    return appel3(1, 1, chemin, n) != n;
}
