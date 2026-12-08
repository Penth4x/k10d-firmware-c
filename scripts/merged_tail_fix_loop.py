#!/usr/bin/env python3
"""merged_tail_fix_loop.py -- the local model splits merged tails that check_merged_tail_constants.py reports.

Stock code often has several paths into ONE shared call, each loading its own constant into an argument
register first (`ldi #0x40,r5; bra:d tail; ldi #0xcc,r4` ... `tail: call set_flg_obj`). Ghidra merges the tail
and keeps ONE constant, so every path raises the same event bit. On first_boot this is why MENU does nothing:
dispatch_event_to_object_1039e58c raises 0x8000 where stock raises 0x40, so t28 never opens the menu.

Which C path corresponds to which stock path needs reading the stock disassembly next to the C: bounded,
non-mechanical work. The tools are read_source, stock_disasm, edit_source, compile; a file is done when it
compiles (gcc -fsyntax-only and fcc), adds no __frv_reg_unset, and every constant stock passes at the tail
appears in the file (check_merged_tail_constants.file_missing is empty).

  merged_tail_fix_loop.py [FILE ...] [--turns N]     default: every file the detector reports
"""
import glob, json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import divergence_harness as H
import compile_fix_loop as CF
import check_merged_tail_constants as MT
import audit_regunset_subst as A

KEEP = ('read_source', 'stock_disasm', 'edit_source', 'compile')
H.TOOLS = [t for t in H.TOOLS if t['function']['name'] in KEEP]

SYSTEM = """You fix C files of the Pentax K10D firmware (Fujitsu FR CPU, decompiled by Ghidra, compiled by fcc, C89).

The bug class: in the stock machine code, several paths of this function jump into ONE shared call (the
"tail"), and each path first loads ITS OWN constant into an argument register (r4..r7 = arguments 1..4), either
in the delay slot of the jump (`bra:d tail` / `jmp:d @r12` followed by `ldi #K,rN`) or just before it. Ghidra
merged the tail and kept a single constant, so in the C every path passes the same value. Example:
  stock:  case A: ldi #0x40,r5;  bra:d tail; ldi #0xcc,r4      case B: ldi #0x800,r5; bra:d tail; ...
          tail:   call set_flg_obj            (r4 = obj+0xcc, r5 = the bit)
  C:      case A: goto tail;   case B: goto tail;   tail: set_flg_obj(&obj->field_0xcc, 0x8000);
The fix: each path passes the constant stock loads on THAT path -- e.g. a local `bit` set before each goto
(`bit = 0x40; goto tail;`) and `set_flg_obj(&obj->field_0xcc, bit)` in the tail -- or the call written out
per path. The fall-through into the tail keeps its own constant.

FR facts that decide which C condition a path belongs to:
- The instruction right after a `:d` branch/jump/call (its delay slot) runs on BOTH outcomes of the branch,
  before the branch takes effect: `cmp #0,r4; beq:d L; ldi #1,r0; ldi #0,r0; L:` leaves r0 = (r4 == 0).
- r4 right after a call is the callee's RETURN value, not the argument it was passed: `call read_x; ...;
  cmp #0,r4` tests what read_x returned. If the C ignores that return value, keep it (`iVar = read_x(...)`)
  and test it.
- `beq`/`bne` after `cmp #0,rN` branch when rN == 0 / != 0. Check the polarity of every condition you write.

How to work:
- You are given, for each stock path into the tail, the address of the jump and the constant it loads. Use
  stock_disasm around those addresses to see which comparison (which case value / which condition) leads to
  each path, and match it to the C branch that tests the same thing.
- Change ONLY which constant each path passes. Do not restructure other logic, rename things, add statics or
  globals, touch other functions, or add __frv_reg_unset placeholders.
- Every constant listed must end up passed on the path stock passes it on. Do not sprinkle constants to
  satisfy a check: a path you cannot match to a C branch, say so in a `finding` and leave it.
- Use edit_source (old snippet -> new) for each change; it compiles and reports. Each tool call needs a
  one-sentence `finding`.
"""


def paths_into(va, cpc, reg):
    """[(transfer pc, constant)] for every stock path whose constant reaches the tail call at cpc"""
    ins = A.stock_insns(va, 0x3000)
    idx = {pc: k for k, (pc, _, _) in enumerate(ins)}
    out = []; r12 = None
    for k, (pc, t, L) in enumerate(ins):
        m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
        if m: r12 = int(m.group(1), 16)
        if not MT.XFER.match(t) or t.startswith(('call', 'ret', 'reti', 'int')): continue
        tg = re.search(r'0x([0-9a-f]{8})', t)
        tgt = int(tg.group(1), 16) if tg else (r12 if '@r12' in t else None)
        if tgt is None or tgt not in idx or not (0 <= cpc - tgt <= 0x20): continue
        regs = MT.consts_before(ins, k)
        if MT.DELAYED.match(t) and k + 1 < len(ins):
            d = MT.LDI.match(ins[k + 1][1])
            if d and d.group(2) == reg: regs[reg] = int(d.group(1), 0)
        if reg in regs: out.append((pc, regs[reg]))
    k = idx.get(cpc)
    if k is not None:          # the fall-through: the last ldi of reg in the run just before the tail
        for j in range(k - 1, max(-1, k - 8), -1):
            d = MT.LDI.match(ins[j][1])
            if d and d.group(2) == reg: out.append((ins[j][0], int(d.group(1), 0))); break
            if MT.XFER.match(ins[j][1]): break
    return out


# clang's flow-sensitive front-end check (fr30 gcc -O1/-O2 -Wall did not flag a tail variable left unset on
# two switch cases); target and includes only matter for parsing
UNINIT = ['clang', '-fsyntax-only', '--target=i386-unknown-none', '-std=gnu89', '-ffreestanding', '-funsigned-char',
          '-Wno-everything', '-Wuninitialized', '-Wsometimes-uninitialized', '-Wconditional-uninitialized',
          '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include', '-I', 'cpu/include']

def uninit(rel):
    """gcc's (maybe-)uninitialized warnings for the file, without line numbers (so edits do not shift them)"""
    r = subprocess.run(UNINIT + [rel], capture_output=True, text=True, cwd=H.ROOT)
    return sorted(set(re.sub(r'^[^:]*:\d+:\d+:', '', l) for l in r.stderr.splitlines() if 'uninitialized' in l))


def done(s, rel, fn, base_ph, base_un):
    """what still stands between this file and acceptance (empty: accepted). A file can contain every stock
    constant and still not pass them: assignments to a variable the tail never reads, a literal left at the
    call, a path that leaves the variable unset -- each is checked separately."""
    g, f, ok = CF.status(s, rel, fn)
    p = os.path.join(H.ROOT, rel)
    probs = []
    if g or not ok: probs.append('compile: ' + '\n'.join(g) + ('' if f.startswith('compiles') else '\nfcc: ' + f[:1500]))
    if CF.placeholders(rel) > base_ph: probs.append('you added a __frv_reg_unset placeholder: remove it')
    for cpc, reg, ks, nm, m in MT.file_missing(p):
        probs.append('%s() at stock 0x%x: %s never passes %s' % (nm, cpc, reg, ', '.join(hex(x) for x in m)))
    for _, cpc, reg, ks, nm, lits in MT.file_report(p):
        probs.append('%s() at stock 0x%x: the call(s) still pass only the literal(s) %s -- the tail must pass the '
                     'value each path chose' % (nm, cpc, ', '.join(hex(x) for x in lits)))
    new_un = [w for w in uninit(rel) if w not in base_un]
    if new_un: probs.append('a path reaches the tail without setting the value:\n' + '\n'.join(new_un[:5]))
    return probs


def fix_file(rel, turns):
    fn = os.path.basename(rel)[:-2]
    text = open(os.path.join(H.ROOT, rel), encoding='latin-1').read()
    va = int(re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', text).group(1), 16)
    mp = os.path.join(H.ROOT, 'cpu', 'out', 'firmware.map')
    st = os.path.join(H.TRACES, 'harness_stock_196cdbb317.etr')
    s = H.Session({'cand_map': mp, 'stock': st, 'cand': st})
    base_ph = CF.placeholders(rel); base_un = uninit(rel)
    miss = MT.file_missing(os.path.join(H.ROOT, rel))
    if not miss and not MT.file_report(os.path.join(H.ROOT, rel)): return 'already-ok', 0
    brief = []
    for cpc, reg, ks, nm, m in miss:
        brief.append('Tail call %s() at stock 0x%x, argument register %s. Stock paths into it:' % (nm, cpc, reg))
        for pc, k in paths_into(va, cpc, reg):
            brief.append('  path at 0x%x loads %s %s' % (pc, hex(k), '' if k not in m else '(C never passes it)'))
    msgs = [{'role': 'system', 'content': SYSTEM},
            {'role': 'user', 'content': 'File %s (function %s, stock 0x%x) has a merged tail.\n%s\n\nRead the C and '
             'the stock disassembly, then make each path pass its own constant.' % (rel, fn, va, '\n'.join(brief))}]
    for turn in range(turns):
        m = None
        while m is None:
            try:
                m = H.llm(H.compact(msgs), turn)
            except Exception as e:
                H.log('merged_tail_fix_loop: llm error (%s); waiting' % e)
                import time; time.sleep(30)
        msgs.append({k: m[k] for k in ('role', 'content', 'reasoning_content', 'tool_calls') if m.get(k) is not None})
        calls = m.get('tool_calls') or []
        if not calls:
            msgs.append({'role': 'user', 'content': 'Use the tools: stock_disasm to match paths, edit_source to fix.'})
            continue
        for tc in calls:
            name = tc['function']['name']
            try:
                args = json.loads(tc['function'].get('arguments') or '{}'); args.pop('finding', None)
                res = getattr(s, 't_' + name)(**args) if name in KEEP else 'tool not available here'
            except Exception as e:
                res = 'tool error: %s' % e
            msgs.append({'role': 'tool', 'tool_call_id': tc.get('id', name), 'content': str(res)[:6000]})
        probs = done(s, rel, fn, base_ph, base_un)
        if not probs: return 'fixed', turn + 1
        msgs.append({'role': 'user', 'content': 'Not done yet:\n' + '\n'.join(probs)})
    return 'gave-up', turns


if __name__ == '__main__':
    argv = sys.argv[1:]
    turns = 16
    if '--turns' in argv:
        i = argv.index('--turns'); turns = int(argv[i + 1]); del argv[i:i + 2]
    # default targets: the detector's report (the C passes only literals at the tail, and misses one of
    # stock's) -- file_missing alone is the ACCEPTANCE check, too loose as a target list (it cannot tell a
    # value the C computes from one it lost)
    files = argv or list(dict.fromkeys(h[0] for h in MT.report() if MT.file_missing(os.path.join(H.ROOT, h[0]))))
    os.makedirs(H.WORK, exist_ok=True)
    for rel in files:
        res, n = fix_file(rel, turns)
        print('%-10s %2d turns  %s' % (res, n, rel), flush=True)
