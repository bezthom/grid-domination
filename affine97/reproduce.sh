#!/bin/sh
# From this directory run sh reproduce.sh
set -eu
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
g++ -std=c++17 -O3 search.cpp -o "$out/search"
"$out/search" > "$out/search.txt"
diff -u search.txt "$out/search.txt"
python3 audit.py > "$out/audit.txt"
diff -u audit.txt "$out/audit.txt"
python3 verify.py
