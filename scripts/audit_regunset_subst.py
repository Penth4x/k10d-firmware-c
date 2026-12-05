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
  audit_regunset_subst.py [--apply]
"""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import frdis, k10d_headers as K
from emit_tree import split_args
COMMIT = '8873ea2e'

def calls(text, name):
    out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        i, d = m.end(), 1
        while i < len(text) and d:
            d += (text[i] == '(') - (text[i] == ')'); i += 1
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

def writes(t, reg):
    parts = t.split(None, 1)
    if len(parts) < 2: return False
    op, ops = parts[0], parts[1]
    if op.startswith(('st', 'cmp', 'btst', 'call', 'b', 'jmp', 'ret')): return False
    return re.search(r',%s$' % reg, ops) is not None

def classify(insns, ci, reg):
    # the delay slot of call:d executes before the target
    if insns[ci][1].startswith('call:d') and ci + 1 < len(insns):
        t = insns[ci + 1][1]
        if writes(t, reg):
            m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+),%s$' % reg, t)
            return ('LITERAL', int(m.group(1), 0)) if m else ('OTHER', t)
    for j in range(ci - 1, -1, -1):
        t = insns[j][1]
        if t.startswith('call') or re.match(r'b\w*', t.split()[0]) and not t.startswith(('band', 'bor', 'beor', 'btst')):
            # a call clobbers r4..r7; a branch target may join paths: stop, undecidable statically
            return ('OTHER', 'crosses ' + t.split()[0])
        if writes(t, reg):
            m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+),%s$' % reg, t)
            return ('LITERAL', int(m.group(1), 0)) if m else ('OTHER', t)
    return ('FORWARD', None)

def main():
    apply = '--apply' in sys.argv
    diff = subprocess.run(['git', '-C', ROOT, 'show', COMMIT, '--', 'cpu/src'], capture_output=True, text=True).stdout
    by_file = {}; cur = None; minus = []
    for l in diff.split('\n'):
        if l.startswith('+++ b/'): cur = l[6:]; minus = []; continue
        if l.startswith('-') and not l.startswith('---'): minus.append(l[1:]); continue
        if l.startswith('+') and not l.startswith('+++') and minus:
            old = minus.pop(0)
            for m in re.finditer(r'__frv_reg_unset\((\d)\)', old):
                by_file.setdefault(cur, []).append((int(m.group(1)), old, l[1:]))
    name2va = {n: va for n, va, p in K.all_entries(asm=True) if K.entries(p)[0][1] == va}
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
                    tally[kind] = tally.get(kind, 0) + 1
                    rows.append((kind, path, cm, k, ai, args[ai].strip()[:40], val))
                    if kind == 'LITERAL' and re.fullmatch(r'\(?\s*(\(\w+\s*\*?\)\s*)?\(?\s*(\(\w+\)\s*)?%s\s*\)?' % pname, args[ai].strip()):
                        fixes.setdefault(full, []).append((a, b, ai, val))
    seen = set(); out_rows = []
    for r in rows:
        key = r[1:6]
        if key in seen: continue
        seen.add(key); out_rows.append(r)
    for r in out_rows:
        if r[0] != 'FORWARD': print('  %-8s %s  %s() call#%d arg%d=%s  stock: %s' % (r[0], os.path.basename(r[1]), r[2], r[3], r[4] + 1, r[5], hex(r[6]) if isinstance(r[6], int) else r[6]))
    print('audit_regunset_subst: %s' % tally)
    nfix = 0
    for full, fx in fixes.items():
        text = open(full, encoding='utf-8', errors='replace').read()
        for a, b, ai, val in sorted(set(fx), reverse=True):
            args = split_args(text[a:b])
            if ai >= len(args): continue
            args[ai] = '0x%x' % val if val >= 0 else str(val)
            text = text[:a] + ','.join(args) + text[b:]; nfix += 1
        if apply: open(full, 'w', encoding='utf-8').write(text)
    print('literal fixes: %d%s' % (nfix, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
