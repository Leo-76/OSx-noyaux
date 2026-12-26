/* Essai des fichiers de appels/ sur un vrai système (XNU). */
long lire(int, void *, long);
long ecrire(int, const void *, long);
long ouvrir(const char *, int, int);
long fermer(int);
long mon_pid(void);
long dupliquer(void);
long executer(const char *, char *const *, char *const *);
long attendre(int, int *);
long envoyer_signal(int, int);
long tube(int[2]);
long reserver(long);
long identite_tache(void);
_Noreturn void quitter(int);

static int echecs;
static void verifier(int ok, const char *nom)
{
    const char *p = nom;
    long n = 0;
    while (p[n]) n++;
    ecrire(1, ok ? "ok    " : "ECHEC ", 6);
    ecrire(1, nom, n);
    ecrire(1, "\n", 1);
    echecs += !ok;
}

int main(void)
{
    int fd[2], etat = 0;
    char c[4] = {0};

    verifier(mon_pid() > 1 || mon_pid() == 1, "getpid");
    verifier(identite_tache() > 0, "identite_tache");
    verifier(tube(fd) == 0, "pipe");
    long enfant = dupliquer();
    if (enfant == 0) {
        ecrire(fd[1], "oui", 3);
        char *const args[] = { "true", 0 }, *const env[] = { 0 };
        executer("/usr/bin/true", args, env);
        quitter(9);
    }
    verifier(enfant > 0, "fork");
    verifier(lire(fd[0], c, 3) == 3 && c[0] == 'o', "write + read");
    verifier(attendre((int)enfant, &etat) == enfant && etat == 0, "execve + wait4 + exit");
    verifier(fermer(fd[0]) == 0 && fermer(fd[1]) == 0, "close");
    verifier(fermer(999) == -9, "erreur EBADF");
    long f = ouvrir("/dev/null", 0, 0);
    verifier(f >= 0 && fermer((int)f) == 0, "open");
    long m = reserver(4096);
    verifier(m > 0 && (*(char *)m = 1) == 1, "mmap");
    verifier(envoyer_signal((int)mon_pid(), 0) == 0, "kill (signal 0)");
    return echecs != 0;
}
