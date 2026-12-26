/* Petit shell en mode utilisateur (anneau 3). Il appelle les programmes de
 * bin/ comme des fonctions : pas de fork ni d'execve dans ce noyau. */
#include "appel_brut.h"
int prog_echo(int, char **);
int prog_cat(int, char **);
int prog_pwd(void);
int prog_ls(void);

#ifdef XNU
#define ECRIRE 4
#define LIRE   3
#define NOM    "puredarwin"
#else
#define ECRIRE 1
#define LIRE   0
#define NOM    "linux"
#endif

static void dit(const char *s)
{
    long n = 0;
    while (s[n]) n++;
    appel3(ECRIRE, 1, s, n);
}
static int egal(const char *a, const char *b)
{
    while (*a && *a == *b) a++, b++;
    return *a == *b;
}

void shell(void)
{
    static char ligne[128];
    char *mots[8];
    dit("\nProgramme en mode utilisateur. Tapez : aide\n");
    for (;;) {
        dit(NOM "$ ");
        long n = appel3(LIRE, 0, ligne, sizeof ligne - 1);
        if (n <= 0) continue;
        ligne[n] = 0;
        int k = 0;
        for (long i = 0; i < n; i++)
            if (ligne[i] == ' ' || ligne[i] == '\n') ligne[i] = 0;
            else if ((i == 0 || !ligne[i - 1]) && k < 7) mots[k++] = &ligne[i];
        mots[k] = 0;
        if (!k) continue;
        if (egal(mots[0], "aide")) dit("echo cat ls pwd id panique\n");
        else if (egal(mots[0], "echo")) prog_echo(k, mots);
        else if (egal(mots[0], "cat"))  { if (prog_cat(k, mots)) dit("cat : erreur\n"); }
        else if (egal(mots[0], "ls"))   prog_ls();
        else if (egal(mots[0], "pwd"))  prog_pwd();
        else if (egal(mots[0], "id")) {
#ifdef XNU
            long v = trap_mach(28);
            const char *quoi = "port de la tache (trap Mach 28) : ";
#else
            long v = appel3(39, 0, 0, 0);
            const char *quoi = "pid (getpid 39) : ";
#endif
            char c[3] = { (char)('0' + v % 10), '\n', 0 };
            dit(quoi);
            dit(c);
        } else if (egal(mots[0], "panique"))
            __asm__ volatile("hlt");   /* interdit en anneau 3 : faute */
        else dit("commande inconnue\n");
    }
}
