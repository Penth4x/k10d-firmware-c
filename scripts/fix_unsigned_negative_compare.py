#!/usr/bin/env python3
"""fix_unsigned_negative_compare.py — an unsigned narrow field compared with a negative literal.

Ghidra typed some byte fields `char` and wrote `param_1->field_0x22 == -1`. Once the field became
uint8_t (stock reads it with ldub: widths from the trace), the comparison is always false: the
uint8_t promotes to 0..255. Stock compares the zero-extended byte with 0xff (dispatch_setup_event:
ldub @(r13,r8),r0 ; ldi:8 #0xff,r12 ; cmp r12,r0) -- the first-run setup never called
first_run_flag_b_done and the city screen's OK never reached Date Adjust.

Rewrites `X->field == -N` / `!= -N` (and < > <= >=) where field is uint8_t / uint16_t in its struct
to the same bit pattern unsigned: -1 -> 0xff / 0xffff. X's struct comes from its declaration in
the function. Comments and strings are ignored.
  fix_unsigned_negative_compare.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import audit_regunset_subst as A

BITS = {'uint8_t': 8, 'byte': 8, 'uchar': 8, 'uint16_t': 16, 'ushort': 16}

def fields():
    S = {}; cur = None
    for l in open(os.path.join(ROOT, 'cpu', 'include', 'structs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'typedef struct (\w+) \{', l)
        if m: cur = S.setdefault(m.group(1), {}); continue
        if l.startswith('}'): cur = None; continue
        if cur is not None:
            f = re.match(r'\s+(\w+)\s+(field_0x[0-9a-f]+)\s*;', l)
            if f and f.group(1) in BITS: cur[f.group(2)] = f.group(1)
    return S

CMP = re.compile(r'\b(\w+)->(field_0x[0-9a-f]+)(\s*(?:==|!=|<=|>=|<|>)\s*)-\s*(0x[0-9a-f]+|\d+)\b')

def main():
    apply = '--apply' in sys.argv; S = fields(); n = 0
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read(); code = A.mask_comments(t)
        decl = {m.group(2): m.group(1) for m in re.finditer(r'\b(cls_\w+)\s*\*\s*(\w+)\b', code)}
        edits = []
        for m in CMP.finditer(code):
            ty = S.get(decl.get(m.group(1)), {}).get(m.group(2))
            if not ty: continue
            v = int(m.group(4), 0); b = BITS[ty]
            if v <= 0 or v > (1 << b): continue
            edits.append((m.start(), m.end(), '%s->%s%s0x%x' % (m.group(1), m.group(2), m.group(3), (1 << b) - v)))
        if edits:
            for a, b_, s in reversed(edits): t = t[:a] + s + t[b_:]
            n += len(edits)
            print('  %s: %d' % (os.path.basename(p), len(edits)))
            if apply: open(p, 'w', encoding='utf-8').write(t)
    print('fix_unsigned_negative_compare: %d comparison(s)%s' % (n, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
