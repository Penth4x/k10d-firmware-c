#!/usr/bin/env python3
"""check_escaped_frame_neighbours.py — a local whose ADDRESS is passed to a call, followed in the stock
frame by locals the function only WRITES: the callee reads them through the pointer.

Ghidra names frame slots by offset below the frame top (auStack_34 = r14-0x34). init_object_state_once
passed auStack_34 (uint8_t[4]) to init_three_buffer_pools, which reads *(p+4) = uStack_30 = 2 — fcc lays
the locals out independently, the callee read 0 (t31 #25305). check_split_arrays only merges runs of
EQUAL element size; this one mixes a byte array with words.

Reported: local X (address-taken as a call argument) at offset o with a write-only local within the 16
bytes above it.

--fix merges X and the OBJECT above it into one local struct laid out as the stock frame (the tree's
_cfg_N idiom). The object is every CONTIGUOUS local upward from X that is write-only or address-taken
(an object a callee sees: init_object_with_two_ids_1048f478's message runs from iStack_30 through its
vtable pointer at +0x10 to uStack_c). Every local in that range is a field — pointers and cls_* structs
included (sizes from structs.h); padding only where stock has an unnamed gap; a local of unknown size
aborts the group (never pad over a real local: that dropped puStack_2c and the vtable, and the
destructor jumped through garbage).
  check_escaped_frame_neighbours.py [--list] | --fix [--apply]
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'bool': 1, 'uint16_t': 2, 'int16_t': 2,
      'short': 2, 'ushort': 2, 'undefined2': 2, 'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4,
      'float': 4, 'uintptr_t': 4, 'code': None}
DECL = re.compile(r'^[ \t]+((?:const\s+)?\w+)\s*(\*+)?\s*(a?[a-z]{1,3}Stack_([0-9a-f]+))\s*(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;[^\n]*$', re.M)

_STRUCTS = None
def struct_size(name):
    """size of a cls_*/named struct from structs.h (sequential members, the generator emits explicit pads)"""
    global _STRUCTS
    if _STRUCTS is None:
        _STRUCTS = {}
        txt = open(os.path.join(ROOT, TREE, 'include', 'structs.h'), errors='replace').read()
        for m in re.finditer(r'typedef struct (\w+) \{(.*?)\} \1;', txt, re.S):
            total = 0; ok = True
            for fm in re.finditer(r'^\s*(\w+)\s*(\*?)\s*\w+\s*(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;', m.group(2), re.M):
                es = 4 if fm.group(2) else SZ.get(fm.group(1))
                if es is None: ok = False; break
                total += es * (int(fm.group(4), 0) if fm.group(4) else 1)
            if ok: _STRUCTS[m.group(1)] = total
    return _STRUCTS.get(name)

def locals_of(t):
    blocks = [(m.start(), m.end()) for m in re.finditer(r'\bstruct\s*\{[^{}]*\}', t)]
    locs = {}
    for m in DECL.finditer(t):
        if any(a <= m.start() < b for a, b in blocks): continue
        ty, ptr, name, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 16)
        n = int(m.group(6), 0) if m.group(6) else None
        es = 4 if ptr else (SZ.get(ty) if ty in SZ else struct_size(ty))
        locs[name] = dict(ty=ty + (' ' + ptr if ptr else ''), off=off, n=n, size=None if es is None else es * (n or 1))
    return locs

def body_of(t):
    body = t[t.find('{'):] if '{' in t else t
    return DECL.sub('', body)                 # declarations are neither reads nor writes

def usage(body, y):
    uses = re.findall(r'(&\s*)?\b%s\b(\s*\[[^\]]*\]|\s*\.\w+)?\s*(=(?!=))?' % y, body)
    addr = any(u[0] for u in uses)
    reads = [u for u in uses if not u[2] and not u[0]]
    return uses, addr, reads

def escapes(body, x, is_array=True):
    if is_array:
        return re.search(r'\w\s*\([^;]*(?:&\s*%s\b|[(,]\s*(?:\([\w ]+\*\)\s*)?%s\s*[,)])' % (x, x), body)
    return re.search(r'\w\s*\([^;]*&\s*%s\b' % x, body)

def scan(t):
    locs = locals_of(t); body = body_of(t); out = []
    for x, L in locs.items():
        if L['size'] is None or not escapes(body, x, is_array=(L['n'] is not None)): continue
        nb = []
        for y, Y in locs.items():
            if y == x or not (L['off'] - 16 <= Y['off'] < L['off']): continue
            uses, addr, reads = usage(body, y)
            if uses and not reads and not addr: nb.append(y)
        if nb: out.append((x, sorted(nb)))
    return out

def group_for(locs, body, x):
    """contiguous upward walk from x over write-only / address-taken locals; None if a size is unknown"""
    order = sorted(locs, key=lambda g: -locs[g]['off'])          # ascending address
    i = order.index(x); grp = [x]; at = locs[x]['off'] - locs[x]['size']
    for y in order[i + 1:]:
        Y = locs[y]
        if Y['off'] > at: return None                             # overlaps the previous member
        if at - Y['off'] > 4: break                               # a real gap: the object ended
        if Y['size'] is None: return None
        uses, addr, reads = usage(body, y)
        if reads and not addr: break                              # a genuine local the function reads
        grp.append(y); at = Y['off'] - Y['size']
    return grp if len(grp) > 1 else None

if __name__ == '__main__' and '--fix' not in sys.argv:
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        for h in scan(open(p, encoding='utf-8', errors='replace').read()):
            hits.append((os.path.relpath(p, ROOT),) + h)
    print('check_escaped_frame_neighbours: %d escaped local(s) with write-only frame neighbours' % len(hits))
    for p, x, nb in hits[:None if '--list' in sys.argv else 30]:
        print('  %s  %s -> %s' % (p, x, ' '.join(nb)))

def fix(t):
    hits = scan(t); n = 0
    if not hits: return t, 0
    done = set()
    for x, nb in hits:
        locs = locals_of(t); body = body_of(t)
        if x in done or x not in locs: continue
        group = group_for(locs, body, x)
        if not group or any(g in done for g in group): continue
        o = locs[x]['off']; B = (o + 3) // 4 * 4
        name = '_cfg_%x' % o
        while re.search(r'\b%s\b' % name, t): name += '_'
        fields = []
        if B - o: fields.append('    uint8_t pad_lead[%d];' % (B - o))
        at = o
        for g in group:
            G = locs[g]; gap = at - G['off']
            if gap > 0: fields.append('    uint8_t pad_%x[%d];' % (G['off'] + gap, gap))
            ty = G['ty']; star = ''
            if ty.endswith('*'): ty, star = ty.split(' ')[0], ' ' + ty.split(' ', 1)[1]
            fields.append('    %s%s %s%s;' % (ty, star, g, '[%d]' % G['n'] if G['n'] else ''))
            at = G['off'] - G['size']
        lines = t.split('\n')
        idx = sorted(i for i, l in enumerate(lines) for g in group if re.fullmatch(r'[ \t]+[\w ]+?\s*\**\s*%s\s*(\[[^\]]*\])?\s*;.*' % g, l))
        if len(idx) != len(group): continue
        for i in reversed(idx[1:]): del lines[i]
        lines[idx[0]] = '@@CFG@@'
        t = '\n'.join(lines)
        parts = re.split(r'(/\*.*?\*/|//[^\n]*)', t, flags=re.S)
        for k in range(0, len(parts), 2):
            for g in group:
                parts[k] = re.sub(r'(?<![.\w])%s\b' % g, '%s.%s' % (name, g), parts[k])
        t = ''.join(parts)
        t = t.replace('@@CFG@@', '  struct {   /* stock frame layout: the callee reads past %s */\n%s\n  } %s;' % (x, '\n'.join(fields), name))
        done |= set(group); n += 1
    return t, n

if __name__ == '__main__' and '--fix' in sys.argv:
    tot = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        new, k = fix(t)
        if k:
            tot += k
            if '--apply' in sys.argv: open(p, 'w', encoding='utf-8').write(new)
    print('merged %d escaped frame group(s)%s' % (tot, '' if '--apply' in sys.argv else ' (dry run)'))
