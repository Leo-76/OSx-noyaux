# osx-noyaux

Deux petits noyaux jouets, un fichier par élément, pour comparer l'organisation « à la Linux »
(`linux/`) et « à la XNU » (`puredarwin/`).

**Exercice personnel : ce ne sont ni Linux ni PureDarwin, sans aucun lien avec Apple ni Linux.**

    ./construire.sh       # fabrique build/osx.iso (Docker)
    ./essai_qemu.py       # démarre les deux entrées (QEMU)

Le CD démarre avec GRUB (logiciel tiers, licence GPL).

Licence MIT (fichier `LICENSE`).
