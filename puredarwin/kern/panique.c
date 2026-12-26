/* XNU : panic() affiche un rapport (avec la pile) puis arrête ou redémarre. */
#include "../autre/noyau.h"

void afficher(char c);

_Noreturn void panique(const char *message)
{
    const char *p = "panic(cpu 0): ";
    while (*p) afficher(*p++);
    while (*message) afficher(*message++);
    for (;;) __asm__ volatile("cli; hlt");
}
