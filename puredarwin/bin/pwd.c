/* pwd pour XNU : pas d'appel getcwd ; on ouvre « . » puis fcntl F_GETPATH */
#include "../autre/appel_brut.h"

int main(void)
{
    char chemin[1024];                       /* MAXPATHLEN */
    long fd = appel3(5, ".", 0, 0);          /* open  */
    if (fd < 0) return 1;
    if (appel3(92, fd, 50, chemin) < 0)      /* fcntl, F_GETPATH = 50 */
        return 1;
    long n = 0;
    while (chemin[n]) n++;
    chemin[n++] = '\n';
    return appel3(4, 1, chemin, n) != n;
}
