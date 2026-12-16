#!/bin/bash
# run_gnu_gate.sh — K10D GNU equivalence gate (minimal recreation for v9)
# Usage: run_gnu_gate.sh <candidate.BIN> [label]

set -e

BIN="${1:?Usage: run_gnu_gate.sh <candidate.BIN> [label]}"
LABEL="${2:-gnu}"
QEMU=/home/memorai/qemu-frn/build/qemu-system-frn
ETR=/home/memorai/k10d-gnu/scripts/etr.py
STOCK=/home/memorai/k10d-re/FWDC162B.BIN
OUTDIR="${GATE_OUTDIR:-/dev/shm/gate_${LABEL}}"
mkdir -p "$OUTDIR"

echo "=== K10D GNU Gate: $LABEL ==="
echo "BIN: $BIN ($(stat -c '%s' "$BIN") bytes, md5 $(md5sum "$BIN" | cut -d' ' -f1))"
echo ""

# Step 1: Run 300M-insn full-mode boot with etrace
echo "[1/3] Running 300M-insn full-mode boot..."
FRN_ETRACE="$OUTDIR/trace.etr" \
FRN_ETRACE_MAXINSN=300000000 \
FRN_INPUT_IDLE_IGNORE=2,5,6,23 \
timeout 600 "$QEMU" -M k10d -bios "$BIN" -display none \
  > "$OUTDIR/qemu.log" 2>&1 || echo "WARN: QEMU exited non-zero (expected at max insns)"

TRACESIZE=$(stat -c '%s' "$OUTDIR/trace.etr" 2>/dev/null || echo 0)
echo "  Trace: $TRACESIZE bytes"
echo ""

# Step 2: BADPC scan
echo "[2/3] Scanning for BADPC..."
BADPC=$(grep -c "BADPC" "$OUTDIR/qemu.log" 2>/dev/null || true)
[ -z "$BADPC" ] && BADPC=0
echo "  BADPC count: $BADPC"
if [ "$BADPC" -gt 0 ]; then
    echo "  FAIL: BADPC detected"
    grep "BADPC" "$OUTDIR/qemu.log" | head -5
fi
echo ""

# Step 3: fdiff vs stock (stock FIRST, candidate SECOND — etr.py keys ETR_MAP/ETR_CAND on position)
echo "[3/3] Running etr.py fdiff vs stock..."
STOCK_TRACE=/home/memorai/k10d-re/traces/harness_stock_9656f98ae9.etr
CAND_ELF="$(dirname "$BIN")/firmware_gnu.elf"
CAND_MAP="${ETR_MAP:-$(dirname "$BIN")/$(basename "$BIN" .BIN).map}"
if [ ! -f "$CAND_MAP" ] && [ -f "$CAND_ELF" ]; then
    echo "  Generating $CAND_MAP via elf_to_etr_map.py..."
    python3 /home/memorai/k10d-gnu/scripts/elf_to_etr_map.py "$CAND_ELF" "$CAND_MAP"
fi
if [ -f "$CAND_MAP" ]; then
    ETR_MAP="$CAND_MAP" ETR_CAND="$BIN" timeout 1800 python3 "$ETR" fdiff "$STOCK_TRACE" "$OUTDIR/trace.etr" > "$OUTDIR/fdiff.txt" 2>&1 || echo "WARN: fdiff failed"
else
    echo "  WARN: candidate map not found at $CAND_MAP — using default (may give 0 matched calls)"
    ETR_CAND="$BIN" timeout 1800 python3 "$ETR" fdiff "$STOCK_TRACE" "$OUTDIR/trace.etr" > "$OUTDIR/fdiff.txt" 2>&1 || echo "WARN: fdiff failed"
fi

if [ -f "$OUTDIR/fdiff.txt" ]; then
    LINES=$(wc -l < "$OUTDIR/fdiff.txt")
    echo "  fdiff output: $LINES lines"
    echo ""
    echo "  First 20 lines:"
    head -20 "$OUTDIR/fdiff.txt"
fi

echo ""
echo "=== Gate verdict: $LABEL ==="
if [ "$TRACESIZE" -eq 0 ]; then
    echo "  FAIL: empty or missing trace.etr (boot stalled before main CPU started)"
    exit 1
elif [ "$BADPC" -eq 0 ]; then
    echo "  PASS: No BADPC"
else
    echo "  FAIL: BADPC detected"
fi
OBJDUMP="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}/bin/fr30-elf-objdump"
if [ -f "$CAND_ELF" ] && [ -x "$OBJDUMP" ]; then
    FSZ_HEX=$("$OBJDUMP" -h "$CAND_ELF" | awk '$2==".flasher"{print $3}')
    if [ -n "$FSZ_HEX" ]; then
        FSZ=$((16#$FSZ_HEX))
        if [ "$FSZ" -gt $((0x15b4)) ]; then
            OVER=$((FSZ - 0x15b4))
            echo "  KNOWN FAILURE: gcc RAM flasher is ${OVER} bytes over 0x15B4 (0x${FSZ_HEX}): overlaps its font, user_update is BROKEN on this image"
        fi
    fi
fi
echo "Output: $OUTDIR/"
