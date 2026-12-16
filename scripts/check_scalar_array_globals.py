#!/usr/bin/env python3
"""check_scalar_array_globals.py -- HARD gate check for task #41.

Verifies two properties with zero hardcoded allowlists:
  1. Source check: No scalar-declared extern global in globals.h / named_data.h /
     runtime_decls.h is indexed as an array ((&SYM)[i], ((T*)&SYM)[i]) or used
     with pointer arithmetic ((T*)&SYM +/- expr, &SYM +/- expr), preventing
     C out-of-bounds scalar UB and stride-scaling bugs.
  2. Binary-vs-stock CFG check (all standalone functions in stock & candidate):
     - Width match: indexed global load/store width matches stock (catches
       1-byte table read compiled as 4-byte ld, e.g. FUN_1045f4b4/FUN_1045fcaa).
     - Negative-delta stride inflation: catches &uint32_t + byte_off scaling
       index 4x from base-4 (e.g. FUN_10429916/FUN_104357c0/FUN_1052e8bc).
     - Same-base stride inflation: catches candidate stride > stock stride with
       uncovered element gaps (k_accesses_in_window * s_stride < c_stride,
       e.g. FUN_10454246, FUN_1045d3c8, FUN_1045f4b4, FUN_1045fcaa).
"""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
sys.path.insert(0, HERE)
import k10d_headers

# ---------------- Part 1: Source check ----------------

_RE_SCALAR_DECL = re.compile(
    r'^\s*extern\s+(.+?)\s+([A-Za-z_]\w*)\s*;'
)
_RE_IDX = re.compile(
    r'&\s*([A-Za-z_]\w*)(?:\s*/\*[^*]*\*/\s*)?\)\s*\['
)
_RE_PTR_ARITH = re.compile(
    r'(\(\s*[A-Za-z_][\w\s\*]*\)\s*)?&\s*([A-Za-z_]\w*)(?:\s*/\*[^*]*\*/\s*)?\s*([+-])\s*([^;,\)\]]+)'
)


def check_source(root):
    scalars = {}
    for rel in ('cpu/include/globals.h', 'cpu/include/named_data.h', 'gnu-compat/runtime_decls.h'):
        p = os.path.join(root, rel)
        if not os.path.exists(p):
            continue
        with open(p, errors='replace') as f:
            for line in f:
                m = _RE_SCALAR_DECL.match(line)
                if m and '[' not in line and '*' not in m.group(1) and '(' not in line:
                    scalars[m.group(2)] = (m.group(1).strip(), rel)

    issues = []
    for base in ('cpu/src', 'gnu-compat/runtime'):
        bdir = os.path.join(root, base)
        if not os.path.isdir(bdir):
            continue
        for dp, _, fns in os.walk(bdir):
            for fn in sorted(fns):
                if not fn.endswith('.c'):
                    continue
                fp = os.path.join(dp, fn)
                rel = os.path.relpath(fp, root)
                with open(fp, errors='replace') as f:
                    txt = f.read()
                clean = re.sub(r'//.*', '', txt)
                clean = re.sub(r'/\*.*?\*/', '', clean, flags=re.S)
                seen_in_file = set()
                for m in _RE_IDX.finditer(clean):
                    sym = m.group(1)
                    if sym in scalars and ('IDX', sym) not in seen_in_file:
                        seen_in_file.add(('IDX', sym))
                        issues.append(('SRC_IDX', rel, sym, scalars[sym][0], m.group(0).strip()))
                for m in _RE_PTR_ARITH.finditer(clean):
                    cast, sym = m.group(1), m.group(2)
                    if sym not in scalars:
                        continue
                    # Pointer arithmetic on scalar: uncast &SYM +/- expr or pointer-cast (T*)&SYM +/- expr.
                    # Integer-cast address arithmetic like (int)&SYM + off is not pointer arithmetic.
                    if cast is None or '*' in cast:
                        if ('ARITH', sym) not in seen_in_file:
                            seen_in_file.add(('ARITH', sym))
                            issues.append(('SRC_ARITH', rel, sym, scalars[sym][0], m.group(0).strip()[:60]))
    return issues, len(scalars)


# ---------------- Part 2: Binary-vs-stock CFG check ----------------

def _parse_imm(s):
    s = s.strip()
    if s.startswith('#'):
        s = s[1:]
    return int(s, 16) if s.startswith(('0x', '-0x')) else int(s, 10)


def _s32(v):
    v &= 0xffffffff
    return v - 0x100000000 if v >= 0x80000000 else v


def _is_data_addr(v):
    return (0x10000000 <= v < 0x10800000) or (0x80000000 <= v < 0x90000000) or \
           (0x40000000 <= v < 0x50000000) or (0x67000000 <= v < 0x6b000000)


_RE_LDI      = re.compile(r'^ldi:\d+ #(0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,(r\d+)$')
_RE_MOV      = re.compile(r'^mov (r\d+),(r\d+)$')
_RE_MOV_MDL  = re.compile(r'^mov mdl,(r\d+)$')
_RE_ADD_IMM  = re.compile(r'^addn?2? #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$')
_RE_ADD_REG  = re.compile(r'^addn? (r\d+),(r\d+)$')
_RE_LSL_I    = re.compile(r'^lsl2? #(\d+),(r\d+)$')
_RE_MUL_REG  = re.compile(r'^mulu?h? (r\d+),(r\d+)$')
_RE_EXT      = re.compile(r'^(extsb|extub|extsh|extuh) (r\d+)$')
_RE_LD_IND   = re.compile(r'^(ld|lduh|ldub) @(r\d+),(r\d+)$')
_RE_LD_R13   = re.compile(r'^(ld|lduh|ldub) @\(r13,(r\d+)\),(r\d+)$')
_RE_ST_IND   = re.compile(r'^(st|sth|stb) (r\d+),@(r\d+)$')
_RE_ST_R13   = re.compile(r'^(st|sth|stb) (r\d+),@\(r13,(r\d+)\)$')
_RE_JMP_REG  = re.compile(r'^jmp(?::d)? @(r\d+)$')
_RE_DST_REG  = re.compile(r',(r\d+)$')

_WIDTH = {'ld': 4, 'lduh': 2, 'ldub': 1, 'st': 4, 'sth': 2, 'stb': 1}
_IS_ST = {'ld': 0, 'lduh': 0, 'ldub': 0, 'st': 1, 'sth': 1, 'stb': 1}
_STEP_WHITELIST = (1, 2, 3, 4, 6, 8, 12, 16, 20, 24, 32, 48, 64, 80)

TOP = ('TOP',)
BOT = ('BOT',)


def _worker_init(bin_path):
    os.environ['K10D_BIN'] = bin_path
    global frdis
    if 'frdis' in sys.modules:
        del sys.modules['frdis']
    import frdis as _frdis
    frdis = _frdis


def _combine_add(va, vb):
    if va[0] == 'IMM' and vb[0] == 'IMM':
        return ('IMM', (va[1] + vb[1]) & 0xffffffff)
    if va[0] == 'IMM' and _is_data_addr(va[1]):
        if vb[0] == 'IDX':
            return ('PTR', va[1], vb[1], 0)
        return ('PTR', va[1], 1, 0)
    if vb[0] == 'IMM' and _is_data_addr(vb[1]):
        if va[0] == 'IDX':
            return ('PTR', vb[1], va[1], 0)
        return ('PTR', vb[1], 1, 0)
    if va[0] == 'PTR' and vb[0] == 'IMM':
        return ('PTR', va[1], va[2], va[3] + _s32(vb[1]))
    if vb[0] == 'PTR' and va[0] == 'IMM':
        return ('PTR', vb[1], vb[2], vb[3] + _s32(va[1]))
    if va[0] == 'PTR' and vb[0] == 'IDX':
        return ('PTR', va[1], min(va[2], vb[1]), va[3])
    if vb[0] == 'PTR' and va[0] == 'IDX':
        return ('PTR', vb[1], min(vb[2], va[1]), vb[3])
    if va[0] == 'IDX' and vb[0] == 'IDX':
        if va[1] == vb[1]:
            return ('IDX', va[1] * 2)
        return ('IDX', va[1] + vb[1])
    if va[0] == 'IDX' and vb[0] == 'IMM':
        return ('IDX', va[1])
    if vb[0] == 'IDX' and va[0] == 'IMM':
        return ('IDX', vb[1])
    return ('IDX', 1)


def _analyze_func(start, length):
    pc, end = start, start + length
    insns = []
    pc_to_idx = {}
    while pc < end:
        try:
            t, sz = frdis.dis1(pc)
            k, tgt, _, _ = frdis.flow(pc)
        except Exception:
            break
        pc_to_idx[pc] = len(insns)
        insns.append((pc, t, sz, k, tgt))
        pc += max(sz, 2)
    if not insns:
        return []
    n = len(insns)

    # Build CFG blocks
    leaders = {0}
    last_ldi = {}
    i = 0
    while i < n:
        ipc, t, sz, k, tgt = insns[i]
        op = t.split()[0]
        m = _RE_LDI.match(t)
        if m:
            last_ldi[m.group(2)] = _parse_imm(m.group(1)) & 0xffffffff
        has_delay = op.endswith(':d')
        step = 2 if (has_delay and i + 1 < n and k != 'other') else 1
        if k in ('bra', 'bcc', 'jmp', 'ret'):
            if tgt is not None and tgt in pc_to_idx:
                leaders.add(pc_to_idx[tgt])
            if k == 'jmp':
                mj = _RE_JMP_REG.match(t)
                if mj:
                    jt = last_ldi.get(mj.group(1))
                    if jt is not None and jt in pc_to_idx:
                        leaders.add(pc_to_idx[jt])
            if i + step < n:
                leaders.add(i + step)
            last_ldi.clear()
        i += step

    ls = sorted(leaders)
    blk_of = {}
    blocks = []
    for bi, st in enumerate(ls):
        en = ls[bi + 1] if bi + 1 < len(ls) else n
        blocks.append((st, en))
        blk_of[st] = bi

    # Build static CFG edges (preds) so we can extract exact natural loops
    # (excluding early-exit/break blocks physically placed between header and backedge).
    preds = collections.defaultdict(set)
    backedges = []  # (src_bi, hdr_bi)
    for bi, (st, en) in enumerate(blocks):
        term_i = None
        i = st
        while i < en:
            ipc, t, sz, k, tgt = insns[i]
            has_delay = t.split()[0].endswith(':d')
            step = 2 if (has_delay and i + 1 < n and k != 'other') else 1
            if k in ('bra', 'bcc', 'jmp', 'ret'):
                term_i = i
                if k in ('bra', 'bcc') and tgt is not None and tgt in pc_to_idx:
                    tidx = pc_to_idx[tgt]
                    if tidx in blk_of:
                        tbi = blk_of[tidx]
                        preds[tbi].add(bi)
                        if tidx <= i:
                            backedges.append((bi, tbi))
                if k == 'bcc' and i + step < n and (i + step) in blk_of:
                    preds[blk_of[i + step]].add(bi)
                break
            i += step
        if term_i is None and en < n and en in blk_of:
            preds[blk_of[en]].add(bi)

    loop_step_at = {}  # (hdr_bi, reg) -> abs(K)
    block_loop_step = collections.defaultdict(dict)  # bi -> {reg: abs(K)}
    for src_bi, hdr_bi in backedges:
        nat_loop = {hdr_bi, src_bi}
        q = collections.deque([src_bi]) if src_bi != hdr_bi else collections.deque()
        while q:
            cur = q.popleft()
            for pbi in preds[cur]:
                if pbi not in nat_loop:
                    nat_loop.add(pbi)
                    if pbi != hdr_bi:
                        q.append(pbi)
        body_adds = collections.defaultdict(list)
        for lbi in sorted(nat_loop):
            bst, ben = blocks[lbi]
            for qi in range(bst, ben):
                m = _RE_ADD_IMM.match(insns[qi][1])
                if m:
                    imm, dst = abs(_parse_imm(m.group(1))), m.group(2)
                    if imm in _STEP_WHITELIST:
                        body_adds[dst].append(imm)
        for dst, imms in body_adds.items():
            step_val = imms[0] if len(imms) == 1 else (sum(imms) if sum(imms) in _STEP_WHITELIST else min(imms))
            prev = loop_step_at.get((hdr_bi, dst))
            if prev is None or step_val < prev:
                loop_step_at[(hdr_bi, dst)] = step_val
        for lbi in nat_loop:
            for dst in body_adds:
                sv = loop_step_at[(hdr_bi, dst)]
                if dst not in block_loop_step[lbi] or sv < block_loop_step[lbi][dst]:
                    block_loop_step[lbi][dst] = sv

    def _join(sb, dst, src):
        ch = False
        for k in set(dst) | set(src):
            a, b = dst.get(k, TOP), src.get(k, TOP)
            if a == b:
                continue
            if a == TOP:
                dst[k] = b
                ch = True
            elif b == TOP:
                continue
            elif a[0] == 'IMM' and b[0] == 'IMM':
                s = loop_step_at.get((sb, k), 1)
                nv = ('IDX', s)
                if dst.get(k) != nv:
                    dst[k] = nv
                    ch = True
            elif a[0] == 'PTR' and b[0] == 'PTR' and a[1] == b[1]:
                nv = ('PTR', a[1], min(a[2], b[2]), 0)
                if dst.get(k) != nv:
                    dst[k] = nv
                    ch = True
            else:
                s = loop_step_at.get((sb, k))
                nv = ('IDX', s) if s else BOT
                if dst.get(k) != nv:
                    dst[k] = nv
                    ch = True
        return ch

    accesses = {}

    def _step(bi, ipc, t, R):
        op = t.split()[0]
        bstep = block_loop_step[bi]
        for rx, is_r13 in ((_RE_LD_R13, True), (_RE_ST_R13, True), (_RE_LD_IND, False), (_RE_ST_IND, False)):
            m = rx.match(t)
            if m:
                mop = m.group(1)
                w, is_st = _WIDTH[mop], _IS_ST[mop]
                rB = m.group(2) if mop.startswith('ld') else m.group(3)
                vB = R.get(rB, BOT)
                if is_r13:
                    v13 = R.get('r13', BOT)
                    addr = _combine_add(vB, v13)
                else:
                    addr = vB
                if addr[0] == 'PTR' and _is_data_addr(addr[1]):
                    accesses[ipc] = (addr[1], addr[3], w, is_st, addr[2])
                if mop.startswith('ld'):
                    dst = m.group(3)
                    R[dst] = ('IDX', 1)
                return

        m = _RE_LDI.match(t)
        if m:
            R[m.group(2)] = ('IMM', _parse_imm(m.group(1)) & 0xffffffff)
            return
        m = _RE_MOV.match(t)
        if m:
            src, dst = m.group(1), m.group(2)
            R[dst] = R.get(src, ('IDX', 1))
            return
        m = _RE_MOV_MDL.match(t)
        if m:
            R[m.group(1)] = R.get('mdl', ('IDX', 1))
            return
        m = _RE_EXT.match(t)
        if m:
            return
        m = _RE_LSL_I.match(t)
        if m:
            sh = int(m.group(1)) + (16 if t.startswith('lsl2 ') else 0)
            dst = m.group(2)
            cur = R.get(dst, ('IDX', 1))
            if cur[0] == 'IMM':
                R[dst] = ('IMM', (cur[1] << sh) & 0xffffffff)
            elif cur[0] == 'IDX':
                R[dst] = ('IDX', cur[1] * (1 << sh))
            else:
                R[dst] = ('IDX', 1 << sh)
            return
        m = _RE_MUL_REG.match(t)
        if m:
            r1, r2 = m.group(1), m.group(2)
            v1, v2 = R.get(r1, ('IDX', 1)), R.get(r2, ('IDX', 1))
            if v1[0] == 'IMM' and v2[0] == 'IMM':
                R['mdl'] = ('IMM', (v1[1] * v2[1]) & 0xffffffff)
            elif v1[0] == 'IMM' and 0 < v1[1] <= 0x1000:
                s = v2[1] if v2[0] == 'IDX' else 1
                R['mdl'] = ('IDX', s * v1[1])
            elif v2[0] == 'IMM' and 0 < v2[1] <= 0x1000:
                s = v1[1] if v1[0] == 'IDX' else 1
                R['mdl'] = ('IDX', s * v2[1])
            else:
                R['mdl'] = ('IDX', 1)
            return
        m = _RE_ADD_IMM.match(t)
        if m:
            imm, dst = _parse_imm(m.group(1)), m.group(2)
            cur = R.get(dst, ('IDX', 1))
            if cur[0] == 'IMM':
                R[dst] = ('IMM', (cur[1] + imm) & 0xffffffff)
            elif cur[0] == 'PTR':
                R[dst] = ('PTR', cur[1], cur[2], cur[3] + imm)
            else:
                R[dst] = ('IDX', cur[1] if cur[0] == 'IDX' else 1)
            return
        m = _RE_ADD_REG.match(t)
        if m:
            src, dst = m.group(1), m.group(2)
            vs = R.get(src, ('IDX', 1))
            vd = R.get(dst, ('IDX', 1))
            R[dst] = _combine_add(vd, vs)
            return
        if op.startswith(('st', 'b', 'cmp', 'btst', 'nop', 'stm', 'ldm', 'enter', 'leave', 'addsp')):
            return
        m = _RE_DST_REG.search(t)
        if m:
            R[m.group(1)] = ('IDX', 1)

    in_R = [None] * len(blocks)
    in_R[0] = {f'r{r}': ('IDX', 1) for r in range(16)}
    wl = collections.deque([0])
    visits = [0] * len(blocks)
    while wl:
        bi = wl.popleft()
        visits[bi] += 1
        if visits[bi] > 24:
            continue
        R = dict(in_R[bi])
        st, en = blocks[bi]
        succs = []
        i = st
        terminated = False
        while i < en:
            ipc, t, sz, k, tgt = insns[i]
            op = t.split()[0]
            has_delay = op.endswith(':d')
            if k == 'call':
                if has_delay and i + 1 < n:
                    _step(bi, insns[i + 1][0], insns[i + 1][1], R)
                    i += 2
                else:
                    i += 1
                for clob in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'r12', 'r13'):
                    R[clob] = ('IDX', 1)
                continue
            if k in ('bra', 'bcc', 'jmp', 'ret'):
                int_jmp = None
                if k == 'jmp':
                    mj = _RE_JMP_REG.match(t)
                    if mj:
                        rv = R.get(mj.group(1))
                        if rv and rv[0] == 'IMM' and rv[1] in pc_to_idx:
                            int_jmp = rv[1]
                if has_delay and i + 1 < n:
                    _step(bi, insns[i + 1][0], insns[i + 1][1], R)
                    i += 2
                else:
                    i += 1
                if k == 'bcc':
                    if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                        succs.append(blk_of[pc_to_idx[tgt]])
                    if i < n and i in blk_of:
                        succs.append(blk_of[i])
                elif k == 'bra':
                    if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                        succs.append(blk_of[pc_to_idx[tgt]])
                elif k == 'jmp' and int_jmp is not None:
                    if int_jmp in pc_to_idx and pc_to_idx[int_jmp] in blk_of:
                        succs.append(blk_of[pc_to_idx[int_jmp]])
                terminated = True
                break
            _step(bi, ipc, t, R)
            i += 1
        if not terminated and en < n and en in blk_of:
            succs.append(blk_of[en])
        for sb in succs:
            if in_R[sb] is None:
                in_R[sb] = dict(R)
                wl.append(sb)
            elif _join(sb, in_R[sb], R):
                wl.append(sb)

    return sorted(accesses.items())


def _scan_chunk(jobs):
    return {name: _analyze_func(start, length) for name, start, length in jobs}


def _run_parallel(bin_path, jobs, nproc=32):
    chunks = [jobs[i::nproc] for i in range(nproc)]
    chunks = [c for c in chunks if c]
    res = {}
    with mp.Pool(len(chunks), initializer=_worker_init, initargs=(bin_path,)) as pool:
        for part in pool.map(_scan_chunk, chunks):
            res.update(part)
    return res


def check_binary(stock_bin, cand_bin, cand_map, root):
    stock_at = {}
    for nm, va, p in k10d_headers.all_entries():
        stock_at[nm] = (va, os.path.relpath(p, DEFAULT_ROOT))
    with open(stock_bin, 'rb') as f:
        rom = f.read()

    def _is_pad(va):
        off = va - 0x10000000
        if not (0 <= off <= len(rom) - 8):
            return False
        hw0 = struct.unpack('>H', rom[off:off + 2])[0]
        if (hw0 & 0xf000) in (0xe000, 0xf000) and (hw0 & 0x0f00) == 0x0000:
            return True
        if hw0 == 0x9f8c and struct.unpack('>H', rom[off + 6:off + 8])[0] in (0x970c, 0x9f0c):
            return True
        return False

    rs = sorted({va for nm, (va, _) in stock_at.items() if not _is_pad(va)})

    def s_len(va):
        idx = bisect.bisect_right(rs, va)
        return min((rs[idx] - va) if idx < len(rs) else 0x400, 0x4000)

    cand_at = {}
    cand_addrs = []
    with open(cand_map) as f:
        for line in f:
            m = re.match(r'^\s*([0-9A-Fa-f]+)\(ABS\)\s+Addr\.\s+\S+\s+@?_(\S+)', line)
            if m and not m.group(2).startswith('.'):
                va, nm = int(m.group(1), 16), m.group(2)
                cand_at[nm] = va
                cand_addrs.append((va, nm))
    cand_addrs.sort()
    c_len = {
        nm: min((cand_addrs[i + 1][0] if i + 1 < len(cand_addrs) else va + 0x400) - va, 0x4000)
        for i, (va, nm) in enumerate(cand_addrs)
    }

    names = sorted(n for n in stock_at if n in cand_at)
    S = _run_parallel(stock_bin, [(n, stock_at[n][0], s_len(stock_at[n][0])) for n in names])
    C = _run_parallel(cand_bin, [(n, cand_at[n], c_len[n]) for n in names])

    issues = []
    for n in names:
        s_map = collections.defaultdict(lambda: [set(), set(), 0])
        c_map = collections.defaultdict(lambda: [set(), set(), 0])
        for pc, (b, off, w, st, stride) in S[n]:
            s_map[(b + off, st)][0].add(w)
            s_map[(b + off, st)][1].add(stride)
            s_map[(b + off, st)][2] += 1
        for pc, (b, off, w, st, stride) in C[n]:
            c_map[(b + off, st)][0].add(w)
            c_map[(b + off, st)][1].add(stride)
            c_map[(b + off, st)][2] += 1

        rel = stock_at[n][1]
        for key in sorted(set(s_map) & set(c_map)):
            sw, ss, sn = s_map[key]
            cw, cs, cn = c_map[key]
            addr, st = key
            kind = 'ST' if st else 'LD'
            if sw != cw:
                issues.append(('BIN_WIDTH', rel, kind, addr, f'S_w={sorted(sw)}', f'C_w={sorted(cw)}'))
            else:
                ms, mc = max(ss), max(cs)
                if ms >= 2 and mc > ms and mc % ms == 0:
                    k_s = sum(s_map[(a, s)][2] for (a, s) in s_map if s == st and addr <= a < addr + ms)
                    k_c = sum(c_map[(a, s)][2] for (a, s) in c_map if s == st and addr <= a < addr + mc)
                    if k_c * ms < k_s * mc:
                        issues.append(('BIN_STRIDE', rel, kind, addr, f'S_stride={ms} (k={k_s})', f'C_stride={mc} (k={k_c})'))

        for (c_addr, st), (cw, cs, cn) in sorted(c_map.items()):
            w = max(cw)
            mc = max(cs)
            if w > 1 and mc == w * w and (c_addr + w, st) in s_map and (c_addr, st) not in s_map:
                sw, ss, sn = s_map[(c_addr + w, st)]
                if w in sw and max(ss) == w:
                    kind = 'ST' if st else 'LD'
                    issues.append(('BIN_NEG_DELTA_STRIDE', rel, kind, c_addr, f'S@+0x{w:x}={max(ss)}', f'C_stride={mc}'))

    return issues, len(names)


def main():
    ap = argparse.ArgumentParser(description='Check scalar-declared globals indexed as arrays (source + binary-vs-stock).')
    ap.add_argument('--cand', required=True, help='Candidate firmware .BIN')
    ap.add_argument('--map', required=True, help='Candidate .map (elf_to_etr_map.py output)')
    ap.add_argument('--stock', default=DEFAULT_STOCK, help='Stock FWDC162B.BIN')
    ap.add_argument('--root', default=DEFAULT_ROOT, help='Repository root for source check')
    args = ap.parse_args()

    src_issues, n_scalars = check_source(args.root)
    bin_issues, n_funcs = check_binary(args.stock, args.cand, args.map, args.root)

    if src_issues or bin_issues:
        print(f'FAIL: check_scalar_array_globals: {len(src_issues)} source issue(s) (vs {n_scalars} scalar externs), '
              f'{len(bin_issues)} binary-vs-stock issue(s) (across {n_funcs} functions)')
        for kind, rel, sym, ty, snip in src_issues[:30]:
            print(f'  [{kind}] {rel}: {sym} ({ty}): {snip}')
        if len(src_issues) > 30:
            print(f'  ... ({len(src_issues) - 30} more source issues)')
        for kind, rel, op, addr, s_info, c_info in bin_issues[:30]:
            print(f'  [{kind}] {rel}: {op} 0x{addr:08x} ({s_info} vs {c_info})')
        if len(bin_issues) > 30:
            print(f'  ... ({len(bin_issues) - 30} more binary issues)')
        sys.exit(1)

    print(f'PASS: check_scalar_array_globals: 0 source scalar-array/ptr-arith issues '
          f'(checked {n_scalars} scalar externs), 0 binary-vs-stock width/stride bugs '
          f'(across {n_funcs} functions)')
    sys.exit(0)


if __name__ == '__main__':
    main()
