/* Colle entre le matériel et les fichiers « façon Linux », puis essais. */
#include "../autre/noyau.h"
#include "../../commun/materiel.h"

char lire_clavier(void);
char lire_serie(void);
void fin_interruption(int irq);
void demarrer_noyau(void);
void interruption(int n);
void panique(const char *);
void touche_recue(char c);

void memoire_init(void);
long allouer_pages(int);
void liberer_pages(long, int);
int  faire_fork(void);
void faire_exit(int);
int  faire_wait(int *);
void ordonnancer(void);
void tic_ordonnanceur(void);
void tic_horloge(void);
int  envoyer(int, int);
int  prochain_signal(struct tache *);
int  demander_irq(int, void (*)(void *), void *);
int  lire_ligne(char *, int);
extern const struct operations operations_tube;
struct bio { uint64_t secteur; void *tampon; int ecriture; void (*fini)(struct bio *, int); };
struct file_disque { int (*soumettre)(struct bio *); };
extern struct file_disque disque0;
int  format_reconnu(const unsigned char *);
int  armer(unsigned long, void (*)(void));
extern volatile unsigned long jiffies;
typedef struct { volatile int pris; } verrou_t;
void verrouiller(verrou_t *);
void deverrouiller(verrou_t *);
int  futex_attendre(int *, int);
void futex_reveiller(void);
struct pilote { const char *nom; int (*sonder)(int); };
int  enregistrer(const struct pilote *);
const char *associer(int);

/* ---- interruptions ---- */
static void irq_horloge(void *d)  { (void)d; tic_horloge(); }
static void irq_clavier(void *d)  { (void)d; char c = lire_clavier(); if (c) touche_recue(c); }
static void irq_serie(void *d)    { (void)d; char c; while ((c = lire_serie())) touche_recue(c); }

void trappe(long vecteur)
{
    if (vecteur < 32) panique("faute du processeur");
    fin_interruption((int)vecteur - 32);
    interruption((int)vecteur - 32);
}

void attendre_interruption(void) { __asm__ volatile("sti; hlt; cli"); }

/* ---- console : descripteurs 0, 1 et 2 ---- */
static long console_lire(struct fichier *f, char *d, size_t n)
{
    int r;
    (void)f;
    while ((r = lire_ligne(d, (int)n)) == -EAGAIN) attendre_interruption();
    return r;
}
static long console_ecrire(struct fichier *f, const char *s, size_t n)
{
    (void)f;
    for (size_t i = 0; i < n; i++) afficher(s[i]);
    return (long)n;
}
static const struct operations ops_console = { console_lire, console_ecrire };
static struct fichier console = { &ops_console, 0, 3 };

/* ---- changement de contexte ---- */
static uint64_t piles_sp[NPROC];
void changer_contexte(struct tache *de, struct tache *vers)
{
    basculer(&piles_sp[de - taches], piles_sp[vers - taches]);
}
static char trace[16];
static int n_trace;
static void travail(char nom)
{
    for (int i = 0; i < 3; i++) { trace[n_trace++] = nom; tic_ordonnanceur(); }
    courante->etat = ZOMBIE;
    ordonnancer();
}
static void travail_a(void) { travail('A'); }
static void travail_b(void) { travail('B'); }

static int sonnerie;
static void sonner(void) { sonnerie = 1; }
static int bio_ok;
static void bio_finie(struct bio *b, int err) { (void)b; bio_ok = !err; }
static int sonde(int materiel) { return materiel == 7 ? 0 : -1; }

void essais_noyau(void)
{
    dire("Noyau facon Linux : essais\n");

    long p = allouer_pages(2);
    bilan("memoire", p >= 0);
    liberer_pages(p, 2);

    int code = 0, pid = faire_fork();
    struct tache *pere = courante;
    for (int i = 1; i < NPROC; i++)
        if (taches[i].etat != LIBRE && taches[i].pid == pid) courante = &taches[i];
    int recu = envoyer(pid, 15) == 0 && prochain_signal(courante) == 15;
    faire_exit(7);
    courante = pere;
    bilan("signaux", recu);
    bilan("processus (fork, exit, wait)", faire_wait(&code) == pid && code == 7);

    char tube_memoire[512 + 2 * sizeof(unsigned)] = {0}, lu[4] = {0};
    struct fichier t = { &operations_tube, tube_memoire, 1 };
    t.op->ecrire(&t, "abc", 3);
    bilan("tube", t.op->lire(&t, lu, 3) == 3 && lu[2] == 'c');

    static uint8_t secteur[512] = { 42 }, copie[512];
    struct bio w = { 3, secteur, 1, bio_finie }, r = { 3, copie, 0, bio_finie };
    disque0.soumettre(&w);
    disque0.soumettre(&r);
    bilan("disque en memoire", bio_ok && copie[0] == 42);

    bilan("format ELF", format_reconnu((const unsigned char *)"\177ELF") == 1);

    verrou_t v = { 0 };
    verrouiller(&v);
    deverrouiller(&v);
    bilan("verrou", v.pris == 0);

    int mot = 1, dort = futex_attendre(&mot, 1) == 0 && courante->etat == ENDORMIE;
    futex_reveiller();
    bilan("futex", dort && courante->etat == PRETE);

    static const struct pilote essai = { "essai", sonde };
    enregistrer(&essai);
    bilan("pilote", associer(7) != 0);

    courante->temps_virtuel = 1000000;          /* laisser passer les autres */
    for (int i = 1; i <= 2; i++) {
        taches[i] = *courante;
        taches[i].temps_virtuel = 0;
        piles_sp[i] = preparer_pile(i, i == 1 ? travail_a : travail_b);
    }
    ordonnancer();
    bilan("ordonnanceur (ABABAB)", n_trace == 6 && trace[0] == 'A' && trace[1] == 'B'
          && trace[5] == 'B');
    taches[1].etat = taches[2].etat = LIBRE;
    courante->temps_virtuel = 0;

    demander_irq(0, irq_horloge, 0);
    demander_irq(1, irq_clavier, 0);
    demander_irq(4, irq_serie, 0);
    for (int i = 0; i < 3; i++) courante->fd[i] = &console;
    courante->pid = courante->tgid = 1;

    armer(5, sonner);
    while (jiffies < 6) attendre_interruption();
    bilan("horloge et minuteur", sonnerie);
}

void principal(void)
{
    materiel_init();
    demarrer_noyau();
}
