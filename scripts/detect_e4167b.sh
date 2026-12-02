#!/bin/bash
# Reliable E4167B detector: a FLAKED wine compile produces no .asm -> retry, don't treat as clean.
: "${SOFTUNE:?}"; export DISPLAY=${DISPLAY:-:0}
ROOT=/home/memorai/k10d-firmware-c
INC="-I Z:${ROOT//\//\\}\\cpu\\include"
OUT="$1"; shift   # output file for broken list
detect(){
  f="$1"; b=$(basename "$f" .c); asm="/tmp/det_${b}_$$.asm"
  for try in 1 2 3; do
    rm -f "$asm"
    err=$(wine "$SOFTUNE/BIN/fcc911s.exe" -S -O1 -KSIZE -B -cpu MB91F128 $INC -o "Z:${asm//\//\\}" "Z:${f//\//\\}" 2>&1)
    if echo "$err" | grep -q E4167B; then echo "$f" >> "$OUT"; return; fi
    [ -s "$asm" ] && { rm -f "$asm"; return; }   # produced asm, no E4167B -> genuinely clean
    sleep 0.3                                     # no asm -> flaked, retry
  done
  echo "FLAKY:$f" >> "$OUT"                        # never got a clean compile in 3 tries
}
export -f detect; export SOFTUNE INC OUT
: > "$OUT"
printf '%s\n' "$@" | xargs -P12 -I{} bash -c 'detect "$@"' _ {}
echo DETECT_DONE >> "$OUT"
