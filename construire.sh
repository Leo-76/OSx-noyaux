#!/bin/sh
# Construit build/osx.iso, un CD BIOS à menu (GCC + GRUB, dans Docker).
set -eu
cd "$(dirname "$0")"
mkdir -p build
IMAGE="${IMAGE:-osx-noyaux-outils}"
docker image inspect "$IMAGE" >/dev/null 2>&1 || docker build --platform linux/amd64 -t "$IMAGE" - < Dockerfile
docker run --rm --platform linux/amd64 -v "$PWD:/src:ro" -v "$PWD/build:/out" -w /src \
    "$IMAGE" sh -euc '
CF="-ffreestanding -fno-pic -fno-pie -fno-stack-protector -fcf-protection=none \
    -mno-red-zone -mgeneral-regs-only -fno-asynchronous-unwind-tables \
    -fno-tree-loop-distribute-patterns -O1 -Wall -Wextra -c"
for n in linux puredarwin; do
    d=/tmp/$n; mkdir -p $d /tmp/iso/boot/grub
    D=; [ $n = puredarwin ] && D=-DXNU
    for f in commun/*.c commun/*.S $n/kern/*.c $n/kern/*.S \
             $n/autre/verrou.c $n/autre/ipc.c $n/autre/pilote.c; do
        o=$d/$(echo $f | tr / _).o
        gcc $CF $D -I$n/autre "$f" -o $o
    done
    for p in echo cat pwd ls; do
        gcc $CF -I$n/autre -Dmain=prog_$p $n/bin/$p.c -o $d/bin_$p.o
    done
    ld -nostdlib -z max-page-size=4096 -T commun/noyau.ld $d/*.o -o /tmp/iso/boot/$n
done
cat > /tmp/iso/boot/grub/grub.cfg <<FIN
set timeout=15
set default=0
menuentry "Noyau a la facon de Linux (exercice)" { multiboot /boot/linux }
menuentry "Noyau a la facon de XNU / PureDarwin (exercice)" { multiboot /boot/puredarwin }
FIN
grub-mkrescue -o /out/osx.iso /tmp/iso >/dev/null 2>&1
echo build/osx.iso'
