#!/bin/sh
# Construit les deux noyaux puis build/osx.iso (CD BIOS, menu GRUB à deux entrées).
# Il faut x86_64-elf-gcc (ou gcc sous Linux, avec CROSS=) et Docker pour GRUB.
set -eu
cd "$(dirname "$0")/.."
for n in linux puredarwin; do make -s COTE=$n ${CROSS+CROSS=$CROSS}; done
rm -rf build/cd && mkdir -p build/cd/boot/grub
cp build/linux/noyau.elf build/cd/boot/linux
cp build/puredarwin/noyau.elf build/cd/boot/puredarwin
cat > build/cd/boot/grub/grub.cfg <<FIN
set timeout=15
set default=0
menuentry "Noyau a la facon de Linux" {
    multiboot /boot/linux
    set gfxpayload=text
}
menuentry "Noyau a la facon de XNU / PureDarwin" {
    multiboot /boot/puredarwin
    set gfxpayload=text
}
FIN
[ -n "${IMAGE-}" ] || { IMAGE=osx-noyaux-outils; docker build -q --platform linux/amd64 -t $IMAGE - < release/Dockerfile >/dev/null; }
docker run --rm --platform linux/amd64 -v "$PWD/build:/b" "$IMAGE" \
    grub-mkrescue -o /b/osx.iso /b/cd >/dev/null 2>&1
ls -l build/osx.iso
