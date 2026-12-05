#!/usr/bin/env python3
"""merge_split_stores.py — rejoin one stock store that Ghidra split across narrow struct fields.

Stock writes a whole word (`st r0,@(r13,r8)` at +0xec); Ghidra's struct has byte or halfword
fields there, so the decompile is
    ((cls_1059cbf0 *)p)->field126_0xec = 0;  ...field127_0xed = 0;  ...0xee = 0;  ...0xef = 0;
and fcc emits four byte stores. widths_from_trace.py sees the stock width but cannot widen the field
while source still names the narrow neighbours ("no padding to absorb a widening").

For each such blocked widening (struct, offset, width) this finds runs of CONSECUTIVE statements that
assign integer constants to exactly the fields covering [offset, offset+width) through the same base
expression, and replaces them with ONE store of the combined value (big-endian: the field at the lowest
offset is the most significant). Runs with a non-constant value, a missing piece, or any other use of
the narrow fields are reported, not edited. Afterwards widths_from_trace.py --apply absorbs the
now-unused fields.
  merge_split_stores.py <stock.etr> [--apply]
"""
import glob, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
STRUCTS = os.path.join(ROOT, 'cpu', 'include', 'structs.h')
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'uint16_t': 2, 'int16_t': 2, 'short': 2, 'uint32_t': 4,
      'int32_t': 4, 'int': 4}
TY = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}

def struct_fields():
    out, cur = {}, None
    for l in open(STRUCTS, encoding='utf-8', errors='replace'):
        m = re.match(r'typedef struct (\w+) \{', l)
        if m: cur = out.setdefault(m.group(1), {}); continue
        if l.startswith('}'): cur = None; continue
        m = re.match(r'\s*([\w ]+?)\s+(field\w*_0x([0-9a-f]+))\s*;', l) if cur is not None else None
        if m and m.group(1).strip() in SZ: cur[int(m.group(3), 16)] = (m.group(2), SZ[m.group(1).strip()])
    return out

def blocked(etr):
    r = subprocess.run([sys.executable, os.path.join(HERE, 'widths_from_trace.py'), etr], capture_output=True, text=True).stdout
    return [(m.group(1), int(m.group(2), 16), SZ[m.group(4)]) for m in
            re.finditer(r'^\s+(cls_\w+)\s+\+0x([0-9a-f]+)\s+(\w+) -> (\w+)', r, re.M) if SZ[m.group(4)] > SZ[m.group(3)]]

def main():
    apply = '--apply' in sys.argv
    F = struct_fields(); done = 0; report = []
    for st, off, w in blocked(sys.argv[1]):
        pieces = []; o = off
        while o < off + w and o in F.get(st, {}):
            pieces.append((o,) + F[st][o]); o += F[st][o][1]
        if o != off + w:
            report.append('%s+0x%x: fields do not tile [0x%x,0x%x)' % (st, off, off, off + w)); continue
        names = [n for _, n, _ in pieces]
        line_rx = r'^(\s*)(.+?)->%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;[ \t]*\n'
        for p in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')):
            t = open(p, encoding='utf-8', errors='replace').read()
            if names[0] not in t: continue
            rx = re.compile(''.join(line_rx % re.escape(n) if i == 0 else
                                    r'\1\2->%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;[ \t]*\n' % re.escape(n)
                                    for i, n in enumerate(names)), re.M)
            m = rx.search(t)
            if not m:
                report.append('%s+0x%x in %s: no constant run of %s' % (st, off, os.path.basename(p), '/'.join(names))); continue
            vals = [int(v, 0) for v in m.groups()[2:]]
            val = 0
            for (o_, n_, s_), v in zip(pieces, vals):
                val |= (v & ((1 << 8 * s_) - 1)) << 8 * (off + w - o_ - s_)
            new = '%s*(%s *)&%s->%s = 0x%x;   /* stock: one %d-byte store */\n' % (m.group(1), TY[w], m.group(2), names[0], val, w)
            rest = t[:m.start()] + new + t[m.end():]
            if any(re.search(r'\b%s\b' % re.escape(n), rest) for n in names[1:]):
                report.append('%s+0x%x in %s: narrow fields used elsewhere, not merged' % (st, off, os.path.basename(p))); continue
            done += 1
            print('merged %s+0x%x (%s) in %s -> 0x%x' % (st, off, '/'.join(names), os.path.relpath(p, ROOT), val))
            if apply: open(p, 'w', encoding='utf-8').write(rest)
    print('merge_split_stores: %d run(s) merged%s' % (done, '' if apply else ' (dry run)'))
    for r in report: print('  skip: ' + r)

if __name__ == '__main__':
    main()
