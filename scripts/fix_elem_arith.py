#!/usr/bin/env python3
"""fix_elem_arith.py — pointer arithmetic on named globals must step by GHIDRA's element size.

Ghidra decompiles `&DAT_800490b8 + param_2 * 4` against its own type for the label: an untyped DAT_
is a byte, so that is a BYTE offset (stock: lsl #2; ld @(r13,r0)). The tree later declared the
global with its access width (uint32_t, from the stock trace), and C scales the same expression by 4
again: +param_2*16 (t1 cls_105b709c_new passed 0x68000088 for 0x68000080). The reverse happens for
Ghidra's UTF-16 strings (`u__10602e92 + 7` = +14 bytes) declared `char[]` in the tree (+7).

The declarations stay as they are (their width is right for direct loads/stores); each ARITHMETIC
site is written in Ghidra's element type instead:
    &G + e      ->  (T *)&G + e          (&G)[i]  ->  ((T *)&G)[i]
    G + e       ->  (T *)G + e           (G an array)
where T is the unsigned type of Ghidra's element size, applied only where it differs from the
tree's element size.

  fix_elem_arith.py addrs > a.txt             # addresses of every named global used in arithmetic
  data_types.py a.txt > types.tsv             # (harness2) Ghidra's element size per address
  fix_elem_arith.py fix types.tsv [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GLOBALS = os.path.join(ROOT, 'cpu', 'include', 'globals.h')
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'undefined': 1, 'bool': 1,
      'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'undefined2': 2, 'wchar16': 2,
      'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4, 'float': 4}
TY = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
ADDR = re.compile(r'(?:^|_)([0-9a-f]{8})$')
CMT = r'(?:\s*/\*\w+\*/)?'
# &G + / &G - / (&G)[ ; and G + / G - for array-declared G
AMP = re.compile(r'(?<![\w)])(\(\s*)?&\s*(\w+)' + CMT + r'(\s*\))?(\s*(?:\+|-(?![->=])|\[))')
BARE = re.compile(r'(?<![\w&*.>)\]])\b(\w+)' + CMT + r'(\s*(?:\+|-(?![->=]))(?!\+|-))')

def decls():
    d = {}
    for m in re.finditer(r'^extern\s+(?:volatile\s+)?(?:const\s+)?([\w ]+?)\s*(\*?)\s*\b(\w+)\s*(\[[^\]]*\])?\s*;',
                         open(GLOBALS, encoding='utf-8', errors='replace').read(), re.M):
        ty, ptr, name, arr = m.group(1).strip(), m.group(2), m.group(3), m.group(4)
        a = ADDR.search(name)
        if not a: continue
        d[name] = (int(a.group(1), 16), 4 if ptr else SZ.get(ty), bool(arr))
    return d

def sites(text, D):
    """(start, end, name, kind) of every arithmetic use of a declared address-named global."""
    out = []
    # never inside a comment (header prose quotes expressions); the inline region tags /*SDRAM*/
    # are matched as part of a site, not as comments containing one
    spans = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/', text, re.S) if '\n' in m.group(0) or ' ' in m.group(0)]
    incomment = lambda i: any(a <= i < b for a, b in spans)
    for m in AMP.finditer(text):
        if incomment(m.start()): continue
        g = m.group(2)
        if g not in D: continue
        # (&G)[i] needs the closing paren; &G + e must not have one
        if m.group(4).strip() == '[' and not (m.group(1) and m.group(3)): continue
        if m.group(4).strip() != '[' and m.group(3): continue
        out.append((m.start(), m.end(), g, 'amp'))
    for m in BARE.finditer(text):
        if incomment(m.start()): continue
        g = m.group(1)
        if g in D and D[g][2]: out.append((m.start(), m.end(), g, 'arr'))
    return out

def main():
    D = decls()
    files = sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')))
    if sys.argv[1] == 'addrs':
        seen = set()
        for p in files:
            for s, e, g, k in sites(open(p, encoding='utf-8', errors='replace').read(), D):
                seen.add(D[g][0])
        for a in sorted(seen): print('%08x' % a)
        return
    ghid = {}
    for l in open(sys.argv[2]):
        f = l.rstrip('\n').split('\t')
        ghid[int(f[0], 16)] = int(f[1])
    apply = '--apply' in sys.argv
    n = nf = unk = 0; changed = []
    for p in files:
        t = open(p, encoding='utf-8', errors='replace').read()
        edits = []
        for s, e, g, k in sites(t, D):
            addr, tsz, arr = D[g]
            gsz = ghid.get(addr)
            if gsz is None or tsz is None: unk += 1; continue
            if gsz == tsz or gsz not in TY: continue
            seg = t[s:e]
            if k == 'amp':
                new = re.sub(r'&\s*' + g, '(%s *)&%s' % (TY[gsz], g), seg, count=1)
            else:
                new = re.sub(r'\b' + g, '(%s *)%s' % (TY[gsz], g), seg, count=1)
            edits.append((s, e, new))
        if edits:
            for s, e, new in sorted(edits, reverse=True): t = t[:s] + new + t[e:]
            n += len(edits); nf += 1; changed.append((os.path.relpath(p, ROOT), len(edits)))
            if apply: open(p, 'w', encoding='utf-8').write(t)
    print('fix_elem_arith: %d site(s) in %d file(s) rewritten to Ghidra element size%s; %d unknown'
          % (n, nf, '' if apply else ' (dry run)', unk))
    for c in changed[:20]: print('   %s (%d)' % c)

STRUCTS = os.path.join(ROOT, 'cpu', 'include', 'structs.h')
# &((cls_X *)expr)->field_0xNN   or   &var->field_0xNN   (then + / - / ), with (&...)[i] handled by the
# closing-paren alternative)
FLD = re.compile(r'(?<![\w)])(\(\s*)?&\s*(\(\s*\(\s*(\w+)\s*\*\s*\)\s*[\w.\[\]]+\s*\)|([A-Za-z_][\w.]*))\s*->\s*'
                 r'(field\w*_0x([0-9a-f]+))\b(?![.\[])(\s*\))?(\s*(?:\+|-(?![->=])|\[))')

def tree_fields():
    """struct -> {field name: element size} (array members: their element)"""
    out, cur = {}, None
    for l in open(STRUCTS, encoding='utf-8', errors='replace'):
        m = re.match(r'typedef struct (\w+) \{', l)
        if m: cur = out.setdefault(m.group(1), {}); continue
        if l.startswith('}'): cur = None; continue
        if cur is None: continue
        m = re.match(r'\s*([\w ]+?)\s*(\*?)\s*(field\w*_0x[0-9a-f]+)\s*(\[[^\]]*\])?\s*;', l)
        if m: cur[m.group(3)] = 4 if m.group(2) else SZ.get(m.group(1).strip())
    return out

def fix_fields(gpath, apply):
    """struct-field arithmetic: `&p->field_0x4 + byte_stride` was a BYTE offset in Ghidra (no component
    at +4 -> undefined1), C scales it by the tree's uint32_t."""
    gs = {}
    for l in open(gpath):
        s, off, es = l.rstrip('\n').split('\t')[:3]
        gs[(s, int(off, 16))] = int(es)
    gstructs = {s for s, _ in gs}
    TF = tree_fields()
    decl = re.compile(r'\b(cls_\w+)\s*\*\s*(\w+)\s*[,;)=]')
    n = nf = unres = 0; changed = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        vt = {v: ty for ty, v in decl.findall(t)}
        spans = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/', t, re.S) if '\n' in m.group(0) or ' ' in m.group(0)]
        edits = []
        for m in FLD.finditer(t):
            if any(a <= m.start() < b for a, b in spans): continue
            op = m.group(8).strip()
            if op == '[' and not (m.group(1) and m.group(7)): continue
            if op != '[' and m.group(7): continue
            st = m.group(3) or vt.get(m.group(4)) or vt.get((m.group(4) or '').split('.')[-1])   # member path: its last name
            fname, off = m.group(5), int(m.group(6), 16)
            if st not in TF or st not in gstructs or fname not in TF[st]: unres += 1; continue
            tsz, gsz = TF[st][fname], gs.get((st, off), 1)
            if tsz is None or gsz == tsz or gsz not in TY: continue
            a = m.start() + (len(m.group(1)) if m.group(1) else 0)
            edits.append((a, '(%s *)' % TY[gsz]))
        if edits:
            for a, ins in sorted(edits, reverse=True): t = t[:a] + ins + t[a:]
            n += len(edits); nf += 1; changed.append((os.path.relpath(p, ROOT), len(edits)))
            if apply: open(p, 'w', encoding='utf-8').write(t)
    print('fix_elem_arith fields: %d site(s) in %d file(s) cast to Ghidra element size%s; %d unresolved base'
          % (n, nf, '' if apply else ' (dry run)', unres))
    for c in changed[:15]: print('   %s (%d)' % c)

# value arithmetic on a field Ghidra typed as a POINTER:  p->field_0x7f8 + 0x48   /   n + p->field
BASE = r'(?:\(\s*\(\s*(\w+)\s*\*\s*\)\s*[\w.\[\]]+\s*\)|\b([A-Za-z_]\w*))'
PV_L = re.compile(r'(?<![&\w.>)])' + BASE + r'\s*->\s*(field\w*_0x([0-9a-f]+))\b(?![.\[(])(?=\s*(?:\+(?![+=])|-(?![->=])))')
PV_R = re.compile(r'(?<=\+)(\s*)' + BASE + r'\s*->\s*(field\w*_0x([0-9a-f]+))\b(?![.\[(])')

def fix_ptr_values(gpath, apply):
    """Ghidra's `p->field_0x7f8 + 0x48` with field_0x7f8 typed `undefined4 *` is +0x48 ELEMENTS
    (+0x120 bytes); the tree flattened the field to uint32_t, so C adds 0x48 BYTES (t1 #9154,
    cls_1059e4d0_new stored 0x80513640 where stock stores 0x80513718). The field operand is cast to
    the pointee type so the step is Ghidra's again; the expression's VALUE is cast back to uint32_t
    so the surrounding code still sees an integer."""
    ptr = {}
    for l in open(gpath):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 5 and int(f[4]) > 1: ptr[(f[0], int(f[1], 16))] = int(f[4])
    TF = tree_fields()
    decl = re.compile(r'\b(cls_\w+)\s*\*\s*(\w+)\s*[,;)=]')
    n = nf = 0; changed = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        vt = {v: ty for ty, v in decl.findall(t)}
        spans = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/', t, re.S) if '\n' in m.group(0) or ' ' in m.group(0)]
        edits = []
        for rx, side in ((PV_L, 'L'), (PV_R, 'R')):
            for m in rx.finditer(t):
                if any(a <= m.start() < b for a, b in spans): continue
                g = m.groups() if side == 'L' else m.groups()[1:]
                st = g[0] or vt.get(g[1]); fname, off = g[2], int(g[3], 16)
                if st not in TF or fname not in TF[st]: continue
                ps = ptr.get((st, off))
                if not ps or ps not in TY or TF[st][fname] is None: continue
                s0 = m.start() if side == 'L' else m.start() + len(m.group(1))
                edits.append((s0, m.end(), ps))
        if not edits: continue
        # wrap each field operand; the enclosing +/- expression then steps by the pointee
        for s0, e0, ps in sorted(edits, reverse=True):
            t = t[:s0] + '(%s *)%s' % (TY[ps], t[s0:e0]) + t[e0:]
        n += len(edits); nf += 1; changed.append((os.path.relpath(p, ROOT), len(edits)))
        if apply: open(p, 'w', encoding='utf-8').write(t)
    print('fix_elem_arith ptrvalues: %d field operand(s) in %d file(s) cast to Ghidra pointee type%s'
          % (n, nf, '' if apply else ' (dry run)'))
    for c in changed[:15]: print('   %s (%d)' % c)

if __name__ == '__main__':
    if sys.argv[1] == 'ptrvalues':
        fix_ptr_values(sys.argv[2], '--apply' in sys.argv)
    elif sys.argv[1] == 'fields':
        fix_fields(sys.argv[2], '--apply' in sys.argv)
    else:
        main()
