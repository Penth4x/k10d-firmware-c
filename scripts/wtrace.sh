#!/bin/bash
# wtrace.sh -- VALUE/ADDRESS ORIGIN tracer: the recursive back-trace primitive behind wdiff.
#
# wdiff.sh finds the FIRST divergent memory write (e.g. stock stores buffer ptr 0x8001ee88,
# candidate stores 0). The next question is always "who PRODUCED that value?" -- and the hop after
# that, "who produced ITS input?". wtrace answers one hop: co-run stock + candidate in qemu-frn and
# report, side by side, every instruction that WRITES a given value (--val) and/or writes to a given
# address (--addr), with the writing function named and a hit count. The producer PRESENT in stock
# but MISSING (or under-counted) in the candidate is the dropped work; recurse on its inputs.
#
#   FW131=/path/FWDC162B.BIN bash scripts/wtrace.sh --val 0x8001ee88
#   FW131=...                bash scripts/wtrace.sh --addr 0x805534b0
#   WALL=25 (default)  CAND=cpu/out/candidate_FWDC162B.BIN (default)
#
# Unlike wdiff this does NOT filter stacks -- a dropped allocation's pointer often first lands on a
# stack, and we want to SEE that. Output is grouped by writer PC so a producer that fires 37x in
# stock and 4x in candidate is obvious at a glance.
set -u
HERE="$(cd "$(dirname "$0")"/.. && pwd)"
QEMU=${QEMU:-/home/memorai/qemu-frn/build/qemu-system-frn}
: "${FW131:?set FW131 to the original FWDC162B.BIN}"
CAND="${CAND:-$HERE/cpu/out/candidate_FWDC162B.BIN}"
WALL=${WALL:-25}
VAL="" ; ADDR=""
while [ $# -gt 0 ]; do case "$1" in
  --val) VAL="${2#0x}"; shift 2;;
  --addr) ADDR="${2#0x}"; shift 2;;
  *) echo "usage: wtrace.sh [--val 0xHEX] [--addr 0xHEX]"; exit 2;;
esac; done
[ -n "$VAL$ADDR" ] || { echo "give --val and/or --addr"; exit 2; }
T=$(mktemp -d)

# Track PC; for each write emit "PC addr val" when it matches the value and/or address we are hunting.
FILT='
BEGIN{ V=ENVIRON["WV"]; A=ENVIRON["WA"] }
/PC=0x/ { if (match($0, /PC=0x([0-9a-f]+)/, m)) pc=m[1]; next }
/W[124] @0x/ {
  if (match($0, /@0x([0-9a-f]+) =0x([0-9a-f]+)/, m)) {
    a=m[1]; v=m[2]
    if (V!="" && v!=V) next
    if (A!="" && a!=A) next
    print pc"\t"a"\t"v
  }
}'
run(){ local bios=$1 out=$2 fifo="$T/f$3"; mkfifo "$fifo"
  ( WV="$VAL" WA="$ADDR" gawk "$FILT" < "$fifo" > "$out" ) & local ap=$!
  timeout "$WALL" env FRN_FT="$fifo" "$QEMU" -machine k10d -bios "$bios" -display none -serial null -monitor none >/dev/null 2>&1
  wait "$ap"; }

[ -s "$CAND" ] || { echo "no candidate — run cpu/build.sh first"; exit 1; }
echo "[wtrace] WALL=${WALL}s  hunting ${VAL:+val=0x$VAL }${ADDR:+addr=0x$ADDR}"
run "$FW131" "$T/stock.w" stock & run "$CAND" "$T/cand.w" cand & wait

name_of(){ python3 - "$1" "$HERE/cpu/out/firmware.map" <<'PY'
import glob,re,sys
t=int(sys.argv[1],16); best=(0,'?')
if t >= 0x10622400:
    for ln in open(sys.argv[2],errors='ignore'):
        m=re.match(r'\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)', ln)
        if m and int(m.group(1),16)<=t and int(m.group(1),16)>best[0]: best=(int(m.group(1),16),m.group(2)+' (packed)')
else:
    for f in glob.glob('/home/memorai/k10d-firmware-c/cpu/src/*/*.c'):
        m=re.search(r'@k10d\s+(\w+)\s+@\s+(0x[0-9a-f]+)', open(f,encoding='latin-1').read(2000))
        if m and int(m.group(2),16)<=t and int(m.group(2),16)>best[0]: best=(int(m.group(2),16),m.group(1))
print(f"{best[1]} @ 0x{best[0]:08x} (+0x{t-best[0]:x})")
PY
}
report(){ local tag=$1 f=$2
  echo ""; echo "=== $tag: $(wc -l < "$f") matching writes, by writer PC ==="
  # group by PC: count, example addr, example val
  awk '{c[$1]++; ad[$1]=$2; v[$1]=$3} END{for(p in c) print c[p]"\t"p"\t"ad[p]"\t"v[p]}' "$f" | sort -rn | head -20 |
  while IFS=$'\t' read -r cnt pc ad v; do
    printf "  %5dx  PC=0x%-8s  (eg @0x%s =0x%s)  %s\n" "$cnt" "$pc" "$ad" "$v" "$(name_of 0x$pc)"
  done
}
report STOCK "$T/stock.w"
report CAND  "$T/cand.w"
# PCs in stock but absent in cand = dropped producers
echo ""; echo "=== producer PCs in STOCK but MISSING in CAND (the dropped work) ==="
comm -23 <(cut -f1 "$T/stock.w" | sort -u) <(cut -f1 "$T/cand.w" | sort -u) |
  while read -r pc; do echo "  PC=0x$pc  $(name_of 0x$pc)"; done
rm -rf "$T"
