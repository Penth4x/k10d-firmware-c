#!/bin/bash
# sfwine.sh — run a SOFTUNE FR tool under wine and EXIT NON-ZERO on any failure the tool itself
# hides. fcc911s / FASM911S / FLNK911S routinely exit 0 while (a) printing an E####/F#### error or
# fatal diagnostic, or (b) leaving no output file / a TRUNCATED one (a wine loader-timeout crash
# mid-write). Every caller that trusted the exit code then linked stale or missing code silently —
# the entire class of "DIAG DONE but the obj is from hours ago" bugs. This wrapper turns those into
# a hard non-zero exit so the build aborts at the point of failure instead of masking it.
#
# Usage:
#   sfwine.sh [--out <file>] [--obj] [--asm] -- <TOOL.EXE> <wine args...>
#     --out <file>   require <file> to exist and be non-empty after the run
#     --obj          additionally require <file> to end in SOFTUNE's 0xfa module-terminator byte
#                    (a valid relocatable/object; a truncated wine-crash obj lacks it)
#     --asm          additionally require <file> to contain fcc's `.END` completion marker. fcc under
#                    a wine loader-timeout can exit 0 after writing only the .GLOBAL boilerplate and
#                    NONE of the function body (cut off mid-line), leaving a large-but-truncated .asm
#                    that assembles to a symbol-less obj and only surfaces as an E4305L unresolved at
#                    the final link. A complete fcc .asm always ends with `.END`.
# Only ERROR (E####) and FATAL (F####) diagnostics fail the run; W#### warnings are passed through
# untouched (the decompiled sources emit unavoidable W1450B "long long" and W1167B approximate-type
# noise — warnings are not failures). Stdout/stderr of the tool are passed through unchanged so
# existing log scraping still works.
set -u
OUT=""; OBJ=0; ASM=0
while [ $# -gt 0 ]; do
  case "$1" in
    --out) OUT="$2"; shift 2;;
    --obj) OBJ=1; shift;;
    --asm) ASM=1; shift;;
    --) shift; break;;
    *) break;;
  esac
done
[ $# -ge 1 ] || { echo "sfwine.sh: no tool given" >&2; exit 64; }

# SOFTUNE prints diagnostics as:  *** <file>(<line>) E4020B: <text>   (also W####B / F####L)
err=$(wine "$@" 2>&1); rc=$?
printf '%s\n' "$err"

# 1) any Error (E) or Fatal (F) diagnostic => fail, whatever the exit code said. (Warnings pass.)
# A real SOFTUNE diagnostic is `E####<letter>:` / `F####<letter>:` (e.g. E4020B:, F9998L:) — four
# digits, a severity letter, a colon. Match ONLY that: wine's own loader-timeout stderr contains bare
# digit runs (E53121460) that must NOT be mistaken for a compile error (that false-aborts the build).
if printf '%s\n' "$err" | grep -qE '[EF][0-9]{4}[A-Z]:'; then
  echo "sfwine.sh: FAIL — tool emitted an E/F diagnostic (exit was $rc)" >&2
  exit 2
fi
# 2) the tool's own non-zero exit still counts.
if [ "$rc" -ne 0 ]; then
  echo "sfwine.sh: FAIL — tool exited $rc" >&2
  exit "$rc"
fi
# 4) output-file existence / validity, the silent-truncation class.
if [ -n "$OUT" ]; then
  if [ ! -s "$OUT" ]; then
    echo "sfwine.sh: FAIL — expected output '$OUT' missing or empty" >&2
    exit 4
  fi
  if [ "$OBJ" -eq 1 ]; then
    last=$(tail -c1 "$OUT" 2>/dev/null | od -An -tx1 | tr -d ' \n')
    if [ "$last" != "fa" ]; then
      echo "sfwine.sh: FAIL — '$OUT' is truncated (no 0xfa SOFTUNE terminator; last byte=$last)" >&2
      exit 5
    fi
  fi
  if [ "$ASM" -eq 1 ]; then
    # fcc completed only if the .asm carries its `.END` marker; a wine-timeout truncation omits it.
    if ! grep -q '^[[:space:]]*\.END\b' "$OUT" 2>/dev/null; then
      echo "sfwine.sh: FAIL — '$OUT' is a truncated fcc output (no .END marker; function body missing)" >&2
      exit 6
    fi
  fi
fi
exit 0
