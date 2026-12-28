# osx-noyaux

Deux noyaux d'apprentissage, « à la Linux » et « à la XNU ». Ni Linux, ni PureDarwin, sans lien avec Apple.
Essayé sous QEMU seulement.

    make iso          # build/osx.iso (x86_64-elf-gcc + Docker)
    ./tests/tout.sh   # essais

## Arborescence

    sys/              noyau ; compat/ : ce qui diffère (linux, puredarwin)
    include/ lib/     en-têtes, bibliothèques
    bin/ sbin/ usr.bin/ usr.sbin/    commandes
    release/ tests/   fabrication du CD, essais

Base : [POSIX-NOYAU-V1](https://github.com/Leo-76/POSIX-NOYAU-V1). Licence MIT ([LICENSE](LICENSE)).
