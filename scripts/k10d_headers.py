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
C_DECL_HDR = re.compile(r'^/\*\s*@k10d\s+([A-Za-z0-9_]+)\s+@\s+0x([0-9a-fA-F]+)', re.M)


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
    """[(name, origVA), ...] — root first.

    For .asm files, scans only the leading comment block (matching interior entries).
    For .c files, scans both the leading comment block and any top-level `/* @k10d name @ 0xVA`
    function headers so multi-function class .c files work identically to 1-func-per-file.
    """
    if path.endswith('.c'):
        txt = open(path, encoding="utf-8", errors="replace").read()
        out = []
        seen = set()
        lead = []
        for line in txt.splitlines(True):
            s = line.strip()
            if not s or s.startswith(('/*', '*', '//')) or s.endswith('*/'):
                lead.append(line)
                continue
            break
        for m in HDR.finditer(''.join(lead)):
            item = (m.group(1), int(m.group(2), 16))
            if item not in seen:
                seen.add(item)
                out.append(item)
        for m in C_DECL_HDR.finditer(txt):
            item = (m.group(1), int(m.group(2), 16))
            if item not in seen:
                seen.add(item)
                out.append(item)
        return out
    return [(m.group(1), int(m.group(2), 16)) for m in HDR.finditer(header_text(path))]


def iter_functions(path):
    """Yield (name, origVA, func_text) for each @k10d function in a C file.

    For a single-function .c file, yields one tuple with the full file text.
    For a multi-function class .c file, slices at each top-level `/* @k10d ...` header.
    """
    txt = open(path, encoding="utf-8", errors="replace").read()
    matches = list(C_DECL_HDR.finditer(txt))
    if len(matches) <= 1:
        ents = entries(path)
        if ents:
            yield (ents[0][0], ents[0][1], txt)
        return
    for i, m in enumerate(matches):
        start = m.start()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(txt)
        yield (m.group(1), int(m.group(2), 16), txt[start:end])


def source_files(c=True, asm=True):
    fs = []
    if c: fs += glob.glob(os.path.join(ROOT, "cpu", "src", "*", "*.c"))
    if asm: fs += [p for p in glob.glob(os.path.join(ROOT, "cpu", "gen", "*.asm"))
                   if os.path.basename(p) != "syms.asm"]
    return sorted(fs)


def all_entries(c=True, asm=True):
    """[(name, origVA, path), ...] over the whole tree."""
    return [(n, va, p) for p in source_files(c, asm) for n, va in entries(p)]
