#!/usr/bin/env python3
"""dropped_return_fix_loop.py -- the local model restores return values the decompiler dropped.

check_dropped_returns.py finds functions the C declares `void` whose stock callers USE r4 after the call, and
(--runtime) which of them leave a DIFFERENT r4 in the candidate than in stock. For each such function the model
gets what stock returns on every path (stock_r4_sources: 'return of decode_rle_image_rows', 'param_1', a
constant, a load), changes the prototype to return it, and makes the callers that stock lets read r4 use the
returned value (Ghidra shows those as `extraout_r4`).

Acceptance (a file is done when all hold): every touched file compiles (gcc -fsyntax-only and fcc), the
function's funcs.h prototype is no longer void, clang finds no path of it that falls off the end without a
value (-Wreturn-type), no __frv_reg_unset is added and no test stock lacks (added_guards). Whether the
returned value now MATCHES stock is checked afterwards on traces (check_dropped_returns.py --runtime).

  dropped_return_fix_loop.py FUNCTION_LIST [--turns N]     FUNCTION_LIST: one function name per line
"""
import json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import divergence_harness as H
ALL_TOOLS = list(H.TOOLS)      # before compile_fix_loop's import narrows H.TOOLS to ITS tool set
import compile_fix_loop as CF
import check_dropped_returns as DR

KEEP = ('read_source', 'stock_disasm', 'edit_source', 'compile', 'set_prototype', 'find')

# set_prototype compiles EVERY caller of the retyped function, one fcc+FASM run through wine each: run 8 spent
# 90 minutes on one call after the model retyped heap_free (hundreds of callers). Turning a void function into
# one that returns a value cannot break a C caller (ignoring a result is legal), and acceptance compiles the
# function and the callers this fix touches -- so the all-callers sweep is skipped here.
_ORIG_CHECK_CALLERS = H.Session._check_prototype_callers

def _params_of(line):
    m = re.search(r'\((.*)\)', line or '')
    a = (m.group(1).strip() if m else '')
    return 0 if a in ('', 'void') else a.count(',') + 1

def _check_callers_if_arity_changed(self, names):
    """compile the C callers only when a prototype's PARAMETER COUNT changed (init_ctrl_block_17 got a
    parameter to hand back its incoming r4: a C caller passing nothing would no longer compile)"""
    head = subprocess.run(['git', 'show', 'HEAD:cpu/include/funcs.h'], capture_output=True, text=True, cwd=H.ROOT).stdout
    changed = set()
    for name in names:
        old = next((l for l in head.splitlines() if re.match(r'\s*[\w\s\*]*\b%s\s*\(' % re.escape(name), l)), None)
        if _params_of(old) != _params_of(proto_line(name)): changed.add(name)
    return _ORIG_CHECK_CALLERS(self, changed) if changed else (0, [])

H.Session._check_prototype_callers = _check_callers_if_arity_changed
H.TOOLS = [t for t in ALL_TOOLS if t['function']['name'] in KEEP]

SYSTEM = """You fix C files of the Pentax K10D firmware (Fujitsu FR CPU, decompiled by Ghidra, compiled by fcc, C89).

The bug class: Ghidra declared a function `void`, but in the original (stock) machine code the function leaves a
value in r4 when it returns, and its callers READ that r4 (r4 is the return-value register). In the recompiled
firmware the function returns nothing, so its callers read whatever happens to be in r4: garbage. Ghidra shows
the caller side of this as a variable named `extraout_r4` (it saw r4 read after a call to a "void" function).
Typical stock shapes:
  - the function ends with a call and returns that call's result (a "tail value"): `return callee(...);`
  - it returns its first parameter unchanged (r4 never written): `return param_1;`
  - it returns a constant or a loaded field on some paths.

Your job, for the ONE function named in the task:
  1. Make it return what stock returns on EVERY path (you are given stock's return source at each `ret`).
     Change its return type: set_prototype (funcs.h) AND the definition. Use uint32_t unless the value is
     clearly a pointer or a bool-like int.
  2. In the callers listed (the ones where stock reads r4 after the call), use the returned value: replace
     `extraout_r4` (or the stand-in the decompiler used) with the call's result, e.g.
     `foo(a); if (extraout_r4 == 0)` -> `if (foo(a) == 0)` or `x = foo(a); if (x == 0)`.
     Callers that ignore the value need no change.

FR facts: r4 right after a call is the callee's RETURN value. A `call:d` executes the next instruction (its delay
slot) before the call. stock_disasm shows the function; read it to confirm the return sources you were given.

Rules: change only the named function and its listed callers; no __frv_reg_unset placeholders, no new
statics/globals, no NULL/range checks stock does not have. Use edit_source (old snippet -> new) for each
change; it compiles and reports. Each tool call needs a one-sentence `finding`.
"""

CLANG_RET = ['clang', '-fsyntax-only', '--target=i386-unknown-none', '-std=gnu89', '-ffreestanding', '-funsigned-char',
             '-Wno-everything', '-Wreturn-type', '-Wreturn-mismatch', '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include', '-I', 'cpu/include']


def file_of(fn):
    for p in __import__('glob').glob(os.path.join(H.ROOT, 'cpu', 'src', '*', fn + '.c')):
        return os.path.relpath(p, H.ROOT)
    r = subprocess.run(['grep', '-rl', '@k10d %s @' % fn, 'cpu/src'], capture_output=True, text=True, cwd=H.ROOT)
    return (r.stdout.split() or [None])[0]


def proto_is_void(fn):
    for line in open(os.path.join(H.ROOT, 'cpu', 'include', 'funcs.h'), encoding='latin-1'):
        if re.match(r'\s*[\w\s\*]*\b%s\s*\(' % re.escape(fn), line):
            return bool(re.match(r'\s*void\s+%s\s*\(' % re.escape(fn), line))
    return None


FUNCS_H = os.path.join(H.ROOT, 'cpu', 'include', 'funcs.h')

def proto_line(fn):
    for line in open(FUNCS_H, encoding='latin-1'):
        if re.match(r'\s*[\w\s\*]*\b%s\s*\(' % re.escape(fn), line): return line
    return None

def set_proto_line(fn, line):
    if line is None: return
    lines = open(FUNCS_H, encoding='latin-1').readlines()
    for i, l in enumerate(lines):
        if re.match(r'\s*[\w\s\*]*\b%s\s*\(' % re.escape(fn), l): lines[i] = line; break
    open(FUNCS_H, 'w', encoding='latin-1').writelines(lines)


def dirty_files():
    r = subprocess.run(['git', 'diff', '--name-only', '--', 'cpu/src', 'cpu/include'], capture_output=True, text=True, cwd=H.ROOT)
    return [l for l in r.stdout.split() if l]


def falls_off(rel):
    r = subprocess.run(CLANG_RET + [rel], capture_output=True, text=True, cwd=H.ROOT)
    return [l for l in r.stderr.splitlines() if 'Wreturn-' in l]     # -type: falls off the end; -mismatch: bare `return;`


def problems(s, fn, files, base_ph):
    out = []
    for rel in files:
        stem = os.path.basename(rel)[:-2]
        g, f, ok = CF.status(s, rel, stem)
        if not ok: out.append('%s does not compile: %s' % (rel, ('\n'.join(g) + ' ' + f)[:600]))
        if CF.placeholders(rel) > base_ph.get(rel, 0): out.append('%s: you added a __frv_reg_unset placeholder' % rel)
    for rel in files:
        if '#include "funcs.h"' not in open(os.path.join(H.ROOT, rel), encoding='latin-1').read():
            out.append('%s: #include "funcs.h" was removed -- put it back; a prototype that disagrees with the '
                       'definition is fixed with set_prototype, never by dropping the header' % rel)
    if proto_is_void(fn): out.append('%s is still declared void in cpu/include/funcs.h: call set_prototype(name="%s", '
                                     'prototype="uint32_t %s(...same parameters...)") so the declaration matches' % (fn, fn, fn))
    rel = file_of(fn)
    if rel:
        fo = falls_off(rel)
        if fo: out.append('%s: a path returns no value: %s' % (fn, fo[0][:200]))
    g_ = s._guard_refusal('REFUSED')
    if g_: out.append(g_)
    if rel: out += missing_sources(fn, rel)
    out += lost_calls(files)
    return out


def call_counts(src):
    body = H._c_mask(src)
    names = re.findall(r'\b([A-Za-z_]\w*)\s*\(', body)
    skip = {'if', 'while', 'for', 'switch', 'return', 'sizeof'}
    out = {}
    for n_ in names:
        if n_ not in skip: out[n_] = out.get(n_, 0) + 1
    return out


def lost_calls(files):
    """an edit that only restores a return value must keep every call: cls_105a6d8c_delete was 'fixed' by
    returning heap_free(...) on the flagged path and dropping the reset_vtable call stock makes first"""
    out = []
    for rel in files:
        r = subprocess.run(['git', 'show', 'HEAD:' + rel], capture_output=True, text=True, cwd=H.ROOT)
        if r.returncode != 0: continue
        before = call_counts(r.stdout)
        after = call_counts(open(os.path.join(H.ROOT, rel), encoding='latin-1').read())
        gone = sorted(n_ for n_, k in before.items() if after.get(n_, 0) < k)
        if gone:
            out.append('%s: your edit removed call(s) to %s -- restoring a return value must keep every call stock '
                       'makes, in the same order (capture the result in a variable instead of skipping a call)'
                       % (rel, ', '.join(gone)))
    return out


def returned_callees(va):
    """names of the functions whose result stock returns on some path (return of X / tail call to X)"""
    out = set()
    for ss in DR.stock_r4_sources(va).values():
        for s_ in ss:
            m = re.match(r'(?:return of|tail call to) (\w+)$', s_)
            if m and not re.match(r'0x[0-9a-f]+$', m.group(1)): out.add(m.group(1))
    return out


def missing_sources(fn, rel):
    """stock returns X(...)'s result on some path, but the C never returns it (dispatch_on_flag_byte was
    'fixed' with return param_1 on every path, while stock returns the decoder's result when it decodes)"""
    src = open(os.path.join(H.ROOT, rel), encoding='latin-1').read()
    m = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', src)
    if not m: return []
    body = H._c_mask(src)
    out = []
    for name in sorted(returned_callees(int(m.group(1), 16))):
        direct = re.search(r'\breturn\b[^;]*\b%s\s*\(' % re.escape(name), body)
        via = any(re.search(r'\breturn\b[^;]*\b%s\b' % re.escape(v), body)
                  for v in re.findall(r'(\w+)\s*=\s*(?:\([^()]*\)\s*)*%s\s*\(' % re.escape(name), body))
        if not (direct or via):
            out.append('stock returns the result of %s(...) on some path: your C must return it there '
                       '(return %s(...); or a variable assigned from it). If %s is void in C, it drops a return '
                       'value too: give it one (set_prototype + its definition), then return it here.' % (name, name, name))
    return out


def fix_function(fn, info, turns):
    rel = file_of(fn)
    if not rel: return 'no-c-file', 0
    va = info['va']
    src = DR.stock_r4_sources(va)
    callers = sorted(info['callers'])
    caller_files = [c for c in (file_of(x) for x in callers) if c]
    files = [rel] + caller_files
    mp = os.path.join(H.ROOT, 'cpu', 'out', 'firmware.map')
    st = os.path.join(H.TRACES, 'harness_stock_196cdbb317.etr')
    s = H.Session({'cand_map': mp, 'stock': st, 'cand': st})
    s.touched = set(files)          # _guard_refusal looks at these
    base_ph = {f: CF.placeholders(f) for f in files}
    orig_funcs = open(FUNCS_H, encoding='latin-1').read()      # the whole header: an attempt may retype callees too
    dirty0 = set(dirty_files())
    brief = ['Function %s (stock 0x%x, %s) is declared void but stock returns a value in r4:' % (fn, va, rel)]
    for pc, ss in sorted(src.items()):
        brief.append('  at its ret 0x%x, r4 = %s' % (pc, ' | '.join(sorted(ss))))
    brief.append('Callers where stock READS r4 after calling it: %s' % ', '.join(
        '%s (%s)' % (c, file_of(c) or 'assembly, no change needed') for c in callers))
    for cf in caller_files:
        txt = open(os.path.join(H.ROOT, cf), encoding='latin-1').read()
        lines = [l.strip() for l in txt.splitlines() if fn in l or 'extraout_r4' in l][:8]
        if lines: brief.append('  in %s:\n    %s' % (cf, '\n    '.join(lines)))
    msgs = [{'role': 'system', 'content': SYSTEM},
            {'role': 'user', 'content': '\n'.join(brief) + '\n\nRestore the return value and use it in the callers.'}]
    for turn in range(turns):
        m = None
        while m is None:
            try:
                m = H.llm(H.compact(msgs), turn)
            except Exception as e:
                H.log('dropped_return_fix_loop: llm error (%s); waiting' % e)
                import time; time.sleep(30)
        msgs.append({k: m[k] for k in ('role', 'content', 'reasoning_content', 'tool_calls') if m.get(k) is not None})
        calls = m.get('tool_calls') or []
        if not calls:
            msgs.append({'role': 'user', 'content': 'Use the tools: set_prototype and edit_source.'})
            continue
        for tc in calls:
            name = tc['function']['name']
            try:
                args = json.loads(tc['function'].get('arguments') or '{}'); args.pop('finding', None)
                res = getattr(s, 't_' + name)(**args) if name in KEEP else 'tool not available here'
            except Exception as e:
                res = 'tool error: %s' % e
            H.log('  %s tool %s %s -> %s' % (fn, name, json.dumps(args)[:160], str(res)[:160].replace('\n', ' | ')))
            msgs.append({'role': 'tool', 'tool_call_id': tc.get('id', name), 'content': str(res)[:6000]})
        p = problems(s, fn, files, base_ph)
        if not p: return 'fixed', turn + 1
        msgs.append({'role': 'user', 'content': 'Not done yet:\n' + '\n'.join(p)})
    # leave nothing half-done behind: the function, its callers and its prototype go back to HEAD
    # everything this attempt touched goes back: its listed files, any other C file it edited (a callee it
    # retyped), and funcs.h as it was when the attempt began (earlier accepted fixes stay)
    touched = sorted((set(dirty_files()) - dirty0) | set(files))
    touched = [f for f in touched if f != 'cpu/include/funcs.h']
    subprocess.run(['git', 'checkout', '--'] + touched, cwd=H.ROOT, capture_output=True)
    open(FUNCS_H, 'w', encoding='latin-1').write(orig_funcs)
    H.log('  %s: gave up; reverted %s and funcs.h' % (fn, ' '.join(touched)))
    return 'gave-up', turns


if __name__ == '__main__':
    argv = sys.argv[1:]
    turns = 16
    if '--turns' in argv:
        i = argv.index('--turns'); turns = int(argv[i + 1]); del argv[i:i + 2]
    names = [l.strip() for l in open(argv[0]) if l.strip()]
    trace = argv[1] if len(argv) > 1 else '/home/memorai/.claude/jobs/738fb4a6/tmp/dr/st.etr'
    arity = argv[2] if len(argv) > 2 else '/home/memorai/k10d-re/traces/harness_stock_bf96aec33f.arity'
    info = DR.scan(trace, arity)
    M = DR.etr.Maps()
    os.makedirs(H.WORK, exist_ok=True)
    for fn in names:
        if fn not in info: print('%-10s %2d turns  %s (not called in the trace)' % ('skipped', 0, fn), flush=True); continue
        d = info[fn]; d['callers'] = {c for ra, v in d['sites'].items() if v == 'USED'
                                      for c in [M.name.get(M.fn(ra - 2, False)[0], '')] if c}
        res, n = fix_function(fn, d, turns)
        print('%-10s %2d turns  %s' % (res, n, fn), flush=True)
