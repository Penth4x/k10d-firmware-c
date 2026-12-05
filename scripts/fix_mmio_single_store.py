#!/usr/bin/env python3
"""fix_mmio_single_store.py — an I/O register read-modify-write is stored ONCE, as in stock.

Stock builds the new register value in a frame temporary and stores it once:
    lduh @(r13,r1),r0 ; and ; [cond: or] ; sth r0,@(r13,r1)
Ghidra folds the temporary into the global, so the C stores twice when the condition holds:
    _DAT_40060080 = _DAT_40060080 & 0x7ff;
    if (param_2 != 0) { _DAT_40060080 = _DAT_40060080 | 0x4000; }
On a control register the first store is an event of its own. imgp_a_start's intermediate store
left an extra resize/convert interrupt source (status bit 0x8) pending: irq40 re-fired ~430k times
and the language screen's OK never completed.

Shape handled: a function-level `G = E1;` (G an I/O global: below 0x1000 or 0x40000000-0x5fffffff),
then further `G = E2;` inside the function, every reference to G being one of those assignments,
and no call between the first assignment and the end, and the stock function storing exactly once. Rewritten with a local temporary and one
store before each return:
    uMmio = E1;  if (...) { uMmio = E2[G -> uMmio]; }  G = uMmio;
An if/else that stores once per branch is left alone (already one store per path).
  fix_mmio_single_store.py [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audit_regunset_subst as A
IO = r'_?DAT_(?:4[0-9a-f]{7}|5[0-9a-f]{7}|00000[0-9a-f]{3})'

def gtype(name):
    m = re.search(r'^extern\s+volatile\s+(\w+)\s+%s;' % re.escape(name),
                  open(os.path.join(ROOT, 'cpu', 'include', 'globals.h')).read(), re.M)
    return m.group(1) if m else None

def main():
    apply = '--apply' in sys.argv; nfix = 0; skipped = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        start = t.find('@end */'); body = t[start:]
        ob = body.find('{\n');
        if ob < 0: continue
        for g in sorted(set(re.findall(r'^\s*(%s)\s*=(?!=)' % IO, body, re.M))):
            assigns = list(re.finditer(r'^([ \t]*)%s\s*=(?!=)\s*([^;]*);' % re.escape(g), body, re.M))
            if len(assigns) < 2: continue
            first = assigns[0]
            if len(first.group(1)) != 2: continue            # first store must be at function level
            refs = len(re.findall(r'\b%s\b' % re.escape(g), body))
            inside = sum(1 + len(re.findall(r'\b%s\b' % re.escape(g), a.group(2))) for a in assigns)
            if refs != inside: skipped.append('%s: %s has other uses' % (os.path.basename(p), g)); continue
            rest = body[first.end():]
            if re.search(r'\b(?!if\b|while\b|for\b|switch\b|return\b)[A-Za-z_]\w*\s*\(', rest):
                skipped.append('%s: call after the first store' % os.path.basename(p)); continue
            ty = gtype(g)
            if not ty: skipped.append('%s: %s not a declared volatile global' % (os.path.basename(p), g)); continue
            # stock must store exactly once: some drivers really write a register several times
            # (the companion-SPI bit toggles store 3x) and those sequences must stay
            hm = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', t)
            if not hm: continue
            nst = sum(1 for _, x, _ in A.stock_insns(int(hm.group(1), 16), 0x300)
                      if re.match(r'st[hb]? r\d+,@(\(r13,r\d+\)|r\d+)$', x))
            if nst != 1:
                skipped.append('%s: stock stores %d times' % (os.path.basename(p), nst)); continue
            tmp = 'uMmio'
            b = body
            for a in reversed(assigns):
                rhs = a.group(2) if a is first else re.sub(r'\b%s\b' % re.escape(g), tmp, a.group(2))
                b = b[:a.start()] + '%s%s = %s;' % (a.group(1), tmp, rhs) + b[a.end():]
            # one store before every return, and before the closing brace of a void fall-through
            b = re.sub(r'^([ \t]*)return\b', lambda m: '%s%s = %s;\n%sreturn' % (m.group(1), g, tmp, m.group(1)), b, flags=re.M)
            if not re.search(r'^\s*return\b', body, re.M):
                b = re.sub(r'\n\}\s*$', '\n  %s = %s;\n}\n' % (g, tmp), b)
            b = b.replace('{\n', '{\n  %s %s;   /* the register value: built here, stored once (as stock) */\n' % (ty, tmp), 1)
            body = b; nfix += 1
        if body != t[start:] and apply:
            open(p, 'w', encoding='utf-8').write(t[:start] + body)
    for s in skipped: print('  SKIP ' + s)
    print('fix_mmio_single_store: %d register(s) rewritten, %d skipped%s' % (nfix, len(skipped), '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
