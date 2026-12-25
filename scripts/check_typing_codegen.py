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
import argparse, collections, difflib, os, re, shutil, subprocess, sys, tarfile, tempfile, io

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

def _disassemble_functions(objdump, obj):
    """Parse objdump -d -r output into two dicts keyed by function name:
      - norm: instructions + relocs (labels dropped; for exact equality & signature)
      - cfg : instructions + relocs + `  label .L...` markers (for CFG call/cross-jump analysis)
    """
    out = run([objdump, '-d', '-r', '--no-show-raw-insn', obj]).stdout
    norm_fs, cfg_fs, cur = {}, {}, None
    for l in out.splitlines():
        s = re.match(r'^Disassembly of section \.text\.(\S+):', l)
        if s:
            cur = s.group(1).lstrip('_')
            norm_fs[cur] = []
            cfg_fs[cur] = []
            continue
        if cur is None:
            continue
        lb = re.match(r'^[0-9a-f]+\s+<(\.[^>]+)>:', l)
        if lb:
            cfg_fs[cur].append('  label %s' % lb.group(1))
            continue
        r = re.match(r'^\s+[0-9a-f]+: (R_\S+)\s+(\S+)', l)
        if r:
            rel = '  reloc %s %s' % (r.group(1), re.sub(r'\+0x[0-9a-f]+$', '', r.group(2)).lstrip('_'))
            norm_fs[cur].append(rel)
            cfg_fs[cur].append(rel)
            continue
        i = re.match(r'^\s+[0-9a-f]+:\s+(.*)$', l)
        if i:
            t = re.sub(r'\s+<[^>]*>', '', i.group(1)).strip()
            if re.match(r'(b\w*|call|bra)(:d)? ', t):
                t = re.sub(r'\b[0-9a-f]+$', 'ADDR', t)
            norm_fs[cur].append(t)
            cfg_fs[cur].append(t)
    return norm_fs, cfg_fs


def functions(objdump, obj):
    """.text.<name> section -> instructions (addresses dropped, relocations as their symbol)"""
    return _disassemble_functions(objdump, obj)[0]


def _r14_is_live_fp(code):
    """True only when `enter` establishes r14 as a genuine frame pointer AND r14 is never
    repurposed as a general-purpose register. FR30 GCC -Os frequently emits `enter N` as a
    2-byte stack-allocate prologue, then immediately overwrites r14 (`mov r4,r14` for param_1
    or `ldi:8 0x0,r14` for a loop counter) and exits with `addsp; ld @r15+,r14` (no `leave`)."""
    if not any(x.startswith('enter ') for x in code):
        return False
    for x in code:
        if x.startswith('  ') or x.startswith(('enter ', 'leave')):
            continue
        if re.match(r'^ld\s+@r15\+,r14$', x):
            continue
        op = x.split()[0].replace(':d', '')
        if op in ('st', 'sth', 'stb', 'cmp', 'btst', 'jmp', 'call', 'push'):
            continue
        if re.search(r'(?:,|\s)r14$', x):
            return False
    return True


def _is_stack_op(x, r14_is_fp=True):
    """True for stack-frame instructions (enter/leave, r15/sp accesses, and @(r14,disp) /
    r14-base frame arithmetic ONLY when r14 is a live frame pointer)."""
    op = x.split()[0].replace(':d', '')
    if op in ('enter', 'leave'):
        return True
    if re.search(r'\br15\b', x):
        return True
    if r14_is_fp:
        return bool(re.search(r'@\(r14,', x) or (re.search(r'\br14\b', x) and op in ('addn', 'addn2', 'add', 'add2')))
    return False


CALLER_SAVED_REGS = frozenset({'r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'r12', 'r13'})
FR30_COND_BRANCHES = frozenset({
    'beq', 'bne', 'bc', 'bnc', 'bn', 'bp', 'bv', 'bnv',
    'blt', 'bge', 'ble', 'bgt', 'bls', 'bhi',
})


def _parse_bundles(code):
    """Group disassembly lines (instructions, attached relocs, preceding `  label` lines)
    into ordered bundles, hoisting delay-slot instructions ahead of their `:d` branch/call
    while keeping entry labels on the first executed instruction of each bundle pair.
    """
    bundles = []
    pending_labels = []
    for x in code:
        if x.startswith('  label '):
            pending_labels.append(x[8:].strip())
        elif x.startswith('  reloc '):
            if bundles:
                m = re.match(r'^  reloc (\S+) (\S+)$', x)
                if m:
                    bundles[-1]['relocs'].append((m.group(1), m.group(2)))
        else:
            bundles.append({'labels': pending_labels, 'insn': x, 'relocs': []})
            pending_labels = []

    # Hoist delay-slot instruction ahead of its `:d` branch/call.
    k = 0
    while k < len(bundles) - 1:
        if ':d ' in bundles[k]['insn'] + ' ' and not bundles[k + 1]['labels']:
            entry_labels = bundles[k]['labels']
            bundles[k]['labels'] = []
            bundles[k], bundles[k + 1] = bundles[k + 1], bundles[k]
            bundles[k]['labels'] = entry_labels
            k += 2
            continue
        k += 1
    return bundles


def _analyze_cfg_calls(code):
    """Per-function CFG reaching-definitions call analyzer.

    Tracks `ldi:32` symbol loads through registers (`r0..r15`) and frame/stack spill slots
    (`@(r14,disp)`, `@(r15,disp)`, `@r15`) along actual CFG edges (`fallthrough`, conditional
    branches, unconditional `bra`, stopping at `ret`/`jmp`), so unrelated sibling branches
    cannot pollute register state and frame-resized stack slots resolve per build.

    Returns `(call_seq, bra_to_call_counts, has_branches)`:
      - `call_seq`: list of resolved call targets in disassembly order
      - `bra_to_call_counts`: Counter mapping target name -> count of unconditional `bra`
        instructions whose target block reaches a call to that target before any branch/call
      - `has_branches`: True if the function contains any control-flow branch/label
    """
    bundles = _parse_bundles(code)
    m = len(bundles)
    if m == 0:
        return [], collections.Counter(), False

    label_to_idx = {}
    for idx, b in enumerate(bundles):
        for lb in b['labels']:
            label_to_idx[lb] = idx

    def _branch_target(b):
        for _, sym in b['relocs']:
            if sym in label_to_idx:
                return label_to_idx[sym]
        parts = b['insn'].split()
        if len(parts) >= 2 and parts[-1] in label_to_idx:
            return label_to_idx[parts[-1]]
        return None

    def _call_or_data_reloc(b):
        sym = None
        for _, s in b['relocs']:
            if not re.match(r'^(\.L|CSWTCH|\.rodata\.)', s):
                sym = s
        return sym

    def _long_jmp_target(idx):
        """FR30 GCC emits `ldi:32 .L<tgt>, rN; [delay-slot]; jmp[:d] @rN` for >256B branches.
        Returns `(is_long_jmp, target_idx)`: even if objdump omitted an aliased `.L` label at
        a shared address (so `target_idx` is None), it is STILL a direct long jump and must
        NEVER be misclassified as an indirect switch-table jump that fans out to all cases.
        """
        m_j = re.match(r'^jmp(?::d)?\s+@(r\d+)$', bundles[idx]['insn'])
        if not m_j:
            return False, None
        jreg = m_j.group(1)
        for k in range(idx - 1, max(-1, idx - 4), -1):
            bk = bundles[k]
            if bk['insn'].startswith('ldi:32 ') and bk['insn'].endswith(',' + jreg):
                for _, sym in bk['relocs']:
                    if sym.startswith('.L'):
                        return True, label_to_idx.get(sym)
                return False, None
            if bk['labels'] or re.search(r',' + jreg + r'$', bk['insn']):
                break
        return False, None

    succs = [[] for _ in range(m)]
    preds = [[] for _ in range(m)]
    jmp_idxs = []
    has_branches = bool(label_to_idx)
    for idx, b in enumerate(bundles):
        op = b['insn'].split()[0].replace(':d', '')
        tgt = _branch_target(b)
        if op in ('ret', 'reti'):
            edges = []
        elif op == 'jmp':
            is_lj, ltgt = _long_jmp_target(idx)
            if is_lj:
                edges = [ltgt] if ltgt is not None else []
            else:
                edges = []
                jmp_idxs.append(idx)
            has_branches = True
        elif op == 'bra':
            edges = [tgt] if tgt is not None else []
            has_branches = True
        elif op in FR30_COND_BRANCHES:
            edges = []
            if idx + 1 < m:
                edges.append(idx + 1)
            if tgt is not None and tgt not in edges:
                edges.append(tgt)
            has_branches = True
        else:
            edges = [idx + 1] if idx + 1 < m else []
        succs[idx] = edges
        for e in edges:
            preds[e].append(idx)

    # Switch-table targets jumped to via indirect `jmp @rN` have labels in `.rodata` rather
    # than direct PCREL branch relocs. Connect `jmp` sites to any 0-pred labeled blocks so
    # preloaded callee-saved registers & stack spill slots propagate into switch cases.
    if jmp_idxs:
        for idx in range(1, m):
            if bundles[idx]['labels'] and not preds[idx]:
                for j in jmp_idxs:
                    succs[j].append(idx)
                    preds[idx].append(j)

    def _transfer(b, state_in):
        st = dict(state_in)
        x = b['insn']
        op = x.split()[0].replace(':d', '')
        rel_sym = _call_or_data_reloc(b)
        if op == 'ldi:32':
            m_dst = re.search(r',(r\d+)$', x)
            if m_dst:
                dst = m_dst.group(1)
                if rel_sym is not None:
                    st[dst] = rel_sym
                else:
                    st.pop(dst, None)
        elif op == 'mov':
            m_mv = re.match(r'^mov\s+(r\d+),(r\d+)$', x)
            if m_mv:
                src, dst = m_mv.group(1), m_mv.group(2)
                if src in st:
                    st[dst] = st[src]
                else:
                    st.pop(dst, None)
        elif op == 'st':
            m_st = re.match(r'^st\s+(r\d+),@(?:(r1[45])|\((r1[45]),([^)]+)\))$', x)
            if m_st:
                src = m_st.group(1)
                base_r = m_st.group(2) or m_st.group(3)
                disp = '0' if m_st.group(2) else m_st.group(4)
                key = (base_r, disp)
                if src in st:
                    st[key] = st[src]
                else:
                    st.pop(key, None)
        elif op == 'ld':
            m_ld = re.match(r'^ld\s+@(?:(r1[45])|\((r1[45]),([^)]+)\)),(r\d+)$', x)
            if m_ld:
                base_r = m_ld.group(1) or m_ld.group(2)
                disp = '0' if m_ld.group(1) else m_ld.group(3)
                dst = m_ld.group(4)
                key = (base_r, disp)
                if key in st:
                    st[dst] = st[key]
                else:
                    st.pop(dst, None)
            else:
                m_wr = re.search(r',(r\d+)$', x)
                if m_wr:
                    st.pop(m_wr.group(1), None)
        elif op == 'call':
            for cr in CALLER_SAVED_REGS:
                st.pop(cr, None)
        else:
            m_wr = re.search(r',(r\d+)$', x)
            if m_wr and op not in ('sth', 'stb', 'cmp', 'btst'):
                st.pop(m_wr.group(1), None)
        return st

    # Forward dataflow fixed-point over CFG.
    in_state = [None] * m
    out_state = [None] * m
    in_state[0] = {}
    work = collections.deque([0])
    in_work = {0}
    while work:
        idx = work.popleft()
        in_work.discard(idx)
        new_out = _transfer(bundles[idx], in_state[idx])
        if out_state[idx] == new_out:
            continue
        out_state[idx] = new_out
        for s in succs[idx]:
            reach_preds = [out_state[p] for p in preds[s] if out_state[p] is not None]
            if not reach_preds:
                continue
            if len(reach_preds) == 1:
                merged = dict(reach_preds[0])
            else:
                merged = {}
                first = reach_preds[0]
                for k, v in first.items():
                    if all(rp.get(k) == v for rp in reach_preds[1:]):
                        merged[k] = v
            if in_state[s] != merged:
                in_state[s] = merged
                if s not in in_work:
                    work.append(s)
                    in_work.add(s)

    # Resolve each call instruction using its reaching in_state.
    resolved_at = {}
    call_seq = []
    for idx, b in enumerate(bundles):
        x = b['insn']
        op = x.split()[0].replace(':d', '')
        if op != 'call':
            continue
        st = in_state[idx] or {}
        m_ind = re.match(r'^call(?::d)?\s+@(r\d+)$', x)
        if m_ind:
            sym = st.get(m_ind.group(1), '@ind')
        else:
            sym = _call_or_data_reloc(b) or '@dir'
        resolved_at[idx] = sym
        call_seq.append(sym)

    # Count unconditional `bra` edges that land on a shared call site (GCC cross-jumping).
    # Walk up to 8 straight-line instructions from the target label to the first call.
    bra_to_call = collections.Counter()
    for idx, b in enumerate(bundles):
        op = b['insn'].split()[0].replace(':d', '')
        if op != 'bra':
            continue
        tgt = _branch_target(b)
        if tgt is None:
            continue
        cur = tgt
        for _ in range(8):
            if cur >= m:
                break
            if cur in resolved_at:
                bra_to_call[resolved_at[cur]] += 1
                break
            cop = bundles[cur]['insn'].split()[0].replace(':d', '')
            if cop in ('ret', 'reti', 'jmp', 'bra') or cop in FR30_COND_BRANCHES:
                break
            cur += 1

    return call_seq, bra_to_call, has_branches


def _extract_call_sequence(code):
    """Return ordered list of executed call targets via CFG reaching definitions."""
    return _analyze_cfg_calls(code)[0]


def _split_features(code):
    """Extract (ops, arith, non_stack_consts, stack_consts) from disassembly."""
    code = [x for x in code if not x.startswith('  label ')]
    k = 0
    while k < len(code) - 1:                      # a delay-slot instruction executes before its branch
        if not code[k].startswith('  reloc') and ':d ' in code[k] + ' ':
            j = k + 1
            while j < len(code) and code[j].startswith('  reloc'): j += 1
            if j < len(code): code[k:j + 1] = [code[j]] + code[k:j]; k = j + 1; continue
        k += 1
    # Identify registers loaded solely to compute a stack-frame address:
    # `ldi:8/20/32 <imm>, rK` followed (possibly after extsb/extsh rK) by `addn r15, rK`
    # or an indexed stack load/store `@(rK, r15)` (and `r14` ONLY when `enter` is present
    # AND r14 is never overwritten as a GPR — FR30 GCC -Os often emits `enter N` purely as
    # a compact stack-allocate prologue before moving param_1 or a loop counter into r14).
    has_fp = _r14_is_live_fp(code)
    sp_reg = r'r1[45]' if has_fp else r'r15'
    frame_ldi_idxs = set()
    for idx, x in enumerate(code):
        m = re.match(r'^ldi:(?:8|20|32)\s+\S+,(r\d+)$', x)
        if not m:
            continue
        reg = m.group(1)
        idx_mem = re.compile(r'^(?:ld|lduh|ldub|st|sth|stb)\s+(?:r\d+,)?@\(' + reg + r',r15\)')
        for nxt in code[idx + 1:idx + 6]:
            if re.match(r'^addn?\s+' + sp_reg + r',' + reg + r'$', nxt) or idx_mem.match(nxt):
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
        if idx in frame_ldi_idxs or _is_stack_op(x, has_fp):
            stack_consts.update(imms)
        else:
            non_stack_consts.update(imms)
        if re.match(r'(ld|lduh|ldub|st|sth|stb)$', op):
            # stack-frame traffic: anything via r15 (sp) and live-FP r14 displacement slots;
            # a plain @r14 is GCC using r14 as an ordinary register and stays in
            if not (re.search(r'\br15\b', x) or (has_fp and re.search(r'@\(r14,', x))): ops.append(op)
        elif op.startswith(('call', 'jmp', 'ret', 'b')):
            ops.append(op)
        elif op.startswith(('mul', 'div', 'ext', 'lsl', 'lsr', 'asr', 'and', 'or', 'eor', 'sub', 'cmp')):
            arith.append(op)
    return ops, arith, non_stack_consts, stack_consts


def signature(code):
    """register-blind: ordered memory accesses (stack frame excluded), calls, branches, returns and
    relocations; arithmetic as a multiset; constants as a set."""
    ops, arith, nsc, sc = _split_features(code)
    return ops + ['--arith'] + sorted(arith) + ['--consts'] + sorted(nsc | sc)


def classify_change_warnings(base_code, head_code, base_cfg=None, head_cfg=None):
    """Flag high-risk typing regressions in a CHANGED function:
      - EXTRA_DEREF : non-stack load count (ld/lduh/ldub) rose (address-of turned dereference, #127B class)
      - SIGNEDNESS  : extsb/extub or extsh/extuh extension mix changed (signed vs unsigned narrowing)
      - OFFSET_BUG  : non-stack immediate constant changed (with uniform-delta frame-resize INFO hint)
      - CALL_SEQ    : per-target-name call multiset changed (with block-reorder & GCC cross-jump INFO hints)
    """
    b_ops, b_arith, b_nsc, _ = _split_features(base_code)
    h_ops, h_arith, h_nsc, _ = _split_features(head_code)
    b_call_seq, b_bra_calls, b_has_br = _analyze_cfg_calls(base_cfg if base_cfg is not None else base_code)
    h_call_seq, h_bra_calls, h_has_br = _analyze_cfg_calls(head_cfg if head_cfg is not None else head_code)
    warnings = []
    b_loads = sum(1 for o in b_ops if o in ('ld', 'lduh', 'ldub'))
    h_loads = sum(1 for o in h_ops if o in ('ld', 'lduh', 'ldub'))
    if h_loads > b_loads:
        warnings.append(
            'LIKELY EXTRA DEREFERENCE: non-stack loads rose %d -> %d (+%d; check embedded struct vs pointer field!)'
            % (b_loads, h_loads, h_loads - b_loads)
        )
    # Signedness-extension swap check (extsb/extub, extsh/extuh), even when total counts match.
    ext_ops = ('extsb', 'extub', 'extsh', 'extuh')
    b_ext = collections.Counter(o for o in b_arith if o in ext_ops)
    h_ext = collections.Counter(o for o in h_arith if o in ext_ops)
    if b_ext != h_ext:
        b_desc = {k: b_ext[k] for k in ext_ops if b_ext[k] or h_ext[k]}
        h_desc = {k: h_ext[k] for k in ext_ops if b_ext[k] or h_ext[k]}
        warnings.append(
            'LIKELY SIGNEDNESS CHANGE: sign/zero-extend mix changed (%s -> %s; check short/uint16_t or char/uint8_t!)'
            % (b_desc, h_desc)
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
        b_cnt = collections.Counter(b_call_seq)
        h_cnt = collections.Counter(h_call_seq)
        first_diff = next(
            (k for k in range(min(len(b_call_seq), len(h_call_seq))) if b_call_seq[k] != h_call_seq[k]),
            min(len(b_call_seq), len(h_call_seq)),
        )
        lo = max(0, first_diff - 1)
        if b_cnt == h_cnt:
            if b_has_br or h_has_br:
                warnings.append(
                    'INFO (basic-block reorder: identical %d-call multiset; linear order differs @#%d)'
                    % (len(b_call_seq), first_diff)
                )
            else:
                warnings.append(
                    'CALL SEQUENCE CHANGED: %d -> %d calls (straight-line order swapped @#%d: %s -> %s; typing must not reorder calls!)'
                    % (len(b_call_seq), len(h_call_seq), first_diff, b_call_seq[lo:first_diff + 4], h_call_seq[lo:first_diff + 4])
                )
        else:
            dropped = b_cnt - h_cnt
            added = h_cnt - b_cnt
            if dropped and not added and all((h_bra_calls[t] - b_bra_calls[t]) >= k for t, k in dropped.items()):
                parts = ['%s (-%d static, +%d bra->call)' % (t, k, h_bra_calls[t] - b_bra_calls[t])
                         for t, k in sorted(dropped.items())]
                warnings.append(
                    'INFO (GCC cross-jumping: %d -> %d static calls; %s)'
                    % (len(b_call_seq), len(h_call_seq), ', '.join(parts))
                )
            elif added and not dropped and all((b_bra_calls[t] - h_bra_calls[t]) >= k for t, k in added.items()):
                parts = ['%s (+%d static, -%d bra->call)' % (t, k, b_bra_calls[t] - h_bra_calls[t])
                         for t, k in sorted(added.items())]
                warnings.append(
                    'INFO (GCC un-cross-jumping: %d -> %d static calls; %s)'
                    % (len(b_call_seq), len(h_call_seq), ', '.join(parts))
                )
            else:
                warnings.append(
                    'CALL SEQUENCE CHANGED: %d -> %d calls (multiset -%s +%s; first diff @#%d: %s -> %s; typing must not drop/merge/reorder calls!)'
                    % (len(b_call_seq), len(h_call_seq), dict(dropped), dict(added), first_diff,
                       b_call_seq[lo:first_diff + 4], h_call_seq[lo:first_diff + 4])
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
                a = anchors(os.path.join(side[name], f)); fn, cfg_fn = _disassemble_functions(objdump, obj)
                per[name] = {a[n]: (n, fn[n], cfg_fn[n]) for n in fn if n in a}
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
                    b_cfg, h_cfg = norm(b[va][2]), h[va][2]
                    for w in classify_change_warnings(bc, hc, base_cfg=b_cfg, head_cfg=h_cfg):
                        prefix = '      info: ' if w.startswith('INFO') else '      !!! '
                        print('%s%s' % (prefix, w))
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

    # Unit 9: CFG cold-tail block across unrelated `ret` branch + frame-resized @(r15,disp) spill
    w_cfg = classify_change_warnings(
        ['ldi:32 0x0,r11', '  reloc R_FR30_48 fn_keep',
         'ldi:32 0x0,r6', '  reloc R_FR30_48 fn_spill',
         'call:d @r6', 'st r6,@(r15,0x1c)',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_tail',
         'ldi:32 0x0,r11', '  reloc R_FR30_48 fn_other',
         'call @r11', 'ret',
         '  label .L_tail',
         'ld @(r15,0x1c),r6', 'call @r6', 'call @r11', 'ret'],
        ['ldi:32 0x0,r11', '  reloc R_FR30_48 fn_keep',
         'ldi:32 0x0,r6', '  reloc R_FR30_48 fn_spill',
         'call:d @r6', 'st r6,@(r15,0x20)',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_tail',
         'ldi:32 0x0,r11', '  reloc R_FR30_48 fn_other',
         'call @r11', 'ret',
         '  label .L_tail',
         'ld @(r15,0x20),r6', 'call @r6', 'call @r11', 'ret'],
    )
    if any('CALL SEQUENCE CHANGED' in w for w in w_cfg):
        print('self-test: unit 9 (CFG cold-tail + r15 spill renumber) FALSE POSITIVE:', w_cfg); return False

    # Unit 10: basic-block reorder with identical per-target-name multiset -> INFO only, not CALL SEQUENCE CHANGED
    w_reord = classify_change_warnings(
        ['beq ADDR', '  reloc R_FR30_9_PCREL .L_b',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_a', 'call @r12', 'ret',
         '  label .L_b',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12', 'ret'],
        ['bne ADDR', '  reloc R_FR30_9_PCREL .L_a',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_b', 'call @r12', 'ret',
         '  label .L_a',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_a', 'call @r12', 'ret'],
    )
    if any('CALL SEQUENCE CHANGED' in w for w in w_reord) or not any('basic-block reorder' in w for w in w_reord):
        print('self-test: unit 10 (basic-block reorder multiset) FAILED:', w_reord); return False

    # Unit 11: GCC cross-jumping (2 static calls to fn_s -> 1 static call + bra .L_shared) -> INFO only
    w_xjmp = classify_change_warnings(
        ['ldi:32 0x0,r9', '  reloc R_FR30_48 fn_s',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_else',
         'call @r9', 'ret',
         '  label .L_else',
         'call @r9', 'ret'],
        ['ldi:32 0x0,r9', '  reloc R_FR30_48 fn_s',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_else',
         '  label .L_shared',
         'call @r9', 'ret',
         '  label .L_else',
         'bra ADDR', '  reloc R_FR30_9_PCREL .L_shared'],
    )
    if any('CALL SEQUENCE CHANGED' in w for w in w_xjmp) or not any('GCC cross-jumping' in w for w in w_xjmp):
        print('self-test: unit 11 (GCC cross-jumping) FAILED:', w_xjmp); return False

    # Unit 12: signedness-extension swap (extsh -> extuh with same total count) -> LIKELY SIGNEDNESS CHANGE
    w_sign = classify_change_warnings(
        ['lduh @r4,r4', 'extsh r4', 'ret'],
        ['lduh @r4,r4', 'extuh r4', 'ret'],
    )
    if not any('LIKELY SIGNEDNESS CHANGE' in w for w in w_sign):
        print('self-test: unit 12 (extsh->extuh signedness swap) MISSED:', w_sign); return False

    # Unit 13: FR30 long jump (`ldi:32 .L<tgt>, r0; jmp @r0`) wires ONLY to .L<tgt> and does not
    # pollute unrelated 0-pred labels (while a true indirect switch `jmp @r1` still fans out)
    w_ljmp = classify_change_warnings(
        ['ldi:32 0x0,r11', '  reloc R_FR30_48 fn_keep',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_other',
         'ldi:32 0x0,r0', '  reloc R_FR30_48 .L_cold', 'jmp @r0',
         '  label .L_other',
         'ldi:32 0x0,r11', '  reloc R_FR30_48 fn_clobber', 'call @r11',
         'ldi:32 0x0,r0', '  reloc R_FR30_48 .L_done', 'jmp @r0',
         '  label .L_cold',
         'call @r11',
         '  label .L_done', 'ret'],
        ['ldi:32 0x0,r12', '  reloc R_FR30_48 fn_keep',
         'beq ADDR', '  reloc R_FR30_9_PCREL .L_other',
         'call @r12', 'ret',
         '  label .L_other',
         'ldi:32 0x0,r12', '  reloc R_FR30_48 fn_clobber', 'call @r12', 'ret'],
    )
    if any('CALL SEQUENCE CHANGED' in w for w in w_ljmp):
        print('self-test: unit 13 (FR30 long-jump CFG edge) FALSE POSITIVE:', w_ljmp); return False

    # Unit 14: `-fomit-frame-pointer` (no `enter`): r14 is a normal pointer reg, not stack frame
    w_r14 = classify_change_warnings(
        ['ldi:20 0x200,r3', 'addn r14,r3', 'ld @r3,r4', 'ret'],
        ['ldi:20 0x200,r3', 'addn r9,r3', 'ld @r3,r4', 'ret'],
    )
    if w_r14:
        print('self-test: unit 14 (omit-frame-pointer r14 offset) FALSE POSITIVE:', w_r14); return False

    # Unit 15: indexed stack load `ldi:8 0x7,r13; ldub @(r13,r15),r13` is a stack-spill read, not a struct offset
    w_idxstk = classify_change_warnings(
        ['ldi:8 0x7,r13', 'ldub @(r13,r15),r13', 'stb r13,@r1', 'ret'],
        ['stb r7,@r1', 'ret'],
    )
    if w_idxstk:
        print('self-test: unit 15 (indexed r15 stack-spill load) FALSE POSITIVE:', w_idxstk); return False

    # Unit 16: FR30 long jump to an aliased `.L` label omitted by objdump must NOT pollute switch-table cases
    w_alias = classify_change_warnings(
        ['ldi:32 0x0,r11', '  reloc R_FR30_48 fn_switch',
         'jmp @r1',
         '  label .L_case1',
         'call @r11', 'ret',
         '  label .L_late',
         'ldi:8 0x28,r11',
         'ldi:32 0x0,r0', '  reloc R_FR30_48 .L_aliased_omitted', 'jmp @r0'],
        ['ldi:32 0x0,r12', '  reloc R_FR30_48 fn_switch',
         'call @r12', 'ret'],
    )
    if any('CALL SEQUENCE CHANGED' in w for w in w_alias):
        print('self-test: unit 16 (aliased .L long-jump switch isolation) FALSE POSITIVE:', w_alias); return False

    # Unit 17: `enter N` + repurposed `mov r4,r14` (param_1 in r14 vs r8) must NOT hide r14 struct offsets
    w_r14_p1 = classify_change_warnings(
        ['enter 0xc', 'mov r4,r14', 'ldi:8 0x24,r8', 'addn r14,r8', 'ld @r8,r4', 'addsp 8', 'ld @r15+,r14', 'ret'],
        ['enter 0xc', 'mov r4,r8', 'ldi:8 0x24,r6', 'addn r8,r6', 'ld @r6,r4', 'addsp 8', 'ld @r15+,r14', 'ret'],
    )
    if w_r14_p1:
        print('self-test: unit 17 (enter + mov r4,r14 param_1 offset) FALSE POSITIVE:', w_r14_p1); return False

    # Unit 18: `enter N` + repurposed loop counter `addn 0x1,r14` vs `addn 0x1,r8` must NOT hide 0x1
    w_r14_lc = classify_change_warnings(
        ['enter 0x7c', 'ldi:8 0x0,r8', 'addn 0x1,r8', 'addsp 120', 'ld @r15+,r14', 'ret'],
        ['enter 0x78', 'ldi:8 0x0,r14', 'addn 0x1,r14', 'addsp 116', 'ld @r15+,r14', 'ret'],
    )
    if w_r14_lc:
        print('self-test: unit 18 (enter + r14 loop counter) FALSE POSITIVE:', w_r14_lc); return False

    # Unit 19: real offset bug (0x24->0x9) on repurposed `mov r4,r14` after `enter` MUST STILL SCREAM!
    w_r14_bug = classify_change_warnings(
        ['enter 0xc', 'mov r4,r14', 'ldi:8 0x24,r8', 'addn r14,r8', 'ld @r8,r4', 'addsp 8', 'ld @r15+,r14', 'ret'],
        ['enter 0xc', 'mov r4,r14', 'ldi:8 0x9,r8', 'addn r14,r8', 'ld @r8,r4', 'addsp 8', 'ld @r15+,r14', 'ret'],
    )
    if not any('LIKELY OFFSET/CONSTANT BUG' in w for w in w_r14_bug):
        print('self-test: unit 19 (real offset bug on repurposed r14) MISSED:', w_r14_bug); return False

    print('self-test: unit checks PASS (19/19: offset-bug, dropped-call, stack-resize, preloaded-regs, swapped-calls, spilled-call, extra-deref, uniform-delta, cfg-spill, block-reorder, cross-jump, signedness, long-jump, omit-fp-r14, idx-stack-load, aliased-longjmp, enter-r14-param1, enter-r14-loopctr, enter-r14-realbug)')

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
