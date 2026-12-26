/* fork, appel BSD 2 : parent et enfant sont distingués par rdx */
#include "../autre/appel_brut.h"

long dupliquer(void)
{
    long enfant;
    long r = appel_bsd(2, 0, 0, 0, 0, 0, 0, &enfant);
    if (r < 0) return r;
    return enfant ? 0 : r;    /* dans l'enfant, rdx vaut 1 */
}
