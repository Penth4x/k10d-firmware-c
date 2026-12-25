#!/usr/bin/env python3
"""check_typing_codegen.py -- Phase-B typing must not change what GCC emits.

Typing a unit (raw casts -> typed struct fields, renames) is meant to be a pure refactor.  This compiles every
.c file the change touches at --base and at --head with the real CFLAGS, pairs each function by its
`@k10d <name> @ 0x...` stock-address anchor (so renames pair up), and classifies it:

  IDENTICAL          same instructions (call targets mapped through the renames)
  REGISTER-ALLOCATION same ordered memory accesses, calls and returns, same constants; differs only in
                     register choice, delay-slot placement, label numbering or instruction scheduling
  CHANGED            anything else -- printed with a diff for review

An extra or missing dereference (#127B: **(int **)self->x for *(int *)self->x) adds or drops a load and
lands in CHANGED.  So do benign rewrites (adjacent zero byte stores merged into a word, a loop rewritten,
GCC inlining a helper that is now in the same file, base+K1+K2 folded to base+K, basic blocks reordered),
which is why this step informs and never fails the gate.

Usage: check_typing_codegen.py [--repo DIR] [--base REV] [--head REV] [--self-test]
"""
import argparse, difflib, os, re, shutil, subprocess, sys, tarfile, tempfile, io

def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)

def cflags(repo):
    """The build's own CFLAGS, as an argument list (no shell: -D'x=__attribute__((y))' stays one token)."""
    out = run(['make', '-s', '-f', 'Makefile.gnu', '--eval', 'printcflags: ; @echo $(CFLAGS)', 'printcflags'], cwd=repo)
    if out.returncode != 0 or not out.stdout.strip():
        sys.exit('cannot read CFLAGS from Makefile.gnu: ' + out.stderr.strip()[:200])
    return out.stdout.split()

def toolchain(repo):
    out = run(['make', '-s', '-f', 'Makefile.gnu', '--eval', 'printcc: ; @echo $(CC)', 'printcc'], cwd=repo)
    cc = out.stdout.strip() or 'fr30-elf-gcc'
    return cc, re.sub(r'gcc$', 'objdump', cc)

def export(repo, rev, paths, dest):
    data = subprocess.run(['git', '-C', repo, 'archive', '--format=tar', rev] + paths, capture_output=True)
    if data.returncode != 0:
        sys.exit('git archive %s failed: %s' % (rev, data.stderr.decode(errors='replace')[:200]))
    tarfile.open(fileobj=io.BytesIO(data.stdout)).extractall(dest, filter='data')

def strip_attributes(line):
    """drop every __attribute__((...)) from a line, matching parentheses so aligned(4) or
    section("x") inside the attribute does not leave a stray `)` behind"""
    while True:
        i = line.find('__attribute__')
        if i < 0: return line
        j = line.find('(', i)
        if j < 0: return line
        depth = 0
        for k in range(j, len(line)):
            depth += {'(': 1, ')': -1}.get(line[k], 0)
            if depth == 0: break
        else:
            return line
        line = line[:i] + line[k + 1:].lstrip()

def anchors(src):
    """function name -> stock address, from the `@k10d <name> @ 0x...` comment before each definition"""
    m, pending = {}, None
    for l in open(src, errors='replace'):
        a = re.search(r'@k10d \S+ @ (0x1[0-9a-f]{7})', l)
        if a: pending = a.group(1); continue
        # `__attribute__((noinline)) int f(` / `int __attribute__((noinline)) f(`: the attribute's own `((`
        # would otherwise be read as the definition, naming every attributed function `__attribute__`
        l = strip_attributes(l)
        # the name may follow its return type on the same line, or stand alone when the type is on the line above
        d = re.match(r'^(?:[A-Za-z_][\w \*]*?[\s\*])?([A-Za-z_]\w*)\s*\([^;]*$', l)
        if d and pending and not re.match(r'^(?:if|while|for|return|typedef)\b', l):
            m[d.group(1)] = pending; pending = None
    return m

def functions(objdump, obj):
    """.text.<name> section -> instructions (addresses dropped, relocations as their symbol)"""
    out = run([objdump, '-d', '-r', '--no-show-raw-insn', obj]).stdout
    fs, cur = {}, None
    for l in out.splitlines():
        s = re.match(r'^Disassembly of section \.text\.(\S+):', l)
        if s: cur = s.group(1).lstrip('_'); fs[cur] = []; continue
        if cur is None: continue
        r = re.match(r'^\s+[0-9a-f]+: (R_\S+)\s+(\S+)', l)
        if r:
            fs[cur].append('  reloc %s %s' % (r.group(1), re.sub(r'\+0x[0-9a-f]+$', '', r.group(2)).lstrip('_'))); continue
        i = re.match(r'^\s+[0-9a-f]+:\s+(.*)$', l)
        if i:
            t = re.sub(r'\s+<[^>]*>', '', i.group(1)).strip()
            if re.match(r'(b\w*|call|bra)(:d)? ', t): t = re.sub(r'\b[0-9a-f]+$', 'ADDR', t)
            fs[cur].append(t)
    return fs

def _is_stack_op(x):
    """True for stack-frame instructions (enter/leave, r15/sp accesses, @(r14,disp) slots)."""
    op = x.split()[0].replace(':d', '')
    if op in ('enter', 'leave'):
        return True
    return bool(re.search(r'\br15\b', x) or re.search(r'@\(r14,', x) or (re.search(r'\br14\b', x) and op in ('addn', 'addn2', 'add', 'add2')))


CALLER_SAVED_REGS = frozenset({'r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'r12', 'r13'})


def _extract_call_sequence(code):
    """Return ordered list of executed call targets by tracking per-register ldi:32 relocs
    (including stack-slot spills/reloads via @(r14,disp)).

    Resolves each `call @rN` / `call:d @rN` back to the `ldi:32 ..., rN` + reloc that loaded
    rN (even when GCC preloads multiple targets into r3/r9 ahead of the calls, reuses a
    callee-saved register r8..r11 across calls, or spills a target address to a stack slot).
    """
    reg_sym = {}
    last_ldi_sym = {}
    bb_clobbered = set()
    slot_sym = {}
    call_seq = []
    n = len(code)
    i = 0
    while i < n:
        x = code[i]
        if x.startswith('  reloc'):
            i += 1
            continue
        op = x.split()[0].replace(':d', '')
        # Peek immediate reloc(s) attached to this instruction
        rel_sym = None
        j = i + 1
        while j < n and code[j].startswith('  reloc'):
            m_rel = re.match(r'^  reloc \S+ (\S+)$', code[j])
            if m_rel:
                sym = m_rel.group(1)
                if not re.match(r'^(\.L|CSWTCH|\.rodata\.)', sym):
                    rel_sym = sym
            j += 1

        if op == 'ldi:32':
            m_dst = re.search(r',(r\d+)$', x)
            if m_dst:
                dst = m_dst.group(1)
                if rel_sym is not None:
                    reg_sym[dst] = rel_sym
                    last_ldi_sym[dst] = rel_sym
                    bb_clobbered.discard(dst)
                else:
                    reg_sym.pop(dst, None)
                    bb_clobbered.add(dst)
        elif op == 'mov':
            m_mv = re.match(r'^mov\s+(r\d+),(r\d+)$', x)
            if m_mv:
                src, dst = m_mv.group(1), m_mv.group(2)
                if src in reg_sym:
                    reg_sym[dst] = reg_sym[src]
                    bb_clobbered.discard(dst)
                else:
                    reg_sym.pop(dst, None)
                    bb_clobbered.add(dst)
        elif op == 'st':
            m_st = re.match(r'^st\s+(r\d+),@\(r1[45],([^)]+)\)$', x)
            if m_st:
                src, disp = m_st.group(1), m_st.group(2)
                if src in reg_sym:
                    slot_sym[disp] = reg_sym[src]
                else:
                    slot_sym.pop(disp, None)
        elif op == 'ld':
            m_ld = re.match(r'^ld\s+@\(r1[45],([^)]+)\),(r\d+)$', x)
            if m_ld:
                disp, dst = m_ld.group(1), m_ld.group(2)
                if disp in slot_sym:
                    reg_sym[dst] = slot_sym[disp]
                    bb_clobbered.discard(dst)
                else:
                    reg_sym.pop(dst, None)
                    bb_clobbered.add(dst)
            else:
                m_wr = re.search(r',(r\d+)$', x)
                if m_wr:
                    reg_sym.pop(m_wr.group(1), None)
                    bb_clobbered.add(m_wr.group(1))
        elif op == 'call':
            m_ind = re.match(r'^call(?::d)?\s+@(r\d+)$', x)
            if m_ind:
                r = m_ind.group(1)
                if r in reg_sym:
                    call_seq.append(reg_sym[r])
                elif r not in bb_clobbered and r in last_ldi_sym:
                    call_seq.append(last_ldi_sym[r])
                else:
                    call_seq.append('@ind')
            elif rel_sym is not None:
                call_seq.append(rel_sym)
            else:
                call_seq.append('@dir')
            # Calls clobber caller-saved regs; callee-saved r8..r11 & stack slots survive
            for cr in CALLER_SAVED_REGS:
                reg_sym.pop(cr, None)
                bb_clobbered.add(cr)
        elif op in ('bra', 'jmp', 'ret'):
            # Unconditional branch ends this basic block; sibling blocks may inherit
            # preloaded callee-saved registers from the entry/dominator block.
            bb_clobbered.clear()
        else:
            # Conservative invalidation when another instruction writes to a register
            m_wr = re.search(r',(r\d+)$', x)
            if m_wr and op not in ('sth', 'stb', 'cmp', 'btst'):
                reg_sym.pop(m_wr.group(1), None)
                bb_clobbered.add(m_wr.group(1))
        i = j
    return call_seq


def _split_features(code):
    """Extract (ops, arith, non_stack_consts, stack_consts, call_seq) from disassembly."""
    code = list(code); k = 0
    while k < len(code) - 1:                      # a delay-slot instruction executes before its branch
        if not code[k].startswith('  reloc') and ':d ' in code[k] + ' ':
            j = k + 1
            while j < len(code) and code[j].startswith('  reloc'): j += 1
            if j < len(code): code[k:j + 1] = [code[j]] + code[k:j]; k = j + 1; continue
        k += 1
    call_seq = _extract_call_sequence(code)
    # Identify registers loaded solely to compute an r14/r15 stack-frame address:
    # `ldi:8/20/32 <imm>, rK` followed (possibly after extsb/extsh rK) by `addn r14/r15, rK`.
    frame_ldi_idxs = set()
    for idx, x in enumerate(code):
        m = re.match(r'^ldi:(?:8|20|32)\s+\S+,(r\d+)$', x)
        if not m:
            continue
        reg = m.group(1)
        for nxt in code[idx + 1:idx + 6]:
            if re.match(r'^addn?\s+r1[45],' + reg + r'$', nxt):
                frame_ldi_idxs.add(idx)
                break
            if re.search(r',' + reg + r'$', nxt) and not nxt.startswith(('extsb', 'extsh', 'extub', 'extuh')):
                break
    ops, arith = [], []
    non_stack_consts, stack_consts = set(), set()
    for idx, x in enumerate(code):
        if x.startswith('  reloc'):
            x = re.sub(r'\.L\S*$', '.L', x); x = re.sub(r'CSWTCH\.\d+$', 'CSWTCH', x)
            ops.append(x)
            continue
        op = x.split()[0].replace(':d', '')
        imms = re.findall(r'(?<![:r\w])-?0x[0-9a-f]+\b', x)
        if idx in frame_ldi_idxs or _is_stack_op(x):
            stack_consts.update(imms)
        else:
            non_stack_consts.update(imms)
        if re.match(r'(ld|lduh|ldub|st|sth|stb)$', op):
            # stack-frame traffic: anything via r15 (sp) and r14 displacement slots; a plain @r14 is GCC using
            # r14 as an ordinary register and stays in
            if not (re.search(r'\br15\b', x) or re.search(r'@\(r14,', x)): ops.append(op)
        elif op.startswith(('call', 'jmp', 'ret', 'b')):
            ops.append(op)
        elif op.startswith(('mul', 'div', 'ext', 'lsl', 'lsr', 'asr', 'and', 'or', 'eor', 'sub', 'cmp')):
            arith.append(op)
    return ops, arith, non_stack_consts, stack_consts, call_seq


def signature(code):
    """register-blind: ordered memory accesses (stack frame excluded), calls, branches, returns and
    relocations; arithmetic as a multiset; constants as a set."""
    ops, arith, nsc, sc, _ = _split_features(code)
    return ops + ['--arith'] + sorted(arith) + ['--consts'] + sorted(nsc | sc)


def classify_change_warnings(base_code, head_code):
    """Flag high-risk typing regressions in a CHANGED function:
      - EXTRA_DEREF: non-stack load count (ld/lduh/ldub) rose (address-of turned dereference, #127B class)
      - OFFSET_BUG : non-stack immediate constant changed (with uniform-delta frame-resize hint)
      - CALL_SEQ   : executed call-target sequence changed (resolved per call register)
    """
    b_ops, _, b_nsc, _, b_call_seq = _split_features(base_code)
    h_ops, _, h_nsc, _, h_call_seq = _split_features(head_code)
    warnings = []
    b_loads = sum(1 for o in b_ops if o in ('ld', 'lduh', 'ldub'))
    h_loads = sum(1 for o in h_ops if o in ('ld', 'lduh', 'ldub'))
    if h_loads > b_loads:
        warnings.append(
            'LIKELY EXTRA DEREFERENCE: non-stack loads rose %d -> %d (+%d; check embedded struct vs pointer field!)'
            % (b_loads, h_loads, h_loads - b_loads)
        )
    if b_nsc != h_nsc:
        removed = sorted(b_nsc - h_nsc)
        added = sorted(h_nsc - b_nsc)
        r_vals = sorted(int(v, 16) for v in removed)
        a_vals = sorted(int(v, 16) for v in added)
        deltas = [a - r for r, a in zip(r_vals, a_vals)] if len(r_vals) == len(a_vals) else []
        if len(deltas) >= 2 and len(set(deltas)) == 1 and deltas[0] != 0 and (deltas[0] % 4) == 0:
            warnings.append(
                'INFO (likely stack-frame resize, uniform delta %+d across %d immediates): -%s +%s'
                % (deltas[0], len(deltas), removed, added)
            )
        else:
            warnings.append(
                'LIKELY OFFSET/CONSTANT BUG: non-stack immediate(s) changed (-%s +%s; check typed pointer scaling!)'
                % (removed, added)
            )
    if b_call_seq != h_call_seq:
        first_diff = next(
            (k for k in range(min(len(b_call_seq), len(h_call_seq))) if b_call_seq[k] != h_call_seq[k]),
            min(len(b_call_seq), len(h_call_seq)),
        )
        lo = max(0, first_diff - 1)
        warnings.append(
            'CALL SEQUENCE CHANGED: %d -> %d calls (first diff @#%d: %s -> %s; typing must not drop/merge/reorder calls!)'
            % (len(b_call_seq), len(h_call_seq), first_diff, b_call_seq[lo:first_diff + 4], h_call_seq[lo:first_diff + 4])
        )
    return warnings

def compare(repo, base, head, verbose=True):
    files = run(['git', '-C', repo, 'diff', '--name-only', '--diff-filter=M', base, head, '--', 'cpu/src/*.c']).stdout.split()
    if not files:
        print('check_typing_codegen: no modified cpu/src .c files between %s and %s' % (base, head)); return None
    flags = cflags(repo); cc, objdump = toolchain(repo)
    tmp = tempfile.mkdtemp(prefix='typing_codegen_')
    try:
        side = {}
        for name, rev in (('base', base), ('head', head)):
            d = os.path.join(tmp, name); os.makedirs(d)
            export(repo, rev, ['cpu/include', 'gnu-compat'] + files, d)
            for f in files:
                r = run([cc] + flags + ['-c', '-o', f[:-2] + '.o', f], cwd=d)
                if r.returncode != 0:
                    print('  compile failed (%s) %s: %s' % (name, f, r.stderr.strip().splitlines()[-1:] or ''))
            side[name] = d
        pairs = []
        for f in files:
            per = {}
            for name in ('base', 'head'):
                obj = os.path.join(side[name], f[:-2] + '.o')
                if not os.path.exists(obj): break
                a = anchors(os.path.join(side[name], f)); fn = functions(objdump, obj)
                per[name] = {a[n]: (n, fn[n]) for n in fn if n in a}
            else:
                pairs.append((f, per['base'], per['head']))
        ren = {}
        for f, b, h in pairs:
            for va in set(b) & set(h):
                if b[va][0] != h[va][0]: ren[b[va][0]] = h[va][0]
        def rn(sym):
            r = re.match(r'^(\.rodata\.)(\S+)$', sym)
            return r.group(1) + ren.get(r.group(2), r.group(2)) if r else ren.get(sym, sym)
        def norm(code):
            return [re.sub(r'^(  reloc \S+ )(\S+)$', lambda m: m.group(1) + rn(m.group(2)), x) for x in code]
        n = {'paired': 0, 'identical': 0, 'regalloc': 0, 'changed': 0, 'unpaired': 0}; changed = []
        for f, b, h in pairs:
            for va in sorted(set(b) | set(h)):
                if va not in b or va not in h: n['unpaired'] += 1; continue
                n['paired'] += 1
                bc, hc = norm(b[va][1]), h[va][1]
                if bc == hc: n['identical'] += 1; continue
                if signature(bc) == signature(hc): n['regalloc'] += 1; continue
                n['changed'] += 1
                d = [x for x in difflib.unified_diff(signature(bc), signature(hc), lineterm='', n=1)
                     if not x.startswith(('---', '+++'))]
                changed.append(b[va][0])
                if verbose:
                    print('  CHANGED %s  %s -> %s  (%s)' % (va, b[va][0], h[va][0], os.path.basename(f)))
                    for w in classify_change_warnings(bc, hc):
                        print('      !!! %s' % w)
                    for x in d[:12]: print('      ' + x)
        print('check_typing_codegen: %(paired)d functions paired: %(identical)d identical, %(regalloc)d register-allocation only, '
              '%(changed)d CHANGED (review), %(unpaired)d unpaired' % n)
        return n, changed
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

def self_test(repo):
    """Unit tests for offset/call warnings + #127B commits (585b99e10 bad, a8a10602f good)."""
    # Unit 1: non-stack immediate change (0x24 -> 0x9, int* pointer scaling bug) -> LIKELY OFFSET/CONSTANT BUG
    w_off = classify_change_warnings(
        ['enter 0x10', 'ldi:8 0x24,r13', 'ldub @(r13,r4),r4', 'leave', 'ret'],
        ['enter 0x10', 'ldi:8 0x9,r13', 'ldub @(r13,r4),r4', 'leave', 'ret'],
    )
    if not any('LIKELY OFFSET/CONSTANT BUG' in w for w in w_off):
        print('self-test: unit 1 (offset bug 0x24->0x9) MISSED:', w_off); return False

    # Unit 2: dropped/merged call -> CALL SEQUENCE CHANGED
    w_call = classify_change_warnings(
        ['ldi:32 0x0,r12', '  reloc R_FR30_32 get_inst', 'call @r12',
         'ldi:32 0x0,r12', '  reloc R_FR30_32 get_inst', 'call @r12', 'ret'],
        ['ldi:32 0x0,r12', '  reloc R_FR30_32 get_inst', 'call @r12', 'ret'],
    )
    if not any('CALL SEQUENCE CHANGED' in w for w in w_call):
        print('self-test: unit 2 (dropped call) MISSED:', w_call); return False

    # Unit 3: stack-frame-only resize (enter 0x28 -> 0x30, @(r14,-8) -> @(r14,-12)) -> NO offset/call warning
    w_stk = classify_change_warnings(
        ['enter 0x28', 'st r4,@(r14,-8)', 'ldi:8 0x4c,r13', 'ld @(r13,r4),r4', 'leave', 'ret'],
        ['enter 0x30', 'st r4,@(r14,-12)', 'ldi:8 0x4c,r13', 'ld @(r13,r4),r4', 'leave', 'ret'],
    )
    if w_stk:
        print('self-test: unit 3 (stack-only resize) FALSE POSITIVE:', w_stk); return False

    # Unit 4: GCC preloads two targets into r9 (fn_b) then r3 (fn_a), calls @r3 then @r9 -> same call seq [fn_a, fn_b]
    w_preload = classify_change_warnings(
        ['ldi:32 0x0,r12', '  reloc R_FR30_48 fn_a', 'call @r12',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12', 'ret'],
        ['ldi:32 0x0,r9', '  reloc R_FR30_48 fn_b',
         'ldi:32 0x0,r3', '  reloc R_FR30_48 fn_a',
         'call @r3', 'call @r9', 'ret'],
    )
    if w_preload:
        print('self-test: unit 4 (preloaded multi-reg call order) FALSE POSITIVE:', w_preload); return False

    # Unit 5: preloaded regs called in SWAPPED order (call @r9 then call @r3) -> MUST flag CALL SEQUENCE CHANGED
    w_swap = classify_change_warnings(
        ['ldi:32 0x0,r12', '  reloc R_FR30_48 fn_a', 'call @r12',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12', 'ret'],
        ['ldi:32 0x0,r9', '  reloc R_FR30_48 fn_b',
         'ldi:32 0x0,r3', '  reloc R_FR30_48 fn_a',
         'call @r9', 'call @r3', 'ret'],
    )
    if not any('CALL SEQUENCE CHANGED' in w for w in w_swap):
        print('self-test: unit 5 (swapped preloaded call order) MISSED:', w_swap); return False

    # Unit 6: stack-spilled call target (base spills to @(r14,-16), head keeps in r9) -> same call seq
    w_spill = classify_change_warnings(
        ['ldi:32 0x0,r12', '  reloc R_FR30_48 fn_a', 'st r12,@(r14,-16)',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12',
         'ld @(r14,-16),r3', 'call @r3', 'ret'],
        ['ldi:32 0x0,r9', '  reloc R_FR30_48 fn_a',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12',
         'call @r9', 'ret'],
    )
    if w_spill:
        print('self-test: unit 6 (spilled call target) FALSE POSITIVE:', w_spill); return False

    # Unit 7: extra non-stack load (address-of turned dereference, #127B / GuiSize* bug class) -> LIKELY EXTRA DEREFERENCE
    w_deref = classify_change_warnings(
        ['ldi:8 0x2c,r13', 'addn r4,r13', 'mov r13,r4', 'call @r12', 'ret'],
        ['ldi:8 0x2c,r13', 'ld @(r13,r4),r4', 'call @r12', 'ret'],
    )
    if not any('LIKELY EXTRA DEREFERENCE' in w for w in w_deref):
        print('self-test: unit 7 (extra dereference load rise) MISSED:', w_deref); return False

    # Unit 8: uniform -4 delta across 3 immediates -> tagged as likely stack-frame resize (not OFFSET BUG)
    w_unif = classify_change_warnings(
        ['ldi:20 0x124,r6', 'ldi:20 0x31c,r7', 'ldi:20 0x534,r8', 'ret'],
        ['ldi:20 0x120,r6', 'ldi:20 0x318,r7', 'ldi:20 0x530,r8', 'ret'],
    )
    if not any('likely stack-frame resize' in w for w in w_unif):
        print('self-test: unit 8 (uniform frame delta hint) MISSED:', w_unif); return False

    print('self-test: unit checks PASS (8/8: offset-bug, dropped-call, stack-resize, preloaded-regs, swapped-calls, spilled-call, extra-deref, uniform-delta)')

    for rev, must in (('585b99e10', True), ('a8a10602f', False)):
        if run(['git', '-C', repo, 'cat-file', '-e', rev + '^{commit}']).returncode != 0:
            print('self-test: %s not in this repo, skipped' % rev); return True
        res = compare(repo, rev + '^', rev, verbose=False)
        got = res is not None and any('read_exposure_params' in c for c in res[1])
        print('self-test: %s read_exposure_params %s (expect %s)' % (rev, 'CHANGED' if got else 'not changed',
                                                                    'CHANGED' if must else 'not changed'))
        if got != must: return False
    return True

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--repo', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    ap.add_argument('--base', default='HEAD~1'); ap.add_argument('--head', default='HEAD')
    ap.add_argument('--self-test', action='store_true')
    a = ap.parse_args()
    if a.self_test and not self_test(a.repo):
        print('check_typing_codegen: SELF-TEST FAILED (informational step; gate not failed)')
    compare(a.repo, a.base, a.head)
    return 0          # informational: never fails the gate

if __name__ == '__main__':
    sys.exit(main())
