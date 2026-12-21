#!/usr/bin/env python3
"""audit_regunset_subst.py — check every `__frv_reg_unset(N) -> param_X` substitution against stock.

Commit 8873ea2e (d329 B-3c) replaced 927 `__frv_reg_unset(N)` call arguments with the enclosing
function's incoming parameter for rN. That is right only when stock FORWARDS rN unchanged to the call.
When stock loads rN itself (often `ldi #K,rN` in the call's delay slot) the substitution passes the wrong
value (initialize_subsystem_with_four_channels: stock r7 = 0x78 and r6 = 1, the tree passed param_4 and
param_3).

For each substituted argument still present in the tree: the k-th call to that callee in the C file is
matched with the k-th call to the callee's address in the stock caller; from that call (delay slot
included) the stock code is scanned BACKWARD for the last write of rN in the same straight-line stretch:
    LITERAL K  -> the substitution is wrong; the fix is the literal (applied with --apply)
    FORWARD    -> no write back to the function entry: the parameter is right
    OTHER      -> rN set from something else: reported for hand review
  audit_regunset_subst.py [--apply] [--json rows.json]
"""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis, k10d_headers as K
from c_args import split_args
# every commit that replaced placeholders with parameters (7eb3ffc5 passed param_1 where
# check_and_update_state_flag's stock code passes r9, the singleton's +4 field)
COMMITS = ['8873ea2e', '7eb3ffc5', 'ee5e88fa', '618070de', '0333aafa', '56fa7602', '5fdc59d3', '35f69e03',
           '39f0fa73', '10c79a5e', '4e2ee616', '86bd3e13', '42e8c8c3', '7a7fc85c', 'dde172d4']

def mask_comments(text):
    """text with every comment (/* */, //) and string/char literal body blanked to spaces: same length
    and offsets, so a match position is valid in the original. Every tool analyses CODE only -- a
    callee named in a header comment counted as an extra call and broke call matching."""
    out = list(text); i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2); j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != '\n': out[k] = ' '
            i = j; continue
        if text.startswith('//', i):
            j = text.find('\n', i); j = n if j < 0 else j
            for k in range(i, j): out[k] = ' '
            i = j; continue
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            for k in range(i + 1, min(j, n)): out[k] = ' '
            i = j + 1; continue
        i += 1
    return ''.join(out)

def calls(text, name):
    """(args start, args end, [args]) for every CALL of name in the code (comments and strings ignored;
    the arguments are returned from the original text)"""
    code = mask_comments(text); out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), code):
        i, d = m.end(), 1
        while i < len(code) and d:
            d += (code[i] == '(') - (code[i] == ')'); i += 1
        if not d: out.append((m.end(), i - 1, split_args(text[m.end():i - 1])))
    return out

def stock_insns(va, n=0x2000):
    out, pc = [], va
    while pc < va + n:
        t, L = frdis.dis1(pc); out.append((pc, t, L)); pc += L
        if t.startswith('ret') and not t.startswith('reti'):
            nxt = frdis.dis1(pc)[0] if t.startswith('ret:d') else ''
            if t.startswith('ret:d'): out.append((pc, nxt, 2))
            break
    return out

def stock_calls(insns, target):
    """indices of the CALL instructions that reach `target` (direct, or ldi:32 #target,r12; call @r12)"""
    res = []
    for i, (pc, t, L) in enumerate(insns):
        if not t.startswith('call'): continue
        m = re.search(r'0x([0-9a-f]{8})', t)
        if m and int(m.group(1), 16) == target: res.append(i); continue
        if '@r12' in t:
            for j in range(i - 1, max(-1, i - 6), -1):
                mm = re.match(r'ldi:32 #0x([0-9a-f]{8})', insns[j][1])
                if mm and insns[j][1].endswith(',r12'):
                    if int(mm.group(1), 16) == target: res.append(i)
                    break
    return res

def all_stock_calls(insns):
    """[(insn index, target va or None)] for every call, in address order"""
    res = []
    for i, (pc, t, L) in enumerate(insns):
        if not t.startswith('call'): continue
        m = re.search(r'0x([0-9a-f]{8})', t)
        if m: res.append((i, int(m.group(1), 16))); continue
        tg = None
        if '@r12' in t:
            for j in range(i - 1, max(-1, i - 6), -1):
                mm = re.match(r'ldi:32 #0x([0-9a-f]{8})', insns[j][1])
                if mm and insns[j][1].endswith(',r12'):
                    tg = int(mm.group(1), 16); break
        res.append((i, tg))
    return res

def writes(t, reg):
    parts = t.split(None, 1)
    if len(parts) < 2: return False
    op, ops = parts[0], parts[1]
    if op.startswith(('st', 'cmp', 'btst', 'call', 'b', 'jmp', 'ret')): return False
    return re.search(r',%s$' % reg, ops) is not None

def origin(insns, j, t, reg):
    """the value a write `t` (at index j) puts in reg: LITERAL K; PARAM rP when it copies a callee-saved
    register whose ONLY write in the function is `mov rP,rS` (rP an argument register) before the first
    call (the prologue's parameter save); otherwise OTHER"""
    m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+),%s$' % reg, t)
    if m: return ('LITERAL', int(m.group(1), 0))
    # `ld @(r13,rN),rN` / `ld @rN,rN` while rN still holds the INCOMING parameter: a field of the
    # parameter object (call_helper_if_field_c_nonzero passes param_1->field_0xc, not param_1)
    m = re.match(r'ld @(?:\(r13,(r[4-7])\)|(r[4-7])),%s$' % reg, t)
    if m:
        src = m.group(1) or m.group(2)
        before = insns[:j]
        if not any(writes(x, src) or x.startswith('call') for _, x, _ in before):
            off = 0
            if m.group(1):
                k = next((x for _, x, _ in reversed(before) if re.search(r',r13$', x)), '')
                mk = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),r13$', k)
                if not mk: return ('OTHER', t)
                off = int(mk.group(1), 0)
            return ('FIELD', (src, off))
    # `ld/lduh/ldub @rB,reg` where rB was last set to an absolute address (ldi:32): a GLOBAL's value
    # (poll_virtual_status_flag keeps the pending-key word *0x8001053c in r5 for its vtable call)
    m = re.match(r'(ld|lduh|ldub) @(r\d+),%s$' % reg, t)
    if m:
        rb = m.group(2)
        for _, x, _ in reversed(insns[:j]):
            if x.startswith('call'): break
            if writes(x, rb):
                ma = re.match(r'ldi:32 #(0x[0-9a-f]+)(?: <[^>]*>)?,%s$' % rb, x)
                if ma: return ('GLOBAL', (int(ma.group(1), 16), {'ld': 4, 'lduh': 2, 'ldub': 1}[m.group(1)]))
                break
    m = re.match(r'mov (r(?:8|9|10|11)),%s$' % reg, t)
    if m:
        rs = m.group(1)
        ws = [(k, x) for k, (_, x, _) in enumerate(insns) if writes(x, rs) and not x.startswith(('stm', 'ldm'))]
        first_call = next((k for k, (_, x, _) in enumerate(insns) if x.startswith('call')), len(insns))
        if len(ws) == 1:
            k, x = ws[0]
            mp = re.match(r'mov (r[4-7]),%s$' % rs, x)
            # a call:d's delay slot runs before the call, so it still sees the incoming argument
            if mp and (k < first_call or (k == first_call + 1 and insns[first_call][1].startswith('call:d'))):
                return ('PARAM', mp.group(1))
    # `mov rA,reg`: whatever rA holds there
    m = re.match(r'mov (r\d+),%s$' % reg, t)
    if m:
        v = _as_param(_back(insns, j, m.group(1), 1, False), m.group(1))
        if v[0] in ('LITERAL', 'PARAM', 'FIELD', 'GLOBAL', 'SUM'): return v
        return ('OTHER', t)
    # `addn rS,reg` with one side a constant: SUM (an item id = base + the caller's index:
    # ldi #0x03010026,r5 ; addn r8,r5 with r8 = param_2)
    m = re.match(r'addn (r\d+),%s$' % reg, t)
    if m:
        a = _as_param(_back(insns, j, reg, 1, False), reg)
        b = _as_param(_back(insns, j, m.group(1), 1, False), m.group(1))
        for k_, v_ in ((a, b), (b, a)):
            if k_[0] == 'LITERAL' and v_[0] in ('PARAM', 'FIELD', 'GLOBAL'):
                return ('SUM', (k_[1], v_))
    return ('OTHER', t)

def _as_param(v, reg):
    """an argument register still holding its incoming value is that parameter"""
    return ('PARAM', reg) if v[0] == 'FORWARD' and reg in ('r4', 'r5', 'r6', 'r7') else v

CALLEE_SAVED = ('r8', 'r9', 'r10', 'r11', 'r14', 'r15')

def classify(insns, ci, reg):
    # the delay slot of call:d executes before the target
    if insns[ci][1].startswith('call:d') and ci + 1 < len(insns):
        t = insns[ci + 1][1]
        if writes(t, reg): return origin(insns, ci + 1, t, reg)
    return _back(insns, ci, reg, 0, False)

def _flow(insns, k):
    return frdis.flow(insns[k][0])

def _join(insns, p, reg, depth):
    """value of reg on entry to insns[p], a branch target: every predecessor must agree.
    dispatch_setup_event loads r5 = 0x0195000a before `cmp; bge` and both paths reach the
    menu_item_register call with it."""
    if depth >= 4: return ('OTHER', 'join at %x (depth)' % insns[p][0])
    vals = []
    # fall-through into p: not when p-1 is an unconditional transfer, or the delay slot of a delayed one
    k1 = _flow(insns, p - 1) if p >= 1 else None
    k2 = _flow(insns, p - 2) if p >= 2 else None
    if p >= 1 and not (k1[0] in ('bra', 'jmp', 'ret') and not k1[2]) and \
       not (k2 and k2[0] in ('bra', 'jmp', 'ret') and k2[2]):
        vals.append(_back(insns, p, reg, depth + 1, True))
    for b in range(len(insns)):
        kind, tgt, delayed, _ = _flow(insns, b)
        if kind in ('bra', 'bcc') and tgt == insns[p][0]:
            vals.append(_back(insns, b + 2 if delayed else b + 1, reg, depth + 1, True))
    if not vals: return ('OTHER', 'join at %x' % insns[p][0])
    if all(v == vals[0] for v in vals) and vals[0][0] in ('LITERAL', 'PARAM', 'FIELD', 'GLOBAL', 'FORWARD'):
        return vals[0]
    return ('OTHER', 'join at %x' % insns[p][0])

def _back(insns, ci, reg, depth, skip_first_join):
    """value of reg just before insns[ci], walking back"""
    targets = branch_targets(insns)
    for j in range(ci - 1, -1, -1):
        t = insns[j][1]
        # stepping back from j+1 to j: only valid if j+1 is reached by fall-through ALONE — a branch target
        # is a join of paths whose values may differ: resolve it from all its predecessors
        if insns[j + 1][0] in targets and not (skip_first_join and j + 1 == ci):
            return _join(insns, j + 1, reg, depth)
        # the delay slot of an EARLIER call:d runs before that call: reached it, the register holds that
        # call's result (r4) or is clobbered
        # (r8-r11/r14/r15 are callee-saved: a call leaves them alone -- param_2 saved in r8 survives)
        if j > 0 and insns[j - 1][1].startswith('call:d') and reg not in CALLEE_SAVED:
            return ('RETVAL', None) if reg == 'r4' else ('OTHER', 'clobbered by call')
        if t.startswith('call') and reg == 'r4':
            return ('RETVAL', None)
        mn = t.split()[0].split(':')[0]
        if t.startswith('call') and reg not in CALLEE_SAVED:
            return ('OTHER', 'clobbered by call')
        if t.startswith('call'):
            continue
        if mn in ('bra', 'jmp', 'ret', 'reti'):
            # no fall-through out of an unconditional transfer (its own delay slot is j+1 and was handled)
            return ('OTHER', 'after ' + mn)
        # a conditional branch falls through to j+1: its fall-through path is a predecessor; continue
        if writes(t, reg): return origin(insns, j, t, reg)
    return ('FORWARD', None)

_TG = {}
def branch_targets(insns):
    key = (insns[0][0], len(insns))
    if key not in _TG:
        s = set()
        lo, hi = insns[0][0], insns[-1][0] + 2
        for _, t, _ in insns:
            m = re.match(r'ldi:32 #0x([0-9a-f]{8})', t)   # `ldi:32 #X,r12; jmp @r12`: X may be a target
            if m and lo <= int(m.group(1), 16) < hi: s.add(int(m.group(1), 16))
            mn = t.split()[0]
            if mn.startswith(('b', 'jmp')) and not mn.startswith(('band', 'bor', 'beor', 'btst')):
                for m in re.finditer(r'0x([0-9a-f]{8})', t): s.add(int(m.group(1), 16))
        _TG[key] = s
    return _TG[key]

def main():
    apply = '--apply' in sys.argv
    diff = ''.join(subprocess.run(['git', '-C', ROOT, 'show', c, '--', 'cpu/src'], capture_output=True, text=True).stdout
                   for c in COMMITS)
    by_file = {}; cur = None; minus = []
    for l in diff.split('\n'):
        if l.startswith('+++ b/'): cur = l[6:]; minus = []; continue
        if l.startswith('-') and not l.startswith('---'): minus.append(l[1:]); continue
        if l.startswith('+') and not l.startswith('+++') and minus:
            old = minus.pop(0)
            for m in re.finditer(r'__frv_reg_unset\((\d)\)', old):
                by_file.setdefault(cur, []).append((int(m.group(1)), old, l[1:]))
    name2va = {}
    for fn in K.all_c_functions():
        name2va[fn.c_name] = fn.orig_va
        name2va.setdefault(fn.orig_name, fn.orig_va)
    for n, va, p in K.all_entries(c=False, asm=True):
        if K.entries(p)[0][1] == va:
            name2va.setdefault(n, va)
    # files those commits CREATED or renamed from .c.handasm (asm forwarders converted to C, 5fdc59d3/35f69e03/56fa7602): they have
    # no '-' lines, but every `param_K` call argument in them was written from a guess
    # (call_helper_if_field_c_nonzero passed param_1; stock passes param_1->field_0xc)
    for c in COMMITS:
        added = subprocess.run(['git', '-C', ROOT, 'show', '--diff-filter=AR', '--name-only', '--format=', c, '--', 'cpu/src'],
                               capture_output=True, text=True).stdout.split()
        for path in added:
            full = os.path.join(ROOT, path)
            if not os.path.exists(full): continue
            t = open(full, encoding='utf-8', errors='replace').read()
            t = t[t.find('@end */'):] if '@end */' in t else t
            for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*[;,)]', t):
                for pk in set(re.findall(r'\bparam_([1-4])\b', m.group(2))):
                    by_file.setdefault(path, []).append((int(pk) + 3, '%s(__frv_reg_unset(%d))' % (m.group(1), int(pk) + 3), ''))
    tally = {}; fixes = {}; rows = []
    for path, subs in sorted(by_file.items()):
        full = os.path.join(ROOT, path)
        if not os.path.exists(full): continue
        text = open(full, encoding='utf-8', errors='replace').read()
        hm = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', text)
        if not hm: continue
        caller_va = int(hm.group(2), 16)
        insns = None
        for reg_n, old, new in subs:
            pname = 'param_%d' % (reg_n - 3)
            # the callee whose argument list held the placeholder
            cm = None
            for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', old):
                if m.group(1) in name2va:
                    seg = old[m.end():]
                    if '__frv_reg_unset(%d)' % reg_n in seg: cm = m.group(1)
            if not cm: continue
            tc = calls(text, cm)
            for k, (a, b, args) in enumerate(tc):
                hit = [ai for ai, x in enumerate(args) if re.search(r'\b%s\b' % pname, x) or 'reg_unset' in x]
                if not hit: continue
                if insns is None: insns = stock_insns(caller_va)
                sc = stock_calls(insns, name2va[cm])
                if k >= len(sc): continue
                for ai in hit:
                    reg = 'r%d' % (4 + ai)
                    kind, val = classify(insns, sc[k], reg)
                    if kind == 'FIELD':
                        src, off = val; pn = 'param_%d' % (int(src[1:]) - 3)
                        a_ = args[ai].strip()
                        if re.fullmatch(r'[\s()\w*]*\b%s\b[\s)]*' % pn, a_):
                            # byte arithmetic: param may be a struct pointer (cls_X *), whose + scales
                            kind, val = 'FIELDFIX', '(*(uint32_t *)((uint8_t *)%s + 0x%x))' % (pn, off)
                        elif re.search(r'\b%s\b' % pn, a_) and (re.search(r'\+\s*(0x%x|%d)\b' % (off, off), a_) or re.search(r'field\w*_0x%x\b' % off, a_)
                                                                or (off == 0 and re.search(r'^\*|->field\w*_0x0\b', a_))):
                            kind = 'FORWARD'
                    if kind == 'PARAM':
                        pm = re.search(r'\bparam_(\d)\b', args[ai])
                        if pm and 'r%d' % (int(pm.group(1)) + 3) == val: kind = 'FORWARD'
                        else: kind, val = 'WRONGPARAM', 'param_%d (%s)' % (int(val[1:]) - 3, val)
                    tally[kind] = tally.get(kind, 0) + 1
                    rows.append((kind, path, cm, k, ai, args[ai].strip()[:40], val, caller_va, name2va[cm], insns[sc[k]][0]))
                    if kind == 'FIELDFIX':
                        fixes.setdefault(full, []).append((a, b, ai, ('field', val)))
                    if kind == 'WRONGPARAM':
                        want = val.split()[0]
                        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(hm.group(1)), text)
                        if sig and re.search(r'\b%s\b' % want, sig.group(1)):
                            fixes.setdefault(full, []).append((a, b, ai, ('param', want)))
                    if kind == 'LITERAL' and re.fullmatch(r'\(?\s*(\(\w+\s*\*?\)\s*)?\(?\s*(\(\w+\)\s*)?%s\s*\)?' % pname, args[ai].strip()):
                        fixes.setdefault(full, []).append((a, b, ai, val))
    seen = set(); out_rows = []
    for r in rows:
        key = r[1:6]
        if key in seen: continue
        seen.add(key); out_rows.append(r)
    if '--json' in sys.argv:
        import json
        json.dump([dict(kind=r[0], path=r[1], callee=r[2], k=r[3], arg=r[4], text=r[5], caller_va=r[7], callee_va=r[8], call_pc=r[9])
                   for r in out_rows if r[0] != 'FORWARD'], open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=0)
    for r in out_rows:
        if r[0] != 'FORWARD': print('  %-8s %s  %s() call#%d arg%d=%s  stock: %s' % (r[0], os.path.basename(r[1]), r[2], r[3], r[4] + 1, r[5], hex(r[6]) if isinstance(r[6], int) else r[6]))
    print('audit_regunset_subst: %s' % tally)
    nfix = 0
    for full, fx in fixes.items():
        text = open(full, encoding='utf-8', errors='replace').read()
        for a, b, ai, val in sorted(set(fx), reverse=True):
            args = split_args(text[a:b])
            if ai >= len(args): continue
            if isinstance(val, tuple):           # WRONGPARAM / FIELDFIX: swap only the parameter token, keep the casts
                args[ai] = re.sub(r'\bparam_\d\b', lambda _m: val[1], args[ai], count=1)
            else:
                args[ai] = '0x%x' % val if val >= 0 else str(val)
            text = text[:a] + ','.join(args) + text[b:]; nfix += 1
        if apply: open(full, 'w', encoding='utf-8').write(text)
    print('literal fixes: %d%s' % (nfix, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
