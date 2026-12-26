#!/bin/sh
# Tous les essais sur les deux entrées de build/osx.iso ; journaux dans build/essais/.
cd "$(dirname "$0")/.."
mkdir -p build/essais
for e in linux puredarwin; do
    for t in essais shell systeme disque abi clavier sans_serie; do
        case $t in
            clavier) a="" ;;
            sans_serie) a="build/osx.iso" ;;
            *) a="--iso build/osx.iso" ;;
        esac
        python3 tests/sur_cd.py $e tests/$t.py $a > build/essais/$e-$t.log 2>&1
        echo "$e $t code=$? $(grep -cE '^OK ' build/essais/$e-$t.log) OK $(grep -cE '^ECHEC' build/essais/$e-$t.log) ECHEC"
    done
done
