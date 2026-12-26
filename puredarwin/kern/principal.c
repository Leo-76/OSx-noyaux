/* Colle entre le matériel et les fichiers « façon XNU », puis essais. */
#include "../autre/noyau.h"
#include "../../commun/materiel.h"

char lire_clavier(void);
char lire_serie(void);
void fin_interruption(int irq);
void demarrer_noyau(void);
void interruption(int n);
void panique(const char *);
void touche_recue(char c);

struct page;
struct zone { long debut, fin; int droits; };
struct carte { struct zone zones[8]; int n; };
int  reserver_zone(struct carte *, long, long, int);
struct page *faute_de_page(struct carte *, long);
int  faire_fork(int *);
void faire_exit(int);
int  faire_wait(int *, int *);
void ordonnancer(void);
void tic_ordonnanceur(void);
int  envoyer(int, int);
struct source { int (*filtre)(void *); void (*action)(void *); void *cible; int en_attente; };
int  ajouter_source(int, struct source);
void boucle_de_travail(void);
int  lire_ligne(char *, int, int *);
extern const struct operations operations_tube;
struct buf { uint64_t bloc; void *donnees; int lecture; int erreur; int fini; };
struct bdevsw { void (*strategy)(struct buf *); };
extern struct bdevsw disque0;
int  format_reconnu(const unsigned char *);
int  differer(uint64_t, void (*)(void));
uint64_t expirer(uint64_t);
typedef struct { struct fil *proprietaire; } verrou_t;
void verrouiller(verrou_t *, struct fil *);
void deverrouiller(verrou_t *);
struct message { uint32_t taille, identifiant; char corps[64]; };
long mach_reply_port(long);
int  envoyer_message(int, const struct message *);
int  recevoir_message(int, struct message *);
struct pilote { const char *nom; int (*sonder)(int); };
const char *associer(const struct pilote *, int, int);

/* ---- interruptions ---- */
static volatile uint64_t temps_absolu;
static void action_horloge(void *d) { (void)d; expirer(++temps_absolu); }
static void action_clavier(void *d) { (void)d; char c = lire_clavier(); if (c) touche_recue(c); }
static void action_serie(void *d)   { (void)d; char c; while ((c = lire_serie())) touche_recue(c); }

void trappe(long vecteur)
{
    if (vecteur < 32) panique("faute du processeur");
    fin_interruption((int)vecteur - 32);
    interruption((int)vecteur - 32);
    boucle_de_travail();                /* simplification : tout de suite */
}

static void attendre_interruption(void) { __asm__ volatile("sti; hlt; cli"); }

/* ---- console ---- */
static int console_lire(struct fichier *f, char *d, size_t n, long *fait)
{
    int lus = 0;
    (void)f;
    while (lire_ligne(d, (int)n, &lus) == EAGAIN) attendre_interruption();
    *fait = lus;
    return 0;
}
static int console_ecrire(struct fichier *f, const char *s, size_t n, long *fait)
{
    (void)f;
    for (size_t i = 0; i < n; i++) afficher(s[i]);
    *fait = (long)n;
    return 0;
}
static const struct operations ops_console = { console_lire, console_ecrire };
static struct fichier console = { &ops_console, 0, 3 };

/* ---- changement de contexte (des fils, pas des processus) ---- */
static uint64_t piles_sp[NFIL];
void changer_contexte(struct fil *de, struct fil *vers)
{
    basculer(&piles_sp[de - fils], piles_sp[vers - fils]);
}
static char trace[16];
static int n_trace;
static void travail(int i, char nom)
{
    for (int k = 0; k < 3; k++) { trace[n_trace++] = nom; tic_ordonnanceur(); }
    fils[i].etat = ZOMBIE;
    ordonnancer();
}
static void travail_a(void) { travail(1, 'A'); }
static void travail_b(void) { travail(2, 'B'); }

static int sonnerie;
static void sonner(void) { sonnerie = 1; }
static int sonde(int materiel) { return materiel == 7 ? 100 : 0; }

void essais_noyau(void)
{
    dire("Noyau facon XNU : essais\n");

    struct carte carte = { .n = 0 };
    bilan("memoire (vm_map + faute)",
          reserver_zone(&carte, 0x1000, 0x1000, 3) == KERN_SUCCESS
          && faute_de_page(&carte, 0x1800) != 0);

    taches[0] = (struct tache){ 1, 1 };
    procs[0].tache = &taches[0];
    int pid = 0, fini = 0, code = 0, ok = faire_fork(&pid) == 0;
    struct proc *pere = proc_courant;
    for (int i = 1; i < NPROC; i++)
        if (procs[i].etat != LIBRE && procs[i].pid == pid) proc_courant = &procs[i];
    bilan("signaux", envoyer(pid, 15) == 0 && (proc_courant->signaux & 1u << 14));
    faire_exit(7);
    proc_courant = pere;
    bilan("processus (proc + tache Mach)",
          ok && faire_wait(&fini, &code) == 0 && fini == pid && code == 7);

    char tube_memoire[512 + 2 * sizeof(unsigned)] = {0}, lu[4] = {0};
    struct fichier t = { &operations_tube, tube_memoire, 1 };
    long n = 0;
    t.op->ecrire(&t, "abc", 3, &n);
    bilan("tube", t.op->lire(&t, lu, 3, &n) == 0 && n == 3 && lu[2] == 'c');

    static uint8_t secteur[512] = { 42 }, copie[512];
    struct buf w = { 3, secteur, 0, 0, 0 }, r = { 3, copie, 1, 0, 0 };
    disque0.strategy(&w);
    disque0.strategy(&r);
    bilan("disque en memoire", r.fini && !r.erreur && copie[0] == 42);

    bilan("format Mach-O", format_reconnu((const unsigned char *)"\xcf\xfa\xed\xfe") == 1);

    verrou_t v = { 0 };
    verrouiller(&v, &fils[0]);
    deverrouiller(&v);
    bilan("verrou", v.proprietaire == 0);

    struct message envoi = { 4, 99, "abc" }, recu = { 0, 0, "" };
    int port = (int)mach_reply_port(0);
    bilan("message Mach", envoyer_message(port, &envoi) == KERN_SUCCESS
          && recevoir_message(port, &recu) == KERN_SUCCESS && recu.identifiant == 99);

    static const struct pilote candidats[] = { { "essai", sonde } };
    bilan("pilote", associer(candidats, 1, 7) != 0);

    fils[0] = (struct fil){ &taches[0], PRETE, 0 };
    for (int i = 1; i <= 2; i++) {
        fils[i] = (struct fil){ &taches[0], PRETE, 31 };
        piles_sp[i] = preparer_pile(i, i == 1 ? travail_a : travail_b);
    }
    ordonnancer();
    bilan("ordonnanceur (les deux fils tournent)",
          n_trace == 6 && trace[0] == 'A' && (trace[1] == 'B' || trace[2] == 'B' || trace[3] == 'B'));
    fils[1].tache = fils[2].tache = 0;

    ajouter_source(0, (struct source){ 0, action_horloge, 0, 0 });
    ajouter_source(1, (struct source){ 0, action_clavier, 0, 0 });
    ajouter_source(4, (struct source){ 0, action_serie, 0, 0 });
    for (int i = 0; i < 3; i++) proc_courant->fd[i] = &console;
    proc_courant->pid = 1;

    differer(5, sonner);
    while (temps_absolu < 6) attendre_interruption();
    bilan("horloge et echeance", sonnerie);
}

void principal(void)
{
    materiel_init();
    demarrer_noyau();
}
