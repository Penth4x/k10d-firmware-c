#!/bin/bash
# Comparisons that are always true/false under fcc's types (plain char is UNSIGNED in fcc911s with our
# flags: LDUB alone; Ghidra's char is signed). gcc with -funsigned-char reports them as -Wtype-limits.
# A compiler never emits a test that cannot change the outcome, so every hit is a decompile type bug.
# Usage: type_limits.sh [file.c ...]   (default: every cpu/src file). Prints file:line:col: warning ...
cd "$(dirname "$0")/.." || exit 2
files=("$@"); [ ${#files[@]} -eq 0 ] && mapfile -t files < <(find cpu/src -name '*.c' | sort)
printf '%s\n' "${files[@]}" | xargs -P 16 -I{} sh -c '/home/memorai/fr30-toolchain/bin/fr30-elf-gcc -fsyntax-only \
  -std=gnu89 -ffreestanding -funsigned-char -fleading-underscore -Wtype-limits -Wno-implicit-function-declaration \
  -Wno-int-conversion -Wno-incompatible-pointer-types -I /home/memorai/k10d-firmware-gnu/gnu-compat/include \
  -I cpu/include "{}" 2>&1 | grep "Wtype-limits"' | sort
