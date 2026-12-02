#!/bin/bash
# Test: N concurrent fcc COMPILES on real prefix clones in /dev/shm (no fuse).
cd /home/memorai/k10d-firmware-c
export SOFTUNE=/home/memorai/k10d-re/softune DISPLAY=:0 WINEDEBUG=-all WINEDLLOVERRIDES="winemenubuilder.exe=d"
N=${1:-4}
SHM=/dev/shm/wptest; rm -rf "$SHM"; mkdir -p "$SHM"
echo "cloning $N prefixes to shm..."
for i in $(seq 1 "$N"); do cp -a cpu/out/wp_golden "$SHM/$i"; done
INC="-I Z:$(echo "$PWD" | sed 's|/|\\|g')\\cpu\\include"
mapfile -t FS < <(find cpu/src -name '*.c' | head -"$N")
cc1(){ local i="$1" f="$2"; local b; b=$(basename "$f" .c)
  export WINEPREFIX="$SHM/$i"
  local asm="/tmp/t_$b.asm"; rm -f "$asm"
  timeout 50 wine "$SOFTUNE/BIN/fcc911s.exe" -S -O1 -KSIZE -B -cpu MB91F128 $INC \
    -o "Z:$(echo "$asm" | sed 's|/|\\|g')" "Z:$(echo "$f" | sed 's|/|\\|g')" >/dev/null 2>&1
  if [ -s "$asm" ]; then echo "slot$i ok"; else echo "slot$i FAIL"; fi; rm -f "$asm"; }
export -f cc1; export SOFTUNE SHM INC
t0=$(date +%s)
for n in $(seq 0 $((N-1))); do printf '%s\t%s\n' "$((n+1))" "${FS[$n]}"; done \
  | xargs -P"$N" -d'\n' -I{} bash -c 'IFS=$'"'"'\t'"'"' read -r a b <<< "{}"; cc1 "$a" "$b"'
echo "elapsed $(( $(date +%s)-t0 ))s"
rm -rf "$SHM"
