/* essais de la convention « facon XNU » : retenue, rdx, traps Mach */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "appel.h"
static int bons, total;
static void v(const char *nom, int ok) { total++; bons += ok; printf("%s %s\n", ok ? "OK   " : "ECHEC", nom); }
static long essai(long classe, long n, long a, long b, long c, long *s, int *cf)
{
    return __xnu(CODE(classe, n), a, b, c, 0, 0, s, cf);
}
int main(void)
{
    long s; int cf, st = 0;
    long r = essai(CLASSE_BSD, 20, 0, 0, 0, &s, &cf);
    v("xnu : getpid = BSD 20", !cf && r == getpid());
    r = essai(CLASSE_BSD, 6, 99, 0, 0, &s, &cf);
    v("xnu : erreur = retenue + EBADF", cf && r == 9);
    r = essai(CLASSE_BSD, 999, 0, 0, 0, &s, &cf);
    v("xnu : appel inconnu = ENOSYS BSD (78)", cf && r == 78);
    r = essai(CLASSE_BSD, 42, 0, 0, 0, &s, &cf);
    v("xnu : pipe rend deux fd (rax, rdx)", !cf && s == r + 1);
    close((int)r); close((int)s);
    r = essai(CLASSE_BSD, 2, 0, 0, 0, &s, &cf);
    if (!cf && s == 1) _exit(5);
    v("xnu : fork, rdx distingue l'enfant", !cf && waitpid((int)r, &st, 0) == r && WEXITSTATUS(st) == 5);
    v("mach : task_self", essai(CLASSE_MACH, 28, 0, 0, 0, &s, &cf) == 0x100 + getpid());
    long port = essai(CLASSE_MACH, 26, 0, 0, 0, &s, &cf);
    v("mach : reply_port", port > 0);
    char envoi[64] = "bonjour par un port", recu[64] = "";
    v("mach : recevoir sur un port vide echoue", essai(CLASSE_MACH, 31, (long)recu, 2, port, &s, &cf) != 0);
    int e = fork();
    if (!e) _exit(essai(CLASSE_MACH, 31, (long)envoi, 1, port, &s, &cf) != 0);
    waitpid(e, &st, 0);
    v("mach : message d'un enfant au parent",
      st == 0 && essai(CLASSE_MACH, 31, (long)recu, 2, port, &s, &cf) == 0 && !strcmp(envoi, recu));
    printf("ABI %d/%d\n", bons, total);
    return bons != total;
}
