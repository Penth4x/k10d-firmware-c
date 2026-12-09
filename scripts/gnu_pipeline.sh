#!/bin/bash
# gnu_pipeline.sh — full K10D GNU firmware pipeline: build → overlay → trace
# Usage: ./scripts/gnu_pipeline.sh [trace_maxinsn]
#   trace_maxinsn defaults to 300000000 (300M)
# All paths are fixed. No arguments needed for the common case.

set -euo pipefail

FW_DIR="$(cd "$(dirname "$0")/.." && pwd)"
STOCK="${FW131:-/home/memorai/k10d-re/FWDC162B.BIN}"
ELF="$FW_DIR/gnu-out/firmware_gnu.elf"
CANDIDATE="$FW_DIR/gnu-out/candidate_gnu_FWDC162B.BIN"
TRACE="$FW_DIR/gnu-out/trace_gnu.etr"
MAP="$FW_DIR/gnu-out/gnu_map.txt"
OVERLAY="$FW_DIR/scripts/gnu_overlay_fixed.py"
MAXINSN="${1:-300000000}"
export FW_DIR

export PATH="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}/bin:$PATH"

echo "=== [1/4] BUILD ==="
make -C "$FW_DIR" -f Makefile.gnu clean 2>&1 | tail -1
make -C "$FW_DIR" -f Makefile.gnu -j8 all 2>&1 | grep -E "C objects|Gen objects|failures|LINKING|Linked"

echo ""
echo "=== [2/4] SELF-ADD PAIR COUNT ==="
fr30-elf-objdump -d "$ELF" 2>/dev/null | python3 -c "
import sys, re
lines = sys.stdin.readlines()
count = 0
for i in range(len(lines)-1):
    l1 = lines[i].strip()
    l2 = lines[i+1].strip()
    m1 = re.search(r'ldi:(?:8|20|32)\s+#?0x[0-9a-f]+,\s*r(\d+)', l1)
    if not m1: continue
    ldi_reg = int(m1.group(1))
    m2 = re.search(r'addn\s+r(\d+),\s*r(\d+)', l2)
    if not m2: continue
    if ldi_reg == int(m2.group(1)) == int(m2.group(2)):
        count += 1
print(f'TRUE ldi+addn self-add pairs: {count}')
"

echo ""
echo "=== [3/4] OVERLAY ==="
python3 "$OVERLAY" "$ELF" "$STOCK" "$CANDIDATE" 2>&1

echo ""
echo "=== [3.5/4] GENERATE MAP ==="
fr30-elf-nm -n "$ELF" | awk '/^[0-9a-f]+ [TtDdRrBb] /{print $1"(ABS) "$1" GNU _"$3}' \
  | grep -E '^0x?10[6-8]' > "$MAP"
echo "map entries: $(wc -l < "$MAP")"

echo ""
echo "=== [4/4] TRACE (${MAXINSN} insn) ==="
FRN_ETRACE="$TRACE" FRN_ETRACE_MAXINSN="$MAXINSN" \
  "${QEMU:-/home/memorai/qemu-frn/build/qemu-system-frn}" -machine k10d -bios "$CANDIDATE" -nographic 2>&1 | tail -5

echo ""
echo "=== TRACE STATS ==="
python3 - "$TRACE" <<'PY'
import os, sys
sys.path.insert(0, os.path.join(os.environ.get('FW_DIR', '.'), 'scripts'))
import etr
calls = stock = badpc = 0
for r in etr.decode(sys.argv[1]):
    if r[2] != 0x20: continue
    calls += 1
    if 0x10000000 <= r[3] < 0x10622400: stock += 1      # original code (below the packed recompiled code)
    if r[3] < 0x10000000: badpc += 1
print('calls: %d   into stock code: %d (%.5f%%)   below the ROM: %d' % (calls, stock, 100.0 * stock / max(calls, 1), badpc))
PY

echo "=== DONE ==="
echo "candidate: $CANDIDATE ($(stat -c%s "$CANDIDATE") bytes)"
echo "trace:     $TRACE ($(stat -c%s "$TRACE") bytes)"
echo "map:       $MAP"
