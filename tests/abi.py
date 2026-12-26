#!/usr/bin/env python3
"""Lance essai_abi (la convention d'appel propre à chaque côté). Usage : --iso build/osx.iso"""
import os, select, subprocess, sys, time
q = subprocess.Popen(["qemu-system-x86_64", "-m", "128", "-cdrom", sys.argv[2], "-boot", "d",
                      "-nographic", "-no-reboot"], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
j = b""
def jusqu_a(motif, delai=60):
    global j
    fin = time.time() + delai
    while time.time() < fin and motif not in j:
        if select.select([q.stdout], [], [], 0.2)[0]:
            j += os.read(q.stdout.fileno(), 4096)
    return motif in j
ok = jusqu_a(b"/# ")
q.stdin.write(b"essai_abi; echo fini-$?\n"); q.stdin.flush()
ok = ok and jusqu_a(b"fini-0")
q.kill()
print(j.decode(errors="replace").replace("\r", "").split("essai_abi; echo fini-$?")[-1])
sys.exit(0 if ok and b"ECHEC" not in j else 1)
