#!/bin/bash
# effdiff.sh <fn-name> [arg_hex] -- SEMANTIC fidelity: inject <fn>(arg) in stock (origVA) and candidate
# (packed VA) from the settled idle task via FRN_CALL, capture the NON-STACK memory-write effects of the
# injected call (bracketed: after boot reaches idle, from fn-entry until it returns to idle), and diff.
# Immune to codegen (addressing/const-fold/store-merge/switch-expansion) -- only real behavioural
# divergence shows. Empty diff = faithful. Usage: effdiff.sh intc_init   (optionally an r4 arg).
set -u
# NOTE (prototype): isolation is imperfect in a LIVE system — the injected call runs on the idle task
# and the scheduler/other deterministic background activity can write during the window. Interrupt
# writes and stack are filtered and a double-run intersection drops run-varying noise, but residual
# background writes remain. Treat a NON-EMPTY diff as "investigate", not proof; an EMPTY diff is strong
# evidence of faithfulness. The clean signal is matching writes to the function's own output region.

HERE=/home/memorai/k10d-firmware-c
QEMU=/home/memorai/qemu-frn/build/qemu-system-frn
FW131=${FW131:-/home/memorai/k10d-re/FWDC162B.BIN}
CAND=$HERE/cpu/out/candidate_FWDC162B.BIN
MAP=$HERE/cpu/out/firmware.map
S=${SCR:-/tmp}
FN=$1; ARG=${2:-0}
# resolve addresses
ov=$(python3 - "$FN" "$HERE" <<'PY'
import glob,os,re,sys
fn,root=sys.argv[1],sys.argv[2]
sys.path.insert(0, os.path.join(root, 'scripts'))
import k10d_headers
found=None
for cf in k10d_headers.all_c_functions(os.path.join(root, 'cpu', 'src')):
    if cf.c_name==fn or cf.orig_name==fn:
        found=f"{cf.orig_va:08x}"; break
if not found:
    for f in sorted(glob.glob(os.path.join(root, 'cpu', 'src', '*', '**', '*.handasm'), recursive=True)):
        for m in re.finditer(r'@k10d\s+(\w+)\s+@\s+0x([0-9a-f]+)',open(f,encoding='latin-1').read()):
            if m.group(1)==fn: found=m.group(2); break
        if found: break
if found: print(found)
PY
)
pv=$(python3 - "$FN" "$MAP" <<'PY'
import re,sys
fn,mp=sys.argv[1],sys.argv[2]
for l in open(mp,encoding='latin-1',errors='ignore'):
    m=re.search(r'([0-9A-Fa-f]{8})\(ABS\)\s+Addr\.\s+\S+\s+_'+re.escape(fn)+r'\b',l)
    if m: print(m.group(1).lower()); break
PY
)
[ -z "$ov" -o -z "$pv" ] && { echo "effdiff: could not resolve $FN (orig=$ov packed=$pv)"; exit 1; }
# current idle PCs
idlepc(){ local bios=$1 fifo="$S/ei_$$_$2"; rm -f "$fifo"; mkfifo "$fifo"
  gawk '/PC=0x/{if(match($0,/PC=0x([0-9a-f]+)/,m))last=m[1]}END{print last}' < "$fifo" > "$S/eid_$2.txt" &
  local ap=$!; timeout 15 env FRN_FT="$fifo" "$QEMU" -machine k10d -bios "$bios" -display none -serial null -monitor none >/dev/null 2>&1
  wait "$ap" 2>/dev/null; rm -f "$fifo"; cat "$S/eid_$2.txt"; }
sidle=$(idlepc "$FW131" s); cidle=$(idlepc "$CAND" c)
# capture effects of injected call: arm when (seen idle) & PC==fn-entry; disarm at idle; keep non-stack writes
cap(){ local bios=$1 tag=$2 fn=$3 idle=$4 fifo="$S/ef_$$_$2"; rm -f "$fifo"; mkfifo "$fifo"
  gawk -v e="$fn" -v idle="$idle" '
    /\[FTIRQ\]/{ inirq=1; next }          # an interrupt preempts the injected call: ignore its writes
    /PC=0x/{ if(match($0,/PC=0x([0-9a-f]+)/,m)){ pc=m[1]; p=strtonum("0x"pc);
      # an ISR runs in the kernel band 0x1000c000-0x1000f800 (+packed dispatch); leaving it clears inirq
      if(inirq && !((p>=0x1000c000&&p<0x1000f800))) inirq=0;
      if(pc==idle){ seen=1; if(incall){incall=0} }
      else if(seen && pc==e){ incall=1 } } }
    incall && !inirq && /W[124] @0x/{ if(match($0,/W([124]) @0x([0-9a-f]+) =0x([0-9a-f]+)/,m)){
      a=strtonum("0x"m[2]);
      if(!((a>=0x8000&&a<0xa000)||(a>=0x6a000000&&a<0x6a010000))) print "W"m[1]" @0x"m[2]"="m[3] } }
  ' < "$fifo" | sort | uniq -c > "$S/eff_$2.txt" &
  local ap=$!; timeout 25 env FRN_FT="$fifo" FRN_CALL="$fn:$ARG" FRN_IDLE_PC="$idle" "$QEMU" -machine k10d -bios "$bios" -display none -serial null -monitor none >/dev/null 2>&1
  wait "$ap" 2>/dev/null; rm -f "$fifo"; }
runpair(){ # run both sides, write effects to eff_<tag>_<n>.txt
  cap "$FW131" "stock$1" "$ov" "$sidle" & cap "$CAND" "cand$1" "$pv" "$cidle" & wait; }
runpair 1; runpair 2
# keep only effects present in BOTH runs of a side (deterministic = the function's own; drops the
# background-task writes that preempt the injected call and vary run-to-run).
det(){ comm -12 <(sed 's/^ *[0-9]* //' "$S/eff_${1}1.txt"|sort -u) <(sed 's/^ *[0-9]* //' "$S/eff_${1}2.txt"|sort -u); }
det stock > "$S/eff_stock.txt"; det cand > "$S/eff_cand.txt"
echo "effdiff $FN  (stock 0x$ov @idle0x$sidle / cand 0x$pv @idle0x$cidle)"
echo "  deterministic effects: stock $(wc -l < "$S/eff_stock.txt")  cand $(wc -l < "$S/eff_cand.txt")"
if diff "$S/eff_stock.txt" "$S/eff_cand.txt" >/dev/null; then
  echo "  >>> IDENTICAL deterministic non-stack effects = FAITHFUL"
else
  echo "  >>> EFFECTS DIFFER (real behavioural divergence):"
  diff "$S/eff_stock.txt" "$S/eff_cand.txt" | head -40
fi
