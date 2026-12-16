#!/bin/bash
# run_gnu_gate.sh — K10D GNU equivalence gate
# Usage: run_gnu_gate.sh <candidate.BIN> [label]

set -e
set -o pipefail   # every hard check runs as `check | tee file || RC=$?`: without pipefail its status is tee's (0) and no check can fail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN="${1:?Usage: run_gnu_gate.sh <candidate.BIN> [label]}"
LABEL="${2:-gnu}"
QEMU=/home/memorai/qemu-frn/build/qemu-system-frn
ETR="$SCRIPT_DIR/etr.py"
STOCK=/home/memorai/k10d-re/FWDC162B.BIN
OUTDIR="${GATE_OUTDIR:-/dev/shm/gate_${LABEL}}"
mkdir -p "$OUTDIR"

echo "=== K10D GNU Gate: $LABEL ==="
echo "BIN: $BIN ($(stat -c '%s' "$BIN") bytes, md5 $(md5sum "$BIN" | cut -d' ' -f1))"
echo ""

# Ensure candidate map exists (generate from sibling firmware_gnu.elf if needed)
CAND_ELF="$(dirname "$BIN")/firmware_gnu.elf"
CAND_MAP="${ETR_MAP:-$(dirname "$BIN")/$(basename "$BIN" .BIN).map}"
if [ ! -f "$CAND_MAP" ] && [ -f "$CAND_ELF" ]; then
    echo "  Generating $CAND_MAP via elf_to_etr_map.py..."
    python3 "$SCRIPT_DIR/elf_to_etr_map.py" "$CAND_ELF" "$CAND_MAP"
fi

# Step 1: Static/machine-code guards (HARD checks)
echo "[1/20] Running check_stack_args.py (HARD check)..."
STKARGS_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_stack_args.py"
    STKARGS_RC=1
else
    python3 "$SCRIPT_DIR/check_stack_args.py" --cand "$BIN" --map "$CAND_MAP" | tee "$OUTDIR/check_stack_args.txt" || STKARGS_RC=$?
fi
echo ""

echo "[2/20] Running check_extraout_uninit.py (HARD check)..."
EXTRAOUT_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}"   python3 "$SCRIPT_DIR/check_extraout_uninit.py" | tee "$OUTDIR/check_extraout_uninit.txt" || EXTRAOUT_RC=$?
echo ""

echo "[3/20] Running frame_struct.py --check-sizeof (HARD check)..."
FRAMESZ_RC=0
python3 "$SCRIPT_DIR/frame_struct.py" --check-sizeof | tee "$OUTDIR/check_frame_sizeof.txt" || FRAMESZ_RC=$?
echo ""

echo "[4/20] Running check_epilogue_stack.py (HARD check)..."
EPILOG_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_epilogue_stack.py"
    EPILOG_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_epilogue_stack.py" "$CAND_ELF" | tee "$OUTDIR/check_epilogue_stack.txt" || EPILOG_RC=$?
fi
echo ""

echo "[5/20] Running check_div1_steps.py (HARD check)..."
DIV1_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_div1_steps.py"
    DIV1_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_div1_steps.py" "$CAND_ELF" | tee "$OUTDIR/check_div1_steps.txt" || DIV1_RC=$?
fi
echo ""

echo "[6/20] Running check_dead_stack_locals.py (HARD check)..."
DEADSTK_RC=0
python3 "$SCRIPT_DIR/check_dead_stack_locals.py" | tee "$OUTDIR/check_dead_stack_locals.txt" || DEADSTK_RC=$?
echo ""

echo "[7/20] Running check_cast_arity.py (HARD check)..."
CASTARITY_RC=0
python3 "$SCRIPT_DIR/check_cast_arity.py" | tee "$OUTDIR/check_cast_arity.txt" || CASTARITY_RC=$?
echo ""

echo "[8/20] Running check_reg_unset.py (HARD check)..."
REGUNSET_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
  python3 "$SCRIPT_DIR/check_reg_unset.py" | tee "$OUTDIR/check_reg_unset.txt" || REGUNSET_RC=$?
echo ""

echo "[9/20] Running check_struct_overflow.py (HARD check)..."
STROVF_RC=0
python3 "$SCRIPT_DIR/check_struct_overflow.py" | tee "$OUTDIR/check_struct_overflow.txt" || STROVF_RC=$?
echo ""

echo "[10/20] Running check_pair_local_size.py (HARD check)..."
PAIRLOCAL_RC=0
python3 "$SCRIPT_DIR/check_pair_local_size.py" | tee "$OUTDIR/check_pair_local_size.txt" || PAIRLOCAL_RC=$?
echo ""

echo "[11/20] Running check_hoisted_polls.py (HARD check)..."
HOISTED_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_hoisted_polls.py"
    HOISTED_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_hoisted_polls.py" "$CAND_ELF" --stock "$STOCK" | tee "$OUTDIR/check_hoisted_polls.txt" || HOISTED_RC=$?
fi
echo ""

echo "[12/20] Running check_uninit_local.py (HARD check)..."
UNINITLOC_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
  python3 "$SCRIPT_DIR/check_uninit_local.py" | tee "$OUTDIR/check_uninit_local.txt" || UNINITLOC_RC=$?
echo ""

echo "[13/20] Running check_call_deref.py (HARD check)..."
CALLDEREF_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_call_deref.py"
    CALLDEREF_RC=1
else
    python3 "$SCRIPT_DIR/check_call_deref.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_call_deref.txt" || CALLDEREF_RC=$?
fi
echo ""
echo "[14/20] Running check_call_const_args.py (HARD check)..."
CALLCONST_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_call_const_args.py"
    CALLCONST_RC=1
else
    python3 "$SCRIPT_DIR/check_call_const_args.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_call_const_args.txt" || CALLCONST_RC=$?
fi
echo ""
echo "[15/20] Running check_scalar_array_globals.py (HARD check)..."
SCALARARR_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_scalar_array_globals.py"
    SCALARARR_RC=1
else
    python3 "$SCRIPT_DIR/check_scalar_array_globals.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_scalar_array_globals.txt" || SCALARARR_RC=$?
fi
echo ""
echo "[16/20] Running check_mid_entry_dups.py (HARD check)..."
MIDDUP_RC=0
python3 "$SCRIPT_DIR/check_mid_entry_dups.py" --stock "$STOCK" | tee "$OUTDIR/check_mid_entry_dups.txt" || MIDDUP_RC=$?
echo ""
echo "[17/20] Running check_raw_stock_addrs.py (HARD check)..."
RAWADDR_RC=0
if [ -f "$CAND_ELF" ]; then
    python3 "$SCRIPT_DIR/check_raw_stock_addrs.py" "$CAND_ELF" --bin "$BIN" --stock "$STOCK" | tee "$OUTDIR/check_raw_stock_addrs.txt" || RAWADDR_RC=$?
else
    echo "  FAIL: candidate ELF not found at $CAND_ELF (required for check_raw_stock_addrs.py)"
    RAWADDR_RC=2
fi
echo ""

# Step 13: Run 300M-insn full-mode boot with etrace
echo "[18/20] Running 300M-insn full-mode boot..."
FRN_ETRACE="$OUTDIR/trace.etr" \
FRN_ETRACE_MAXINSN=300000000 \
FRN_INPUT_IDLE_IGNORE=2,5,6,23 \
timeout 600 "$QEMU" -M k10d -bios "$BIN" -display none \
  > "$OUTDIR/qemu.log" 2>&1 || echo "WARN: QEMU exited non-zero (expected at max insns)"

TRACESIZE=$(stat -c '%s' "$OUTDIR/trace.etr" 2>/dev/null || echo 0)
echo "  Trace: $TRACESIZE bytes"
echo ""

# Step 7: BADPC scan
echo "[19/20] Scanning for BADPC..."
BADPC=$(grep -c "BADPC" "$OUTDIR/qemu.log" 2>/dev/null || true)
[ -z "$BADPC" ] && BADPC=0
echo "  BADPC count: $BADPC"
if [ "$BADPC" -gt 0 ]; then
    echo "  FAIL: BADPC detected"
    grep "BADPC" "$OUTDIR/qemu.log" | head -5
fi
echo ""

# Step 8: fdiff vs stock (stock FIRST, candidate SECOND — etr.py keys ETR_MAP/ETR_CAND on position)
echo "[20/20] Running etr.py fdiff vs stock..."
STOCK_TRACE="${STOCK_TRACE:-/home/memorai/k10d-re/traces/harness_stock_9656f98ae9.etr}"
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
# In-place images (sections .ip_*): the cross-layer ABI must hold -- every function, data pointer, vector entry
# and RAM-flasher entry one flash layer reaches in another at its stock address, and the RAM flasher naming no
# main-firmware code (scripts/check_abi_pins.py). A relocated image keeps all of stock underneath and is exempt.
ABI_RC=0
if [ -f "$CAND_ELF" ] && "${OBJDUMP:-fr30-elf-objdump}" -h "$CAND_ELF" | grep -q " \.ip_"; then
    echo "[in-place] Running check_abi_pins.py (HARD check)..."
    python3 "$SCRIPT_DIR/check_abi_pins.py" --nm "$(dirname "${OBJDUMP:-/home/memorai/fr30-toolchain/bin/fr30-elf-objdump}")/fr30-elf-nm" "$CAND_ELF" | tee "$OUTDIR/check_abi_pins.txt" || ABI_RC=$?
fi
echo "=== Gate verdict: $LABEL ==="
GATE_FAIL=0
if [ "$ABI_RC" -ne 0 ]; then
    echo "  FAIL: check_abi_pins.py: the in-place image breaks the cross-layer ABI (rc=$ABI_RC)"
    GATE_FAIL=1
fi
if [ "$STKARGS_RC" -ne 0 ]; then
    echo "  FAIL: check_stack_args.py reported dropped stack arguments (rc=$STKARGS_RC)"
    GATE_FAIL=1
fi
if [ "$EXTRAOUT_RC" -ne 0 ]; then
    echo "  FAIL: check_extraout_uninit.py reported uninitialized extraout_* warnings (rc=$EXTRAOUT_RC)"
    GATE_FAIL=1
fi
if [ "$FRAMESZ_RC" -ne 0 ]; then
    echo "  FAIL: frame_struct.py --check-sizeof reported frame overflow or split _cfg_ pairs (rc=$FRAMESZ_RC)"
    GATE_FAIL=1
fi
if [ "$EPILOG_RC" -ne 0 ]; then
    echo "  FAIL: check_epilogue_stack.py reported post-dealloc stack accesses in epilogue (rc=$EPILOG_RC)"
    GATE_FAIL=1
fi
if [ "$DIV1_RC" -ne 0 ]; then
    echo "  FAIL: check_div1_steps.py reported non-32-step div0u/div0s sequences (rc=$DIV1_RC)"
    GATE_FAIL=1
fi
if [ "$DEADSTK_RC" -ne 0 ]; then
    echo "  FAIL: check_dead_stack_locals.py reported write-only *Stack_* locals (rc=$DEADSTK_RC)"
    GATE_FAIL=1
fi
if [ "$CASTARITY_RC" -ne 0 ]; then
    echo "  FAIL: check_cast_arity.py reported arity-dropping function-pointer casts (rc=$CASTARITY_RC)"
    GATE_FAIL=1
fi
if [ "$REGUNSET_RC" -ne 0 ]; then
    echo "  FAIL: check_reg_unset.py reported live __frv_reg_unset calls (rc=$REGUNSET_RC)"
    GATE_FAIL=1
fi
if [ "$STROVF_RC" -ne 0 ]; then
    echo "  FAIL: check_struct_overflow.py reported constant-overflow struct ops (rc=$STROVF_RC)"
    GATE_FAIL=1
fi
if [ "$PAIRLOCAL_RC" -ne 0 ]; then
    echo "  FAIL: check_pair_local_size.py reported undersized/shadowed stack locals or pre-decrement copy loops (rc=$PAIRLOCAL_RC)"
    GATE_FAIL=1
fi
if [ "$HOISTED_RC" -ne 0 ]; then
    echo "  FAIL: check_hoisted_polls.py reported GCC-hoisted polling loops (rc=$HOISTED_RC)"
    GATE_FAIL=1
fi
if [ "$UNINITLOC_RC" -ne 0 ]; then
    echo "  FAIL: check_uninit_local.py reported 'local' uninitialized reads under GCC -Os (rc=$UNINITLOC_RC)"
    GATE_FAIL=1
fi
if [ "$CALLDEREF_RC" -ne 0 ]; then
    echo "  FAIL: check_call_deref.py reported dropped/extra call-argument dereferences (rc=$CALLDEREF_RC)"
    GATE_FAIL=1
fi
if [ "$CALLCONST_RC" -ne 0 ]; then
    echo "  FAIL: check_call_const_args.py reported binary-vs-stock constant-argument mismatches (rc=$CALLCONST_RC)"
    GATE_FAIL=1
fi
if [ "$SCALARARR_RC" -ne 0 ]; then
    echo "  FAIL: check_scalar_array_globals.py reported scalar-array UB or binary-vs-stock stride/width mismatches (rc=$SCALARARR_RC)"
    GATE_FAIL=1
fi
if [ "$MIDDUP_RC" -ne 0 ]; then
    echo "  FAIL: check_mid_entry_dups.py reported duplicate @k10d VAs or mid-entry duplicate functions (rc=$MIDDUP_RC)"
    GATE_FAIL=1
fi
if [ "$RAWADDR_RC" -ne 0 ]; then
    echo "  FAIL: check_raw_stock_addrs.py reported raw stock-address references or corrupted flash-sector table (rc=$RAWADDR_RC)"
    GATE_FAIL=1
fi
if [ "$TRACESIZE" -eq 0 ]; then
    echo "  FAIL: empty or missing trace.etr (boot stalled before main CPU started)"
    GATE_FAIL=1
fi
if [ "$BADPC" -ne 0 ]; then
    echo "  FAIL: BADPC detected ($BADPC)"
    GATE_FAIL=1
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
if [ "$GATE_FAIL" -eq 0 ]; then
    echo "  PASS: No BADPC, 0 dropped stack args, 0 uninit extraout_*"
fi
echo "Output: $OUTDIR/"
exit "$GATE_FAIL"
