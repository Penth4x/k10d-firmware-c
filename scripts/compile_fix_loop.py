#!/usr/bin/env python3
"""compile_fix_loop.py -- the local model fixes compile errors left by a mechanical sweep, one file at a time.

A re-decompile sweep (e.g. widening prototypes in Ghidra and re-decompiling every caller) leaves files that
no longer compile: undeclared locals the merge dropped, a cast or type that no longer matches. Each is small
and the compilers say exactly what is wrong, so the local model fixes them with a narrow tool set
(read_source, prototype, stock_disasm, edit_source, compile) and the compilers decide when a file is done:
gcc -fsyntax-only clean AND fcc compiles, with no __frv_reg_unset placeholder added.

  compile_fix_loop.py FILE_LIST [--turns N]     FILE_LIST: one cpu/src/.../*.c path per line

Run it from the tree that holds the sweep (it imports that tree's harness, so ROOT, the build and the
live log -- cpu/out/harness/live.log -- are that tree's). Writes a summary line per file to stdout.
"""
import json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import divergence_harness as H

KEEP = ('read_source', 'prototype', 'stock_disasm', 'edit_source', 'compile')
H.TOOLS = [t for t in H.TOOLS if t['function']['name'] in KEEP]

GCC = ['/home/memorai/fr30-toolchain/bin/fr30-elf-gcc', '-fsyntax-only', '-std=gnu89', '-ffreestanding',
       '-funsigned-char', '-fleading-underscore', '-Wno-implicit-function-declaration', '-Wno-int-conversion',
       '-Wno-incompatible-pointer-types', '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include',
       '-I', 'cpu/include']

SYSTEM = """You fix C files of the Pentax K10D firmware (Fujitsu FR CPU, decompiled by Ghidra, compiled by fcc, C89)
that stopped compiling after a mechanical sweep: some callees were given their real (wider) prototypes in
Ghidra and every caller was re-decompiled and merged. What is left are small compile errors -- a local
variable the merge did not declare, a type or cast that no longer matches, a call whose arguments no longer
fit the prototype.

Your job: make THIS file compile, changing as little as possible. The compilers decide when you are done.
- Declare a missing local with the type its uses need (look at how it is assigned and passed). A name that
  "did you mean" points at is usually a rename: use the existing name.
- For a call that no longer fits: read the callee's prototype (prototype tool); if unsure what stock passes,
  stock_disasm the CALLER near the call -- r4..r7 hold the first four arguments.
- Never add __frv_reg_unset placeholders, never add static or global variables, never change logic that
  compiles, never touch other functions or cpu/include.
- Never INVENT an argument value (0, param_1, ...) to make a call compile. If the value the stock code passes
  is a register the function itself received from its caller, stop: that needs a prototype change, not a guess.
- Use edit_source (old snippet -> new) for each change; it compiles and reports. Each tool call needs a
  one-sentence `finding`.
"""


def gcc_errors(rel):
    r = subprocess.run(GCC + [rel], capture_output=True, text=True, cwd=H.ROOT)
    return [l for l in r.stderr.splitlines() if ': error:' in l]


def placeholders(rel):
    return open(os.path.join(H.ROOT, rel), encoding='latin-1').read().count('__frv_reg_unset')


def status(s, rel, fn):
    g = gcc_errors(rel)
    f = s.t_compile(fn)
    return g, f, (not g and f.startswith('compiles'))


def fix_file(rel, turns):
    fn = os.path.basename(rel)[:-2]
    # stock_disasm names functions through a link map; an unbuilt worktree has none, so use the newest one
    mp = os.path.join(H.ROOT, 'cpu', 'out', 'firmware.map')
    if not os.path.exists(mp): mp = '/home/memorai/k10d-firmware-c/cpu/out/firmware.map'
    # stock_disasm also names indirect-call targets from the stock trace (the full-mode first_boot trace)
    st = os.path.join(H.TRACES, 'harness_stock_196cdbb317.etr')
    s = H.Session({'cand_map': mp, 'stock': st, 'cand': st})
    base_ph = placeholders(rel)
    g, f, ok = status(s, rel, fn)
    if ok:
        return 'already-ok', 0
    # an incoming-register read (in_rN / unaff_rN / caller_rN) means the function forwards a caller's register:
    # the faithful fix widens its prototype (and its callers), not a value invented here -- report, do not guess
    if re.search(r"'(?:in|unaff|caller)_r\d+'", '\n'.join(g) + f):
        return 'needs-widening', 0
    errs = '\n'.join(g) + ('' if f.startswith('compiles') else '\nfcc: ' + f[:1500])
    msgs = [{'role': 'system', 'content': SYSTEM},
            {'role': 'user', 'content': 'File %s (function %s) no longer compiles. Errors:\n%s\n\nFix it.' % (rel, fn, errs)}]
    for turn in range(turns):
        m = None
        while m is None:
            try:
                m = H.llm(H.compact(msgs), turn)
            except Exception as e:        # model server restarting: wait, do not burn a turn
                H.log('compile_fix_loop: llm error (%s); waiting' % e)
                import time; time.sleep(30)
        msgs.append({k: m[k] for k in ('role', 'content', 'reasoning_content', 'tool_calls') if m.get(k) is not None})
        calls = m.get('tool_calls') or []
        if not calls:
            msgs.append({'role': 'user', 'content': 'Use the tools: edit_source to fix the errors.'})
            continue
        for tc in calls:
            name = tc['function']['name']
            try:
                args = json.loads(tc['function'].get('arguments') or '{}'); args.pop('finding', None)
                res = getattr(s, 't_' + name)(**args) if name in KEEP else 'tool not available here'
            except Exception as e:
                res = 'tool error: %s' % e
            msgs.append({'role': 'tool', 'tool_call_id': tc.get('id', name), 'content': str(res)[:6000]})
        if placeholders(rel) > base_ph:
            msgs.append({'role': 'user', 'content': 'You added a __frv_reg_unset placeholder: remove it.'})
            continue
        g, f, ok = status(s, rel, fn)
        if ok:
            return 'fixed', turn + 1
        msgs.append({'role': 'user', 'content': 'Still failing:\n%s' % ('\n'.join(g) + ('' if f.startswith('compiles') else '\nfcc: ' + f[:1500]))})
    return 'gave-up', turns


if __name__ == '__main__':
    files = [l.strip() for l in open(sys.argv[1]) if l.strip()]
    turns = int(sys.argv[sys.argv.index('--turns') + 1]) if '--turns' in sys.argv else 12
    os.makedirs(H.WORK, exist_ok=True)
    for rel in files:
        res, n = fix_file(rel, turns)
        print('%-10s %2d turns  %s' % (res, n, rel), flush=True)
