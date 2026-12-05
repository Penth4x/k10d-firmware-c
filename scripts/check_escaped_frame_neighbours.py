#!/usr/bin/env python3
"""check_escaped_frame_neighbours.py — a local whose ADDRESS is passed to a call, followed in the stock
frame by locals the function only WRITES: the callee reads them through the pointer.

Ghidra names frame slots by offset below the frame top (auStack_34 = r14-0x34). init_object_state_once
passed auStack_34 (uint8_t[4]) to init_three_buffer_pools, which reads *(p+4) = uStack_30 = 2 — fcc lays
the locals out independently, the callee read 0 (t31 #25305). check_split_arrays only merges runs of
EQUAL element size; this one mixes a byte array with words.

Reported: local X (address-taken as a call argument) at offset o, and the locals at offsets in [o-16, o)
(higher addresses, within 16 bytes) that are assigned but never read in the function.
  check_escaped_frame_neighbours.py [--list] | --fix [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'bool': 1, 'uint16_t': 2, 'int16_t': 2,
      'short': 2, 'ushort': 2, 'undefined2': 2, 'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4,
      'float': 4}
DECL = re.compile(r'^\s+(\w+)\s+(a?[a-z]{1,2}Stack_([0-9a-f]+))\s*(\[\s*(\d+)\s*\])?\s*;', re.M)

def scan(t):
    blocks = [(m.start(), m.end()) for m in re.finditer(r'\bstruct\s*\{[^{}]*\}', t)]
    locs = {}
    for m in DECL.finditer(t):
        if any(a <= m.start() < b for a, b in blocks) or m.group(1) not in SZ: continue
        n = int(m.group(5)) if m.group(5) else 1
        locs[m.group(2)] = (int(m.group(3), 16), SZ[m.group(1)] * n)
    body = t[t.find('{'):] if '{' in t else t
    body = DECL.sub('', body)            # declarations are neither reads nor writes
    out = []
    for x, (o, s) in locs.items():
        # address escapes into a call argument: name as an argument (array decays) or &name
        if not re.search(r'\w\s*\([^;]*(?:&\s*%s\b|[(,]\s*(?:\([\w ]+\*\)\s*)?%s\s*[,)])' % (x, x), body): continue
        nb = []
        for y, (oy, sy) in locs.items():
            if y == x or not (o - 16 <= oy < o): continue
            uses = re.findall(r'\b%s\b(\s*\[[^\]]*\])?\s*(=(?!=))?' % y, body)
            reads = [u for u in uses if not u[1]]
            if uses and not reads: nb.append(y)
        if nb: out.append((x, sorted(nb)))
    return out

if __name__ == '__main__' and '--fix' not in sys.argv:
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        for h in scan(open(p, encoding='utf-8', errors='replace').read()):
            hits.append((os.path.relpath(p, ROOT),) + h)
    print('check_escaped_frame_neighbours: %d escaped local(s) with write-only frame neighbours' % len(hits))
    for p, x, nb in hits[:None if '--list' in sys.argv else 30]:
        print('  %s  %s -> %s' % (p, x, ' '.join(nb)))

def fix(t):
    """merge each escaped local X and every local between it and its farthest write-only neighbour into ONE
    local struct laid out as the stock frame (the tree's `_cfg_N` idiom): fields ordered by address, padding
    where stock has a gap; uses become `_cfg_N.field`. Field types keep their natural alignment, which the
    stock offsets already satisfy; a leading pad keeps X's offset parity within a word-aligned struct."""
    hits = scan(t); n = 0
    if not hits: return t, 0
    blocks = [(m.start(), m.end()) for m in re.finditer(r'\bstruct\s*\{[^{}]*\}', t)]
    decl = {}
    for m in DECL.finditer(t):
        if any(a <= m.start() < b for a, b in blocks) or m.group(1) not in SZ: continue
        decl[m.group(2)] = (m.group(1), int(m.group(3), 16), int(m.group(5)) if m.group(5) else None)
    done = set()
    for x, nb in hits:
        if x in done or x not in decl: continue
        o = decl[x][1]; lo = min(decl[y][1] for y in nb if y in decl)
        group = [g for g in decl if lo <= decl[g][1] <= o and g not in done]
        if x not in group: continue
        group.sort(key=lambda g: -decl[g][1])                       # ascending address
        size = lambda g: SZ[decl[g][0]] * (decl[g][2] or 1)
        # overlapping members (Ghidra views of the same bytes) cannot be laid out as separate fields
        if any(decl[a][1] - size(a) < decl[b][1] for a, b in zip(group, group[1:])): continue
        name = '_cfg_%x' % o
        while re.search(r'\b%s\b' % name, t): name += '_'
        B = (o + 3) // 4 * 4
        fields = []; pos = B - o
        if pos: fields.append('    uint8_t pad_lead[%d];' % pos)
        at = o
        for g in group:
            gap = at - decl[g][1]
            if gap > 0: fields.append('    uint8_t pad_%x[%d];' % (decl[g][1] + gap, gap))
            ty, og, cnt = decl[g]
            fields.append('    %s %s%s;' % (ty, g, '[%d]' % cnt if cnt else ''))
            at = og - size(g)
        lines = t.split('\n')
        idx = sorted(i for i, l in enumerate(lines) for g in group if re.fullmatch(r'\s+\w+\s+%s\s*(\[\s*\d+\s*\])?\s*;.*' % g, l))
        if len(idx) != len(group): continue
        for i in reversed(idx[1:]): del lines[i]
        lines[idx[0]] = '@@CFG@@'
        t = '\n'.join(lines)
        # uses outside comments only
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
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        new, k = fix(t)
        if k:
            tot += k
            if '--apply' in sys.argv: open(p, 'w', encoding='utf-8').write(new)
    print('merged %d escaped frame group(s)%s' % (tot, '' if '--apply' in sys.argv else ' (dry run)'))
