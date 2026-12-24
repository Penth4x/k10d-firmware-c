#!/bin/bash
# link.sh -- link the recompiled companion (after fcc_build.sh) and build its images.
#
#   SOFTUNE=/path/to/softune FW131=/path/to/FWDC162B.BIN bash companion/link.sh
#   -> companion/out/companion.abs + .map, companion/out/candidate_FWDC162B.BIN (stock main firmware;
#      companion partition with our vector table), companion/out/companion_xrom.bin (all our code)
#
# Run it in qemu-frn with FRN_COMPANION_XROM=companion/out/companion_xrom.bin and the candidate image.
# Layout: INTVECT (the vector table, from src/000_recovered/companion_vectors.c) at 0xffc00 where stock
# keeps it; CODE (and the CONST that follows it) from 0x100000, the emulator-only XROM.
set -u
: "${SOFTUNE:?set SOFTUNE to the dir containing BIN/FLNK911S.EXE}"
: "${FW131:=/home/memorai/k10d-re/FWDC162B.BIN}"
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT="$(dirname "$HERE")"
: "${XDG_RUNTIME_DIR:=/tmp/xdg-$(id -u)}"; mkdir -p "$XDG_RUNTIME_DIR" && chmod 700 "$XDG_RUNTIME_DIR"; export XDG_RUNTIME_DIR
export WINEPREFIX="${WINEPREFIX:-$ROOT/cpu/out/wp_golden}" WINEDEBUG=-all
CPU=MB91F362; OUT="$HERE/out"; OBJ="$OUT/obj"
w(){ echo "Z:${1//\//\\}"; }

for a in crt0 syms; do
  d=$(mktemp -d "$OBJ/.fasm.XXXXXX")
  bash "$ROOT/scripts/sfwine.sh" --out "$d/x.obj" --obj -- "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "$(w "$d/x.obj")" "$(w "$HERE/gen/$a.asm")" > "$OUT/asm_$a.log" 2>&1 \
    && mv "$d/x.obj" "$OBJ/_gen_$a.obj" || { echo "ASSEMBLE FAILED: gen/$a.asm"; cat "$OUT/asm_$a.log" | head; rm -rf "$d"; exit 1; }
  rm -rf "$d"
done

# AGG=1 (default, as fcc_build.sh): the companion's code links from its generated aggregates (out/agg/*.obj), never
# from per-function objects (out/obj holds stale ones from AGG=0 builds; linking both would double-define)
AGG=${AGG:-1}; UNIT="$OUT/agg"
if [ "$AGG" = 1 ]; then
  n_u=$(grep -c . "$UNIT/units.txt" 2>/dev/null); n_o=$(ls "$UNIT"/*.obj 2>/dev/null | wc -l)
  [ -n "$n_u" ] && [ "$n_u" = "$n_o" ] || { echo "only $n_o of ${n_u:-?} aggregates have objects: run fcc_build.sh first"; exit 1; }
  for u in $(cut -d' ' -f1 "$UNIT/units.txt"); do [ "$UNIT/$u.obj" -nt "$UNIT/$u.c" ] || { echo "aggregate $u: object older than its source"; exit 1; }; done
  CODEOBJS=$(ls "$UNIT"/*.obj; ls "$OBJ"/_gen_*.obj)
else
  n_c=$(find "$HERE/src" -name '*.c' | wc -l)
  n_o=$(find "$HERE/src" -name '*.c' | while read -r f; do b=$(basename "$f" .c); [ -s "$OBJ/$b.obj" ] && echo x; done | wc -l)
  [ "$n_c" = "$n_o" ] || { echo "only $n_o of $n_c sources have objects: run fcc_build.sh first"; exit 1; }
  CODEOBJS=$(ls "$OBJ"/*.obj)
fi

# the RAM flasher (src/ram_flasher) is a separate program: linked on its own to RUN at FLASHER_RUN
# (include/ram_flasher.h), its entry ram_flasher_main first, and stored at FLASHER_LOAD by companion_image.py
FLASHER=$(ls "$HERE/src/ram_flasher"/*.c 2>/dev/null | xargs -n1 basename 2>/dev/null | sed 's/\.c$//')
is_flasher(){ echo "$FLASHER" | grep -qx "$1"; }
{ echo "-cpu $CPU"; echo "-a"; echo "-e _companion_reset"
  echo "-sc INTVECT=0x000FFC00"; echo "-sc CODE=0x00100000"
  echo "-dt"; echo "-pw 1023"
  echo "-m $(w "$OUT/companion.map")"; echo "-o $(w "$OUT/companion.abs")"
  for f in $CODEOBJS; do is_flasher "$(basename "$f" .obj)" || w "$f"; done; } > "$OUT/link.opt"
rm -f "$OUT/companion.abs"
wine "$SOFTUNE/BIN/FLNK911S.EXE" -f "$(w "$OUT/link.opt")" > "$OUT/link.log" 2>&1
if [ ! -s "$OUT/companion.abs" ] || grep -qiE 'E[0-9]+L:|unresolved' "$OUT/link.log"; then
  echo "LINK FAILED (companion/out/link.log):"; grep -iE 'E[0-9]+L:|unresolved|W[0-9]+L:' "$OUT/link.log" | head -20; exit 1
fi
wine "$SOFTUNE/BIN/F2MS.EXE" -o "$(w "$OUT/companion.mhx")" "$(w "$OUT/companion.abs")" > /dev/null 2>&1
test -s "$OUT/companion.mhx" || { echo "F2MS produced nothing"; exit 1; }
FLMHX=""
if [ -n "$FLASHER" ]; then
  FLRUN=$(awk '$2=="FLASHER_RUN"{print $3}' "$HERE/include/ram_flasher.h")
  { echo "-cpu $CPU"; echo "-a"; echo "-e _ram_flasher_main"; echo "-sc CODE=$FLRUN"; echo "-dt"; echo "-pw 1023"
    echo "-m $(w "$OUT/flasher.map")"; echo "-o $(w "$OUT/flasher.abs")"
    w "$OBJ/ram_flasher_main.obj"
    for b in $FLASHER; do [ "$b" = ram_flasher_main ] || w "$OBJ/$b.obj"; done
    w "$OBJ/_gen_syms.obj"; } > "$OUT/flasher.opt"
  rm -f "$OUT/flasher.abs"
  wine "$SOFTUNE/BIN/FLNK911S.EXE" -f "$(w "$OUT/flasher.opt")" > "$OUT/flasher_link.log" 2>&1
  if [ ! -s "$OUT/flasher.abs" ] || grep -qiE 'E[0-9]+L:|unresolved' "$OUT/flasher_link.log"; then
    echo "FLASHER LINK FAILED (companion/out/flasher_link.log):"; grep -iE 'E[0-9]+L:|unresolved' "$OUT/flasher_link.log" | head -20; exit 1
  fi
  wine "$SOFTUNE/BIN/F2MS.EXE" -o "$(w "$OUT/flasher.mhx")" "$(w "$OUT/flasher.abs")" > /dev/null 2>&1
  test -s "$OUT/flasher.mhx" || { echo "F2MS produced nothing for the flasher"; exit 1; }
  FLMHX="$OUT/flasher.mhx"
fi
python3 "$ROOT/scripts/companion_image.py" "$OUT/companion.mhx" "$FW131" "$OUT/candidate_FWDC162B.BIN" "$OUT/companion_xrom.bin" $FLMHX
