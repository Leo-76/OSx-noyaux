/* Ce que le PC offre aux deux noyaux. */
#ifndef MATERIEL_H
#define MATERIEL_H
#include <stdint.h>
void materiel_init(void);
void afficher(char c);
void dire(const char *s);
void bilan(const char *nom, int ok);
_Noreturn void lancer_utilisateur(void);
void basculer(uint64_t *ancienne, uint64_t nouvelle);
uint64_t preparer_pile(int i, void (*f)(void));
#endif
