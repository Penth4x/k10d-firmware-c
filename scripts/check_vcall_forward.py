#!/usr/bin/env python3
"""check_vcall_forward.py — virtual calls that drop arguments their function forwards unchanged.

invoke_virtual_slot_two_1049467c(param_1, param_x1) calls slot 2 with only `this`; stock leaves r5 (=
param_x1) untouched, so the slot-2 method receives it (0x190003f, a setting id). Ghidra emits vtable calls
with the arguments it could see; forwarded registers are invisible to it (t2 #779).
dispatch_single_subobj(this) is the same shape one level down: stock forwards r5 = 0xf (the IRQ number)
to cpucom_poll_on_irq15, which tests `param_2 == 0xf`; the candidate passed a leftover pointer and the
rear-button key never reached the UI task.

For each C function: walk stock from entry; at each call through a vtable (`ld @(r13,r12),r12` then
`call @r12`), the argument registers r5..r7 not written since entry are forwarded. The k-th vtable call
in stock is matched with the k-th `.fn)(` call in the C (only when both counts agree).

A forwarded register MATTERS when a method the call reached in a stock trace reads it before writing
it (vcall targets come from CALL records in the stock .etr traces, keyed by return address). Only
those are reported / fixed; a register the targets ignore is a dead leftover.

--apply appends the forwarded parameters (the C parameter for that register) to the vcall.
--widen also gives the function the parameter when its signature lacks it (`uint32_t param_N`,
  funcs.h follows), and every C caller of a widened function gets `__frv_reg_unset(N)` for the new
  position — run resolve_regunset.py --apply afterwards to replace those with what stock passes.
  check_vcall_forward.py [--apply] [--widen] [--list] [--trace F.etr ...] [--skip NAME ...]
"""
import glob, json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import audit_regunset_subst as A
from c_args import split_args
import frdis
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

TRACES = ['/home/memorai/k10d-re/traces/stock_6g.etr', '/home/memorai/k10d-re/traces/stock_key.etr']
CACHE = '/home/memorai/k10d-re/traces/vcall_targets.json'

def vcall_targets(traces):
    """return address -> set of call targets seen in the stock traces (cached by trace mtimes)"""
    key = [[t, os.path.getmtime(t)] for t in traces if os.path.exists(t)]
    if os.path.exists(CACHE):
        c = json.load(open(CACHE))
        if c.get('key') == key:
            return {int(k): set(v) for k, v in c['map'].items()}
    import etr
    m = {}
    for t, _ in key:
        for r in etr.decode(t):
            if r[2] == 0x20: m.setdefault(r[4], set()).add(r[3])
    json.dump({'key': key, 'map': {str(k): sorted(v) for k, v in m.items()}}, open(CACHE, 'w'))
    return m

def _ops(t):
    ops = t.split(None, 1)[1] if ' ' in t else ''
    parts = [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []
    return (parts[:-1], parts[-1]) if len(parts) > 1 else (parts, None)

def _rw(t, reg):
    """'r' = instruction reads reg, 'w' = writes it (without reading), None = neither"""
    srcs, dst = _ops(t)
    R = r'\b%s\b' % reg
    if t.startswith(('stm', 'ldm')):
        return 'r' if t.startswith('stm') and int(reg[1:]) < 8 and reg in t else None
    if any(re.search(R, x) for x in srcs) or (dst and '@' in dst and re.search(R, dst)):
        return 'r'
    if dst and re.fullmatch(reg, dst):
        if t.startswith(('st ', 'sth ', 'stb ', 'cmp', 'btst')): return 'r'
        if t.split()[0] in ('ldi:8', 'ldi:20', 'ldi:32', 'ld', 'lduh', 'ldub', 'mov', 'extsb', 'extub',
                            'extsh', 'extuh') and not re.search(R, ' '.join(srcs)):
            return 'w'
        return 'r'                                      # add/or/... read-modify-write
    return None

_RD = {}
def reads_reg(va, reg, depth=0, budget=None):
    """does stock code entered at va read `reg` before writing it, on any path? Follows conditional
    branches (both ways), bra, and direct calls (a callee that ignores the register clobbers it)."""
    if depth == 0 and (va, reg) in _RD: return _RD[(va, reg)]
    budget = budget if budget is not None else [400]
    seen = set(); work = [va]; res = False
    while work and not res:
        pc = work.pop()
        while budget[0] > 0:
            if pc in seen: break
            seen.add(pc); budget[0] -= 1
            t, L = frdis.dis1(pc); kind, tgt, delayed, _ = frdis.flow(pc)
            if kind == 'other':
                rw = _rw(t, reg)
                if rw == 'r': res = True; break
                if rw == 'w': break
                pc += L; continue
            # transfer: the delay slot executes first
            if delayed:
                rw = _rw(frdis.dis1(pc + L)[0], reg)
                if rw == 'r': res = True; break
                if rw == 'w': break
            if kind in ('ret', 'jmp', 'callr'):
                if kind == 'jmp' or kind == 'callr':
                    pass                                  # unknown target: not counted as a read
                break
            if kind == 'bcc':
                work.append(tgt); pc += L + (2 if delayed else 0); continue
            if kind == 'bra':
                pc = tgt; continue
            if kind == 'call':
                if depth < 3 and reads_reg(tgt, reg, depth + 1, budget): res = True
                break                                     # the call clobbers r4..r7
        if res: break
    if depth == 0: _RD[(va, reg)] = res
    return res

def stock_vcalls(va):
    """(insns, [(insn index, return addresses, forwarded regs)]) for each vtable call in stock, in order"""
    ins = A.stock_insns(va, 0x3000); written = set(); out = []
    for k, (pc, t, L) in enumerate(ins):
        if t.startswith('call'):
            vt = any(re.match(r'ld @\(r13,r12\),r12', ins[j][1]) for j in range(max(0, k - 4), k))
            ds = ins[k + 1][1] if t.startswith('call:d') and k + 1 < len(ins) else ''
            w = set(written)
            mds = re.search(r',(r[4-7])$', ds)
            if mds and not ds.startswith(('st', 'cmp')): w.add(mds.group(1))
            if vt and '@r12' in t:
                out.append((k, {pc + 2, pc + 4}, [r for r in ('r5', 'r6', 'r7') if r not in w]))
            written |= {'r4', 'r5', 'r6', 'r7'}          # a call clobbers them
            continue
        m = re.search(r',(r[4-7])$', t)
        if m and not t.startswith(('st', 'cmp', 'btst')): written.add(m.group(1))
    return ins, out

GLOBS = None
def global_expr(addr, width):
    """C expression for the value stock loads from absolute `addr` with `width` bytes: the declared
    global of that width at that address, else an explicit volatile access"""
    global GLOBS
    if GLOBS is None:
        GLOBS = {}
        for m in re.finditer(r'^extern\s+(?:volatile\s+)?(uint8_t|uint16_t|uint32_t)\s+((?:_?DAT_|[a-z]+Ram)([0-9a-f]{8}));',
                             open(os.path.join(ROOT, TREE, 'include', 'globals.h')).read(), re.M):
            GLOBS.setdefault((int(m.group(3), 16), {'uint8_t': 1, 'uint16_t': 2, 'uint32_t': 4}[m.group(1)]), m.group(2))
    n = GLOBS.get((addr, width))
    ty = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}[width]
    return '(uint32_t)%s' % n if n else '(uint32_t)*(volatile %s *)0x%08x' % (ty, addr)

def value_expr(ins, ci, reg, params):
    """stock's value of `reg` at the vcall (insn index ci) as a C expression, or None"""
    kind, val = A.classify(ins, ci, reg)
    if kind == 'LITERAL': return '0x%x' % (val & 0xffffffff)
    if kind == 'GLOBAL': return global_expr(*val)
    if kind == 'PARAM':
        i = int(val[1:]) - 4
        return params[i] if i < len(params) and params[i] else None
    if kind == 'FIELD':
        i = int(val[0][1:]) - 4
        if i < len(params) and params[i]: return '*(uint32_t *)((uint8_t *)%s + 0x%x)' % (params[i], val[1])
    return None

def main():
    apply = '--apply' in sys.argv; widen = '--widen' in sys.argv
    # --skip NAME: leave a function for separate work (menu_item_register: ~1650 callers whose
    # values stock computes; widening it would leave hundreds of placeholders)
    skip = {sys.argv[i + 1] for i, x in enumerate(sys.argv) if x == '--skip'}
    traces = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--trace'] or TRACES
    VT = vcall_targets(traces)
    fh = os.path.join(ROOT, TREE, 'include', 'funcs.h'); protos = open(fh).read()
    rows = []; nfix = 0; widened = {}; nunseen = 0
    files = sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')))
    texts = {}
    for p in files:
        t = open(p, encoding='utf-8', errors='replace').read()
        texts[p] = t
        if '].fn)' not in t: continue
        hm = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', t)
        if not hm or hm.group(1) in skip: continue
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(hm.group(1)), t)
        params = []
        if sig and sig.group(1).strip() not in ('', 'void'):
            for x in split_args(sig.group(1)):
                w = re.findall(r'(\w+)\s*$', x.strip()); params.append(w[0] if w else None)
        ins, sv = stock_vcalls(int(hm.group(2), 16))
        cv = []
        for m in re.finditer(r'\]\.fn\)\s*\(', A.mask_comments(t)):
            a = m.end(); j, d = a, 1
            while j < len(t) and d:
                d += (t[j] == '(') - (t[j] == ')'); j += 1
            cv.append((a, j - 1, [x for x in split_args(t[a:j - 1]) if x.strip()]))
        if len(sv) != len(cv): continue
        edits = []; newparams = []
        widen_ok = widen and sig is not None and '...' not in sig.group(1)
        for (a, b, args), (ci, rts, fwd) in zip(cv, sv):
            tg = set().union(*[VT.get(r, set()) for r in rts])
            if not tg: nunseen += 1; continue
            live = [r for r in ('r5', 'r6', 'r7') if any(reads_reg(x, r) for x in tg)]
            if not live: continue
            need = max(int(r[1]) for r in live) - 3
            if len(args) >= need: continue
            add = []
            for i in range(len(args), need):
                reg = 'r%d' % (4 + i)
                if reg not in fwd:
                    # the function itself sets the register before the call: stock's value as C
                    e = value_expr(ins, ci, reg, params)
                    if e is None: break
                    add.append(e); continue
                pn = params[i] if i < len(params) else None
                if not pn:
                    if not widen_ok or i != len(params): break
                    pn = 'param_%d' % (i + 1)
                    while re.search(r'\b%s\b' % pn, t): pn += '_fwd'
                    params.append(pn); newparams.append('uint32_t ' + pn)
                add.append(pn)
            rows.append('%s  vcall passes %d, targets %s read %s  -> add %s' % (
                os.path.basename(p), len(args), ','.join(frdis.nm(x) or '%x' % x for x in sorted(tg))[:80],
                live, add or None))
            if add: edits.append((a, b, args + add))
        if edits:
            for a, b, args in sorted(edits, reverse=True): t = t[:a] + ','.join(x.strip() for x in args) + t[b:]
            nfix += len(edits)
            if newparams:
                fn = hm.group(1)
                s2 = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fn), t)
                old = s2.group(1).strip()
                new = ','.join(([] if old in ('', 'void') else [old]) + newparams)
                t = t[:s2.start(1)] + new + t[s2.end(1):]
                pm = re.search(r'^([^\n;]*\b%s\s*\()([^)]*)(\)\s*;)' % re.escape(fn), protos, re.M)
                if pm: protos = protos[:pm.start(2)] + new + protos[pm.end(2):]
                widened[fn] = len(params)
            texts[p] = t
    # callers of widened functions: pad the new positions with visible placeholders
    npad = 0
    for p, t in texts.items():
        body_from = t.find('@end */'); changed = False
        for fn, ar in widened.items():
            if fn + '(' not in t: continue
            for a, b, args in sorted(A.calls(t, fn), reverse=True):
                if a < body_from: continue
                if re.search(r'[\w*]\s+%s\s*\($' % re.escape(fn), t[max(0, a - 120):a]): continue
                args = [x for x in args if x.strip()]
                if len(args) >= ar: continue
                for i in range(len(args), ar): args.append('__frv_reg_unset(%d)' % (4 + i))
                t = t[:a] + ','.join(x.strip() for x in args) + t[b:]; changed = True; npad += 1
        if changed: texts[p] = t
    if apply:
        for p, t in texts.items():
            if t != open(p, encoding='utf-8', errors='replace').read(): open(p, 'w', encoding='utf-8').write(t)
        if widened: open(fh, 'w').write(protos)
    for r in rows[:None if '--list' in sys.argv else 40]: print('  ' + r)
    print('check_vcall_forward: %d short vcall(s) whose targets read the dropped register; %d fixed, '
          '%d function(s) widened, %d caller(s) padded; %d vcall(s) never reached in the traces%s'
          % (len(rows), nfix, len(widened), npad, nunseen, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
