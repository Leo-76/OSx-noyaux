/* Types et fonctions partagés par les fichiers de linux/kern (modèle). */
#ifndef NOYAU_H
#define NOYAU_H
#include <stddef.h>
#include <stdint.h>

#define NPROC 16
#define NFD   8

/* Linux : processus et thread sont la même chose, une « tâche ». */
struct tache {
    int pid, tgid;            /* tgid = le « pid » vu par le programme */
    int etat;                 /* LIBRE, PRETE, ENDORMIE, ZOMBIE */
    uint64_t temps_virtuel;   /* sert à l'ordonnanceur */
    uint64_t signaux;         /* un bit par signal en attente */
    struct fichier *fd[NFD];
    struct tache *parent;
    int code_sortie;
};
enum { LIBRE, PRETE, ENDORMIE, ZOMBIE };

/* Chaque fichier ouvert porte sa table de fonctions. */
struct operations {
    long (*lire)(struct fichier *, char *, size_t);
    long (*ecrire)(struct fichier *, const char *, size_t);
};
struct fichier { const struct operations *op; void *donnees; int refs; };

extern struct tache taches[NPROC];
extern struct tache *courante;

#define ENOENT 2
#define ESRCH  3
#define EBADF  9
#define ECHILD 10
#define EAGAIN 11
#define ENOMEM 12
#define EINVAL 22
#define ENOSYS 38
#endif
