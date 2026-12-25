#!/bin/bash
# run_gnu_gate.sh — K10D GNU equivalence gate
# Usage: run_gnu_gate.sh <candidate.BIN> [label]

set -e
set -o pipefail   # every hard check runs as `check | tee file || RC=$?`: without pipefail its status is tee's (0) and no check can fail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN="${1:?Usage: run_gnu_gate.sh <candidate.BIN> [label]}"
LABEL="${2:-gnu}"
QEMU=/home/memorai/qemu-frn/build/qemu-system-frn
ETR="${K10D_ETR:-$SCRIPT_DIR/etr.py}"
# Function names (@k10d anchors) come from the tree that built the candidate, whichever etr.py / checkers run.
export K10D_SRC_ROOT="${K10D_SRC_ROOT:-$(git -C "$(dirname "$BIN")" rev-parse --show-toplevel 2>/dev/null || (cd "$SCRIPT_DIR/.." && pwd))}"
STOCK=/home/memorai/k10d-re/FWDC162B.BIN
OUTDIR="${GATE_OUTDIR:-/dev/shm/gate_${LABEL}}"
mkdir -p "$OUTDIR"

echo "=== K10D GNU Gate: $LABEL ==="
echo "BIN: $BIN ($(stat -c '%s' "$BIN") bytes, md5 $(md5sum "$BIN" | cut -d' ' -f1))"
echo ""

# Resolve toolchain objdump/nm before any check uses them (fr30-elf-* is not on default PATH).
OBJDUMP="${OBJDUMP:-${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}/bin/fr30-elf-objdump}"
if [ -z "${NM:-}" ]; then
    if [[ "$OBJDUMP" == */* ]]; then
        NM="$(dirname "$OBJDUMP")/fr30-elf-nm"
    else
        NM="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}/bin/fr30-elf-nm"
    fi
fi

# Detect in-place candidates (filename, stock-flash size 8650752 B, or .ip_* ELF sections).
BIN_SIZE=$(stat -c '%s' "$BIN")
STOCK_SIZE=$(stat -c '%s' "$STOCK")
IS_INPLACE=0
if [[ "$(basename "$BIN")" == *inplace* ]] || [ "$BIN_SIZE" -eq "$STOCK_SIZE" ]; then
    IS_INPLACE=1
fi

# Ensure candidate map exists (prefer sibling inplace.elf for in-place candidates, else firmware_gnu.elf)
if [ -z "${CAND_ELF:-}" ]; then
    if [ "$IS_INPLACE" -eq 1 ] && [ -f "$(dirname "$BIN")/inplace.elf" ]; then
        CAND_ELF="$(dirname "$BIN")/inplace.elf"
    else
        CAND_ELF="$(dirname "$BIN")/firmware_gnu.elf"
    fi
fi
if [ "$IS_INPLACE" -eq 0 ] && [ -f "$CAND_ELF" ] && command -v "$OBJDUMP" >/dev/null 2>&1 && "$OBJDUMP" -h "$CAND_ELF" | awk '/ \.ip_/{f=1} END{exit !f}'; then
    IS_INPLACE=1
fi
CAND_MAP="${ETR_MAP:-$(dirname "$BIN")/$(basename "$BIN" .BIN).map}"
if [ ! -f "$CAND_MAP" ] && [ -f "$CAND_ELF" ]; then
    echo "  Generating $CAND_MAP via elf_to_etr_map.py..."
    python3 "$SCRIPT_DIR/elf_to_etr_map.py" "$CAND_ELF" "$CAND_MAP"
fi

# Step 1: Static/machine-code guards (HARD checks)
echo "[1/40] Running check_stack_args.py (HARD check)..."
STKARGS_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_stack_args.py"
    STKARGS_RC=1
else
    python3 "$SCRIPT_DIR/check_stack_args.py" --cand "$BIN" --map "$CAND_MAP" | tee "$OUTDIR/check_stack_args.txt" || STKARGS_RC=$?
fi
echo ""

echo "[2/40] Running check_extraout_uninit.py (HARD check)..."
EXTRAOUT_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}"   python3 "$SCRIPT_DIR/check_extraout_uninit.py" | tee "$OUTDIR/check_extraout_uninit.txt" || EXTRAOUT_RC=$?
echo ""

echo "[3/40] Running frame_struct.py --check-sizeof (HARD check)..."
FRAMESZ_RC=0
python3 "$SCRIPT_DIR/frame_struct.py" --self-test && \
python3 "$SCRIPT_DIR/frame_struct.py" --check-sizeof | tee "$OUTDIR/check_frame_sizeof.txt" || FRAMESZ_RC=$?
echo ""

echo "[4/40] Running check_epilogue_stack.py (HARD check)..."
EPILOG_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_epilogue_stack.py"
    EPILOG_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_epilogue_stack.py" "$CAND_ELF" | tee "$OUTDIR/check_epilogue_stack.txt" || EPILOG_RC=$?
fi
echo ""

echo "[5/40] Running check_div1_steps.py (HARD check)..."
DIV1_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_div1_steps.py"
    DIV1_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_div1_steps.py" "$CAND_ELF" | tee "$OUTDIR/check_div1_steps.txt" || DIV1_RC=$?
fi
echo ""

echo "[6/40] Running check_dead_stack_locals.py (HARD check)..."
DEADSTK_RC=0
python3 "$SCRIPT_DIR/check_dead_stack_locals.py" | tee "$OUTDIR/check_dead_stack_locals.txt" || DEADSTK_RC=$?
echo ""

echo "[7/40] Running check_cast_arity.py (HARD check)..."
CASTARITY_RC=0
python3 "$SCRIPT_DIR/check_cast_arity.py" | tee "$OUTDIR/check_cast_arity.txt" || CASTARITY_RC=$?
echo ""

echo "[8/40] Running check_reg_unset.py (HARD check)..."
REGUNSET_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
  python3 "$SCRIPT_DIR/check_reg_unset.py" | tee "$OUTDIR/check_reg_unset.txt" || REGUNSET_RC=$?
echo ""

echo "[9/40] Running check_struct_overflow.py (HARD check)..."
STROVF_RC=0
python3 "$SCRIPT_DIR/check_struct_overflow.py" | tee "$OUTDIR/check_struct_overflow.txt" || STROVF_RC=$?
echo ""

echo "[10/40] Running check_pair_local_size.py (HARD check)..."
PAIRLOCAL_RC=0
python3 "$SCRIPT_DIR/check_pair_local_size.py" | tee "$OUTDIR/check_pair_local_size.txt" || PAIRLOCAL_RC=$?
echo ""

echo "[11/40] Running check_hoisted_polls.py (HARD check)..."
HOISTED_RC=0
if [ ! -f "$CAND_ELF" ]; then
    echo "  FAIL: candidate ELF missing ($CAND_ELF) — cannot run check_hoisted_polls.py"
    HOISTED_RC=1
else
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_hoisted_polls.py" --self-test && \
    FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
      python3 "$SCRIPT_DIR/check_hoisted_polls.py" "$CAND_ELF" --stock "$STOCK" | tee "$OUTDIR/check_hoisted_polls.txt" || HOISTED_RC=$?
fi
echo ""

echo "[12/40] Running check_uninit_local.py (HARD check)..."
UNINITLOC_RC=0
FR30_TOOLCHAIN="${FR30_TOOLCHAIN:-/home/memorai/fr30-toolchain}" \
  python3 "$SCRIPT_DIR/check_uninit_local.py" | tee "$OUTDIR/check_uninit_local.txt" || UNINITLOC_RC=$?
echo ""

echo "[13/40] Running check_call_deref.py (HARD check)..."
CALLDEREF_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_call_deref.py"
    CALLDEREF_RC=1
else
    python3 "$SCRIPT_DIR/check_call_deref.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_call_deref.txt" || CALLDEREF_RC=$?
fi
echo ""
echo "[14/40] Running check_call_const_args.py (HARD check)..."
CALLCONST_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_call_const_args.py"
    CALLCONST_RC=1
else
    python3 "$SCRIPT_DIR/check_call_const_args.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_call_const_args.txt" || CALLCONST_RC=$?
fi
echo ""
echo "[15/40] Running check_scalar_array_globals.py (HARD check)..."
SCALARARR_RC=0
if [ ! -f "$CAND_MAP" ]; then
    echo "  FAIL: candidate map missing ($CAND_MAP) — cannot run check_scalar_array_globals.py"
    SCALARARR_RC=1
else
    python3 "$SCRIPT_DIR/check_scalar_array_globals.py" --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_scalar_array_globals.txt" || SCALARARR_RC=$?
fi
echo ""
echo "[16/40] Running check_mid_entry_dups.py (HARD check)..."
MIDDUP_RC=0
python3 "$SCRIPT_DIR/check_mid_entry_dups.py" --stock "$STOCK" | tee "$OUTDIR/check_mid_entry_dups.txt" || MIDDUP_RC=$?
echo ""
echo "[17/40] Running check_raw_stock_addrs.py (HARD check)..."
RAWADDR_RC=0
if [ -f "$CAND_ELF" ]; then
    python3 "$SCRIPT_DIR/check_raw_stock_addrs.py" "$CAND_ELF" --bin "$BIN" --stock "$STOCK" | tee "$OUTDIR/check_raw_stock_addrs.txt" || RAWADDR_RC=$?
else
    echo "  FAIL: candidate ELF not found at $CAND_ELF (required for check_raw_stock_addrs.py)"
    RAWADDR_RC=2
fi
echo ""
echo "[18/40] Running check_in_stack_params.py (HARD check)..."
INSTK_RC=0
python3 "$SCRIPT_DIR/check_in_stack_params.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_in_stack_params.py" --stock "$STOCK" | tee "$OUTDIR/check_in_stack_params.txt" || INSTK_RC=$?
echo ""
echo "[19/40] Running check_unrecovered_jumptable.py (HARD check)..."
UNRECJT_RC=0
python3 "$SCRIPT_DIR/check_unrecovered_jumptable.py" | tee "$OUTDIR/check_unrecovered_jumptable.txt" || UNRECJT_RC=$?
echo ""
echo "[20/40] Running check_bogus_param_x.py (HARD check)..."
PARAMX_RC=0
python3 "$SCRIPT_DIR/check_bogus_param_x.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_bogus_param_x.py" --stock "$STOCK" | tee "$OUTDIR/check_bogus_param_x.txt" || PARAMX_RC=$?
echo ""
echo "[21/40] Running check_merged_tail_gate.py (HARD check)..."
MTAIL_RC=0
python3 "$SCRIPT_DIR/check_merged_tail_gate.py" --stock "$STOCK" | tee "$OUTDIR/check_merged_tail_gate.txt" || MTAIL_RC=$?
echo ""
echo "[22/40] Running check_mmio_loop_loads.py (HARD check)..."
MMIOLOOP_RC=0
python3 "$SCRIPT_DIR/check_mmio_loop_loads.py" --stock "$STOCK" --cand "$BIN" --elf "$CAND_ELF" --nm "$NM" | tee "$OUTDIR/check_mmio_loop_loads.txt" || MMIOLOOP_RC=$?
echo ""
echo "[23/40] Running check_signed_compares_gate.py (HARD check)..."
SIGNCMP_RC=0
python3 "$SCRIPT_DIR/check_signed_compares.py" --self-test && \
python3 "$SCRIPT_DIR/check_signed_compares_gate.py" --stock "$STOCK" --elf "$CAND_ELF" --nm "$NM" | tee "$OUTDIR/check_signed_compares_gate.txt" || SIGNCMP_RC=$?
echo ""
echo "[24/40] Running check_access_widths_gate.py (HARD check)..."
ACCWIDTH_RC=0
python3 "$SCRIPT_DIR/check_access_widths_gate.py" --stock "$STOCK" --elf "$CAND_ELF" --nm "$NM" | tee "$OUTDIR/check_access_widths_gate.txt" || ACCWIDTH_RC=$?
echo ""
echo "[25/40] Running check_local_oob_gate.py (HARD check)..."
LOCALOOB_RC=0
python3 "$SCRIPT_DIR/check_local_oob_gate.py" | tee "$OUTDIR/check_local_oob_gate.txt" || LOCALOOB_RC=$?
echo ""
echo "[26/40] Running check_int64_abi_gate.py (HARD check)..."
INT64ABI_RC=0
python3 "$SCRIPT_DIR/check_int64_abi_gate.py" --elf "$CAND_ELF" --nm "$NM" --objdump "$OBJDUMP" | tee "$OUTDIR/check_int64_abi_gate.txt" || INT64ABI_RC=$?
echo ""
echo "[27/40] Running check_clang_tidy_gate.py (HARD check)..."
CLANGTIDY_RC=0
python3 "$SCRIPT_DIR/check_clang_tidy_gate.py" | tee "$OUTDIR/check_clang_tidy_gate.txt" || CLANGTIDY_RC=$?
echo ""
echo "[28/40] Running check_io_write_counts.py (HARD check)..."
IOWRITES_RC=0
python3 "$SCRIPT_DIR/check_io_write_counts.py" --elf "$CAND_ELF" --nm "$NM" --objdump "$OBJDUMP" | tee "$OUTDIR/check_io_write_counts.txt" || IOWRITES_RC=$?
echo ""
echo "[29/40] Running check_ptr_offsets.py (HARD check)..."
PTROFF_RC=0
python3 "$SCRIPT_DIR/check_ptr_offsets.py" --elf "$CAND_ELF" --stock "$STOCK" --nm "$NM" --objdump "$OBJDUMP" | tee "$OUTDIR/check_ptr_offsets.txt" || PTROFF_RC=$?
echo ""

echo "[30/40] Running check_reg_unset_subst.py (HARD check)..."
REGUNSETSUBST_RC=0
python3 "$SCRIPT_DIR/check_reg_unset_subst.py" --self-test && \
python3 "$SCRIPT_DIR/check_reg_unset_subst.py" --stock "$STOCK" | tee "$OUTDIR/check_reg_unset_subst.txt" || REGUNSETSUBST_RC=$?
echo ""

echo "[31/40] Running check_short_div.py (HARD check)..."
SHORTDIV_RC=0
python3 "$SCRIPT_DIR/check_short_div.py" --self-test && \
python3 "$SCRIPT_DIR/check_short_div.py" --stock "$STOCK" | tee "$OUTDIR/check_short_div.txt" || SHORTDIV_RC=$?
echo ""

echo "[32/40] Running check_char_signedness.py (HARD check)..."
CHARSIGN_RC=0
python3 "$SCRIPT_DIR/check_char_signedness.py" --self-test && \
python3 "$SCRIPT_DIR/check_char_signedness.py" --stock "$STOCK" | tee "$OUTDIR/check_char_signedness.txt" || CHARSIGN_RC=$?
echo ""

echo "[33/40] Running check_delayed_branch_args.py (HARD check)..."
DELAYBR_RC=0
python3 "$SCRIPT_DIR/check_delayed_branch_args.py" --self-test && \
python3 "$SCRIPT_DIR/check_delayed_branch_args.py" --stock "$STOCK" | tee "$OUTDIR/check_delayed_branch_args.txt" || DELAYBR_RC=$?
echo ""

echo "[34/40] Running check_vtable_call_arity.py (HARD check)..."
VTBLARITY_RC=0
python3 "$SCRIPT_DIR/check_vtable_call_arity.py" --self-test && \
python3 "$SCRIPT_DIR/check_vtable_call_arity.py" --stock "$STOCK" | tee "$OUTDIR/check_vtable_call_arity.txt" || VTBLARITY_RC=$?
echo ""

echo "[35/40] Running check_frame_tail_padding.py (HARD check)..."
FRAMETAIL_RC=0
python3 "$SCRIPT_DIR/check_frame_tail_padding.py" --self-test --stock "$STOCK" | tee "$OUTDIR/check_frame_tail_padding.txt" || FRAMETAIL_RC=$?
echo ""

echo "[36/40] Running check_stack_arg_clobber.py (HARD check)..."
STKCLOB_RC=0
python3 "$SCRIPT_DIR/check_stack_arg_clobber.py" --self-test | tee "$OUTDIR/check_stack_arg_clobber.txt" || STKCLOB_RC=$?
echo ""

echo "[37/42] Running check_copy_loop_oob.py (HARD check)..."
COPYOOB_RC=0
python3 "$SCRIPT_DIR/check_copy_loop_oob.py" --self-test | tee "$OUTDIR/check_copy_loop_oob.txt" || COPYOOB_RC=$?
echo ""

echo "[38/42] Running check_set_flg_patterns.py (HARD check)..."
SETFLG_RC=0
python3 "$SCRIPT_DIR/check_set_flg_patterns.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_set_flg_patterns.py" --stock "$STOCK" | tee "$OUTDIR/check_set_flg_patterns.txt" || SETFLG_RC=$?
echo ""

echo "[39/43] Running check_narrow_struct_width.py (HARD check)..."
NARROWST_RC=0
python3 "$SCRIPT_DIR/check_narrow_struct_width.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_narrow_struct_width.py" --stock "$STOCK" | tee "$OUTDIR/check_narrow_struct_width.txt" || NARROWST_RC=$?
echo ""

echo "[40/44] Running check_dropped_stack_init.py (HARD check)..."
STKINIT_RC=0
python3 "$SCRIPT_DIR/check_dropped_stack_init.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_dropped_stack_init.py" --stock "$STOCK" | tee "$OUTDIR/check_dropped_stack_init.txt" || STKINIT_RC=$?
echo ""

echo "[41/45] Running check_vcall_stack_args.py (HARD check)..."
VCALLSTK_RC=0
python3 "$SCRIPT_DIR/check_vcall_stack_args.py" --self-test --stock "$STOCK" && \
python3 "$SCRIPT_DIR/check_vcall_stack_args.py" --stock "$STOCK" | tee "$OUTDIR/check_vcall_stack_args.txt" || VCALLSTK_RC=$?
echo ""

echo "[42/46] Running check_frm_pad_reads.py (HARD check)..."
FRMPAD_RC=0
python3 "$SCRIPT_DIR/check_frm_pad_reads.py" --self-test && \
python3 "$SCRIPT_DIR/check_frm_pad_reads.py" | tee "$OUTDIR/check_frm_pad_reads.txt" || FRMPAD_RC=$?
echo ""

echo "[43/47] Running check_mmio_rmw_read.py (HARD check)..."
MMIORMW_RC=0
python3 "$SCRIPT_DIR/check_mmio_rmw_read.py" --self-test --stock "$STOCK" | tee "$OUTDIR/check_mmio_rmw_read.txt" || MMIORMW_RC=$?
echo ""

echo "[44/48] Running check_vtable_missing_deref.py (HARD check)..."
VTBLDEREF_RC=0
python3 "$SCRIPT_DIR/check_vtable_missing_deref.py" --self-test | tee "$OUTDIR/check_vtable_missing_deref.txt" || VTBLDEREF_RC=$?
echo ""

echo "[45/48] Running check_menu_item_register_switches.py (HARD check)..."
MIRSW_RC=0
python3 "$SCRIPT_DIR/check_menu_item_register_switches.py" --self-test --stock "$STOCK" | tee "$OUTDIR/check_menu_item_register_switches.txt" || MIRSW_RC=$?
echo ""

echo "[46/49] Running check_unaligned_int_derefs.py (HARD check)..."
UNALDEREF_RC=0
python3 "$SCRIPT_DIR/check_unaligned_int_derefs.py" --self-test | tee "$OUTDIR/check_unaligned_int_derefs.txt" || UNALDEREF_RC=$?
echo ""

echo "[47/50] Running check_call_targets.py (HARD check)..."
CALLTGT_RC=0
python3 "$SCRIPT_DIR/check_call_targets.py" --self-test --git-changed --cand "$BIN" --map "$CAND_MAP" --stock "$STOCK" | tee "$OUTDIR/check_call_targets.txt" || CALLTGT_RC=$?
echo ""

echo "[48/51] Running check_stale_objects.py (HARD check)..."
STALEOBJ_RC=0
python3 "$SCRIPT_DIR/check_stale_objects.py" --self-test --bin "$BIN" | tee "$OUTDIR/check_stale_objects.txt" || STALEOBJ_RC=$?
echo ""

echo "[49/52] Running check_orphan_protos.py (HARD check)..."
ORPHAN_RC=0
ORPHAN_REPO="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel 2>/dev/null || echo "$SCRIPT_DIR/..")"
ORPHAN_BASE="${ORPHAN_BASE:-HEAD~1}"
python3 "$SCRIPT_DIR/check_orphan_protos.py" --self-test --repo "$ORPHAN_REPO" --base "$ORPHAN_BASE" --head HEAD | tee "$OUTDIR/check_orphan_protos.txt" || ORPHAN_RC=$?
echo ""

echo "[50/53] Running check_text_sources.py (HARD check)..."
TEXTSRC_RC=0
python3 "$SCRIPT_DIR/check_text_sources.py" --self-test --repo "$ORPHAN_REPO" | tee "$OUTDIR/check_text_sources.txt" || TEXTSRC_RC=$?
echo ""

echo "[51/54] Running check_cpu_anchors.py (HARD check)..."
CPUANCHOR_RC=0
python3 "$SCRIPT_DIR/check_cpu_anchors.py" --self-test --repo "$ORPHAN_REPO" --base "$ORPHAN_BASE" --head HEAD | tee "$OUTDIR/check_cpu_anchors.txt" || CPUANCHOR_RC=$?
echo ""

echo "[52/55] Running check_typing_codegen.py (INFO: lists functions whose GCC code a typing change altered; never fails)..."
python3 "$SCRIPT_DIR/check_typing_codegen.py" --repo "$ORPHAN_REPO" --base "$ORPHAN_BASE" --head HEAD | tee "$OUTDIR/check_typing_codegen.txt" || true
echo ""

# Step 13: Run 300M-insn full-mode boot with etrace
echo "[43/45] Running 300M-insn full-mode boot..."
FRN_ETRACE="$OUTDIR/trace.etr" \
FRN_ETRACE_MAXINSN=300000000 \
FRN_INPUT_IDLE_IGNORE=2,5,6,23 \
timeout 600 "$QEMU" -M k10d -bios "$BIN" -display none \
  > "$OUTDIR/qemu.log" 2>&1 || echo "WARN: QEMU exited non-zero (expected at max insns)"

TRACESIZE=$(stat -c '%s' "$OUTDIR/trace.etr" 2>/dev/null || echo 0)
echo "  Trace: $TRACESIZE bytes"
echo ""

# Step 7: BADPC scan
echo "[42/43] Scanning for BADPC..."
BADPC=$(grep -c "BADPC" "$OUTDIR/qemu.log" 2>/dev/null || true)
[ -z "$BADPC" ] && BADPC=0
echo "  BADPC count: $BADPC"
if [ "$BADPC" -gt 0 ]; then
    echo "  FAIL: BADPC detected"
    grep "BADPC" "$OUTDIR/qemu.log" | head -5
fi
echo ""

# Step 8: fdiff vs stock (stock FIRST, candidate SECOND — etr.py keys ETR_MAP/ETR_CAND on position)
echo "[42/42] Running etr.py fdiff vs stock (HARD check)..."
FDIFF_RC=0
if [ "$IS_INPLACE" -eq 1 ]; then
    export ETR_CODEBASE="${ETR_CODEBASE:-0x10000000}"
fi
STOCK_TRACE="${STOCK_TRACE:-/home/memorai/k10d-re/traces/harness_stock_9656f98ae9.etr}"
if [ -f "$CAND_MAP" ]; then
    ETR_MAP="$CAND_MAP" ETR_CAND="$BIN" timeout 1800 python3 "$ETR" fdiff "$STOCK_TRACE" "$OUTDIR/trace.etr" > "$OUTDIR/fdiff.txt" 2>&1 || FDIFF_RC=$?
else
    echo "  WARN: candidate map not found at $CAND_MAP — using default (may give 0 matched calls)"
    ETR_CAND="$BIN" timeout 1800 python3 "$ETR" fdiff "$STOCK_TRACE" "$OUTDIR/trace.etr" > "$OUTDIR/fdiff.txt" 2>&1 || FDIFF_RC=$?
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
if [ "$IS_INPLACE" -eq 1 ]; then
    echo "[in-place] Running check_abi_pins.py (HARD check)..."
    if [ ! -f "$CAND_ELF" ]; then
        echo "  FAIL: in-place candidate requires inplace.elf (or in-place firmware_gnu.elf), not found at $CAND_ELF"
        ABI_RC=1
    elif ! command -v "$OBJDUMP" >/dev/null 2>&1 || ! command -v "$NM" >/dev/null 2>&1; then
        echo "  FAIL: FR30 objdump/nm not found or not executable (OBJDUMP=$OBJDUMP NM=$NM)"
        ABI_RC=1
    elif ! "$OBJDUMP" -h "$CAND_ELF" | awk '/ \.ip_/{f=1} END{exit !f}'; then
        echo "  FAIL: in-place candidate ELF $CAND_ELF has no .ip_* sections (missing inplace.elf?)"
        ABI_RC=1
    else
        python3 "$SCRIPT_DIR/check_abi_pins.py" --nm "$NM" "$CAND_ELF" | tee "$OUTDIR/check_abi_pins.txt" || ABI_RC=$?
    fi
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
if [ "$INSTK_RC" -ne 0 ]; then
    echo "  FAIL: check_in_stack_params.py reported in_stack_* placeholders, proto arity mismatches, or callee stack-param shortfalls (rc=$INSTK_RC)"
    GATE_FAIL=1
fi
if [ "$UNRECJT_RC" -ne 0 ]; then
    echo "  FAIL: check_unrecovered_jumptable.py reported UNRECOVERED_JUMPTABLE or halt_baddata artifacts (rc=$UNRECJT_RC)"
    GATE_FAIL=1
fi
if [ "$PARAMX_RC" -ne 0 ]; then
    echo "  FAIL: check_bogus_param_x.py reported bogus dead-at-entry param_xN parameters (rc=$PARAMX_RC)"
    GATE_FAIL=1
fi
if [ "$MTAIL_RC" -ne 0 ]; then
    echo "  FAIL: check_merged_tail_gate.py reported merged-tail constant losses (rc=$MTAIL_RC)"
    GATE_FAIL=1
fi
if [ "$MMIOLOOP_RC" -ne 0 ]; then
    echo "  FAIL: check_mmio_loop_loads.py reported non-volatile MMIO or lost loop-repeated loads (rc=$MMIOLOOP_RC)"
    GATE_FAIL=1
fi
if [ "$SIGNCMP_RC" -ne 0 ]; then
    echo "  FAIL: check_signed_compares_gate.py reported unsigned-vs-signed compare violations (rc=$SIGNCMP_RC)"
    GATE_FAIL=1
fi
if [ "$ACCWIDTH_RC" -ne 0 ]; then
    echo "  FAIL: check_access_widths_gate.py reported binary-vs-stock access-width violations (rc=$ACCWIDTH_RC)"
    GATE_FAIL=1
fi
if [ "$LOCALOOB_RC" -ne 0 ]; then
    echo "  FAIL: check_local_oob_gate.py reported local OOB, escaped frame neighbours, or negative plain-char locals (rc=$LOCALOOB_RC)"
    GATE_FAIL=1
fi
if [ "$INT64ABI_RC" -ne 0 ]; then
    echo "  FAIL: check_int64_abi_gate.py reported 64-bit register-pair ABI, 32-bit >>0x20, or broken __cmpd/__cmpf violations (rc=$INT64ABI_RC)"
    GATE_FAIL=1
fi
if [ "$CLANGTIDY_RC" -ne 0 ]; then
    echo "  FAIL: check_clang_tidy_gate.py reported clang-tidy violations or parse errors (rc=$CLANGTIDY_RC)"
    GATE_FAIL=1
fi
if [ "$IOWRITES_RC" -ne 0 ]; then
    echo "  FAIL: check_io_write_counts.py reported lost non-RAM/MMIO/flash writes (rc=$IOWRITES_RC)"
    GATE_FAIL=1
fi
if [ "$PTROFF_RC" -ne 0 ]; then
    echo "  FAIL: check_ptr_offsets.py reported scaled/shifted struct or pointer offset bugs (rc=$PTROFF_RC)"
    GATE_FAIL=1
fi
if [ "$REGUNSETSUBST_RC" -ne 0 ]; then
    echo "  FAIL: check_reg_unset_subst.py reported bad __frv_reg_unset -> param_K substitutions (rc=$REGUNSETSUBST_RC)"
    GATE_FAIL=1
fi
if [ "$SHORTDIV_RC" -ne 0 ]; then
    echo "  FAIL: check_short_div.py reported Ghidra 16-bit div0u (<< 0x10 / div) bugs (rc=$SHORTDIV_RC)"
    GATE_FAIL=1
fi
if [ "$CHARSIGN_RC" -ne 0 ]; then
    echo "  FAIL: check_char_signedness.py reported -funsigned-char signedness mismatches vs stock extsb (rc=$CHARSIGN_RC)"
    GATE_FAIL=1
fi
if [ "$DELAYBR_RC" -ne 0 ]; then
    echo "  FAIL: check_delayed_branch_args.py reported delayed-branch dropped args or swapped arm constants (rc=$DELAYBR_RC)"
    GATE_FAIL=1
fi
if [ "$VTBLARITY_RC" -ne 0 ]; then
    echo "  FAIL: check_vtable_call_arity.py reported dropped args on direct vtable calls (rc=$VTBLARITY_RC)"
    GATE_FAIL=1
fi
if [ "$FRAMETAIL_RC" -ne 0 ]; then
    echo "  FAIL: check_frame_tail_padding.py reported truncated frame_ structs missing stock tail padding (rc=$FRAMETAIL_RC)"
    GATE_FAIL=1
fi
if [ "$STKCLOB_RC" -ne 0 ]; then
    echo "  FAIL: check_stack_arg_clobber.py reported clobbered outgoing stack arguments (rc=$STKCLOB_RC)"
    GATE_FAIL=1
fi
if [ "$COPYOOB_RC" -ne 0 ]; then
    echo "  FAIL: check_copy_loop_oob.py reported out-of-bounds stack copy loops (rc=$COPYOOB_RC)"
    GATE_FAIL=1
fi
if [ "$SETFLG_RC" -ne 0 ]; then
    echo "  FAIL: check_set_flg_patterns.py reported set_flg_obj eventflag pattern mismatches vs stock (rc=$SETFLG_RC)"
    GATE_FAIL=1
fi
if [ "$NARROWST_RC" -ne 0 ]; then
    echo "  FAIL: check_narrow_struct_width.py reported 32-bit values truncated via narrow struct fields (rc=$NARROWST_RC)"
    GATE_FAIL=1
fi
if [ "$STKINIT_RC" -ne 0 ]; then
    echo "  FAIL: check_dropped_stack_init.py reported unwritten stack arrays initialized in stock (rc=$STKINIT_RC)"
    GATE_FAIL=1
fi
if [ "$VCALLSTK_RC" -ne 0 ]; then
    echo "  FAIL: check_vcall_stack_args.py reported indirect/vtable calls missing 5th+ stack args (rc=$VCALLSTK_RC)"
    GATE_FAIL=1
fi
if [ "$FRMPAD_RC" -ne 0 ]; then
    echo "  FAIL: check_frm_pad_reads.py reported reads into uninitialized _frm._pad_* regions (rc=$FRMPAD_RC)"
    GATE_FAIL=1
fi
if [ "$MMIORMW_RC" -ne 0 ]; then
    echo "  FAIL: check_mmio_rmw_read.py reported dropped volatile 16-bit full-mask MMIO RMW reads (rc=$MMIORMW_RC)"
    GATE_FAIL=1
fi
if [ "$VTBLDEREF_RC" -ne 0 ]; then
    echo "  FAIL: check_vtable_missing_deref.py reported missing-deref vtable loads (rc=$VTBLDEREF_RC)"
    GATE_FAIL=1
fi
if [ "$MIRSW_RC" -ne 0 ]; then
    echo "  FAIL: check_menu_item_register_switches.py reported scrambled menu_item_register switch item IDs (rc=$MIRSW_RC)"
    GATE_FAIL=1
fi
if [ "$UNALDEREF_RC" -ne 0 ]; then
    echo "  FAIL: check_unaligned_int_derefs.py reported unaligned scalar-base pointer derefs (rc=$UNALDEREF_RC)"
    GATE_FAIL=1
fi
if [ "$CALLTGT_RC" -ne 0 ]; then
    echo "  FAIL: check_call_targets.py reported binary-vs-stock direct call-target mismatches (rc=$CALLTGT_RC)"
    GATE_FAIL=1
fi
if [ "$STALEOBJ_RC" -ne 0 ]; then
    echo "  FAIL: check_stale_objects.py reported stale or orphaned object files (rc=$STALEOBJ_RC)"
    GATE_FAIL=1
fi
if [ "$ORPHAN_RC" -ne 0 ]; then
    echo "  FAIL: check_orphan_protos.py reported orphaned/duplicated funcs.h prototypes (rc=$ORPHAN_RC)"
    GATE_FAIL=1
fi
if [ "$TEXTSRC_RC" -ne 0 ]; then
    echo "  FAIL: check_text_sources.py found a cpu/ source with NUL/control bytes or invalid UTF-8 -- grep skips such files (rc=$TEXTSRC_RC)"
    GATE_FAIL=1
fi
if [ "$CPUANCHOR_RC" -ne 0 ]; then
    echo "  FAIL: check_cpu_anchors.py reported renamed, dropped, or duplicate @k10d anchors in cpu/src/ (rc=$CPUANCHOR_RC)"
    GATE_FAIL=1
fi
# fdiff is a HARD check: a store divergence (rc 2), stores compared over too few aligned calls (rc 3, e.g. a
# name skew between etr.py and the candidate map), a crash or the 1800 s timeout (124) all fail the gate.
if [ "$FDIFF_RC" -ne 0 ] || [ ! -s "$OUTDIR/fdiff.txt" ]; then
    case "$FDIFF_RC" in
        2)   echo "  FAIL: etr.py fdiff: STORE divergence vs stock (see $OUTDIR/fdiff.txt)";;
        3)   echo "  FAIL: etr.py fdiff: alignment collapse -- stores compared over too few calls ($(grep -m1 'ALIGNMENT COLLAPSE' "$OUTDIR/fdiff.txt" | cut -c1-160))";;
        124) echo "  FAIL: etr.py fdiff timed out (1800 s)";;
        *)   echo "  FAIL: etr.py fdiff did not complete (rc=$FDIFF_RC, $(wc -l < "$OUTDIR/fdiff.txt" 2>/dev/null || echo 0) lines)";;
    esac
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
