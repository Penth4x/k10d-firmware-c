#!/usr/bin/env python3
"""gen_link_cmd.py <codebase> — emit the fr30-elf-ld command line for mode-A packed-overlay.
--section-start for every LOCATEd section in cpu/gen/*.asm, CODE at codebase, entry _reset_entry.
SYSTRAP (REL) is NOT pinned — it flows after CODE. ABS sections (ENTRY, CRT0) get their addresses.
Also includes a linker script that defines all kernel data symbols at their absolute addresses.
"""
import glob, os, re, sys

CODEBASE = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x10840000
HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GEN = os.path.join(HERE, 'cpu', 'gen')

# Collect every LOCATEd section -> address
loc = {}
for f in glob.glob(os.path.join(GEN, '*.asm')):
    for line in open(f, errors='replace'):
        m = re.match(r'\s*\.SECTION\s+(\w+),\s*\w+,\s*LOCATE=0x([0-9a-fA-F]+)', line)
        if m:
            loc[m.group(1)] = int(m.group(2), 16)

# ld command: CODE base + entry + section-start for each located section
# SYSTRAP is REL (not LOCATEd) — pin it past .text end so thunks land at their
# original addresses (0x10a40030+ in the fcc build). Without this, ld puts it at 0.
SYSTRAP_BASE = 0x10a40000
parts = ['-T', os.path.join(HERE, 'k10d-gnu.lk'),
         '-Ttext', '%x' % CODEBASE, '-e', '_reset_entry',
         '--section-start', 'SYSTRAP=%x' % SYSTRAP_BASE]
for name in sorted(loc):
    parts += ['--section-start', '%s=%x' % (name, loc[name])]

# Print as a single line of args (the objects are appended by the Makefile)
print(' '.join(parts))
