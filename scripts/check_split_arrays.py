#!/usr/bin/env python3
"""check_split_arrays.py — find stack ARRAYS that Ghidra split into separate scalar locals.

Ghidra names stack locals by frame offset (uStack_14 = 0x14 below the frame top). When the original
code fills a local array and passes its address, Ghidra often emits one scalar per element
    uint16_t uStack_14; uint16_t uStack_12; ...     puVar7 = &uStack_14;
and the tree inherits it. fcc then lays the scalars out however it likes, so `&uStack_14 + 1` is
no longer uStack_12: the callee reads garbage (t1 #4378, initialize_exposure_metering_state passed
a 6 x uint16_t table to cls_106210ec_new; stock: sth r4,@(r14,-12..-2), base r14-12).

Reported: a scalar local whose ADDRESS is taken and which starts a run of >= 2 same-type scalars at
consecutive offsets (offset step == element size). That run is the array.
  check_split_arrays.py [--list]
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'bool': 1, 'undefined1': 1,
      'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'undefined2': 2,
      'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4, 'float': 4}
DECL = re.compile(r'^\s+(\w+)\s+([a-z]{1,3}Stack_([0-9a-f]+)|local_([0-9a-f]+))\s*;', re.M)

def runs(text):
    locs = {}
    # members of a local `struct { ... } _cfg_N;` block are not function locals
    blocks = [(m.start(), m.end()) for m in re.finditer(r'\bstruct\s*\{[^{}]*\}', text)]
    for m in DECL.finditer(text):
        if any(a <= m.start() < b for a, b in blocks): continue
        ty, name = m.group(1), m.group(2)
        if ty not in SZ: continue
        off = int(m.group(3) or m.group(4), 16)
        locs[name] = (ty, off)
    # group by element SIZE, not type name: `uint pair_hi; uint32_t pair_lo;` is one 8-byte pair
    byoff = {(SZ[ty], off): n for n, (ty, off) in locs.items()}
    out = []
    for n, (ty, off) in locs.items():
        if not re.search(r'&\s*%s\b' % n, text): continue
        es, run, o = SZ[ty], [n], off - SZ[ty]
        while (es, o) in byoff:
            run.append(byoff[(es, o)]); o -= es
        if len(run) >= 2: out.append((ty, run))
    return out

def fix(text):
    """merge each maximal run into one array (Ghidra's own convention: au<Stack>_<offset of element 0>),
    every scalar use -> arr[i]. Overlapping runs (address taken mid-array) collapse into the largest."""
    rs = sorted(runs(text), key=lambda r: -len(r[1]))
    taken, merged = set(), []
    for ty, run in rs:
        if taken & set(run): continue
        taken |= set(run); merged.append((ty, run))
    n = 0
    for ty, run in merged:
        off = re.search(r'_([0-9a-f]+)$', run[0]).group(1)
        arr = 'auStack_%s' % off
        while re.search(r'\b%s\b' % arr, text): arr += '_'
        lines = text.split('\n')
        decl = {}
        for i, l in enumerate(lines):
            m = re.fullmatch(r'\s+(\w+)\s+(%s)\s*;' % '|'.join(run), l)
            if m: decl[m.group(2)] = (i, m.group(1))
        if len(decl) != len(run): continue
        # one element type for the array (the unsigned one of that size); an element whose own type
        # differs (int beside uint32_t) keeps it through a typed access, so signedness never changes
        es = SZ[decl[run[0]][1]]
        aty = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}[es]
        idx = sorted(i for i, _ in decl.values())
        lines[idx[0]] = '  %s %s[%d];' % (aty, arr, len(run))
        for i in reversed(idx[1:]): del lines[i]
        text = '\n'.join(lines)
        for i, v in enumerate(run):
            vt = decl[v][1]
            same = vt == aty or (vt, aty) in (('uint', 'uint32_t'), ('ushort', 'uint16_t'), ('byte', 'uint8_t'))
            ref = '%s[%d]' % (arr, i) if same else '(*(%s *)&%s[%d])' % (vt, arr, i)
            text = re.sub(r'&\s*%s\b' % v, '&' + ref if same else '(%s *)&%s[%d]' % (vt, arr, i), text)
            text = re.sub(r'\b%s\b' % v, ref, text)
        n += 1
    return text, n

if __name__ == '__main__' and '--fix' in sys.argv:
    tot = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        new, n = fix(t)
        if n:
            tot += n
            if '--apply' in sys.argv: open(p, 'w', encoding='utf-8').write(new)
    print('split arrays merged: %d%s' % (tot, '' if '--apply' in sys.argv else ' (dry run)'))
    sys.exit(0)

if __name__ == '__main__':
    tot = 0; files = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        r = runs(open(p, encoding='utf-8', errors='replace').read())
        if r: files.append((os.path.relpath(p, ROOT), r)); tot += len(r)
    print('check_split_arrays: %d split array(s) in %d file(s)' % (tot, len(files)))
    for f, r in files[:None if '--list' in sys.argv else 15]:
        for ty, run in r: print('  %s  %s[%d]  %s' % (f, ty, len(run), ' '.join(run)))
    sys.exit(1 if tot else 0)
