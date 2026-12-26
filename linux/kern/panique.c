/* Linux : panic() affiche un message et arrête la machine. */
#include "../autre/noyau.h"

void afficher(char c);

_Noreturn void panique(const char *message)
{
    const char *p = "Kernel panic - ";
    while (*p) afficher(*p++);
    while (*message) afficher(*message++);
    for (;;) __asm__ volatile("cli; hlt");
}
