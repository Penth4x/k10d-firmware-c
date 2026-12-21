#!/bin/bash
# wdiff.sh -- find the FIRST REAL recompilation divergence by diffing the MEMORY-WRITE streams of
# stock vs candidate, co-run in qemu-frn. This is the RELIABLE divergence finder; use it instead of
# mapped fnseq (name-collision lies for packed fns, d324) or register/stack diffs (polluted by
# packed-vs-original frame-size drift). See the stored "K10D divergence-finding METHODOLOGY" fact.
#
# Two filters make it work (Andrew: "stack pointers are not expected to agree"):
#   (1) ignore writes whose ADDRESS is in the stack region (SP ~0x8xxx internal RAM),
#   (2) ignore writes whose VALUE is a stack pointer (0x8000-0x8fff) -- those differ by frame drift.
# The first surviving divergence is the bug (e.g. a dropped handler-pointer write -> null callback ->
# ready_list_insert_spin panic). The writing PC + function are reported directly from the traces.
#
#   QEMU=/path/qemu-system-frn  FW131=/path/FWDC162B.BIN  bash scripts/wdiff.sh
#   WALL=20 (default)  CAND=out/candidate_FWDC162B.BIN (default)
set -u
HERE="$(cd "$(dirname "$0")"/.. && pwd)"
QEMU=${QEMU:-/home/memorai/qemu-frn/build/qemu-system-frn}
: "${FW131:?set FW131 to the original FWDC162B.BIN}"
CAND="${CAND:-$HERE/cpu/out/candidate_FWDC162B.BIN}"
WALL=${WALL:-20}
T=$(mktemp -d)

# Stream a trace through this filter: track the current PC; for each memory WRITE keep it ONLY if the
# address is non-stack (>=0x10000) AND the value is not a stack pointer (not 0x8000-0x8fff). Emit
# "PC addr=val" so a later positional diff pinpoints the first real divergence AND its writing PC.
FILT='
function hex(s){ return strtonum("0x" s) }
function page(x){ return int(x/0x800) }   # 2KB stack-page granularity
/PC=0x/ { if (match($0, /PC=0x([0-9a-f]+)/, m)) pc=m[1];
          if (match($0, /r15=([0-9a-f]+)/, s)) { sp=hex(s[1]);
            # Remember EVERY stack region the SP has ever pointed into (the firmware has multiple
            # stacks: internal-RAM 0x86xx AND per-task stacks in 0x6Axxxxxx). Mark pages around SP.
            stk[page(sp)]=1; stk[page(sp)-1]=1; stk[page(sp)+1]=1 } next }
/W[124] @0x/ {
  if (match($0, /@0x([0-9a-f]+) =0x([0-9a-f]+)/, m)) {
    a=hex(m[1]); v=hex(m[2])
    # Exclude writes to ANY observed stack region (by address): pushes, SP/FP locals, AND writes to
    # a task stack via a passed &local while running on a different stack. Stack drift is benign.
    if (page(a) in stk) next
    # Exclude writes whose VALUE is a known stack/frame POINTER (any stack page we have seen).
    if (page(v) in stk) next
    # emit WRITE-KEY first (addr=val); the diff compares ONLY the key (PC differs packed-vs-original).
    if (a>=0x10000) print "@0x"m[1]"=0x"m[2]" "pc
  }
}'
run(){ local bios=$1 out=$2 fifo="$T/f$3"; mkfifo "$fifo"
  ( gawk "$FILT" < "$fifo" > "$out" ) & local ap=$!
  timeout "$WALL" env FRN_FT="$fifo" "$QEMU" -machine k10d -bios "$bios" -display none -serial null -monitor none >/dev/null 2>&1
  wait "$ap"; }

[ -s "$CAND" ] || { echo "no candidate — run cpu/build.sh first"; exit 1; }
echo "[wdiff] WALL=${WALL}s  co-running stock + candidate, diffing real-value memory writes"
run "$FW131" "$T/stock.w" stock & run "$CAND" "$T/cand.w" cand & wait
echo "[wdiff] stock real-writes: $(wc -l < "$T/stock.w")   cand: $(wc -l < "$T/cand.w")"

# Reloc-swap map: our fn-ptr relocations make the candidate STORE a packed address (0x1062xxxx+)
# where stock stores the ORIGINAL address of the SAME function — an INTENTIONAL divergence, not a
# bug. Build origVA->packedVA for every function (origVA from @k10d headers / gen asm, packed from
# the link map) so the diff skips a write that is exactly such a swap and reports the first REAL
# divergence. Without this, wdiff stops on the idle-task / dispatch-table relocations.
python3 - "$HERE" > "$T/reloc.map" <<'PY'
import glob,os,re,sys
ROOT=sys.argv[1]
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import k10d_headers
va2name={}
for fn in k10d_headers.all_c_functions(os.path.join(ROOT, 'cpu', 'src')):
    va2name[fn.orig_va]=fn.c_name
for p in sorted(glob.glob(ROOT+'/cpu/src/*/**/*.c.handasm',recursive=True)):
    for m in re.finditer(r'@k10d\s+(\w+)\s+@\s+0x([0-9a-fA-F]{8})',open(p,encoding='latin-1').read()):
        va2name.setdefault(int(m.group(2),16),m.group(1))
for p in sorted(glob.glob(ROOT+'/cpu/gen/*.asm')):
    for m in re.finditer(r';\s*(\w+)\s+@\s+(0x[0-9a-fA-F]{8})',open(p,encoding='latin-1').read()):
        va2name.setdefault(int(m.group(2),16),m.group(1))
n2p={}
for l in open(ROOT+'/cpu/out/firmware.map',encoding='latin-1',errors='ignore'):
    m=re.search(r'([0-9A-Fa-f]{8})\(ABS\)\s+Addr\.',l)
    if m: n2p[l.rstrip().split()[-1].lstrip('@_')]=int(m.group(1),16)
for va,nm in va2name.items():
    pk=n2p.get(nm)
    if pk and pk!=va: print('%08x %08x'%(va,pk))
PY
# first positional divergence in the WRITE-KEY ($1 = addr=val); $2 is the PC, for reporting only.
# A mismatch that is exactly an intentional stock->packed relocation swap (same ADDR, cand VAL ==
# packed(stock VAL)) is skipped; the first surviving mismatch is the real divergence.
D=$(awk -v RM="$T/reloc.map" '
  BEGIN { while ((getline line < RM) > 0) { split(line,a," "); rel[strtonum("0x"a[1])]=strtonum("0x"a[2]) } }
  NR==FNR { k[FNR]=$1; p[FNR]=$2; next }
  { if($1!=k[FNR]){
      na=index(k[FNR],"="); saddr=substr(k[FNR],1,na-1); sval=substr(k[FNR],na+3)
      ma=index($1,"=");     caddr=substr($1,1,ma-1);     cval=substr($1,ma+3)
      if (saddr==caddr && rel[strtonum("0x"sval)]==strtonum("0x"cval)) next
      print FNR"\t"k[FNR]"\t"p[FNR]"\t"$1"\t"$2; exit
    } }' "$T/stock.w" "$T/cand.w")
if [ -z "$D" ]; then echo "[wdiff] NO real-value write divergence in ${WALL}s (identical, or diverges only in stack/SP noise)"; rm -rf "$T"; exit 0; fi
IDX=$(echo "$D" | cut -f1); SW=$(echo "$D" | cut -f2); SPC=$(echo "$D" | cut -f3); CW=$(echo "$D" | cut -f4); CPC=$(echo "$D" | cut -f5)
echo ""
echo "=== FIRST real-value divergence (write #$IDX) ==="
echo "  STOCK: $SW  (by PC=0x$SPC)"
echo "  CAND:  $CW  (by PC=0x$CPC)"
# name the culprit functions from the @k10d headers
name_of(){ python3 - "$1" "$HERE/cpu/out/firmware.map" "$HERE" <<'PY'
import os,re,sys
t=int(sys.argv[1],16); best=(0,'?')
if t >= 0x10622400:   # PACKED: resolve via the link map's ABS symbols
    for ln in open(sys.argv[2],errors='ignore'):
        m=re.match(r'\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)', ln)
        if m and int(m.group(1),16)<=t and int(m.group(1),16)>best[0]: best=(int(m.group(1),16),m.group(2)+' (packed)')
else:                 # ORIGINAL: resolve via canonical k10d_headers (multi-func + recursive)
    sys.path.insert(0, os.path.join(sys.argv[3], 'scripts'))
    import k10d_headers
    for fn in k10d_headers.all_c_functions(os.path.join(sys.argv[3], 'cpu', 'src')):
        if fn.orig_va<=t and fn.orig_va>best[0]: best=(fn.orig_va, fn.c_name)
print(f"{best[1]} @ 0x{best[0]:08x} (+0x{t-best[0]:x})")
PY
}
echo "  STOCK writer: $(name_of 0x$SPC)"
echo "  CAND  writer: $(name_of 0x$CPC)"
rm -rf "$T"
