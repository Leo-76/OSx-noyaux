# osx-noyaux, base POSIX-NOYAU-V1 ; make COTE=linux|puredarwin ; compilation croisee x86_64 (x86_64-elf-gcc, ou gcc sous Linux x86_64 avec CROSS=)
CROSS ?= x86_64-elf-
CC = $(CROSS)gcc
LD = $(CROSS)ld
OBJCOPY = $(CROSS)objcopy
COMMUN = -std=gnu11 -Os -ffreestanding -fno-pic -fno-pie -fno-stack-protector -mno-red-zone -fno-asynchronous-unwind-tables -fcf-protection=none -Wall -Wextra -Wno-unused-parameter -Iinclude -Isys/compat/$(COTE) -Ilib/libc/$(COTE)
KFLAGS = $(COMMUN) -mgeneral-regs-only -mcmodel=kernel -fno-tree-loop-distribute-patterns
UFLAGS = $(COMMUN) -mcmodel=small -ffunction-sections -fno-tree-loop-distribute-patterns
COTE ?= linux
B = build/$(COTE)
ENTETES = $(wildcard include/*.h include/sys/*.h lib/libc/$(COTE)/*.h sys/compat/$(COTE)/*.h)
PROGS = init sh boite essais newgrp planif essai_if essai_fp vi essai_vi essai_abi
KOBJ = $(addprefix $(B)/k/,boot.o trap.o main.o lib.o mm.o proc.o signal.o fs.o file.o tty.o exec.o syscall.o verrou.o menu.o temps.o select.o mmap.o fil.o ata.o disque.o entree.o appels_systeme.o binaires.o $(if $(filter puredarwin,$(COTE)),mach.o))

all: $(B)/noyau.elf

vpath %.c sys/kern sys/vm sys/fs sys/dev sys/compat/$(COTE)
vpath %.S sys/amd64
$(B)/k/%.o: %.c sys/sys/k.h sys/dev/claviers.h $(ENTETES) | $(B)/k
	$(CC) $(KFLAGS) -Isys/sys -Isys/dev -c $< -o $@
$(B)/k/%.o: %.S | $(B)/k
	$(CC) -c $< -o $@

# un dossier par commande : <dossier>/<nom>/<nom>.c
ENTETES_CMD = $(wildcard bin/*.h bin/*/*.h tests/*/*.h)
define REGLE_CMD
$$(B)/u/bin/$(1).o: $(2) $$(ENTETES) $$(ENTETES_CMD) | $$(B)/u
	$$(CC) $$(UFLAGS) -Ibin -c $$< -o $$@
endef
$(eval $(call REGLE_CMD,init,sbin/init/init.c))
$(foreach p,sh boite,$(eval $(call REGLE_CMD,$(p),bin/$(p)/$(p).c)))
$(foreach p,newgrp vi,$(eval $(call REGLE_CMD,$(p),usr.bin/$(p)/$(p).c)))
$(eval $(call REGLE_CMD,planif,usr.sbin/planif/planif.c))
$(foreach p,essais essai_if essai_fp essai_vi,$(eval $(call REGLE_CMD,$(p),tests/$(p)/$(p).c)))
$(eval $(call REGLE_CMD,essai_abi,tests/essai_abi/$(COTE)/essai_abi.c))

$(B)/u/retour.o: lib/libc/$(COTE)/retour.S | $(B)/u
	$(CC) -c $< -o $@
$(B)/u/%.o: lib/libc/%.c $(ENTETES) $(wildcard lib/libc/*.h) | $(B)/u
	$(CC) $(UFLAGS) -c $< -o $@
$(B)/u/%.o: lib/libm/%.c $(ENTETES) $(wildcard lib/libm/*.h) | $(B)/u
	$(CC) $(UFLAGS) -c $< -o $@
$(B)/u/crt0.o: lib/libc/crt0.S | $(B)/u
	$(CC) -c $< -o $@
$(B)/u/setjmp.o: lib/libc/setjmp.S | $(B)/u
	$(CC) -c $< -o $@
# la bibliotheque, dans l'ordre de l'edition des liens
LIBC = base flux complements fils synchro regex spawn divers larges messages relatifs nombres terminfo curses
LIBOBJS = $(addprefix $(B)/u/,$(addsuffix .o,$(LIBC) libm libm_env libm_complexe setjmp retour))
$(B)/bin/%: $(B)/u/crt0.o $(B)/u/bin/%.o $(LIBOBJS) lib/libc/user.ld | $(B)/bin
	$(LD) -static -s --gc-sections -z max-page-size=0x1000 -T lib/libc/user.ld -o $@ $(filter %.o,$^)

# les programmes sont incorpores au noyau, qui les installe dans /bin au demarrage
$(B)/k/binaires.o: $(addprefix $(B)/bin/,$(PROGS)) | $(B)/k
	{ echo '.section .rodata'; for p in $(PROGS); do printf '.balign 16\nd_%s: .incbin "$(B)/bin/%s"\nf_%s:\nn_%s: .asciz "%s"\n' $$p $$p $$p $$p $$p; done; \
	  printf '.balign 8\n.global binaires\nbinaires:\n'; for p in $(PROGS); do echo ".quad n_$$p, d_$$p, f_$$p"; done; echo '.quad 0, 0, 0'; } > $(B)/k/binaires.S
	$(CC) -c $(B)/k/binaires.S -o $@

$(B)/noyau64.elf: $(KOBJ) sys/amd64/linker.ld
	$(LD) -z max-page-size=0x1000 -T sys/amd64/linker.ld -o $@ $(KOBJ)
# Multiboot 1 exige une enveloppe ELF 32 bits
$(B)/noyau.elf: $(B)/noyau64.elf
	$(OBJCOPY) -O elf32-i386 $< $@

$(B)/k $(B)/u $(B)/bin:
	mkdir -p $@ $(B)/u/bin

iso:
	sh release/construire.sh
clean:
	rm -rf build
.PHONY: all iso clean
.PRECIOUS: $(B)/u/bin/%.o $(B)/u/%.o
