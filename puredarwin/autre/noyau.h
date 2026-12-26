/* Types partagés par les fichiers de puredarwin/kern (modèle). */
#ifndef NOYAU_H
#define NOYAU_H
#include <stddef.h>
#include <stdint.h>

#define NPROC 16
#define NFIL  32
#define NFD   8

/* XNU : la couche Mach connaît des « tâches » (ressources) et des « fils »
 * (exécution) ; la couche BSD ajoute le « proc » (pid, fichiers, signaux). */
struct tache { int active; int nb_fils; };                 /* Mach */
struct fil   { struct tache *tache; int etat; int priorite; }; /* Mach */
struct proc {                                              /* BSD  */
    int pid, etat;
    struct tache *tache;
    struct proc *parent;
    uint32_t signaux;
    struct fichier *fd[NFD];
    int code_sortie;
};
enum { LIBRE, PRETE, ENDORMIE, ZOMBIE };

struct operations {
    int (*lire)(struct fichier *, char *, size_t, long *fait);
    int (*ecrire)(struct fichier *, const char *, size_t, long *fait);
};
struct fichier { const struct operations *op; void *donnees; int refs; };

extern struct proc procs[NPROC];
extern struct proc *proc_courant;
extern struct tache taches[NPROC];
extern struct fil fils[NFIL];

/* BSD renvoie 0 ou un code d'erreur positif ; Mach renvoie un kern_return_t. */
#define ENOENT 2
#define ESRCH  3
#define EBADF  9
#define ECHILD 10
#define ENOMEM 12
#define EINVAL 22
#define EAGAIN 35
#define ENOSYS 78
#define KERN_SUCCESS 0
#define KERN_INVALID_ARGUMENT 4
#endif
