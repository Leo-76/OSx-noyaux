/* Matériel du PC (écran, port série, interruptions, clavier, horloge). */
#include "materiel.h"

static inline void sortie(uint16_t port, uint8_t v)
{ __asm__ volatile("outb %0, %1" : : "a"(v), "Nd"(port)); }
static inline uint8_t entree(uint16_t port)
{ uint8_t v; __asm__ volatile("inb %1, %0" : "=a"(v) : "Nd"(port)); return v; }

/* ---- sortie : écran texte VGA et port série COM1 ---- */
static int curseur;
static void serie(char c)
{
    while (!(entree(0x3FD) & 0x20)) { }
    sortie(0x3F8, (uint8_t)c);
}
void afficher(char c)
{
    volatile uint16_t *ecran = (volatile uint16_t *)0xB8000;
    if (c == '\b') {
        serie('\b'); serie(' '); serie('\b');
        if (curseur) ecran[--curseur] = 0x0720;
        return;
    }
    if (c == '\n') { serie('\r'); curseur += 80 - curseur % 80; }
    else ecran[curseur++] = (uint16_t)(0x0700 | (uint8_t)c);
    serie(c);
    if (curseur >= 80 * 25) {
        for (int i = 0; i < 80 * 24; i++) ecran[i] = ecran[i + 80];
        for (int i = 80 * 24; i < 80 * 25; i++) ecran[i] = 0x0720;
        curseur -= 80;
    }
}
void dire(const char *s) { while (*s) afficher(*s++); }
void bilan(const char *nom, int ok)
{
    dire(ok ? "  ok    " : "  ECHEC ");
    dire(nom);
    afficher('\n');
}

/* ---- tables du processeur ---- */
struct porte { uint16_t bas, segment; uint8_t ist, type; uint16_t milieu; uint32_t haut, zero; };
static struct porte idt[48];
static struct { uint32_t r0; uint64_t rsp0, reste[11]; uint16_t r1, iomap; }
    __attribute__((packed)) tss;
extern uint64_t gdt[], portes[];
extern char pile_irq_haut[], pile_appel_haut[];
void entree_appel(void);

static void msr(uint32_t n, uint64_t v)
{ __asm__ volatile("wrmsr" : : "c"(n), "a"((uint32_t)v), "d"((uint32_t)(v >> 32))); }

void materiel_init(void)
{
    for (int i = 0; i < 80 * 25; i++) ((volatile uint16_t *)0xB8000)[i] = 0x0720;
    sortie(0x3F9, 0); sortie(0x3FB, 0x80); sortie(0x3F8, 1); sortie(0x3F9, 0);
    sortie(0x3FB, 3); sortie(0x3FA, 7);    sortie(0x3FC, 0x0B);

    for (int i = 0; i < 48; i++) {
        uint64_t a = portes[i];
        idt[i] = (struct porte){ (uint16_t)a, 0x08, 0, 0x8E,
                                 (uint16_t)(a >> 16), (uint32_t)(a >> 32), 0 };
    }
    struct { uint16_t taille; uint64_t base; } __attribute__((packed))
        d = { sizeof idt - 1, (uint64_t)idt };
    __asm__ volatile("lidt %0" : : "m"(d));

    tss.rsp0 = (uint64_t)pile_irq_haut;
    tss.iomap = sizeof tss;
    uint64_t b = (uint64_t)&tss;
    gdt[6] = (sizeof tss - 1) | (b & 0xFFFFFF) << 16 | 0x89ULL << 40
           | (b >> 24 & 0xFF) << 56;
    gdt[7] = b >> 32;
    __asm__ volatile("ltr %w0" : : "r"(0x30));

    /* « syscall » : STAR, adresse d'entrée, drapeaux coupés (interruptions) */
    msr(0xC0000081, 0x001BULL << 48 | 0x0008ULL << 32);
    msr(0xC0000082, (uint64_t)entree_appel);
    msr(0xC0000084, 0x600);

    /* contrôleur d'interruptions : IRQ 0-15 vers les vecteurs 32-47 */
    sortie(0x20, 0x11); sortie(0xA0, 0x11);
    sortie(0x21, 32);   sortie(0xA1, 40);
    sortie(0x21, 4);    sortie(0xA1, 2);
    sortie(0x21, 1);    sortie(0xA1, 1);
    sortie(0x21, 0xE0); sortie(0xA1, 0xFF);   /* 0 à 4 : horloge, clavier, série */
    sortie(0x43, 0x36); sortie(0x40, 0x9C); sortie(0x40, 0x2E);  /* 100 Hz */
    sortie(0x3F9, 1);                         /* le port série interrompt */
}

/* ---- clavier (disposition AZERTY, sans accents) ---- */
static const char normal[58] =
    "\0\0&\0\"'(-\0_\0\0)=\b\tazertyuiop^$\n\0qsdfghjklm\0\0\0*wxcvbn,;:!\0\0\0 ";
static const char majuscule[58] =
    "\0\0" "1234567890\0+\b\tAZERTYUIOP\0\0\n\0QSDFGHJKLM%\0\0\0WXCVBN?./\0\0\0\0 ";

char lire_clavier(void)
{
    static int maj;
    uint8_t s = entree(0x60);
    if (s == 0x2A || s == 0x36) { maj = 1; return 0; }
    if (s == 0xAA || s == 0xB6) { maj = 0; return 0; }
    if (s >= sizeof normal) return 0;
    char c = maj ? majuscule[s] : normal[s];
    return c == '\b' ? 127 : c;            /* « effacer » pour le terminal */
}
char lire_serie(void)
{
    if (!(entree(0x3FD) & 1)) return 0;
    char c = (char)entree(0x3F8);
    if (c == '\b') return 127;
    return c == '\r' ? '\n' : c;
}
void fin_interruption(int irq)
{
    if (irq >= 8) sortie(0xA0, 0x20);
    sortie(0x20, 0x20);
}

/* ---- une pile neuve pour un fil du noyau ---- */
uint64_t preparer_pile(int i, void (*f)(void))
{
    static uint64_t piles[4][1024];
    uint64_t *p = &piles[i][1022];
    *--p = (uint64_t)f;                     /* adresse du « ret » */
    for (int r = 0; r < 6; r++) *--p = 0;   /* registres */
    return (uint64_t)p;
}

_Noreturn void lancer_utilisateur(void)
{
    static uint8_t pile[65536] __attribute__((aligned(16)));
    void shell(void);
    void aller_utilisateur(void (*)(void), void *);
    aller_utilisateur(shell, pile + sizeof pile - 8);
    for (;;) { }
}
