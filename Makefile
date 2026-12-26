# osx-noyaux, base POSIX-NOYAU-V1 ; make COTE=linux|puredarwin ; compilation croisee x86_64 (x86_64-elf-gcc, ou gcc sous Linux x86_64 avec CROSS=)
CROSS ?= x86_64-elf-
CC = $(CROSS)gcc
LD = $(CROSS)ld
OBJCOPY = $(CROSS)objcopy
COMMUN = -std=gnu11 -Os -ffreestanding -fno-pic -fno-pie -fno-stack-protector -mno-red-zone -fno-asynchronous-unwind-tables -fcf-protection=none -Wall -Wextra -Wno-unused-parameter -Icommun/include -I$(COTE)/autre -I$(COTE)/appels
KFLAGS = $(COMMUN) -mgeneral-regs-only -mcmodel=kernel -fno-tree-loop-distribute-patterns
UFLAGS = $(COMMUN) -mcmodel=small -ffunction-sections -fno-tree-loop-distribute-patterns -Icommun/user/include
COTE ?= linux
B = build/$(COTE)
ENTETES = $(wildcard commun/user/include/*.h commun/user/include/sys/*.h) commun/include/abi.h $(wildcard $(COTE)/appels/*.h $(COTE)/autre/*.h)
PROGS = init sh boite essais newgrp planif essai_if essai_fp vi essai_vi essai_abi
KOBJ = $(addprefix $(B)/k/,boot.o trap.o main.o lib.o mm.o proc.o signal.o fs.o file.o tty.o exec.o syscall.o verrou.o menu.o temps.o select.o mmap.o fil.o ata.o disque.o entree.o appels_systeme.o binaires.o $(if $(filter puredarwin,$(COTE)),mach.o))

all: $(B)/noyau.elf

$(B)/k/%.o: commun/noyau/%.c commun/noyau/k.h commun/noyau/claviers.h $(ENTETES) | $(B)/k
	$(CC) $(KFLAGS) -c $< -o $@
$(B)/k/%.o: commun/noyau/%.S | $(B)/k
	$(CC) -c $< -o $@
$(B)/k/%.o: $(COTE)/kern/%.c commun/noyau/k.h $(ENTETES) | $(B)/k
	$(CC) $(KFLAGS) -Icommun/noyau -c $< -o $@
# la regle de user/bin en premier : le make 3.81 de macOS prend la premiere qui convient
$(B)/u/bin/essai_abi.o: $(COTE)/bin/essai_abi.c $(ENTETES) | $(B)/u
	$(CC) $(UFLAGS) -c $< -o $@
$(B)/u/retour.o: $(COTE)/appels/retour.S | $(B)/u
	$(CC) -c $< -o $@
$(B)/u/bin/%.o: commun/user/bin/%.c $(ENTETES) $(wildcard commun/user/bin/*.h) | $(B)/u
	$(CC) $(UFLAGS) -c $< -o $@
$(B)/u/%.o: commun/user/%.c $(ENTETES) | $(B)/u
	$(CC) $(UFLAGS) -c $< -o $@
$(B)/u/crt0.o: commun/user/crt0.S | $(B)/u
	$(CC) -c $< -o $@
$(B)/u/setjmp.o: commun/user/setjmp.S | $(B)/u
	$(CC) -c $< -o $@
$(B)/bin/%: $(B)/u/crt0.o $(B)/u/bin/%.o $(B)/u/libc.o $(B)/u/libc2.o $(B)/u/libc3.o $(B)/u/libc4.o $(B)/u/libc5.o $(B)/u/libc6.o $(B)/u/libc7.o $(B)/u/libc8.o $(B)/u/libc9.o $(B)/u/libc10.o $(B)/u/libc11.o $(B)/u/libc12.o $(B)/u/libc13.o $(B)/u/libc14.o $(B)/u/libm.o $(B)/u/libm_env.o $(B)/u/libm_complexe.o $(B)/u/setjmp.o $(B)/u/retour.o commun/user/user.ld | $(B)/bin
	$(LD) -static -s --gc-sections -z max-page-size=0x1000 -T commun/user/user.ld -o $@ $(filter %.o,$^)

# les programmes sont incorpores au noyau, qui les installe dans /bin au demarrage
$(B)/k/binaires.o: $(addprefix $(B)/bin/,$(PROGS)) | $(B)/k
	{ echo '.section .rodata'; for p in $(PROGS); do printf '.balign 16\nd_%s: .incbin "$(B)/bin/%s"\nf_%s:\nn_%s: .asciz "%s"\n' $$p $$p $$p $$p $$p; done; \
	  printf '.balign 8\n.global binaires\nbinaires:\n'; for p in $(PROGS); do echo ".quad n_$$p, d_$$p, f_$$p"; done; echo '.quad 0, 0, 0'; } > $(B)/k/binaires.S
	$(CC) -c $(B)/k/binaires.S -o $@

$(B)/noyau64.elf: $(KOBJ) commun/noyau/linker.ld
	$(LD) -z max-page-size=0x1000 -T commun/noyau/linker.ld -o $@ $(KOBJ)
# Multiboot 1 exige une enveloppe ELF 32 bits
$(B)/noyau.elf: $(B)/noyau64.elf
	$(OBJCOPY) -O elf32-i386 $< $@

$(B)/k $(B)/u $(B)/bin:
	mkdir -p $@ $(B)/u/bin

iso:
	sh construire.sh
clean:
	rm -rf build
.PHONY: all iso clean
.PRECIOUS: $(B)/u/bin/%.o $(B)/u/%.o
