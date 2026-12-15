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
# reap pools of builds that died before their trap ran (k10d_comp_wp.<pid>, pid gone): ~1.7G of tmpfs per slot
for d in /dev/shm/k10d_comp_wp.*; do [ -d "$d" ] || continue; opid=${d##*.}; kill -0 "$opid" 2>/dev/null || rm -rf "$d"; done
# with aggregation only the RAM flasher compiles per file: a few prefixes are plenty (each clone is ~1.7G of tmpfs)
[ "${AGG:-1}" = 1 ] && [ "$J" -gt 4 ] && J=4
mkdir -p "$POOL"
for i in $(seq 1 "$J"); do
  cp -a "$GOLDEN" "$POOL/$i"
  WINEPREFIX="$POOL/$i" WINEDEBUG=-all WINEDLLOVERRIDES="winemenubuilder.exe=d" wine cmd /c exit >/dev/null 2>&1
done

K10D_TREE=companion python3 "$ROOT/scripts/header_deps.py" invalidate || { echo "header_deps.py FAILED"; exit 1; }
# AGG=1 (default): build-time aggregation -- the companion's code is ONE chunk, so it compiles as one generated
# aggregate (scripts/gen_aggregates.py: every member #included in stock-address order) and every call between members is
# same-file, which the assembler shortens (CALL32 8 bytes -> CALL 2). Only the RAM flasher (997_ram_flasher, linked
# on its own) is still compiled per file. AGG=0: the old one-object-per-function build.
AGG=${AGG:-1}; UNIT="$OUT/agg"; export UNIT
if [ "$AGG" = 1 ]; then SRCS=$(find "$HERE/src/997_ram_flasher" -name '*.c'); else SRCS=$(find "$HERE/src" -name '*.c'); fi
N=$(echo "$SRCS" | grep -c .)
echo "[1] compile $N companion files one by one (J=$J, -cpu $CPU)"
echo "$SRCS" | parallel -j"$J" --line-buffer runone {%} {} >/dev/null 2>&1
for pass in 1 2; do
  miss=$(echo "$SRCS" | while read -r f; do b=$(basename "$f" .c); fresh "$f" "$OBJ/$b.obj" || echo "$f"; done)
  [ -z "$miss" ] && break
  : > "$ERRS"
  echo "   retry pass $pass: $(echo "$miss" | wc -l) without an obj (J=2)"
  echo "$miss" | parallel -j2 runone {%} {} >/dev/null 2>&1
done
ok=$(echo "$SRCS" | while read -r f; do b=$(basename "$f" .c); fresh "$f" "$OBJ/$b.obj" && echo x; done | wc -l)
if [ "$AGG" = 1 ]; then
  mkdir -p "$UNIT"
  python3 "$ROOT/scripts/gen_aggregates.py" companion "$UNIT" --group whole --exclude 997_ram_flasher > "$UNIT/units.txt" || { echo "gen_aggregates.py FAILED"; exit 1; }
  # an aggregate's object is fresh only if it is newer than its generated file AND every member (header_deps.py above
  # touched every member that uses a changed header symbol, so header edits arrive the same way)
  unit_fresh(){ local u="$1" m; fresh "$UNIT/$u.c" "$UNIT/$u.obj" || return 1
    while read -r m; do [ "$UNIT/$u.obj" -nt "$m" ] || return 1; done < "$UNIT/$u.members"; return 0; }
  while read -r u n; do
    unit_fresh "$u" && { echo "   aggregate $u ($n members): up to date"; continue; }
    echo "   aggregate $u ($n members): compiling"
    rm -f "$UNIT/$u.obj"
    # a failure without an E####X: diagnostic is wine flakiness (loader timeouts), not the C: retry it
    for try in 1 2 3; do
      cerr=$(WINEPREFIX="$POOL/$(( (try - 1) % J + 1 ))" bash "$ROOT/scripts/sfwine.sh" --out "$UNIT/$u.asm" --asm -- "$SOFTUNE/BIN/fcc911s.exe" -S $COPT -cpu $CPU $INC -o "$(w "$UNIT/$u.asm")" "$(w "$UNIT/$u.c")" 2>&1); rc=$?
      [ $rc -eq 0 ] && break
      echo "$cerr" | grep -qE 'E[0-9]{4}[A-Z]:' && break
      echo "   aggregate $u: compile attempt $try failed without a diagnostic: $(echo "$cerr" | tail -2 | tr '\n' ' ')"
    done
    if [ $rc -ne 0 ]; then { echo "=== aggregate $u"; echo "$cerr" | grep -E 'E[0-9]{4}[A-Z]:' | head -20; echo "$cerr" | grep -qE 'E[0-9]{4}[A-Z]:' || echo "$cerr" | tail -5; } >> "$ERRS"; continue; fi
    d=$(mktemp -d "$UNIT/.fasm.XXXXXX")
    if WINEPREFIX="$POOL/1" timeout -k 5 600 bash "$ROOT/scripts/sfwine.sh" --out "$d/x.obj" --obj -- "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "$(w "$d/x.obj")" "$(w "$UNIT/$u.asm")" >/dev/null 2>&1; then
      mv "$d/x.obj" "$UNIT/$u.obj"
    else echo "=== aggregate $u: FASM failed" >> "$ERRS"; fi
    rm -rf "$d"
  done < <(grep -v '^$' "$UNIT/units.txt")
fi
nerr=$(grep -c '^===' "$ERRS")
# record the headers only after a clean compile phase, so a failed build re-invalidates next time
[ "$nerr" = 0 ] && K10D_TREE=companion python3 "$ROOT/scripts/header_deps.py" snapshot
echo "compiled: $ok / $N per-file$( [ "$AGG" = 1 ] && echo ", aggregates: $(ls "$UNIT"/*.obj 2>/dev/null | wc -l) / $(grep -c . "$UNIT/units.txt")")   real fcc errors: $nerr (see $ERRS)"
