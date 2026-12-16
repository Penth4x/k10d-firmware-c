#!/usr/bin/env python3
"""check_call_deref.py -- HARD gate check for dropped/extra dereferences in call arguments (task #36).

Compares FR30 machine code of stock FWDC162B.BIN against the candidate image across all C
functions using 100%-block-coverage intraprocedural CFG dataflow (including internal long
`ldi:32; jmp @rN` edges, stack-slot spill resolution, accurate `r14` FP vs GPR tracking, and
delay-slot semantics).

Detects four high-precision dereference-mismatch classes per matched (caller, callee, arg):
  1. GLOBAL_DROPPED_DEREF / GLOBAL_EXTRA_DEREF : *DAT_A vs &DAT_A (within +-3 bytes)
  2. FIELD_DROPPED_DEREF  / FIELD_EXTRA_DEREF  : *(base + off) vs (base + off) (0 < off < 0x2000)
  3. ZERO_DROPPED_DEREF   / ZERO_EXTRA_DEREF   : *X vs X on direct & indirect vtable calls
  4. DEREF_VS_PARAM                            : stock passes DEREF_FIELD/DEREF_IDX/DEREF_ABS
                                                 while candidate passes raw PARAM_k (direct calls)

Usage: check_call_deref.py --cand IMAGE --map MAP [--stock STOCK]
"""
import argparse, collections, glob, multiprocessing as mp, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE
import k10d_headers

DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')

def _parse_imm(s):
    s = s.strip()
    if s.startswith('#'): s = s[1:]
    return int(s, 16) if s.startswith(('0x', '-0x')) else int(s, 10)

def _s32(v):
    v &= 0xffffffff
    return v - 0x100000000 if v >= 0x80000000 else v

def _is_abs_addr(v):
    return (0x80000000 <= v < 0x90000000) or (0x6a000000 <= v < 0x6a100000) or (0x10000000 <= v < 0x11000000)

_RE_LDI      = re.compile(r'^ldi:\d+ #(0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,(r\d+)$')
_RE_MOV      = re.compile(r'^mov (r\d+),(r\d+)$')
_RE_ADD_IMM  = re.compile(r'^addn?2? #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$')
_RE_ADD_REG  = re.compile(r'^addn? (r\d+),(r\d+)$')
_RE_SUB_REG  = re.compile(r'^subn? (r\d+),(r\d+)$')
_RE_LD_IND   = re.compile(r'^(ld|lduh|ldub) @(r\d+),(r\d+)$')
_RE_LD_R13   = re.compile(r'^(ld|lduh|ldub) @\(r13,(r\d+)\),(r\d+)$')
_RE_LD_FP    = re.compile(r'^(ld|lduh|ldub) @\((r14|r15),(-?(?:0x[0-9a-f]+|\d+))\),(r\d+)$')
_RE_ST_FP    = re.compile(r'^(st|sth|stb) (r\d+),@\((r14|r15),(-?(?:0x[0-9a-f]+|\d+))\)$')
_RE_ST_IND   = re.compile(r'^(st|sth|stb) (r\d+),@(r\d+)$')
_RE_ST_R13   = re.compile(r'^(st|sth|stb) (r\d+),@\(r13,(r\d+)\)$')
_RE_EXT      = re.compile(r'^ext[su][bh] (r\d+)$')
_RE_CALL_DIR = re.compile(r'^call(?::d)? (?:0x)?([0-9a-f]+)')
_RE_CALL_REG = re.compile(r'^call(?::d)? @(r\d+)$')
_RE_JMP_REG  = re.compile(r'^jmp(?::d)? @(r\d+)$')
_RE_DST_REG  = re.compile(r',(r\d+)$')

TOP = ('TOP',)
BOT = ('BOT',)

def _width_of(op):
    if op in ('ldub', 'stb'): return 1
    if op in ('lduh', 'sth'): return 2
    return 4

def _depth(v):
    if not isinstance(v, tuple): return 0
    if v[0] in ('DEREF_ABS', 'DEREF_STK'): return 1
    if v[0] in ('DEREF_FIELD', 'DEREF_IDX'): return 1 + _depth(v[1])
    if v[0] == 'PTR_ADD': return _depth(v[1])
    return 0

def _add_val(v, k):
    if k == 0:
        return v if v is not None else BOT
    if v is None or v == TOP or v == BOT:
        return ('PTR_ADD', ('UNK',), k)
    tag = v[0]
    if tag == 'IMM':
        return ('IMM', (v[1] + k) & 0xffffffff)
    if tag == 'STK':
        return ('STK', v[1], v[2] + k)
    if tag == 'PTR_ADD':
        nk = v[2] + k
        return v[1] if nk == 0 else ('PTR_ADD', v[1], nk)
    if _depth(v) >= 3:
        return ('PTR_ADD', ('UNK',), k)
    return ('PTR_ADD', v, k)

def _deref_val(base, off, w, rB, slots):
    if rB == 'r15':
        if off is not None:
            sv = slots.get(('r15', off))
            if sv is not None and sv != TOP and sv != BOT and w == 4:
                return sv
            return ('DEREF_STK', 'r15', off, w)
        return ('DEREF_STK', 'r15', None, w)
    if base is None or base == TOP or base == BOT:
        base = ('REG', rB)
    tag = base[0]
    if tag == 'STK':
        tot = base[2] + (off or 0) if off is not None else None
        if tot is not None and w == 4:
            sv = slots.get((base[1], tot))
            if sv is not None and sv != TOP and sv != BOT:
                return sv
        return ('DEREF_STK', base[1], tot, w)
    if tag == 'IMM':
        if off is not None:
            return ('DEREF_ABS', (base[1] + off) & 0xffffffff, w)
        return ('DEREF_IDX', base, w)
    if tag == 'PTR_ADD':
        if off is not None:
            if _depth(base[1]) >= 3: return ('DEREF_FIELD', ('UNK',), base[2] + off, w)
            return ('DEREF_FIELD', base[1], base[2] + off, w)
        return ('DEREF_IDX', base[1], w)
    if _depth(base) >= 3:
        return ('DEREF_FIELD', ('UNK',), off, w) if off is not None else ('DEREF_IDX', ('UNK',), w)
    if off is not None:
        return ('DEREF_FIELD', base, off, w)
    return ('DEREF_IDX', base, w)

def _reg_val(R, r):
    if r == 'r15':
        return ('STK', 'r15', 0)
    return R.get(r, ('REG', r))

def _step_insn(t, R, slots):
    op = t.split()[0]
    if op == 'enter':
        R['r14'] = ('STK', 'r14', 0)
        for k in [k for k in slots if k[0] in ('r14', 'r15')]:
            del slots[k]
        return
    if op == 'leave':
        R.pop('r14', None)
        return
    m = _RE_LDI.match(t)
    if m:
        R[m.group(2)] = ('IMM', _parse_imm(m.group(1)) & 0xffffffff)
        return
    m = _RE_MOV.match(t)
    if m:
        src, dst = m.group(1), m.group(2)
        R[dst] = _reg_val(R, src)
        return
    m = _RE_ADD_IMM.match(t)
    if m:
        imm, dst = _parse_imm(m.group(1)), m.group(2)
        if dst == 'r15':
            for k in [k for k in slots if k[0] == 'r15']:
                del slots[k]
            return
        R[dst] = _add_val(_reg_val(R, dst), imm)
        return
    m = _RE_ADD_REG.match(t)
    if m:
        src, dst = m.group(1), m.group(2)
        vs = _reg_val(R, src)
        vd = _reg_val(R, dst)
        if vs[0] == 'IMM':
            R[dst] = _add_val(vd, _s32(vs[1]))
        elif vd[0] == 'IMM':
            R[dst] = _add_val(vs, _s32(vd[1]))
        else:
            R[dst] = BOT
        return
    m = _RE_SUB_REG.match(t)
    if m:
        src, dst = m.group(1), m.group(2)
        vs = _reg_val(R, src)
        vd = _reg_val(R, dst)
        if vs[0] == 'IMM':
            R[dst] = _add_val(vd, -_s32(vs[1]))
        else:
            R[dst] = BOT
        return
    m = _RE_LD_IND.match(t)
    if m:
        lop, rB, dst = m.group(1), m.group(2), m.group(3)
        R[dst] = _deref_val(_reg_val(R, rB), 0, _width_of(lop), rB, slots)
        return
    m = _RE_LD_R13.match(t)
    if m:
        lop, rB, dst = m.group(1), m.group(2), m.group(3)
        w = _width_of(lop)
        v13 = R.get('r13')
        vB  = _reg_val(R, rB)
        if v13 and v13[0] == 'IMM' and not (vB and vB[0] == 'IMM'):
            R[dst] = _deref_val(vB, _s32(v13[1]), w, rB, slots)
        elif vB and vB[0] == 'IMM' and not (v13 and v13[0] == 'IMM'):
            R[dst] = _deref_val(v13, _s32(vB[1]), w, 'r13', slots)
        elif v13 and v13[0] == 'IMM' and vB and vB[0] == 'IMM':
            R[dst] = ('DEREF_ABS', (v13[1] + vB[1]) & 0xffffffff, w)
        else:
            R[dst] = _deref_val(vB, None, w, rB, slots)
        return
    m = _RE_LD_FP.match(t)
    if m:
        lop, rB, disp_s, dst = m.group(1), m.group(2), m.group(3), m.group(4)
        base = ('STK', rB, 0) if (rB == 'r15' or (R.get('r14') and R['r14'][0] == 'STK')) else _reg_val(R, rB)
        R[dst] = _deref_val(base, _parse_imm(disp_s), _width_of(lop), rB, slots)
        return
    m = _RE_ST_FP.match(t)
    if m:
        sop, rS, rB, disp_s = m.group(1), m.group(2), m.group(3), m.group(4)
        off = _parse_imm(disp_s)
        slots[(rB, off)] = R.get(rS, BOT) if sop == 'st' else BOT
        return
    m = _RE_ST_IND.match(t)
    if m:
        sop, rS, rB = m.group(1), m.group(2), m.group(3)
        bv = _reg_val(R, rB)
        if bv and bv[0] == 'STK':
            slots[(bv[1], bv[2])] = R.get(rS, BOT) if sop == 'st' else BOT
        return
    m = _RE_ST_R13.match(t)
    if m:
        sop, rS, rB = m.group(1), m.group(2), m.group(3)
        r13v = R.get('r13')
        off = _s32(r13v[1]) if (r13v and r13v[0] == 'IMM') else None
        bv = _reg_val(R, rB)
        if bv and bv[0] == 'STK' and off is not None:
            slots[(bv[1], bv[2] + off)] = R.get(rS, BOT) if sop == 'st' else BOT
        return
    if _RE_EXT.match(t):
        return
    if op == 'addsp':
        for k in [k for k in slots if k[0] == 'r15']:
            del slots[k]
        return
    if op in ('st', 'sth', 'stb', 'stm0', 'stm1', 'cmp', 'cmp2', 'btst', 'nop', 'ldm0', 'ldm1'):
        return
    m = _RE_DST_REG.search(t)
    if m and not op.startswith(('st', 'b', 'cmp')):
        R[m.group(1)] = BOT

def _join_map(dst, src):
    changed = False
    for k in set(dst) | set(src):
        a = dst.get(k, TOP)
        b = src.get(k, TOP)
        if a == b: continue
        if a == TOP:
            dst[k] = b; changed = True
        elif b == TOP:
            continue
        else:
            if dst.get(k) != BOT:
                dst[k] = BOT; changed = True
    return changed

def _worker_init(bin_path):
    os.environ['K10D_BIN'] = bin_path
    global frdis, _BIN_BYTES
    if 'frdis' in sys.modules:
        del sys.modules['frdis']
    import frdis as _frdis
    frdis = _frdis
    _BIN_BYTES = open(bin_path, 'rb').read()

def _resolve_veneer(a):
    if a is None or not (0x10000000 <= a < 0x11000000):
        return a
    o = a - 0x10000000
    b = _BIN_BYTES[o:o+8]
    if len(b) == 8 and b[0:2] == b'\x9f\x8c' and b[6:8] == b'\x97\x0c':
        return struct.unpack('>I', b[2:6])[0]
    return a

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

    in_R = [None] * len(blocks)
    in_S = [None] * len(blocks)
    in_R[0] = {'r4': ('PARAM', 0), 'r5': ('PARAM', 1), 'r6': ('PARAM', 2), 'r7': ('PARAM', 3)}
    in_S[0] = {}

    prologue_R = {}
    prologue_S = {}
    visits = [0] * len(blocks)
    calls_by_pc = {}

    def run_wl(seed_blocks):
        wl = collections.deque(seed_blocks)
        while wl:
            bi = wl.popleft()
            if visits[bi] > 8: continue
            visits[bi] += 1
            R = dict(in_R[bi])
            slots = dict(in_S[bi])
            st, en = blocks[bi]
            i = st
            succs = []
            terminated = False
            while i < en:
                ipc, t, sz, k, tgt = insns[i]
                op = t.split()[0]
                has_delay = op.endswith(':d')
                is_call = (k == 'call') or op.startswith('call')
                is_tail_jmp = False
                call_tgt = None
                ind_slot = None
                int_jmp_tgt = None

                if is_call:
                    if tgt is not None and 0x10000000 <= tgt < 0x20000000:
                        call_tgt = _resolve_veneer(tgt)
                    else:
                        m = _RE_CALL_DIR.match(t)
                        if m:
                            call_tgt = _resolve_veneer(int(m.group(1), 16))
                        else:
                            m = _RE_CALL_REG.match(t)
                            if m:
                                rv = R.get(m.group(1))
                                if rv and rv[0] == 'IMM' and 0x10000000 <= rv[1] < 0x20000000:
                                    call_tgt = _resolve_veneer(rv[1])
                                elif rv and rv[0] == 'DEREF_FIELD':
                                    ind_slot = rv[2]
                elif op.startswith('jmp'):
                    m = _RE_JMP_REG.match(t)
                    if m:
                        rv = R.get(m.group(1))
                        if rv and rv[0] == 'IMM':
                            if rv[1] in pc_to_idx:
                                int_jmp_tgt = rv[1]
                            elif 0x10000000 <= rv[1] < 0x20000000 and not (start <= rv[1] < end):
                                is_tail_jmp = True
                                call_tgt = _resolve_veneer(rv[1])
                elif k == 'bra' and tgt is not None and not (start <= tgt < end) and 0x10000000 <= tgt < 0x20000000:
                    is_tail_jmp = True
                    call_tgt = _resolve_veneer(tgt)

                if is_call or is_tail_jmp:
                    if has_delay and i + 1 < n:
                        _step_insn(insns[i + 1][1], R, slots)
                    reg_args = tuple(R.get(f'r{4+ri}') for ri in range(4))
                    stk_args = tuple(slots.get(('r15', 4 * si)) for si in range(4))
                    calls_by_pc[ipc] = (call_tgt, ind_slot, reg_args + stk_args)
                    i += 2 if has_delay else 1
                    if is_call:
                        for rk in ('r0','r1','r2','r3','r5','r6','r7','r12','r13'):
                            R[rk] = BOT
                        R['r4'] = ('RET', ipc)
                    else:
                        terminated = True
                        break
                    continue

                if k in ('bra', 'bcc', 'jmp', 'ret'):
                    if has_delay and i + 1 < n:
                        _step_insn(insns[i + 1][1], R, slots)
                        i += 2
                    else:
                        i += 1
                    if bi == 0 and not prologue_R:
                        for rk in ('r8', 'r9', 'r10', 'r11', 'r14'):
                            if rk in R: prologue_R[rk] = R[rk]
                        prologue_S.update(slots)
                    if k == 'bcc':
                        if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                            succs.append(blk_of[pc_to_idx[tgt]])
                        if i < n and i in blk_of:
                            succs.append(blk_of[i])
                    elif k == 'bra':
                        if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                            succs.append(blk_of[pc_to_idx[tgt]])
                    elif k == 'jmp' and int_jmp_tgt is not None:
                        if int_jmp_tgt in pc_to_idx and pc_to_idx[int_jmp_tgt] in blk_of:
                            succs.append(blk_of[pc_to_idx[int_jmp_tgt]])
                    terminated = True
                    break

                _step_insn(t, R, slots)
                i += 1

            if bi == 0 and not prologue_R:
                for rk in ('r8', 'r9', 'r10', 'r11', 'r14'):
                    if rk in R: prologue_R[rk] = R[rk]
                prologue_S.update(slots)

            if not terminated and en < n and en in blk_of:
                succs.append(blk_of[en])

            for sb in succs:
                if in_R[sb] is None:
                    in_R[sb] = dict(R)
                    in_S[sb] = dict(slots)
                    wl.append(sb)
                else:
                    c1 = _join_map(in_R[sb], R)
                    c2 = _join_map(in_S[sb], slots)
                    if c1 or c2:
                        wl.append(sb)

    run_wl([0])
    for bi in range(len(blocks)):
        if in_R[bi] is None:
            in_R[bi] = dict(prologue_R)
            in_S[bi] = dict(prologue_S)
            run_wl([bi])

    return [(ipc, v[0], v[1], v[2]) for ipc, v in sorted(calls_by_pc.items())]

def _scan_chunk(jobs):
    return {name: _analyze_func(start, length) for name, start, length in jobs}

def _run_parallel(bin_path, jobs, nproc=None):
    if nproc is None:
        nproc = min(32, os.cpu_count() or 8)
    chunks = [jobs[i::nproc] for i in range(nproc)]
    chunks = [c for c in chunks if c]
    res = {}
    with mp.Pool(len(chunks), initializer=_worker_init, initargs=(bin_path,)) as pool:
        for part in pool.map(_scan_chunk, chunks):
            res.update(part)
    return res

def _callee_info_batch(stock_bin, vas):
    _worker_init(stock_bin)
    out = {}
    for va in vas:
        mask = 0
        for ri in range(4):
            rname = f'r{4+ri}'
            rpat = re.compile(r'\b' + rname + r'\b')
            pc, res = va, False
            for _ in range(64):
                try:
                    t, L = frdis.dis1(pc)
                    k = frdis.flow(pc)[0]
                except Exception:
                    break
                ops = t.split(None, 1)[1] if ' ' in t else ''
                parts = [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []
                srcs, dst = (parts[:-1], parts[-1]) if len(parts) > 1 else (parts, None)
                if t.startswith('int '):
                    res = True; break
                if any(rpat.search(x) for x in srcs) or (dst and '@' in dst and rpat.search(dst)):
                    res = True; break
                if dst and dst == rname and t.startswith(('cmp', 'btst', 'and', 'or', 'eor', 'add', 'sub', 'lsl', 'lsr', 'asr', 'mul')):
                    res = True; break
                if dst and dst == rname and not t.startswith(('st ', 'sth ', 'stb ', 'cmp', 'btst')):
                    break
                if k != 'other':
                    if t.split(None, 1)[0].endswith(':d'):
                        try:
                            t2, _ = frdis.dis1(pc + L)
                        except Exception:
                            break
                        ops2 = t2.split(None, 1)[1] if ' ' in t2 else ''
                        p2 = [x.strip() for x in re.split(r',(?![^()]*\))', ops2)] if ops2 else []
                        s2, d2 = (p2[:-1], p2[-1]) if len(p2) > 1 else (p2, None)
                        if any(rpat.search(x) for x in s2) or (d2 and '@' in d2 and rpat.search(d2)) \
                                or (d2 and d2 == rname and t2.startswith(('cmp', 'btst', 'and', 'or', 'eor', 'add', 'sub', 'lsl', 'lsr', 'asr', 'mul'))):
                            res = True
                    break
                pc += max(L, 2)
            if res: mask |= (1 << ri)
        pc, r13, pushed, entered, need = va, None, 0, False, 0
        for _ in range(0x200):
            try: t, sz = frdis.dis1(pc)
            except Exception: break
            if not entered:
                if re.match(r'st (r\d+|sr1|rp),@-r15$', t): pushed += 4
                m = re.match(r'stm[01] \((0x[0-9a-f]+)\)$', t)
                if m: pushed += 4 * bin(int(m.group(1), 16)).count('1')
                if t.startswith('enter'): entered = True
            else:
                base = 4 + pushed
                m = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r13$', t)
                if m: r13 = int(m.group(1), 16)
                m = re.match(r'ld(ub|uh)? @\(r14,(\d+)\),', t)
                off = int(m.group(2)) if m else (r13 if re.match(r'ld(ub|uh)? @\(r13,r14\),', t) and r13 is not None and r13 < 0x80 else None)
                if off is not None and off >= base: need = max(need, (off - base) // 4 + 1)
            if t in ('ret', 'reti', 'ret:d'): break
            pc += max(sz, 2)
        out[va] = (mask, min(need, 4))
    return out

def _load_arity():
    arity = {}
    fp = os.path.join(ROOT, TREE, 'include', 'funcs.h')
    if not os.path.exists(fp):
        return arity
    for line in open(fp, errors='replace'):
        m = re.match(r'^[^/]*?\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*;', line.strip())
        if not m: continue
        nm, args = m.group(1), m.group(2).strip()
        if not args or args == 'void':
            arity[nm] = 0
        else:
            depth = 0; n = 1
            for ch in args:
                if ch == '(': depth += 1
                elif ch == ')': depth -= 1
                elif ch == ',' and depth == 0: n += 1
            arity[nm] = n
    return arity

def _unwrap_ptr(v):
    if isinstance(v, tuple) and v[0] == 'DEREF_FIELD' and v[2] == 0:
        return v[1]
    return None

def _is_meaningful_base(x):
    return isinstance(x, tuple) and x[0] in ('PARAM', 'DEREF_ABS', 'DEREF_FIELD', 'RET')

def _base_sig(v):
    if not isinstance(v, tuple): return None
    t = v[0]
    if t == 'PARAM': return ('PARAM', v[1])
    if t == 'RET': return ('RET',)
    if t == 'IMM': return ('IMM', v[1])
    if t == 'DEREF_ABS': return ('DEREF_ABS', v[1])
    if t == 'DEREF_FIELD':
        sub = _base_sig(v[1])
        return None if sub is None else ('DEREF_FIELD', sub, v[2])
    if t == 'PTR_ADD':
        sub = _base_sig(v[1])
        return None if sub is None else ('PTR_ADD', sub, v[2])
    return None

def _arg_label(idx):
    return f'r{4+idx}' if idx < 4 else f'stk{idx-4}'

def _is_deref(v):
    return isinstance(v, tuple) and v[0] in ('DEREF_FIELD', 'DEREF_IDX', 'DEREF_ABS')

def compare_arg_lists(path, caller, cname, idx, s_vals, c_vals, findings, is_direct):
    # 1. GLOBAL ABS vs DEREF_ABS (within +-3 bytes)
    s_abs = collections.Counter(v[1] for v in s_vals if v[0] == 'IMM' and _is_abs_addr(v[1]))
    c_abs = collections.Counter(v[1] for v in c_vals if v[0] == 'IMM' and _is_abs_addr(v[1]))
    s_dabs = collections.Counter(v[1] for v in s_vals if v[0] == 'DEREF_ABS' and _is_abs_addr(v[1]))
    c_dabs = collections.Counter(v[1] for v in c_vals if v[0] == 'DEREF_ABS' and _is_abs_addr(v[1]))

    for sa, scnt in sorted(s_dabs.items()):
        if scnt > c_dabs.get(sa, 0):
            for ca, ccnt in sorted(c_abs.items()):
                if abs(sa - ca) <= 3 and ccnt > s_abs.get(ca, 0):
                    findings.append(('GLOBAL_DROPPED_DEREF', path, cname, idx,
                        f'stock *0x{sa:08x}({scnt}) vs cand &0x{ca:08x}({ccnt})'))
                    break
    for sa, scnt in sorted(s_abs.items()):
        if scnt > c_abs.get(sa, 0):
            for ca, ccnt in sorted(c_dabs.items()):
                if abs(sa - ca) <= 3 and ccnt > s_dabs.get(ca, 0):
                    findings.append(('GLOBAL_EXTRA_DEREF', path, cname, idx,
                        f'stock &0x{sa:08x}({scnt}) vs cand *0x{ca:08x}({ccnt})'))
                    break

    # 2. FIELD PTR_ADD(off) vs DEREF_FIELD(off) for 0 < off < 0x2000
    s_foff = collections.Counter(v[2] for v in s_vals if v[0] == 'PTR_ADD' and 0 < v[2] < 0x2000)
    c_foff = collections.Counter(v[2] for v in c_vals if v[0] == 'PTR_ADD' and 0 < v[2] < 0x2000)
    s_df   = collections.Counter(v[2] for v in s_vals if v[0] == 'DEREF_FIELD' and 0 < v[2] < 0x2000)
    c_df   = collections.Counter(v[2] for v in c_vals if v[0] == 'DEREF_FIELD' and 0 < v[2] < 0x2000)

    for off in sorted(set(s_df) & set(c_foff)):
        if s_df[off] > c_df.get(off, 0) and c_foff[off] > s_foff.get(off, 0):
            findings.append(('FIELD_DROPPED_DEREF', path, cname, idx,
                f'stock *(base+0x{off:x})[{s_df[off]}v{c_df.get(off,0)}] vs cand (base+0x{off:x})[{c_foff[off]}v{s_foff.get(off,0)}]'))
    for off in sorted(set(s_foff) & set(c_df)):
        if s_foff[off] > c_foff.get(off, 0) and c_df[off] > s_df.get(off, 0):
            findings.append(('FIELD_EXTRA_DEREF', path, cname, idx,
                f'stock (base+0x{off:x})[{s_foff[off]}v{c_foff.get(off,0)}] vs cand *(base+0x{off:x})[{c_df[off]}v{s_df.get(off,0)}]'))

    # 3. ZERO-OFFSET DEREF (*X vs X) on direct and indirect vtable calls
    s_base = collections.Counter(_base_sig(v) for v in s_vals if _is_meaningful_base(v))
    c_base = collections.Counter(_base_sig(v) for v in c_vals if _is_meaningful_base(v))
    s_d0 = collections.Counter(_base_sig(_unwrap_ptr(v)) for v in s_vals if _is_meaningful_base(_unwrap_ptr(v)))
    c_d0 = collections.Counter(_base_sig(_unwrap_ptr(v)) for v in c_vals if _is_meaningful_base(_unwrap_ptr(v)))
    s_base.pop(None, None); c_base.pop(None, None); s_d0.pop(None, None); c_d0.pop(None, None)

    zero_hit = False
    for b in sorted(set(s_d0) & set(c_base), key=str):
        if s_d0[b] > c_d0.get(b, 0) and c_base[b] > s_base.get(b, 0):
            findings.append(('ZERO_DROPPED_DEREF', path, cname, idx,
                f'stock *({b})[{s_d0[b]}v{c_d0.get(b,0)}] vs cand ({b})[{c_base[b]}v{s_base.get(b,0)}]'))
            zero_hit = True
    for b in sorted(set(s_base) & set(c_d0), key=str):
        if s_base[b] > c_base.get(b, 0) and c_d0[b] > s_d0.get(b, 0):
            findings.append(('ZERO_EXTRA_DEREF', path, cname, idx,
                f'stock ({b})[{s_base[b]}v{c_base.get(b,0)}] vs cand *({b})[{c_d0[b]}v{s_d0.get(b,0)}]'))
            zero_hit = True

    # 4. Direct calls: stock passes memory DEREF while candidate passes raw PARAM_k (or vice versa)
    if is_direct and not zero_hit:
        sd = sum(1 for v in s_vals if _is_deref(v))
        cd = sum(1 for v in c_vals if _is_deref(v))
        sp = sum(1 for v in s_vals if v[0] == 'PARAM')
        cp = sum(1 for v in c_vals if v[0] == 'PARAM')
        if sd > cd and cp > sp:
            findings.append(('DEREF_VS_PARAM', path, cname, idx,
                f'stock deref[{sd}v{cd}] vs cand param[{cp}v{sp}] (S={s_vals[0]} C={c_vals[0]})'))
        elif cd > sd and sp > cp:
            findings.append(('PARAM_VS_DEREF', path, cname, idx,
                f'stock param[{sp}v{cp}] vs cand deref[{cd}v{sd}] (S={s_vals[0]} C={c_vals[0]})'))

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--cand', default=os.path.join(ROOT, TREE, 'out', 'candidate_FWDC162B.BIN'))
    ap.add_argument('--map',  default=os.path.join(ROOT, TREE, 'out', 'firmware.map'))
    ap.add_argument('--stock', default=DEFAULT_STOCK)
    args = ap.parse_args()

    arity = _load_arity()
    stock_at = {}
    for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]{8})', open(f, errors='replace').readline())
        if m: stock_at[m.group(1)] = (int(m.group(2), 16), os.path.relpath(f, ROOT))

    name_to_stock = {n: v[0] for n, v in stock_at.items()}
    for nm, va, _p in k10d_headers.all_entries():
        name_to_stock.setdefault(nm, va)
    lp = os.path.join(HERE, 'data', 'lib911_in_stock.tsv')
    if os.path.exists(lp):
        for line in open(lp):
            if line.startswith('#') or '\t' not in line: continue
            va_s, sym_ = line.split('\t')[:2]
            sym_ = sym_.strip()
            if sym_.startswith('_') and not sym_.startswith('__'):
                name_to_stock.setdefault(sym_[1:], int(va_s, 16))
    fp = os.path.join(HERE, 'data', 'stock_functions.tsv')
    if os.path.exists(fp):
        for line in open(fp):
            if line.startswith('#'): continue
            parts = line.rstrip('\n').split('\t')
            if len(parts) >= 4 and parts[3]:
                name_to_stock.setdefault(parts[3], int(parts[0], 16))

    cand_at = {}
    for line in open(args.map, errors='replace'):
        m = re.match(r'\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+@?_(\w+)$', line.rstrip())
        if m: cand_at[m.group(2)] = int(m.group(1), 16)

    back = {}
    for nm, cva in cand_at.items():
        sva = name_to_stock.get(nm)
        if sva is None:
            mm = re.match(r'(?:FUN|thunk_FUN|isr_stub)_([0-9a-fA-F]{8})$', nm)
            if mm: sva = int(mm.group(1), 16)
        if sva is not None:
            back[cva] = sva

    # Prefer funcs.h canonical name for VA so arity lookup matches (e.g., eventflag_clr_flg vs clr_flg_obj)
    sname = {}
    for nm, va in name_to_stock.items():
        if nm in arity: sname[va] = nm
    for nm, va in name_to_stock.items():
        sname.setdefault(va, nm)

    names = sorted(n for n in stock_at if n in cand_at)
    if not names:
        print(f"check_call_deref: FAIL: 0 matched functions (bad/missing map {args.map})", file=sys.stderr)
        return 1
    def extents(addrs):
        srt = sorted(set(addrs.values()))
        nxt = {x: y for x, y in zip(srt, srt[1:])}
        return {n: min(nxt.get(v, v + 0x800) - v, 0x2000) for n, v in addrs.items()}

    s_len = extents({n: v[0] for n, v in stock_at.items()})
    c_len = extents(cand_at)

    S = _run_parallel(args.stock, [(n, stock_at[n][0], s_len[n]) for n in names])
    C = _run_parallel(args.cand,  [(n, cand_at[n], c_len[n]) for n in names])

    all_targets = {tgt for n in names for _, tgt, _, _ in S[n] if tgt is not None}
    cinfo = _callee_info_batch(args.stock, sorted(all_targets))

    findings = []
    for n in names:
        path = stock_at[n][1]
        s_by_t = collections.defaultdict(list)
        c_by_t = collections.defaultdict(list)
        s_ind_all = []
        c_ind_all = []
        for ipc, tgt, ind_slot, a in S[n]:
            if tgt is not None:
                s_by_t[tgt].append(a)
            else:
                s_by_t[('IND', ind_slot)].append(a)
                s_ind_all.append(a)
        for ipc, tgt, ind_slot, a in C[n]:
            if tgt is not None:
                c_by_t[back.get(tgt, tgt)].append(a)
            else:
                c_by_t[('IND', ind_slot)].append(a)
                c_ind_all.append(a)

        matched_ind = False
        for key in sorted(set(s_by_t) & set(c_by_t), key=str):
            if isinstance(key, int):
                rmask, nstk = cinfo.get(key, (0, 0))
                cname = sname.get(key, f'0x{key:08x}')
                na = arity.get(cname, 8)
                idxs = [ri for ri in range(min(4, na)) if (rmask & (1 << ri))] + [4 + si for si in range(nstk)]
                is_direct = True
            else:
                matched_ind = True
                cname = f'INDIRECT(slot={key[1]})'
                idxs = [0, 1, 2, 3]
                is_direct = False
            for idx in idxs:
                s_vals = [a[idx] for a in s_by_t[key] if a[idx] is not None and a[idx] != BOT]
                c_vals = [a[idx] for a in c_by_t[key] if a[idx] is not None and a[idx] != BOT]
                if not s_vals or not c_vals: continue
                compare_arg_lists(path, n, cname, idx, s_vals, c_vals, findings, is_direct=is_direct)

        if not matched_ind and s_ind_all and c_ind_all:
            for idx in range(4):
                s_vals = [a[idx] for a in s_ind_all if a[idx] is not None and a[idx] != BOT]
                c_vals = [a[idx] for a in c_ind_all if a[idx] is not None and a[idx] != BOT]
                if s_vals and c_vals:
                    compare_arg_lists(path, n, 'INDIRECT(any)', idx, s_vals, c_vals, findings, is_direct=False)

    s_calls = sum(len(v) for v in S.values())
    c_calls = sum(len(v) for v in C.values())
    print(f'check_call_deref: {len(findings)} dereference mismatch(es) across {len(names)} functions '
          f'(stock={s_calls} calls, cand={c_calls} calls)')
    for cat, path, cname, idx, desc in findings:
        print(f'  [{cat}] {path} -> {cname} {_arg_label(idx)}: {desc}')
    return 1 if findings else 0

if __name__ == '__main__':
    sys.exit(main())
