# osx-noyaux

Deux noyaux pour comparer « à la Linux » (`linux/`) et « à la XNU » (`puredarwin/`).
Ce ne sont ni Linux ni PureDarwin, et le projet n'a aucun lien avec Apple ni avec Linux.

La base (noyau, bibliothèque, shell, commandes, essais) est
[POSIX-NOYAU-V1](https://github.com/Leo-76/POSIX-NOYAU-V1) (MIT, même auteur).

    ./construire.sh       # fabrique build/osx.iso (x86_64-elf-gcc + Docker pour GRUB)
    ./tests/tout.sh       # essais de V1 sur les deux entrées du CD (QEMU)

## Organisation

Ce qui est identique n'existe qu'une fois, dans `commun/` (un fichier par élément).
Chaque côté ne contient que ce qui diffère.

| Élément | Fichier commun (`commun/noyau/`) |
|---|---|
| démarrage | `boot.S`, `main.c`, `menu.c` |
| interruptions, entrée des appels | `trap.S`, `entree.S` |
| répartition des appels | `syscall.c` |
| mémoire | `mm.c`, `mmap.c` |
| processus, fils | `proc.c`, `fil.c`, `verrou.c` |
| signaux, temps, attente | `signal.c`, `temps.c`, `select.c` |
| fichiers, exécution | `fs.c`, `file.c`, `exec.c` |
| terminal, disque | `tty.c`, `ata.c`, `disque.c` |

| Différence | `linux/` | `puredarwin/` |
|---|---|---|
| numéro d'appel (`appels/`) | numéro Linux x86_64 | classe + numéro BSD de XNU |
| erreur | `-errno` dans rax | retenue levée, errno BSD |
| `fork` dans l'enfant | rax = 0 | rdx = 1 |
| `pipe` | tableau écrit en mémoire | deux descripteurs dans rax et rdx |
| retour de signal (`appels/retour.S`) | appel 15 | appel BSD 184 |
| traps Mach (`kern/mach.c`) | aucun | task_self, thread_self, reply_port, mach_msg réduit |
| essai propre (`bin/essai_abi.c`) | 3 contrôles | 9 contrôles |

## Essais (depuis le CD, sous QEMU, le 26/12/2026)

Les mêmes résultats sur les deux entrées.

| Essai | Résultat |
|---|---|
| `essais.py` | 98/98 |
| `shell.py` (dont édition de ligne) | 300/300 et 12/12 |
| `systeme.py` | 19/19 |
| `disque.py` | 7/7 |
| `clavier.py`, `sans_serie.py` | 3/3, 1/1 |
| `abi.py` (propre à chaque côté) | Linux 3/3, XNU 9/9 |

## Limites

- Les deux côtés partagent le même noyau : mémoire, ordonnanceur et fichiers sont identiques.
  Seule l'interface entre les programmes et le noyau diffère.
- Côté XNU, seuls les numéros et la convention sont imités. Les structures et les signaux
  sont ceux de V1. Les appels sans équivalent BSD direct (brk, futex, getcwd, minuteurs...)
  passent par une classe 3 propre à ce projet. Programmes en ELF, pas en Mach-O.
- `mach_msg` n'est pas celui de Mach : messages de 64 octets, sans droits ni attente.
- Essais de V1 non repris : `clavier_menu.py` (menu interne du noyau, remplacé par GRUB)
  et `tests/pts` (suite POSIX externe).
- Essayé sous QEMU seulement.

Le CD démarre avec GRUB, logiciel tiers sous licence GPL
(sources Debian : <https://sources.debian.org/src/grub2/>).

Licence MIT (fichier `LICENSE`).
