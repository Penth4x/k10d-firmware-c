#!/usr/bin/env python3
"""divergence_harness.py — the local model runs the firmware-fixing loop; the driver judges.

The method (DEBUGGING_METHODOLOGY.md) as a harness:

  DRIVER (deterministic)                         MODEL (local qwen on llama-server, tools only)
  1 build cpu/build.sh
  2 gate: stock share ~0.3%, 1.2G etr diff 43/43,
    no [BADPC]                    ── divergence ──> investigate with tools, fix the CLASS (run a
  3 scenario (first_boot.txt)                       fixer) or the function (write_source, from
  4 failing step -> trace it on stock + candidate   stock evidence), compile, submit(class,
    -> etr diff = the CASE                          summary, evidence)
  5 rebuild + gate + scenario  <────── submit ──────
    accept: build ok, gate ok, scenario no worse, the targeted divergence moved/gone
    reject: revert every edit, tell the model why, next attempt
  6 accepted -> (optionally) commit, next case

The model never decides acceptance. Every edit is confined to cpu/src and cpu/include/funcs.h and
reverted on rejection. The cpu/ tree must be clean (committed) when the harness starts.

  divergence_harness.py [--cases N] [--attempts K] [--commit] [--turns T] [--scenario FILE]
Logs and session transcripts: cpu/out/harness/.
"""
import argparse, datetime, glob, hashlib, json, os, re, subprocess, sys, time, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
TRACES = '/home/memorai/k10d-re/traces'
STOCK_BIN = '/home/memorai/k10d-re/FWDC162B.BIN'
QEMU = '/home/memorai/qemu-frn/build/qemu-system-frn'
CAND_BIN = os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN')
WORK = os.path.join(ROOT, 'cpu', 'out', 'harness')
LLM = os.environ.get('HARNESS_LLM', 'http://localhost:8841/v1/chat/completions')
MODEL = os.environ.get('HARNESS_MODEL', 'qwen3.8-27b')
ENV = dict(os.environ, SOFTUNE='/home/memorai/k10d-re/softune', FW131=STOCK_BIN)
FIXERS = {   # class fixers the model may run (name -> argv after the script); dry run unless apply
    'fix_frame_struct': ['fix_frame_struct.py'],
    'fix_stk_frame_alias': ['fix_stk_frame_alias.py'],
    'fix_mmio_single_store': ['fix_mmio_single_store.py'],
    'fix_unsigned_negative_compare': ['fix_unsigned_negative_compare.py'],
    'fix_e4167b': ['fix_e4167b.py', 'cpu/out/warnings.txt'],
    'resolve_regunset': ['resolve_regunset.py'],
    'check_vcall_forward': ['check_vcall_forward.py', '--widen', '--skip', 'menu_item_register'] +
                           sum([['--trace', os.path.join(TRACES, t)] for t in
                                ('stock_6g.etr', 'stock_key.etr', 'ok_stock.etr', 'disc1.etr', 'disc2.etr', 'disc3.etr')], []),
}

def log(*a):
    s = '[%s] ' % datetime.datetime.now().strftime('%H:%M:%S') + ' '.join(str(x) for x in a)
    print(s, flush=True)
    with open(os.path.join(WORK, 'harness.log'), 'a') as f: f.write(s + '\n')

def sh(cmd, timeout=None, cwd=ROOT):
    p = subprocess.run(cmd, shell=isinstance(cmd, str), cwd=cwd, env=ENV, capture_output=True, text=True,
                       errors='replace', timeout=timeout)
    return p.returncode, p.stdout + p.stderr

# ---------------------------------------------------------------- driver: build / gate / scenario
def building():
    rc, out = sh("ps -eo args | grep -iE 'build\\.sh|FASM911|FLNK911|fcc911s|F2MS|fplnks|fcpp' | grep -viE 'winedevice|wineserver|grep'")
    return out.strip() != ''

def build():
    while building():
        log('a build is already running; waiting'); time.sleep(30)
    rc, out = sh('./cpu/build.sh', timeout=7200)
    open(os.path.join(WORK, 'build.log'), 'w').write(out)
    errs = re.findall(r'^\s+(\w+)\s+(E\d{4}\w:.*)$', out, re.M)
    return rc == 0, errs, out[-3000:]

def gate():
    """regression over the boot: stock share, etr diff, BADPC"""
    et = os.path.join(WORK, 'cand_1g2.etr')
    rc, out = sh('FRN_ETRACE=%s FRN_ETRACE_MAXINSN=1200000000 %s -machine k10d -bios %s -display none -serial null -monitor none'
                 % (et, QEMU, CAND_BIN), timeout=3600)
    badpc = '[BADPC]' in out
    rc, share = sh(['python3', os.path.join(HERE, 'stock_share.py'), et, '--top', '0'], timeout=3600)
    m = re.search(r'\(([\d.]+)%\)', share); pct = float(m.group(1)) if m else 100.0
    rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', os.path.join(TRACES, 'stock_1g2.etr'), et, '--ctx', '6'], timeout=3600)
    bad = [l for l in diff.splitlines() if re.match(r'^t\d+:', l) and 'identical' not in l]
    ident = len(re.findall(r'^t\d+: \d+ calls identical', diff, re.M))
    ok = not badpc and pct < 1.0 and not bad
    return ok, dict(badpc=badpc, stock_share=pct, identical=ident, diverging=bad, diff=diff)

def scenario_steps(path):
    return [s for s in ''.join(l for l in open(path) if not l.startswith('#')).replace('\n', '').split(';') if s.strip()]

def run_scenario(steps, prefix, trace=None, image=CAND_BIN):
    cmd = ['python3', os.path.join(HERE, 'input_run.py'), image, prefix, ';'.join(steps), '--timeout', '1200']
    if trace: cmd += ['--trace', trace]
    rc, out = sh(cmd, timeout=1800)
    done = [int(x) for x in re.findall(r'\[input\] step (\d+) ', out)]
    fail = re.search(r'FAIL step (\d+)', out)
    return dict(passed='RESULT: PASS' in out, reached=max(done) if done else -1,
                fail_step=int(fail.group(1)) if fail else None, badpc='[BADPC]' in out, out=out[-4000:])

def case_for_step(steps, k):
    """trace the scenario up to the failing step k on stock and candidate (same script) and diff"""
    script = [s.split('~')[0] if i == k else s for i, s in enumerate(steps[:k])] + ['idle=30000000:mark']
    script = [re.sub(r':pause$', ':mark', s) for s in script]
    h = hashlib.sha1(';'.join(script).encode()).hexdigest()[:10]
    st = os.path.join(TRACES, 'harness_stock_%s.etr' % h)
    if not os.path.exists(st):
        run_scenario(script, os.path.join(WORK, 'stock_' + h), trace=st, image=STOCK_BIN)
    ct = os.path.join(WORK, 'cand_case.etr')
    r = run_scenario(script, os.path.join(WORK, 'cand_' + h), trace=ct)
    rc, diff = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', st, ct, '--ctx', '8'], timeout=3600)
    return dict(stock=st, cand=ct, script=script, diff=diff, run=r)

_CMAP = None
def cand_fn(addr):
    """(name, offset, previous function's name) for a candidate code address, from the link map"""
    global _CMAP
    if _CMAP is None:
        _CMAP = sorted((int(m.group(1), 16), m.group(2)) for m in re.finditer(
            r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)\s*$',
            open(os.path.join(ROOT, 'cpu', 'out', 'firmware.map'), encoding='latin-1').read(), re.M))
    import bisect
    i = bisect.bisect_right([a for a, _ in _CMAP], addr) - 1
    if i < 0: return None, 0, None
    return _CMAP[i][1], addr - _CMAP[i][0], (_CMAP[i - 1][1] if i > 0 else None)

def crash_of(out):
    """the [BADPC] block of a run, resolved to functions"""
    m = re.search(r'\[BADPC\][^\n]*\n[^\n]*FROM pc=0x([0-9a-f]+)\s+rp=0x([0-9a-f]+)\s+sp=0x([0-9a-f]+)[^\n]*\n[^\n]*', out)
    if not m: return None
    pc, rp = int(m.group(1), 16), int(m.group(2), 16)
    fn, off, prev = cand_fn(pc)
    kind = 'ret' if '*** ret' in m.group(0) else 'call'
    culprit = prev if (kind == 'ret' and off == 0) else fn
    return dict(text=m.group(0), kind=kind, pc_fn='%s+0x%x' % (fn, off), culprit=culprit)

def summary_lines(diff):
    return [l for l in diff.splitlines() if re.match(r'^(t\d+|irq\d+|boot|sp[0-9a-f]+):', l) and 'identical' not in l]

def context_block(diff, ctx):
    out, on = [], False
    for l in diff.splitlines():
        if re.match(r'^(t\d+|irq\d+|boot|sp[0-9a-f]+):', l):
            on = l.startswith(ctx + ':') and 'identical' not in l
        if on: out.append(l)
    return '\n'.join(out)

# ---------------------------------------------------------------- the model's tools
def src_path(fn):
    m = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', fn + '.c'))
    if m: return m[0]
    rc, out = sh(['grep', '-rl', '@k10d %s @' % fn, 'cpu/src'])
    return os.path.join(ROOT, out.split()[0]) if out.strip() else None

def stock_va(fn):
    p = src_path(fn)
    if not p: return None
    m = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', open(p, errors='replace').read())
    return int(m.group(1), 16) if m else None

class Session:
    def __init__(self, case):
        self.case = case; self.touched = set(); self.submitted = None

    def t_diff_detail(self, context, lines=20):
        rc, d = sh(['python3', os.path.join(HERE, 'etr.py'), 'diff', self.case['stock'], self.case['cand'], '--ctx', str(int(lines))], timeout=3600)
        return context_block(d, context)[:12000] or 'context %s is identical or absent' % context

    def t_calls(self, side, context, start=0, count=30):
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        rc, out = sh(['python3', os.path.join(HERE, 'etr.py'), 'calls', tr, '--task', context] + (['--cand'] if side != 'stock' else []), timeout=3600)
        rows = [l for l in out.splitlines() if ' CALL ' in l]
        return '\n'.join(rows[int(start):int(start) + min(int(count), 60)])[:8000]

    def t_effects(self, side, context, call_index, max_records=80):
        import etr
        tr = self.case['stock'] if side == 'stock' else self.case['cand']
        M = etr.Maps(); n = -1; out = []; depth = 0; on = False
        for r in etr.decode(tr):
            if r[1] != context: continue
            if r[2] == 0x20:
                n += 1
                if n == int(call_index): on = True
            if not on: continue
            out.append('%10d %s' % (r[0], etr.fmt(M, r, side != 'stock')))
            if len(out) >= int(max_records): break
        return '\n'.join(out) or 'no such call'

    def t_read_source(self, function):
        p = src_path(function)
        return open(p, errors='replace').read()[:16000] if p else 'no source file for %s' % function

    def t_stock_disasm(self, function_or_address, length=0x100):
        va = int(function_or_address, 16) if re.fullmatch(r'(0x)?[0-9a-fA-F]{8}', str(function_or_address)) else stock_va(function_or_address)
        if va is None: return 'unknown function'
        rc, out = sh(['python3', os.path.join(HERE, 'frdis.py'), '%x' % va, '+0x%x' % int(length)])
        return out[:12000]

    def t_candidate_asm(self, function):
        p = os.path.join(ROOT, 'cpu', 'out', 'obj', function + '.asm')
        if not os.path.exists(p): return 'no fcc output for %s' % function
        code = [l for l in open(p, errors='replace').read().splitlines()
                if not re.match(r'\s*\.(GLOBAL|IMPORT|PROGRAM|LIBRARY|SECTION|ALIGN|DEBUG|FILE|LINE)\b', l)]
        return '\n'.join(code)[:6000]

    def t_find(self, pattern):
        rc, out = sh(['grep', '-rnE', pattern, 'cpu/src', '--include=*.c'])
        return '\n'.join(out.splitlines()[:40]) or 'no matches'

    def t_prototype(self, name):
        rc, a = sh(['grep', '-nE', r'\b%s\s*\(' % re.escape(name), 'cpu/include/funcs.h'])
        rc, b = sh(['grep', '-n', '-A40', 'typedef struct %s {' % name, 'cpu/include/structs.h'])
        rc, c = sh(['grep', '-nE', r'\b%s;' % re.escape(name), 'cpu/include/globals.h'])
        return (a + b[:4000] + c).strip() or 'not found'

    def t_bestiary(self, query):
        t = open(os.path.join(ROOT, 'BESTIARY.md'), errors='replace').read()
        secs = re.split(r'(?m)^## ', t)
        hits = [s for s in secs if query.lower() in s.lower()]
        return ('## ' + '\n## '.join(hits))[:10000] if hits else 'no bestiary section mentions %r' % query

    def _snapshot(self):
        rc, out = sh(['git', 'status', '--porcelain', '--untracked-files=no', '--', 'cpu/src', 'cpu/include'])
        return set(l[3:] for l in out.splitlines())

    def t_run_fixer(self, name, apply=False):
        if name not in FIXERS: return 'unknown fixer; available: ' + ', '.join(FIXERS)
        argv = ['python3', os.path.join(HERE, FIXERS[name][0])] + FIXERS[name][1:] + (['--apply'] if apply else [])
        rc, out = sh(argv, timeout=3600)
        if apply: self.touched |= self._snapshot()      # the tree was clean at start: every change is ours
        return '\n'.join(out.splitlines()[-40:])

    def t_write_source(self, function, code):
        p = src_path(function)
        if not p: return 'no source file for %s' % function
        t = open(p, errors='replace').read(); k = t.find('@end */')
        head = t[:k + len('@end */')] + '\n' if k >= 0 else ''
        if '@k10d' in code: return 'write only the code AFTER the header comment (#includes and the function)'
        open(p, 'w').write(head + code.lstrip('\n'))
        self.touched.add(os.path.relpath(p, ROOT))
        return 'written. ' + self.t_compile(function)

    def t_compile(self, function):
        p = src_path(function)
        if not p: return 'no source file'
        asm = os.path.join(WORK, 'compile_check.asm')
        w = lambda x: 'Z:' + x.replace('/', '\\')
        rc, out = sh(['bash', os.path.join(HERE, 'sfwine.sh'), '--out', asm, '--asm', '--',
                      os.path.join(ENV['SOFTUNE'], 'BIN', 'fcc911s.exe'), '-S', '-O1', '-KSIZE', '-B', '-KLONGADDRESS',
                      '-cpu', 'MB91F128', '-I', w(os.path.join(ROOT, 'cpu', 'include')), '-o', w(asm), w(p)], timeout=300)
        diags = [l for l in out.splitlines() if re.search(r'[EW]\d{4}[A-Z]:', l) and 'W1450B' not in l]
        return ('compiles' if rc == 0 else 'COMPILE FAILED') + ('\n' + '\n'.join(diags[:20]) if diags else '')

    def t_uninit(self, function):
        p = src_path(function)
        rc, out = sh(['/home/memorai/fr30-toolchain/bin/fr30-elf-gcc', '-O2', '-std=gnu89', '-ffreestanding', '-funsigned-char',
                      '-fleading-underscore', '-fno-strict-aliasing', '-fwrapv', '-Wuninitialized', '-Wmaybe-uninitialized',
                      '-Wno-implicit-function-declaration', '-Wno-int-conversion', '-Wno-incompatible-pointer-types',
                      '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include', '-I', 'cpu/include', '-c', p, '-o', '/dev/null'])
        hits = [l for l in out.splitlines() if 'uninitialized' in l]
        return '\n'.join(hits) or 'no uninitialised reads'

    def t_submit(self, class_id, summary, evidence):
        self.submitted = dict(class_id=class_id, summary=summary, evidence=evidence)
        return 'submitted; the driver will rebuild and judge it'

TOOLS_SPEC = [
    ('diff_detail', 'The divergence of one context with N lines of surrounding calls (stock S: vs candidate C:).',
     {'context': 'string', 'lines': 'integer'}, ['context']),
    ('calls', 'Calls of one context, in order, with r4..r7 (side = stock | candidate). Use start/count to page.',
     {'side': 'string', 'context': 'string', 'start': 'integer', 'count': 'integer'}, ['side', 'context']),
    ('effects', 'Every load/store/call/return from the call_index-th call of a context onward (side = stock | candidate).',
     {'side': 'string', 'context': 'string', 'call_index': 'integer', 'max_records': 'integer'}, ['side', 'context', 'call_index']),
    ('read_source', 'The C source file of a function (header gives its stock address).', {'function': 'string'}, ['function']),
    ('stock_disasm', 'Stock (original) disassembly of a function name or 8-hex-digit address.', {'function_or_address': 'string', 'length': 'integer'}, ['function_or_address']),
    ('candidate_asm', 'What fcc generated for a function (cpu/out/obj/<fn>.asm).', {'function': 'string'}, ['function']),
    ('find', 'grep -E over cpu/src/*.c (first 40 hits).', {'pattern': 'string'}, ['pattern']),
    ('prototype', 'funcs.h prototype, structs.h typedef, or globals.h declaration of a name.', {'name': 'string'}, ['name']),
    ('bestiary', 'BESTIARY.md sections mentioning a class id (e.g. B-22) or keyword.', {'query': 'string'}, ['query']),
    ('run_fixer', 'Run a class fixer tree-wide. apply=false is a dry run (shows what it would change). Fixers: ' + ', '.join(FIXERS),
     {'name': 'string', 'apply': 'boolean'}, ['name']),
    ('write_source', 'Replace the code of ONE function file (everything after the @k10d header comment: #includes + the function). Compiles it and reports.',
     {'function': 'string', 'code': 'string'}, ['function', 'code']),
    ('compile', 'Compile one function file with fcc and report errors.', {'function': 'string'}, ['function']),
    ('uninit', 'gcc uninitialised-read check of one function file.', {'function': 'string'}, ['function']),
    ('submit', 'Finish: the bug class (B-xx or new), what you changed, and the STOCK evidence (instructions / trace records). The driver rebuilds and judges.',
     {'class_id': 'string', 'summary': 'string', 'evidence': 'string'}, ['class_id', 'summary', 'evidence']),
]
TOOLS = [{'type': 'function', 'function': {'name': n, 'description': d,
          'parameters': {'type': 'object', 'properties': {k: {'type': v} for k, v in p.items()}, 'required': r}}}
         for n, d, p, r in TOOLS_SPEC]

# ---------------------------------------------------------------- guidance
def guidance():
    meth = open(os.path.join(ROOT, 'DEBUGGING_METHODOLOGY.md'), errors='replace').read()
    sec = lambda n: (re.search(r'(?ms)^## %d\..*?(?=^## \d+\.|\Z)' % n, meth) or re.search('', '')).group(0)
    best = open(os.path.join(ROOT, 'BESTIARY.md'), errors='replace').read()
    index = best[best.find('## BUG CLASS INDEX'):]
    fr = open(os.path.join(ROOT, 'docs', 'FR_ARCHITECTURE.md'), errors='replace').read()
    return (
        "You are fixing the recompiled firmware of the Pentax K10D camera (Fujitsu FR CPU, big-endian, "
        "uITRON RTOS). The C in cpu/src is decompiled from the original ROM and recompiled; it must behave "
        "exactly like the original (stock). The driver has booted both, pressed the same keys at the same "
        "firmware state, recorded effect traces (calls with r4..r7, loads, stores) and diffed them. You are "
        "given the first divergences. Your job: find the FIRST thing the candidate does differently, prove "
        "from STOCK (stock_disasm, trace records) what it should do, name the bug class, fix it, submit.\n\n"
        "Rules:\n"
        "- Stock is the oracle. Every change must be justified by stock instructions or stock trace records; "
        "quote them in submit(evidence).\n"
        "- Fix the CLASS when a fixer covers it (run_fixer dry run first, then apply). Write a function by "
        "hand only when no fixer applies; then write it so it does what the stock disassembly does.\n"
        "- Keep C89 (fcc dialect). Never add __frv_reg_unset placeholders. Do not rename functions or change "
        "unrelated code.\n"
        "- A difference is not a divergence until you have checked it (read section 4 below): dead registers, "
        "stack addresses, E_OK=0 returns, veneers, delay slots.\n"
        "- When you are done, call submit. The driver rebuilds and checks the boot regression and the "
        "scenario; it reverts your change if it does not help.\n\n"
        "PROTOCOL (follow it in order, one step per turn or two):\n"
        "1. In your first reply, name the ONE thing you are chasing: the crash's suspect function if the case "
        "has a crash, otherwise the first divergence in the first diverging task context. Say why it is first.\n"
        "2. read_source + stock_disasm of that function. Write down where the C differs from what stock does "
        "(a local written past its end, a value stock passes that the C drops, a wrong width, a missing call).\n"
        "3. If the difference is a known class (bestiary), run that class's fixer (dry run, then apply). "
        "Otherwise write_source the function so it does what stock does; compile; uninit.\n"
        "4. submit with the class, a one-paragraph summary, and the stock instructions that prove it.\n"
        "Do not wander: no more than ~10 turns of investigation before step 3.\n\n"
        + sec(4) + '\n' + sec(5) + '\n\n' + index + '\n\n==== FR ARCHITECTURE ====\n' + fr[:12000])

# ---------------------------------------------------------------- llm
LIVE = None
def live(s):
    """the live feed (cpu/out/harness/live.log): the model's reasoning and replies as they stream,
    its tool calls and their full results. `tail -f` it to watch a session."""
    global LIVE
    if LIVE is None: LIVE = open(os.path.join(WORK, 'live.log'), 'a', buffering=1)
    LIVE.write(s); LIVE.flush()

def llm(messages, turn=0):
    payload = json.dumps({'model': MODEL, 'messages': messages, 'tools': TOOLS, 'max_tokens': 16000,
                          'temperature': 0.3, 'stream': True,
                          'chat_template_kwargs': {'enable_thinking': True}}).encode()
    req = urllib.request.Request(LLM, data=payload, headers={'Content-Type': 'application/json'})
    content, reasoning, tool_acc, mode = [], [], {}, [None]
    live('\n\n========== turn %d  [%s] ==========\n' % (turn, datetime.datetime.now().strftime('%H:%M:%S')))
    def put(s, kind):
        if mode[0] != kind:
            live({'think': '\n--- thinking ---\n', 'say': '\n--- reply ---\n'}[kind]); mode[0] = kind
        live(s)
    with urllib.request.urlopen(req, timeout=1800) as r:
        for raw in r:
            line = raw.decode('utf-8', 'ignore').strip()
            if not line.startswith('data:'): continue
            data = line[5:].strip()
            if data == '[DONE]': break
            try:
                delta = json.loads(data)['choices'][0].get('delta', {})
            except Exception:
                continue
            if delta.get('reasoning_content'):
                reasoning.append(delta['reasoning_content']); put(delta['reasoning_content'], 'think')
            if delta.get('content'):
                content.append(delta['content']); put(delta['content'], 'say')
            for tc in delta.get('tool_calls') or []:
                acc = tool_acc.setdefault(tc.get('index', 0), {'id': '', 'type': 'function',
                                                                 'function': {'name': '', 'arguments': ''}})
                if tc.get('id'): acc['id'] = tc['id']
                fn = tc.get('function') or {}
                if fn.get('name'): acc['function']['name'] = fn['name']
                if fn.get('arguments'): acc['function']['arguments'] += fn['arguments']
    msg = {'role': 'assistant', 'content': ''.join(content)}
    if reasoning: msg['reasoning_content'] = ''.join(reasoning)
    if tool_acc: msg['tool_calls'] = [tool_acc[k] for k in sorted(tool_acc)]
    return msg

def case_text(case, s):
    parts = ['CASE: scenario step %d failed (%s).' % (case['step'], case['step_text'])]
    cr = case.get('crash')
    if cr:
        parts.append('THE CANDIDATE CRASHED (stock does not):\n%s\n'
                     'pc is in %s. %s The prime suspect is %s: read its C and its stock disassembly '
                     'FIRST.' % (cr['text'], cr['pc_fn'],
                                 'For a wild ret at the start of a function, the ret is the last instruction of the '
                                 'function laid out before it: its saved return address was overwritten -- a local '
                                 'buffer/record written past its end (frame-layout classes B-1, B-17, B-22).'
                                 if cr['kind'] == 'ret' else 'A call through a null/garbage pointer (B-6 / B-18 / B-20).',
                                 cr['culprit']))
        if cr['culprit']:
            parts.append('--- C of %s ---\n%s' % (cr['culprit'], s.t_read_source(cr['culprit'])[:5000]))
            parts.append('--- stock disassembly of %s ---\n%s' % (cr['culprit'], s.t_stock_disasm(cr['culprit'], 0x140)[:5000]))
    tasks = case['contexts']
    if tasks:
        parts.append('FIRST DIVERGING TASK CONTEXT: %s\n%s' % (tasks[0], context_block(case['diff'], tasks[0])[:3500]))
        if len(tasks) > 1: parts.append('Other diverging task contexts: ' + ', '.join(tasks[1:]))
    parts.append('IRQ contexts (irqNN) differing early are timing jitter between builds: ignore them unless no '
                 'task context diverges. All summary lines:\n' + '\n'.join(summary_lines(case['diff'])))
    return '\n\n'.join(parts)

KEEP_TOOL_RESULTS = 8       # tool results sent in full; older ones are elided (the model can re-run a tool)
TOOL_RESULT_CAP = 6000

def compact(msgs):
    """what is SENT each turn: the system prompt, the case and every model message in full, the last
    KEEP_TOOL_RESULTS tool results in full, older tool results cut to their head. The full history stays
    in the checkpoint and the transcript."""
    tool_idx = [i for i, m in enumerate(msgs) if m.get('role') == 'tool']
    old = set(tool_idx[:-KEEP_TOOL_RESULTS])
    out = []
    for i, m in enumerate(msgs):
        if i in old:
            c = m.get('content') or ''
            m = dict(m, content=c[:400] + ('\n[... %d chars elided to save context; call the tool again if you need it]' % (len(c) - 400) if len(c) > 400 else ''))
        out.append(m)
    return out

CKPT = None
def save(state):
    """checkpoint after every turn / phase: the harness can be killed and resumed (--resume)"""
    tmp = CKPT + '.tmp'
    json.dump(state, open(tmp, 'w'))
    os.replace(tmp, CKPT)

def agent(state, turns):
    """run (or continue) the model session held in state['msgs']"""
    case = state['case']; s = Session(case)
    s.touched = set(state.get('touched', []))
    if not state.get('msgs'):
        live('\n\n#################### CASE: scenario step %d (%s), attempt %d ####################\n'
             % (case['step'], case['step_text'], state['att']))
        state['msgs'] = [{'role': 'system', 'content': guidance()},
                         {'role': 'user', 'content': case_text(case, s) +
                          ('\n\nEARLIER ATTEMPTS (rejected):\n' + state['prior'] if state['prior'] else '') +
                          '\n\nYou have %d turns. Follow the PROTOCOL.' % turns}]
        state['turn'] = 0
    else:
        live('\n\n#################### RESUMED at turn %d ####################\n' % state['turn'])
    msgs = state['msgs']
    while state['turn'] < turns and not state.get('submitted'):
        turn = state['turn']; left = turns - turn
        if left == 8:
            msgs.append({'role': 'user', 'content': '8 turns left. Stop investigating: make your best-supported fix '
                         '(run_fixer apply or write_source), compile it, and call submit with the stock evidence.'})
        elif left == 2:
            msgs.append({'role': 'user', 'content': 'Last turns: call submit now.'})
        m = None
        while m is None:
            try:
                view = compact(msgs)
                size = sum(len(json.dumps(x)) for x in view)
                log('  turn %d: sending %d messages, %d chars (~%dk tokens)' % (turn, len(view), size, size // 3500))
                live('\n[context: %d messages, %d chars, ~%dk tokens]' % (len(view), size, size // 3500))
                m = llm(view, turn)
            except Exception as e:      # the server is down / restarting: wait, do not burn a turn
                log('llm error (%s); waiting for the model server' % e)
                while True:
                    time.sleep(30)
                    try:
                        urllib.request.urlopen(LLM.replace('/v1/chat/completions', '/health'), timeout=5); break
                    except Exception:
                        pass
        msgs.append({k: m[k] for k in ('role', 'content', 'tool_calls') if m.get(k) is not None})
        tcs = m.get('tool_calls') or []
        if not tcs:
            msgs.append({'role': 'user', 'content': 'Use the tools; call submit when you have a fix.'})
        for tc in tcs:
            name = tc['function']['name']; args = {}
            try:
                args = json.loads(tc['function'].get('arguments') or '{}')
                res = getattr(s, 't_' + name)(**args)
            except Exception as e:
                res = 'tool error: %s' % e
            log('  tool', name, json.dumps(args)[:160], '->', str(res)[:120].replace('\n', ' | '))
            live('\n--- tool %s %s ---\n%s\n' % (name, json.dumps(args)[:400], str(res)[:6000]))
            msgs.append({'role': 'tool', 'tool_call_id': tc.get('id', name), 'content': str(res)[:TOOL_RESULT_CAP]})
        state['turn'] = turn + 1; state['touched'] = sorted(s.touched); state['submitted'] = s.submitted
        save(state)
    json.dump(msgs, open(os.path.join(WORK, 'session_%d.json' % int(time.time())), 'w'), indent=1)
    s.submitted = state.get('submitted')
    return s

def revert(paths):
    if paths:
        sh(['git', 'checkout', '--'] + sorted(paths))
        sh(['git', 'checkout', '--', 'cpu/include'])

def dirty_files():
    rc, out = sh(['git', 'status', '--porcelain', '--untracked-files=no', '--', 'cpu'])
    return set(l[3:] for l in out.splitlines() if l.strip())

def new_case(state, steps):
    sc = run_scenario(steps, os.path.join(WORK, 'scenario'))
    if sc['passed']: return False
    k = sc['fail_step'] if sc['fail_step'] is not None else sc['reached'] + 1
    log('case %d: scenario fails at step %d (%s)%s' % (state['n'], k, steps[k] if k < len(steps) else '?',
                                                      ' after a [BADPC]' if sc['badpc'] else ''))
    case = case_for_step(steps, k)
    case.update(step=k, step_text=steps[k] if k < len(steps) else '?')
    case['contexts'] = [l.split(':')[0] for l in summary_lines(case['diff']) if l.startswith('t')][:4]
    case['crash'] = crash_of(sc['out']) or crash_of(case['run']['out'])
    state.update(case=case, sc=dict(reached=sc['reached'], fail_step=sc['fail_step'], passed=sc['passed']),
                 before_sig='\n'.join(summary_lines(case['diff'])), prior='', att=0, msgs=None, turn=0,
                 touched=[], submitted=None, phase='session')
    save(state)
    return True

def judge(state, steps, a):
    """rebuild + gate + scenario; accept (commit) or revert. Returns True when accepted."""
    s_sub = state['submitted']; touched = state['touched']; k = state['case']['step']; sc = state['sc']
    ok, errs, tail = build()
    verdict = None
    if not ok: verdict = 'build failed: %s' % errs[:5]
    else:
        g_ok, g = gate()
        if not g_ok: verdict = 'boot regression gate failed: share %.2f%%, badpc %s, diverging %s' % (g['stock_share'], g['badpc'], g['diverging'][:4])
        else:
            sc2 = run_scenario(steps, os.path.join(WORK, 'scenario'))
            if sc2['reached'] < sc['reached']: verdict = 'scenario got worse: reached step %d, was %d' % (sc2['reached'], sc['reached'])
            elif sc2['reached'] == sc['reached'] and not sc2['passed']:
                c2 = case_for_step(steps, k)
                if '\n'.join(summary_lines(c2['diff'])) == state['before_sig']: verdict = 'no effect: the divergence is unchanged'
    if verdict:
        log('  REJECTED:', verdict); revert(touched)
        state['prior'] += '\n- attempt %d (%s: %s) rejected: %s' % (state['att'], s_sub['class_id'], s_sub['summary'][:300], verdict)
        build()
        return False
    log('  ACCEPTED:', s_sub['class_id'], s_sub['summary'][:200])
    if a.commit and touched:
        msg = '%s\n\n%s\n\nStock evidence:\n%s\n\nFound by divergence_harness: scenario step %d (%s).' % (
            s_sub['summary'].split('\n')[0][:72], s_sub['summary'], s_sub['evidence'], k, state['case']['step_text'])
        sh(['git', 'add'] + sorted(touched) + ['cpu/include']); sh(['git', 'commit', '-q', '-m', msg])
    return True

def main():
    global CKPT
    ap = argparse.ArgumentParser()
    ap.add_argument('--cases', type=int, default=3); ap.add_argument('--attempts', type=int, default=3)
    ap.add_argument('--turns', type=int, default=40); ap.add_argument('--commit', action='store_true')
    ap.add_argument('--resume', action='store_true', help='continue the checkpointed session (edits kept)')
    ap.add_argument('--scenario', default=os.path.join(HERE, 'scenarios', 'first_boot.txt'))
    a = ap.parse_args()
    os.makedirs(WORK, exist_ok=True)
    CKPT = os.path.join(WORK, 'checkpoint.json')
    steps = scenario_steps(a.scenario)
    ck = json.load(open(CKPT)) if os.path.exists(CKPT) else None
    dirty = dirty_files()
    if a.resume:
        if not ck: sys.exit('--resume: no checkpoint at %s' % CKPT)
        if not dirty <= set(ck.get('touched', [])) | {'cpu/include/funcs.h'}:
            sys.exit('--resume: cpu/ has changes the checkpoint does not account for: %s' % sorted(dirty))
        state = ck
        log('RESUMING case %d attempt %d, phase %s, turn %d' % (state['n'], state['att'], state['phase'], state.get('turn', 0)))
    else:
        if ck and dirty and dirty <= set(ck.get('touched', [])) | {'cpu/include/funcs.h'}:
            log('reverting the edits of an interrupted session (checkpoint): %s' % sorted(dirty))
            revert(ck.get('touched', [])); dirty = dirty_files()
        if dirty: sys.exit('cpu/ has uncommitted changes; commit or stash them first:\n' + '\n'.join(sorted(dirty)))
        ok, errs, _ = build()
        if not ok: sys.exit('build fails before the harness starts: %s' % errs[:5])
        g_ok, g = gate()
        if not g_ok: sys.exit('the boot regression gate fails before the harness starts: %s' % {k: v for k, v in g.items() if k != 'diff'})
        state = dict(n=0, phase='new_case')
    while state['n'] < a.cases:
        if state['phase'] == 'new_case':
            if not new_case(state, steps):
                log('scenario PASSES:', a.scenario); os.remove(CKPT); return
        if state['phase'] == 'session':
            s = agent(state, a.turns)
            if not s.submitted:
                revert(state['touched'])
                state['prior'] += '\n- attempt %d: no submit' % state['att']
                state.update(att=state['att'] + 1, msgs=None, turn=0, touched=[], submitted=None)
            else:
                state['phase'] = 'judging'
            save(state)
        if state['phase'] == 'judging':
            if judge(state, steps, a):
                state.update(n=state['n'] + 1, phase='new_case'); save(state); continue
            state.update(att=state['att'] + 1, msgs=None, turn=0, touched=[], submitted=None, phase='session')
            save(state)
        if state['phase'] == 'session' and state['att'] >= a.attempts:
            log('case %d: no accepted fix after %d attempts' % (state['n'], a.attempts))
            os.remove(CKPT); return
    if os.path.exists(CKPT): os.remove(CKPT)

if __name__ == '__main__':
    main()
