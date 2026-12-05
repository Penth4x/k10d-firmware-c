#!/usr/bin/env python3
"""fix_extraout.py — Ghidra's `extraout_r4`: the r4 a call leaves behind, never assigned in the C.

Ghidra names the value a callee returns in r4, when the prototype it chose for the callee says nothing
is returned, `extraout_r4`, and the C keeps it as an UNINITIALISED local. call_helper_and_store_result_
10480496 stored `extraout_r4` (garbage: a stack address) where stock stores process_buffer_with_status_
check's result (0xffffffed) -> t3 #147.

For each function: the nearest call before extraout_r4's first use. If that call is a bare statement
`callee(args);` and callee's prototype returns a value: it becomes `extraout_r4 = (T)callee(args);`.
Callees declared void are reported (their own C would have to return the value as well).
  fix_extraout.py [--apply] [--list]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def main():
    apply = '--apply' in sys.argv
    protos = open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h')).read()
    def ret_type(n):
        m = re.search(r'^(.*?)\b%s\s*\(' % re.escape(n), protos, re.M)
        return m.group(1).strip() if m else None
    fixed = 0; report = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if 'extraout_r4' not in t: continue
        d = re.search(r'^[ \t]+([\w ]+?\s*\**)\s*extraout_r4\s*;', t, re.M)
        if not d: continue
        ty = d.group(1).strip()
        body_start = d.end()
        first = re.search(r'\bextraout_r4\b', t[body_start:])
        if not first: continue
        pos = body_start + first.start()
        # nearest bare call statement before the first use
        calls = list(re.finditer(r'^([ \t]*)([A-Za-z_]\w*)\s*\(([^;]*)\);[ \t]*$', t[:pos], re.M))
        calls = [c for c in calls if c.start() > body_start and c.group(2) not in ('if', 'while', 'for', 'return', 'switch')]
        if not calls:
            report.append('NO-BARE-CALL %s' % os.path.basename(p)); continue
        c = calls[-1]
        # a call that ASSIGNS (x = f(...);) between the bare call and the first use would be nearer
        between = t[c.end():pos]
        if [w for w in re.findall(r'\b([A-Za-z_]\w*)\s*\(', re.sub(r'\((?:\w+\s*\**)\)', '', between))
              if w not in ('if', 'while', 'for', 'switch', 'return', 'sizeof')]:
            report.append('INTERVENING-CALL %s (%s)' % (os.path.basename(p), c.group(2))); continue
        rt = ret_type(c.group(2))
        if rt is None or rt == 'void':
            report.append('VOID-CALLEE %s (%s returns %s)' % (os.path.basename(p), c.group(2), rt)); continue
        new = '%sextraout_r4 = (%s)%s(%s);' % (c.group(1), ty, c.group(2), c.group(3))
        t = t[:c.start()] + new + t[c.end():]
        fixed += 1
        if apply: open(p, 'w', encoding='utf-8').write(t)
    kinds = {}
    for r in report: kinds[r.split()[0]] = kinds.get(r.split()[0], 0) + 1
    for r in report[:None if '--list' in sys.argv else 15]: print('  ' + r)
    print('fix_extraout: %d assigned%s; not handled: %s' % (fixed, '' if apply else ' (dry run)', kinds))

if __name__ == '__main__':
    main()
