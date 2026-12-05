"""k10d_headers.py — the ONE reader of @k10d origVA declarations in the source tree.

A source file declares the original function(s) it implements in its leading comment block:

    /* @k10d name @ 0x1000e6ac          (C)
    ; @k10d name @ 0x1000ea00           (asm)

A byte-faithful asm harvest of a function the catalog over-split declares its ROOT entry first,
then every INTERIOR entry it subsumes (fall-through fragments, call-return sites, extra entry
points of hand-written kernel code), each with its own exported label in the body. All of them are
real symbols at real original addresses, so every consumer (fnptr relocation, syms pruning,
asmdiff, trace mapping) must see all of them, not just the first.

The header ends at the first assembler directive / C token after the comment block; @k10d text
appearing later in a body is not a declaration.
"""
import glob, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = re.compile(r'@k10d\s+([A-Za-z0-9_]+)\s+@\s+0x([0-9a-fA-F]+)')


def header_text(path):
    out = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            s = line.strip()
            if not s or s.startswith((';', '/*', '*', '//')) or s.endswith('*/'):
                out.append(line)
                continue
            break
    return ''.join(out)


def entries(path):
    """[(name, origVA), ...] — root first."""
    return [(m.group(1), int(m.group(2), 16)) for m in HDR.finditer(header_text(path))]


def source_files(c=True, asm=True):
    fs = []
    if c: fs += glob.glob(os.path.join(ROOT, "cpu", "src", "*", "*.c"))
    if asm: fs += [p for p in glob.glob(os.path.join(ROOT, "cpu", "gen", "*.asm"))
                   if os.path.basename(p) != "syms.asm"]
    return sorted(fs)


def all_entries(c=True, asm=True):
    """[(name, origVA, path), ...] over the whole tree."""
    return [(n, va, p) for p in source_files(c, asm) for n, va in entries(p)]
