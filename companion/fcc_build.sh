#!/bin/bash
# fcc_build.sh -- compile every companion/src/*.c with the SOFTUNE FR toolchain (fcc911s -> FASM911S)
# into companion/out/obj/*.obj. Compile phase only; linking comes later.
#
#   SOFTUNE=/path/to/softune bash companion/fcc_build.sh
#
# The companion is an MB91360-series part (FR30 core): -cpu MB91F362. Same options as the main
# build otherwise (see cpu/build.sh for why -KLONGADDRESS, the per-slot wine prefixes, and the
# low-parallelism retry exist). fcc ships no <stdint.h>; cpu/include provides it, searched AFTER
# companion/include so the companion's own funcs.h/globals.h/structs.h win.
set -u
: "${SOFTUNE:?set SOFTUNE to the dir containing BIN/fcc911s.exe}"
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT="$(dirname "$HERE")"
: "${XDG_RUNTIME_DIR:=/tmp/xdg-$(id -u)}"; mkdir -p "$XDG_RUNTIME_DIR" && chmod 700 "$XDG_RUNTIME_DIR"; export XDG_RUNTIME_DIR
CPU=MB91F362; COPT=${COPT:--O1 -KSIZE -B -KLONGADDRESS}
J=${J:-$(( $(nproc) / 2 ))}; [ "$J" -lt 1 ] && J=1; [ "$J" -gt 24 ] && J=24
OUT="${COMPANION_OUT:-$HERE/out}"; OBJ="$OUT/obj"; mkdir -p "$OBJ"   # COMPANION_OUT: build elsewhere (e.g. other COPT)
ERRS="$OUT/compile_errors.txt"; : > "$ERRS"
w(){ echo "Z:${1//\//\\}"; }
INC="-I $(w "$HERE/include") -I $(w "$ROOT/cpu/include")"
# an object is current if newer than its .c and complete (FASM ends it with the 0xfa terminator). Header edits
# are handled as in cpu/build.sh: scripts/header_deps.py touches exactly the sources that use a header symbol
# whose declaration changed (a prototype, a global's width or volatility), so those -- and only those -- rebuild.
fresh(){ [ -s "$2" ] && [ "$2" -nt "$1" ] && [ "$(tail -c1 "$2" | od -An -tx1 | tr -d ' \n')" = "fa" ]; }
export SOFTUNE CPU COPT INC OBJ ERRS ROOT
export -f w fresh

one(){ local f="$1" b; b=$(basename "$f" .c)
  local asm="$OBJ/$b.asm" obj="$OBJ/$b.obj" d cerr rc
  fresh "$f" "$obj" && return 0
  cerr=$(bash "$ROOT/scripts/sfwine.sh" --out "$asm" --asm -- "$SOFTUNE/BIN/fcc911s.exe" -S $COPT -cpu $CPU $INC -o "$(w "$asm")" "$(w "$f")" 2>&1); rc=$?
  if [ $rc -ne 0 ]; then
    # a real SOFTUNE diagnostic has the form E####<letter>: ; anything else is wine contention (retried)
    if echo "$cerr" | grep -qE 'E[0-9]{4}[A-Z]:'; then
      { echo "=== $b"; echo "$cerr" | grep -E '\*\*\*.*E[0-9]{4}[A-Z]:' | head -5; } >> "$ERRS"
    fi
    return 1
  fi
  d=$(mktemp -d "$OBJ/.fasm.XXXXXX")   # FASM writes scratch files beside its output: isolate them
  if timeout -k 5 90 bash "$ROOT/scripts/sfwine.sh" --out "$d/x.obj" --obj -- "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "$(w "$d/x.obj")" "$(w "$asm")" >/dev/null 2>&1; then
    mv "$d/x.obj" "$obj"; rm -rf "$d"; return 0
  fi
  rm -rf "$d"; return 1
}
export -f one
runone(){ WINEPREFIX="$POOL/$1" WINEDLLOVERRIDES="winemenubuilder.exe=d" one "$2"; }
export -f runone

GOLDEN="$ROOT/cpu/out/wp_golden"; POOL="/dev/shm/k10d_comp_wp.$$"; export POOL
[ -d "$GOLDEN/drive_c" ] || { echo "no golden wine prefix at $GOLDEN (run cpu/build.sh once)"; exit 1; }
teardown(){
  for p in $(ps -eo pid,comm | awk '/wineserver/{print $1}'); do
    grep -qzae "WINEPREFIX=$POOL" "/proc/$p/environ" 2>/dev/null && kill -9 "$p" 2>/dev/null
  done
  sleep 1; rm -rf "$POOL"; }
trap teardown EXIT
mkdir -p "$POOL"
for i in $(seq 1 "$J"); do
  cp -a "$GOLDEN" "$POOL/$i"
  WINEPREFIX="$POOL/$i" WINEDEBUG=-all WINEDLLOVERRIDES="winemenubuilder.exe=d" wine cmd /c exit >/dev/null 2>&1
done

K10D_TREE=companion python3 "$ROOT/scripts/header_deps.py" invalidate || { echo "header_deps.py FAILED"; exit 1; }
N=$(find "$HERE/src" -name '*.c' | wc -l)
echo "[1] compile $N companion files (J=$J, -cpu $CPU)"
find "$HERE/src" -name '*.c' | parallel -j"$J" --line-buffer runone {%} {} >/dev/null 2>&1
for pass in 1 2; do
  miss=$(find "$HERE/src" -name '*.c' | while read -r f; do b=$(basename "$f" .c); fresh "$f" "$OBJ/$b.obj" || echo "$f"; done)
  [ -z "$miss" ] && break
  : > "$ERRS"
  echo "   retry pass $pass: $(echo "$miss" | wc -l) without an obj (J=2)"
  echo "$miss" | parallel -j2 runone {%} {} >/dev/null 2>&1
done
ok=$(find "$HERE/src" -name '*.c' | while read -r f; do b=$(basename "$f" .c); fresh "$f" "$OBJ/$b.obj" && echo x; done | wc -l)
nerr=$(grep -c '^===' "$ERRS")
# record the headers only after a clean compile phase, so a failed build re-invalidates next time
[ "$nerr" = 0 ] && K10D_TREE=companion python3 "$ROOT/scripts/header_deps.py" snapshot
echo "compiled: $ok / $N   real fcc errors: $nerr (see $ERRS)"
