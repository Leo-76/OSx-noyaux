/* Linux : un compteur de tics (jiffies) et des minuteurs. */
#include "../autre/noyau.h"

volatile unsigned long jiffies;
struct minuteur { unsigned long echeance; void (*f)(void); };
static struct minuteur minuteurs[8];
void tic_ordonnanceur(void);

void temps_init(void) { jiffies = 0; }

int armer(unsigned long dans, void (*f)(void))
{
    for (int i = 0; i < 8; i++)
        if (!minuteurs[i].f) {
            minuteurs[i] = (struct minuteur){ jiffies + dans, f };
            return 0;
        }
    return -ENOMEM;
}

void tic_horloge(void)
{
    jiffies++;
    for (int i = 0; i < 8; i++)
        if (minuteurs[i].f && jiffies >= minuteurs[i].echeance) {
            void (*f)(void) = minuteurs[i].f;
            minuteurs[i].f = 0;
            f();
        }
    tic_ordonnanceur();
}
