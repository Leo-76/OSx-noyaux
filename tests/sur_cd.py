#!/usr/bin/env python3
"""Lance un essai de V1, sans le modifier, sur une entrée du CD à menu.
Usage : python3 tests/sur_cd.py linux|puredarwin tests/essais.py [--iso build/osx.iso]
On ajoute un moniteur QEMU pour choisir l'entrée dans le menu GRUB."""
import os, runpy, socket, subprocess, sys, tempfile, threading, time

entree, essai = sys.argv[1], sys.argv[2]
rang = {"linux": 0, "puredarwin": 1}[entree]
Popen = subprocess.Popen


def choisir(prise, processus):
    time.sleep(float(os.environ.get("ATTENTE_GRUB", "5")))
    if processus.poll() is not None:
        return
    s = socket.socket(socket.AF_UNIX)
    s.connect(prise)
    for touche in ["down"] * rang + ["ret"]:
        s.sendall(f"sendkey {touche}\n".encode())
        time.sleep(0.5)
    time.sleep(0.5)
    s.close()


def popen(cmd, *a, **k):
    if not (isinstance(cmd, list) and cmd[0].startswith("qemu") and "-cdrom" in cmd):
        return Popen(cmd, *a, **k)
    cmd = [c.replace("posix-noyau.iso", "osx.iso") for c in cmd]      # nom écrit dans V1
    prise = os.path.join(tempfile.mkdtemp(), "m")
    if "-monitor" in cmd and cmd[cmd.index("-monitor") + 1] == "none":
        del cmd[cmd.index("-monitor"):cmd.index("-monitor") + 2]
    p = Popen(cmd + ["-monitor", f"unix:{prise},server,nowait"], *a, **k)
    threading.Thread(target=choisir, args=(prise, p), daemon=True).start()
    return p


subprocess.Popen = popen
sys.argv = [essai] + sys.argv[3:]
sys.path.insert(0, os.path.dirname(os.path.abspath(essai)))
runpy.run_path(essai, run_name="__main__")
