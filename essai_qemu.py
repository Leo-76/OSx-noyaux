#!/usr/bin/env python3
"""Démarre chaque entrée du CD dans QEMU, tape des commandes sur le port série, vérifie."""
import subprocess, sys, time, os, socket, tempfile
os.chdir(os.path.dirname(os.path.abspath(__file__)))
echecs = 0
for rang, nom in enumerate(("linux", "puredarwin")):
    prise = os.path.join(tempfile.mkdtemp(), "moniteur")
    q = subprocess.Popen(
        ["qemu-system-x86_64", "-cdrom", "build/osx.iso", "-display", "none",
         "-serial", "stdio", "-monitor", f"unix:{prise},server,nowait", "-no-reboot", "-m", "128"],
        stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    os.set_blocking(q.stdout.fileno(), False)
    recu = b""
    def attendre(motif, limite=60):
        global recu
        fin = time.time() + limite
        while motif not in recu and time.time() < fin:
            recu += q.stdout.read() or b""
            time.sleep(0.05)
        return motif in recu
    # Menu GRUB : descendre jusqu'à l'entrée voulue puis Entrée.
    time.sleep(5)
    moniteur = socket.socket(socket.AF_UNIX)
    moniteur.connect(prise)
    for touche in ["down"] * rang + ["ret"]:
        moniteur.sendall(f"sendkey {touche}\n".encode())
        time.sleep(0.5)
    pret = attendre(b"$ ")
    for c in ["aide", "echo bonjour", "ls", "cat bonjour.txt", "pwd", "id",
              "cat absent", "panique"]:
        if not pret:
            break
        avant = recu.count(b"$ ")
        for o in (c + "\r").encode():
            q.stdin.write(bytes([o])); q.stdin.flush(); time.sleep(0.02)
        fin = time.time() + 10
        while recu.count(b"$ ") <= avant and b"panic" not in recu.lower()[-80:] and time.time() < fin:
            recu += q.stdout.read() or b""
            time.sleep(0.05)
    time.sleep(0.5)
    recu += q.stdout.read() or b""
    q.kill()
    texte = recu.decode(errors="replace").replace("\r", "")
    texte = texte[texte.find("Noyau facon"):]
    print(f"===== {nom} =====\n{texte}")
    voulu = ["\nbonjour\n", "bonjour.txt\nLISEZMOI", "Bonjour depuis", "\n/\n",
             "cat : erreur", "faute du processeur"]
    manque = [v for v in voulu if v not in texte]
    if manque or "ECHEC" in texte:
        print("ECHEC", nom, manque); echecs += 1
    else:
        print("RESULTAT ok", nom)
sys.exit(echecs)
