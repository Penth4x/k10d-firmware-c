#!/usr/bin/env python3
"""check_param_args_trace.py — settle `callee(..., param_K, ...)` call arguments from the STOCK trace.

audit_regunset_subst.py classifies statically; where stock does not visibly forward rK (RETVAL: the
register holds an earlier call's result; OTHER: set from something else), the C argument `param_K`
may still be right — e.g. the earlier callee returns its own argument. This decides it dynamically:
for every execution of the site in the stock trace (a CALL to the callee whose return address is the
site's), the argument register is compared with the CALLER's incoming rK (from the caller's CALL record).
    SAME     every execution: equal            -> param_K is behaviourally right
    DIFFERS  some execution: not equal         -> param_K is wrong (values printed)
    UNSEEN   the site never ran in the trace   -> undecided
  check_param_args_trace.py rows.json stock.etr [--list]
"""
import json, os, re, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

def main():
    rows = json.load(open(sys.argv[1]))
    sites = {}
    for r in rows:
        pm = re.search(r'\bparam_(\d)\b', r['text'])
        if not pm: continue
        sites.setdefault((r['call_pc'], r['callee_va']), []).append((r, int(pm.group(1)) - 1))
    rets = {}
    for (pc, cv), lst in sites.items():
        for d in (2, 4): rets[(pc + d, cv)] = (pc, cv)
    seen = defaultdict(list)                      # site -> [(arg value, caller param value)]
    stack = defaultdict(list)
    for rec in etr.decode(sys.argv[2]):
        t = rec[2]
        if t == 0x20:
            ctx = rec[1]; tg, rt = rec[3], rec[4]; regs = rec[5:9]
            st = stack[ctx]
            key = rets.get((rt, tg))
            if key and st:
                for r, pk in sites[key]:
                    seen[(key, r['arg'], pk)].append((regs[r['arg']], st[-1][1][pk]))
            st.append((tg, regs))
        elif t == 0x21:
            if stack[rec[1]]: stack[rec[1]].pop()
    tally = defaultdict(int); out = []
    for key, lst in sites.items():
        for r, pk in lst:
            v = seen.get((key, r['arg'], pk))
            if not v: kind = 'UNSEEN'
            elif all(a == b for a, b in v): kind = 'SAME'
            else: kind = 'DIFFERS'
            tally[kind] += 1
            out.append((kind, r, pk, v))
    for kind, r, pk, v in sorted(out, key=lambda x: x[0]):
        if kind == 'DIFFERS' or '--list' in sys.argv:
            bad = [(hex(a), hex(b)) for a, b in (v or []) if a != b][:3]
            print('  %-7s %s  %s() arg%d=%s  [%s]  n=%d  stock arg vs param_%d: %s' % (
                kind, os.path.basename(r['path']), r['callee'], r['arg'] + 1, r['text'], r['kind'],
                len(v or []), pk + 1, bad))
    print('check_param_args_trace: %s' % dict(tally))

if __name__ == '__main__':
    main()
