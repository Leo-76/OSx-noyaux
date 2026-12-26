# osx-noyaux

**Projet personnel sans aucun lien avec Apple ni avec Linux** (ni affiliation, ni code).

La même organisation de fichiers pour deux noyaux, pour comparer élément par élément.

**C'est un exercice d'organisation. Ce ne sont ni Linux ni PureDarwin** : deux petits
noyaux jouets qui démarrent depuis un même CD. Le code est très réduit, écrit pour ce dépôt ;
aucune ligne ne vient de Linux, de XNU ni de PureDarwin. PureDarwin utilise le noyau XNU
d'Apple : le côté `puredarwin/` montre donc la façon de faire de XNU.

## Démarrer

    ./construire.sh       # fabrique build/osx.iso (Docker)
    ./essai_qemu.py       # démarre les deux entrées et vérifie
    qemu-system-x86_64 -cdrom build/osx.iso -serial stdio

Le CD (BIOS) affiche un menu GRUB à deux entrées : « à la façon de Linux » (par défaut,
après 15 s) et « à la façon de XNU / PureDarwin ». GRUB, présent sur le CD, est un
logiciel libre tiers sous GPL ; il ne fait que charger les noyaux.

Au démarrage : essais de chaque élément, puis un shell en mode utilisateur
(`aide`, `echo`, `cat`, `ls`, `pwd`, `id`, `panique`). Clavier AZERTY sans accents.

## Limites

- Pas de protection mémoire : le programme utilisateur voit toute la mémoire.
- Un seul processeur, un seul programme. Pas de `fork` ni d'`execve` réels : le shell
  appelle les commandes comme des fonctions. `fork` n'est essayé que dans le noyau, sur ses tables.
- Disque et fichiers sont des tableaux en mémoire.
- « Format ELF / Mach-O » : seul l'en-tête est reconnu, rien n'est chargé.
- Les deux noyaux sont compilés en ELF avec GCC (le vrai XNU est en Mach-O) et démarrés
  par GRUB, sur PC avec BIOS. Pas essayé sur une vraie machine ni en UEFI.

## Arborescence

    commun/  matériel du PC, identique pour les deux (démarrage 64 bits, écran,
           port série, clavier, horloge, changement de contexte, shell)
  linux/  et  puredarwin/
      kern/    le noyau (modèle), un fichier par élément
      bin/     commandes : echo, cat, pwd, ls
      appels/  appels système vus par un programme, un par fichier
      autre/   en-têtes, verrou, communication, pilote, essai des appels

## Comparaison

| Élément | Fichier (des deux côtés) | Linux | PureDarwin (XNU) |
|---|---|---|---|
| Démarrage | `kern/demarrage.c` | une seule suite d'init, puis `/sbin/init` | Mach puis BSD, puis `launchd` |
| Entrée des appels | `kern/entree.S` | `syscall`, numéro simple | la classe dans rax choisit Mach ou BSD |
| Table des appels | `kern/appels_systeme.c` | une table, erreur = valeur négative | deux tables ; BSD signale l'erreur par la retenue |
| Interruptions | `kern/interruptions.c` | fonction attachée à une IRQ | filtre court puis fil de travail (IOKit) |
| Mémoire | `kern/memoire.c` | blocs de 2^n pages (buddy) | pages libres et cartes `vm_map` |
| Processus | `kern/processus.c` | une seule structure « tâche » | proc BSD + tâche et fils Mach |
| Ordonnanceur | `kern/ordonnanceur.c` | part équitable du temps | priorités entre fils |
| Signaux | `kern/signaux.c` | signaux directement | exceptions Mach, puis signaux BSD |
| Fichiers | `kern/fichiers.c` | VFS, `file_operations` | VFS BSD, arguments en structure |
| Tube | `kern/tube.c` | retour = nombre d'octets | retour = erreur, nombre à part |
| Clavier/terminal | `kern/clavier_terminal.c` | discipline de ligne N_TTY | files brute et canonique du tty BSD |
| Disque | `kern/disque.c` | requêtes `bio` | `buf` et `strategy` |
| Temps | `kern/temps.c` | tics (jiffies) | échéances absolues |
| Exécution | `kern/execution.c` | format ELF | format Mach-O et « fat » |
| Panique | `kern/panique.c` | `Kernel panic` | `panic(cpu N)` |
| Communication | `autre/ipc.c` | futex | messages et ports Mach |
| Pilotes | `autre/pilote.c` | enregistrement + sonde | IOKit : le pilote le mieux noté |

## Numéros d'appels (x86_64)

| Appel | Linux | XNU |
|---|---|---|
| exit | 231 (exit_group) | BSD 1 |
| fork | 57 | BSD 2 (enfant repéré par rdx) |
| read / write | 0 / 1 | BSD 3 / 4 |
| open / close | 2 / 3 | BSD 5 / 6 |
| wait4 | 61 | BSD 7 |
| getpid | 39 | BSD 20 |
| kill | 62 | BSD 37 |
| pipe | 22 | BSD 42 (résultat dans rax et rdx) |
| execve | 59 | BSD 59 |
| mmap | 9 | BSD 197 |
| identité de tâche | gettid 186 | trap Mach 28 (task_self) |
| lire un dossier | getdents64 217 | getdirentries64 344 |
| dossier courant | getcwd 79 | pas d'appel : fcntl 92 + F_GETPATH |

## Où regarder dans les vraies sources

Chemins dans `torvalds/linux` et `apple-oss-distributions/xnu` (branche par défaut,
présence vérifiée le 2026-12-26 ; `drivers/` cité comme dossier).

| Élément | Linux | XNU |
|---|---|---|
| Démarrage | init/main.c | osfmk/kern/startup.c, bsd/kern/bsd_init.c |
| Entrée des appels | arch/x86/entry/entry_64.S | osfmk/x86_64/idt64.s |
| Table des appels | arch/x86/entry/syscalls/syscall_64.tbl | bsd/kern/syscalls.master, osfmk/kern/syscall_sw.c |
| Interruptions | arch/x86/kernel/idt.c | osfmk/i386/trap.c |
| Mémoire | mm/page_alloc.c | osfmk/vm/vm_resident.c, osfmk/vm/vm_map.c |
| Processus | kernel/fork.c | bsd/kern/kern_fork.c, osfmk/kern/task.c |
| Ordonnanceur | kernel/sched/fair.c | osfmk/kern/sched_prim.c |
| Signaux | kernel/signal.c | bsd/kern/kern_sig.c |
| Fichiers | fs/read_write.c | bsd/kern/sys_generic.c, bsd/vfs/vfs_syscalls.c |
| Tube | fs/pipe.c | bsd/kern/sys_pipe.c |
| Clavier/terminal | drivers/tty/n_tty.c | bsd/kern/tty.c |
| Disque | block/blk-core.c | bsd/dev/memdev.c (disque en mémoire) |
| Temps | kernel/time/timer.c | osfmk/kern/timer_call.c |
| Exécution | fs/exec.c | bsd/kern/kern_exec.c |
| Panique | kernel/panic.c | osfmk/kern/debug.c |
| Communication | kernel/futex/syscalls.c | osfmk/ipc/mach_msg.c |
| Pilotes | (dossier drivers/) | iokit/Kernel/IOService.cpp |

## Vérifier

    ./verifier.sh

- Compilé avec `-Werror` : tous les fichiers `.c` et `.S`.
- Essayé sur les vrais noyaux Linux et XNU : `bin/` et `appels/` (XNU sur un Mac Intel avec macOS,
  Linux dans Docker).
- `kern/` et `autre/` : liés dans les ISO et exercés au démarrage (`essai_qemu.py`).
  Les essais sont courts : un cas par élément.
- **Non vérifié** : vraie machine, UEFI, système PureDarwin.
