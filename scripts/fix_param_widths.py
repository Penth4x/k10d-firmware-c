#!/usr/bin/env python3
"""fix_param_widths.py -- parameters declared narrower than the corrected Ghidra decompile says.

The companion's first decompile ran with fr.sinc's `dmovh r13,@dir` storing only r13's low byte, so Ghidra
inferred an 8-bit parameter wherever a function passed its argument straight to a halfword I/O register:
write_three_globals(uint8_t) truncated the link timeout 0x30d3 to 0xd3, the companion's link timer expired
~60x early and the first CPUCOM packet to the main CPU was abandoned. regen_companion_from_ghidra.py kept the
old signatures, so the corrected decompile (pseudo_dsp_v2_d348) is the reference here.

A parameter is widened (to uint16_t or uint32_t, keeping its name) where the corrected decompile's parameter in
the same position is wider. Both the prototype in funcs.h and the function's definition change. Parameters
that are pointers on either side, and functions whose parameter counts differ, are listed, not changed.

  K10D_TREE=companion python3 scripts/fix_param_widths.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE

PSEUDO = '/home/memorai/k10d-re/harness2/pseudo_dsp_v2_d348'
W = {'undefined1': 1, 'byte': 1, 'char': 1, 'uchar': 1, 'bool': 1, 'uint8_t': 1, 'int8_t': 1, 'signed char': 1,
     'unsigned char': 1, 'undefined2': 2, 'short': 2, 'ushort': 2, 'uint16_t': 2, 'int16_t': 2,
     'unsigned short': 2, 'undefined4': 4, 'int': 4, 'uint': 4, 'uint32_t': 4, 'int32_t': 4, 'long': 4,
     'ulong': 4, 'undefined': 4, 'unsigned int': 4, 'unsigned long': 4}
WIDE = {2: 'uint16_t', 4: 'uint32_t'}

def params(sig):
    s = sig.strip()
    if s in ('', 'void'): return []
    out = []
    for p in s.split(','):
        p = p.strip(); m = re.match(r'(.*?)(\w+)$', p)
        out.append((m.group(1).strip(), m.group(2)) if m else (p, ''))
    return out

def width(t):
    if '*' in t: return 'ptr'
    return W.get(re.sub(r'\b(volatile|const)\b', '', t).strip())

def main():
    apply = '--apply' in sys.argv
    fh = os.path.join(ROOT, TREE, 'include', 'funcs.h'); H = open(fh).read()
    changed = 0; skipped = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h: continue
        name, va = h.group(1), int(h.group(2), 16)
        ref = os.path.join(PSEUDO, '0x%x.c' % va)
        if not os.path.exists(ref): continue
        rm = re.search(r'^[^\n(]*\b\w+\s*\(([^)]*)\)\s*\n\s*\{', open(ref, errors='replace').read(), re.M)
        dm = re.search(r'(\n[^\n(]*\b%s\s*\()([^)]*)(\)\s*\n\s*\{)' % re.escape(name), t)
        if not rm or not dm: continue
        ours, theirs = params(dm.group(2)), params(rm.group(1))
        if len(ours) != len(theirs):
            if any(width(a) in (1, 2) for a, _ in ours): skipped.append('%s: %d params here, %d in the decompile' % (name, len(ours), len(theirs)))
            continue
        new = list(ours); why = []
        for i, ((ot, on), (tt, _)) in enumerate(zip(ours, theirs)):
            wo, wt = width(ot), width(tt)
            if wo in (1, 2) and wt in (2, 4) and wt > wo:
                new[i] = (WIDE[wt], on); why.append('%s %s -> %s' % (on, ot, WIDE[wt]))
            elif wo in (1, 2) and wt == 'ptr':
                skipped.append('%s: %s is %s here, a pointer in the decompile' % (name, on, ot))
        if not why: continue
        changed += 1
        print('  %-44s %s' % (name, ', '.join(why)))
        if apply:
            ps = ', '.join('%s %s' % x for x in new)
            t = t[:dm.start(2)] + ps + t[dm.end(2):]
            open(p, 'w').write(t)
            H, n = re.subn(r'(\b%s\s*\()[^)]*(\)\s*;)' % re.escape(name), lambda m: m.group(1) + ps + m.group(2), H)
            if n != 1: print('    !! funcs.h has %d prototypes of %s' % (n, name))
    if apply: open(fh, 'w').write(H)
    for s in skipped: print('  ?  ' + s)
    print('%d functions with parameters narrower than the corrected decompile%s; %d listed for review'
          % (changed, ' (widened)' if apply else '', len(skipped)))

if __name__ == '__main__':
    main()
