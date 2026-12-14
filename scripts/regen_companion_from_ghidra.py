#!/usr/bin/env python3
"""regen_companion_from_ghidra.py -- replace companion function BODIES with the corrected Ghidra decompile.

The corrected setup (fr.sinc dmovh/dmovb fixed, volatile io block 0x0-0xfff) re-decompiled every companion
function into k10d-re/harness2/pseudo_dsp_v2_d348/0x<va>.c. For each file named on the command line (or listed
in a file with @list), this keeps the current header comment and signature (so funcs.h and every caller stay
valid) and takes the body from the new decompile, converted to the tree's conventions:
  - FUN_000xxxxx callees -> the tree's name for that address (data/companion_functions.tsv)
  - scalar references to an absolute low address (I/O 0x0-0xfff, RAM 0x3c000-0x3ffff) under any of Ghidra's
    names (DAT_, _DAT_, Ram, bRam, uRam, cRam, UNK_) -> IO8/IO16/IO32(addr) at the width stock accesses it
    with in this function (declare_new_globals.widths_in_stock), default 8; where stock uses one address at two
    widths, Ghidra's name picks the site's (site_width). Address-of and indexed uses
    keep the symbol name.
  - interrupt state (fr.sinc emits these as pcodeops so the decompiler keeps them, d349):
    setILM(n) -> __set_il(n), andCCR(0xef) -> __DI(), orCCR(0x10) -> __EI(), readPS()/writePS(v) ->
    companion_read_ps()/companion_write_ps(v) (gen/crt0.asm). Ghidra restores a saved PS through a pointer
    to its stack slot (P = &X; X = readPS(); ... writePS(*P)); that becomes writePS(X). Any other
    andCCR/orCCR value is left as it is and fails to compile: it needs a look, not a guess.

  K10D_TREE=companion python3 scripts/regen_companion_from_ghidra.py @/path/list.txt | file.c ...
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
os.environ.setdefault('K10D_TREE', 'companion')
sys.path.insert(0, HERE)
from declare_new_globals import widths_in_stock

NEW = os.environ.get('REGEN_SRC', '/home/memorai/k10d-re/harness2/pseudo_dsp_v3_d349')
NAMES = {}
for l in open(os.path.join(HERE, 'data', 'companion_functions.tsv')):
    if l.startswith('#'): continue
    f = l.split('\t'); NAMES[int(f[0], 16)] = f[3].strip()

# a file written or fixed by hand from stock says so; regenerating it would silently undo that work
HAND = re.compile(r'stock[ :)(]|stock\'s|[Ww]ritten from|by hand|__asm|companion_(read|write)_ps|frm_|frame_\.|^static ', re.M)

SYM = re.compile(r'(?<![\w&])(?:_?DAT_|[bcu]?Ram|UNK_)(000[0-9a-f]{5})\b(?!\s*\[)')

def interrupt_state(body):
    body = re.sub(r'\bsetILM\((0x[0-9a-f]+|\d+)\)', r'__set_il(\1)', body)
    body = re.sub(r'\bandCCR\(0xef\)', '__DI()', body)
    body = re.sub(r'\borCCR\(0x10\)', '__EI()', body)
    body = re.sub(r'\breadPS\(\)', 'companion_read_ps()', body)
    for m in re.finditer(r'\n\s*(\w+) = &(\w+);', body):
        ptr, slot = m.group(1), m.group(2)
        if re.search(r'writePS\(\*%s\)' % ptr, body):
            body = re.sub(r'writePS\(\*%s\)' % ptr, 'writePS(%s)' % slot, body)
            if len(re.findall(r'\b%s\b' % ptr, body)) == 2:          # the declaration and this assignment
                body = body.replace(m.group(0), '', 1)
                body = re.sub(r'\n\s*[\w ]+\*\s*%s;' % ptr, '', body, count=1)
    body = re.sub(r'\bwritePS\(', 'companion_write_ps(', body)
    if len(re.findall(r'\bin_r15\b', body)) == 1:
        body = re.sub(r'\n\s*BADSPACEBASE \*in_r15;', '', body)
    return body

def convert(body, va):
    body = interrupt_state(body)
    body = re.sub(r'\bFUN_(000[0-9a-f]{5})\b', lambda m: NAMES.get(int(m.group(1), 16), m.group(0)), body)
    return SYM.sub(lambda m: io_width_name(m, va), body)

def site_width(name, ws):
    """the width of one access. Stock can use one address at two widths in one function (a halfword and its
    low byte); Ghidra's name then tells the sites apart: DAT_ (and bRam/cRam) is the data's own type, the
    byte, while _DAT_ (an access at a different size), uRam and Ram are the other width. When stock uses a
    halfword and a word there, the name cannot decide: None."""
    if not ws: return 8
    if len(ws) == 1: return next(iter(ws))
    if name.startswith(('DAT_', 'bRam', 'cRam')): return 8 if 8 in ws else None
    rest = sorted(ws - {8})
    return rest[0] if len(rest) == 1 else None      # {16, 32}: the name cannot tell them apart

def io_width_name(m, va):
    a = int(m.group(1), 16)
    if not (a < 0x1000 or 0x3c000 <= a < 0x40000): return m.group(0)
    w = site_width(m.group(0), widths_in_stock(va, every=True).get(a, set()))
    if w is None: return 'IO_AMBIGUOUS(0x%x)' % a          # does not compile: needs a look
    return '%s(0x%x)' % ({8: 'IO8', 16: 'IO16', 32: 'IO32'}[w], a)

def main():
    files = []
    for a in sys.argv[1:]:
        if a.startswith('@'): files += [x.strip() for x in open(a[1:]) if x.strip()]
        else: files.append(a)
    src = {os.path.basename(p): p for p in glob.glob(os.path.join(ROOT, 'companion', 'src', '*', '*.c'))}
    done = 0
    for f in files:
        p = src.get(os.path.basename(f))
        if not p: print('  no such file', f); continue
        t = open(p).read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600]); va = int(m.group(2), 16)
        if HAND.search(t):
            print('  hand-written, not regenerated:', os.path.basename(p)); continue
        nf = os.path.join(NEW, '0x%x.c' % va)
        if not os.path.exists(nf): print('  no new decompile for', f); continue
        new = open(nf).read()
        nb = new[new.index('{'):]
        i = t.index('{', t.index('\n', t.index('#include "funcs.h"')))
        head = t[:i]
        if 'bits8.h' not in head: head = head.replace('#include "funcs.h"\n', '#include "funcs.h"\n#include "bits8.h"\n', 1)
        open(p, 'w').write(head + convert(nb, va).rstrip() + '\n')
        done += 1
    print('regenerated %d of %d' % (done, len(files)))

if __name__ == '__main__':
    main()
