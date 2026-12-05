#!/bin/sh
# check_uninit.sh — every local read before it is written, by gcc's dataflow (-Wuninitialized).
#
# An uninitialised read in the decompiled C is a data flow stock has and the C lost: a struct split
# into separate locals (copy_setting_into_buffer passed uninitialised words instead of the record),
# a dropped store (pop_stack_frame_and_swap), a frame alias (wait_and_copy_status_word), a register
# "pass-through" returning an unset local (return_r4_passthrough_*), extraout_r4 / in_stack_N
# placeholders. Triage every definite hit against stock (frdis) and fix the class with a tool.
#
#   scripts/check_uninit.sh [OUT]      (default /tmp/uninit.txt)
# Prints: total warnings, definite ("is used uninitialized"), files, and the definite hits grouped by
# variable-name pattern. Needs the fr30 gcc (FR30_GCC, default /home/memorai/fr30-toolchain/bin/fr30-elf-gcc)
# and the GNU build's compat headers (GNU_COMPAT, default /home/memorai/k10d-firmware-gnu/gnu-compat/include).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=${1:-/tmp/uninit.txt}
G=${FR30_GCC:-/home/memorai/fr30-toolchain/bin/fr30-elf-gcc}
COMPAT=${GNU_COMPAT:-/home/memorai/k10d-firmware-gnu/gnu-compat/include}
cd "$ROOT"
find cpu/src -name '*.c' | xargs -P 32 -n 40 sh -c 'for f; do "$0" -O2 -std=gnu89 -ffreestanding -funsigned-char \
  -fleading-underscore -fno-strict-aliasing -fwrapv -Wuninitialized -Wmaybe-uninitialized \
  -Wno-implicit-function-declaration -Wno-int-conversion -Wno-incompatible-pointer-types \
  -I "'"$COMPAT"'" -I cpu/include -c "$f" -o /dev/null 2>&1 | grep -E "warning: .*(is used uninitialized|may be used uninitialized)" || true; done' "$G" > "$OUT"
echo "warnings: $(wc -l < "$OUT")   definite: $(grep -c 'is used uninitialized' "$OUT")   files: $(cut -d: -f1 "$OUT" | sort -u | wc -l)"
grep 'is used uninitialized' "$OUT" | sed -E "s/.*'([A-Za-z_]+)[0-9a-f_]*'.*/\1/" | sort | uniq -c | sort -rn
