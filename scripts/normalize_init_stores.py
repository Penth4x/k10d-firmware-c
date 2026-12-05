#!/usr/bin/env python3
"""normalize_init_stores.py — constant field-initialisation blocks written with stock's store widths.

Ghidra splits one stock store into byte pieces when its struct has byte fields there (stock
`sth #0x30,@(0x82)`; tree `field_0x82 = 0; field_0x83 = 0x30;`), and earlier passes widened only some
pieces. The bytes may end up right while the stores are wrong (extra/missing/odd-width effects), or
the bytes are wrong too.

For each maximal run of constant stores through param_1 in a function, the BYTE IMAGE the run writes
(big-endian, by offset; later stores win) is compared with the image stock's stores write over the same
bytes (stock_const_stores.stores). Only if the images are IDENTICAL is the run replaced by stock's stores
(stock order and widths) — memory contents never change, only the store granularity. Runs whose image
differs, or that stock does not write the same way, are reported.
  normalize_init_stores.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import stock_const_stores as SS
import fix_elem_arith as FE
TYW = {'uint8_t': 1, 'char': 1, 'byte': 1, 'uint16_t': 2, 'short': 2, 'ushort': 2, 'uint32_t': 4, 'int': 4, 'uint': 4}
TYN = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
LIT = r"(0x[0-9a-fA-F]+|\d+|'\\0'|'\\x[0-9a-fA-F]{2}'|'.')"
# the object pointer: ((cls_X *)param_1), or a variable / member path (obj, _cfg_14.pcStack_14)
P = r'(?:\(\(\s*(cls_\w+)\s*\*\s*\)\s*param_1\s*\)|([A-Za-z_][\w.]*))'
FORMS = [
    re.compile(r'^\s*\*\((\w+) \*\)\(\(int\)&%s->field\w*?_0x([0-9a-f]+) \+ (\d+)\) = %s;' % (P, LIT)),   # *(T *)((int)&p->f + k)
    re.compile(r'^\s*\*\((\w+) \*\)&%s->field\w*?_0x([0-9a-f]+) = %s;' % (P, LIT)),                     # *(T *)&p->f
    re.compile(r'^\s*%s->field\w*?_0x([0-9a-f]+) = %s;' % (P, LIT)),                                    # p->f
    re.compile(r'^\s*\*\((\w+) \*\)\(\(uint8_t \*\)(?:param_1|[A-Za-z_][\w.]*) \+ 0x([0-9a-f]+)\) = %s;' % LIT),   # *(T *)((uint8_t *)p + o)
    re.compile(r'^\s*\(\*\((\w+) \*\)\(\(uint8_t \*\)[A-Za-z_][\w.]* \+ 0x([0-9a-f]+)\)\) = %s;' % LIT),           # (*(T *)((uint8_t *)p + o))
    re.compile(r'^\s*\*\((\w+) \*\)\(\(int\)\(\(uint8_t \*\)[A-Za-z_][\w.]* \+ 0x([0-9a-f]+)\) \+ (\d+)\) = %s;' % LIT),   # *(T *)((int)((uint8_t *)p + o) + k)
]
VARTY = {}     # variable/member name -> struct type, filled per file
def lit(s):
    if s == "'\\0'": return 0
    m = re.fullmatch(r"'\\x([0-9a-fA-F]{2})'", s)
    if m: return int(m.group(1), 16)
    m = re.fullmatch(r"'(.)'", s)
    if m: return ord(m.group(1))
    return int(s, 0)

def parse(line, TF):
    """-> (offset, width, value) or None"""
    def st_of(m, gi):
        return m.group(gi) or VARTY.get((m.group(gi + 1) or '').split('.')[-1])
    m = FORMS[0].match(line)
    if m: return (int(m.group(4), 16) + int(m.group(5)), TYW.get(m.group(1)), lit(m.group(6)))
    m = FORMS[1].match(line)
    if m: return (int(m.group(4), 16), TYW.get(m.group(1)), lit(m.group(5)))
    m = FORMS[2].match(line)
    if m:
        st, off = st_of(m, 1), int(m.group(3), 16)
        w = next((s for f, s in TF.get(st, {}).items() if f.endswith('_0x%x' % off)), None)
        return (off, w, lit(m.group(4)))
    m = FORMS[5].match(line)
    if m: return (int(m.group(2), 16) + int(m.group(3)), TYW.get(m.group(1)), lit(m.group(4)))
    for f in (FORMS[3], FORMS[4]):
        m = f.match(line)
        if m: return (int(m.group(2), 16), TYW.get(m.group(1)), lit(m.group(3)))
    return None

def image(stores):
    img = {}
    for o, w, v in stores:
        if w is None or v is None: return None
        for k in range(w): img[o + k] = (v >> (8 * (w - 1 - k))) & 0xff
    return img

def main():
    apply = '--apply' in sys.argv
    TF = FE.tree_fields()
    fixed = runs_seen = 0; report = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        hm = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', t)
        if not hm: continue
        VARTY.clear(); VARTY.update({v: ty for ty, v in re.findall(r'\b(cls_\w+)\s*\*\s*(\w+)\s*[,;)=]', t)})
        fname_ = re.search(r'@k10d (\S+)', t).group(1)
        sm = re.search(r'\b%s\s*\(\s*[\w\s]*?\*?\s*(\w+)\s*[,)]' % re.escape(fname_), t[t.find('@end */'):] if '@end */' in t else t)
        p1 = sm.group(1) if sm else None          # the first parameter's name (the function's own object)
        L = t.split('\n'); i = 0; edits = []; stock = None
        while i < len(L):
            if parse(L[i], TF) is None: i += 1; continue
            j = i; run = []
            while j < len(L) and parse(L[j], TF) is not None:
                run.append(parse(L[j], TF)); j += 1
            if len(run) >= 2:
                runs_seen += 1
                if stock is None: stock = SS.stores(int(hm.group(1), 16), 0x400)
                tim = image(run)
                if tim:
                    lo, hi = min(tim), max(tim)
                    bm = re.search(r'([A-Za-z_][\w.]*)(?:->|\s*\+ 0x)', L[i])
                    own = ('param_1' in L[i] or bool(bm and (bm.group(1) == p1 or
                           re.search(r'^\s*%s\s*=\s*(param_1|%s)\s*;' % (re.escape(bm.group(1)), re.escape(p1 or 'param_1')), t, re.M))))
                    # a CONTIGUOUS window of stock's stores (program order) inside the run's byte range: the
                    # same offsets may be written more than once in stock (zero-init first, values later), and
                    # only the window that corresponds to THIS run may replace it
                    best = None
                    k = 0
                    while k < len(stock):
                        if stock[k] is None or stock[k][2] is None or not (lo <= stock[k][0] <= hi):
                            k += 1; continue
                        e = k
                        while e < len(stock) and stock[e] is not None and stock[e][2] is not None and lo <= stock[e][0] <= hi:
                            e += 1
                        win = stock[k:e]; sim = image(win)
                        if sim == tim: best = win; break
                        if ('--superset' in sys.argv and own and sim and set(tim) <= set(sim)
                                and all(sim[o] == tim[o] for o in tim)):
                            best = best or win
                        k = e
                    if best is not None and [tuple(r) for r in run] != [tuple(s) for s in best]:
                        ind = re.match(r'\s*', L[i]).group(0)
                        bx = bm.group(1) if (bm and not 'param_1' in L[i]) else 'param_1'
                        new = ['%s*(%s *)((uint8_t *)%s + 0x%x) = 0x%x;' % (ind, TYN[w], bx, o, v) for o, w, v in best]
                        edits.append((i, j, new))
                    elif best is None:
                        report.append('%s: run at line %d has no matching stock store window' % (os.path.basename(p), i + 1))
            i = j
        if edits:
            for a, b, new in sorted(edits, reverse=True): L[a:b] = new
            fixed += len(edits)
            print('normalised %d run(s) in %s' % (len(edits), os.path.relpath(p, ROOT)))
            if apply: open(p, 'w', encoding='utf-8').write('\n'.join(L))
    print('normalize_init_stores: %d run(s) rewritten to stock store widths%s; %d runs examined'
          % (fixed, '' if apply else ' (dry run)', runs_seen))
    for r in report[:25]: print('  DIFF ' + r)
    print('  (%d runs differ from stock)' % len(report))

if __name__ == '__main__':
    main()
