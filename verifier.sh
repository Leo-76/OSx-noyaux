#!/bin/sh
# Vérifie la syntaxe de tout, puis essaie bin/ et appels/ sur un vrai noyau.
# XNU : sur un Mac Intel. Linux : avec Docker (IMAGE doit contenir gcc).
set -eu
cd "$(dirname "$0")"
T=$(mktemp -d)
CF="-Wall -Wextra -Werror -ffreestanding -c"

for f in linux/*/*.c linux/kern/*.S; do
    clang -target x86_64-linux-gnu $CF "$f" -o "$T/o"
done
for f in puredarwin/*/*.c puredarwin/kern/*.S; do
    clang -arch x86_64 $CF "$f" -o "$T/o"
done
echo "compilation : ok"

echo "--- XNU (ce Mac) ---"
for c in echo cat pwd ls; do clang -arch x86_64 -Wall puredarwin/bin/$c.c -o "$T/$c"; done
"$T/echo" bonjour XNU
"$T/cat" README.md | cmp - README.md && echo "cat : ok"
[ "$("$T/pwd")" = "$(pwd -P)" ] && echo "pwd : ok"
"$T/ls"
clang -arch x86_64 -Wall puredarwin/autre/essai_appels.c puredarwin/appels/*.c -o "$T/essai"
"$T/essai"

echo "--- Linux (Docker) ---"
docker run --rm --platform linux/amd64 -v "$PWD:/src:ro" -w /src "${IMAGE:-posix-noyau-outils}" sh -euc '
  for c in echo cat pwd ls; do gcc -static -Wall linux/bin/$c.c -o /tmp/$c; done
  /tmp/echo bonjour Linux
  /tmp/cat README.md | cmp - README.md && echo "cat : ok"
  [ "$(/tmp/pwd)" = /src ] && echo "pwd : ok"
  /tmp/ls
  gcc -static -Wall linux/autre/essai_appels.c linux/appels/*.c -o /tmp/essai
  /tmp/essai'
rm -rf "$T"
