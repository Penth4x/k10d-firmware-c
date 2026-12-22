#!/usr/bin/env python3
"""check_call_const_args.py -- HARD gate check for binary-vs-stock call constant-argument mismatches.

Performs 100%-block-coverage CFG abstract interpretation on both stock FWDC162B.BIN
and the GNU candidate image for every standalone function (with true CFG callee
live-in register analysis, delay-slot branch-equality narrowing, big-endian
subword stack-slot tracking, runtime alias mapping, and per-edge resolution of
GCC -Os cross-jumped calls).

Fails (exit 1) on any stock-vs-candidate mismatch across five zero-FP classes:
  - BOTH_UNIQUE:    all calls to callee are constant in both binaries, with
                    disjoint constant values unique to stock and to candidate
  - CAND_ONLY:      all stock calls to callee are constant, and candidate passes
                    a constant value that never appears in stock
  - CONST_VS_PARAM: stock passes a constant, candidate passes a non-narrowed param
  - PARAM_VS_CONST: stock passes a parameter, candidate passes a constant
  - RET_VS_CONST:   stock passes a callee return value, candidate passes a constant
                    (e.g. dropped 64-bit soft-float return compiled to 0x0)
"""
import argparse, bisect, collections, multiprocessing as mp, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
sys.path.insert(0, HERE)
import k10d_headers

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
_RE_CMP_IMM  = re.compile(r'^cmp2? #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$')
_RE_CMP_REG  = re.compile(r'^cmp (r\d+),(r\d+)$')
_RE_ADD_IMM  = re.compile(r'^addn?2? #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$')
_RE_ADD_REG  = re.compile(r'^addn? (r\d+),(r\d+)$')
_RE_SUB_REG  = re.compile(r'^subn? (r\d+),(r\d+)$')
_RE_SHIFT_I  = re.compile(r'^(lsl|lsr|asr)2? #(\d+),(r\d+)$')
_RE_SHIFT_R  = re.compile(r'^(lsl|lsr|asr) (r\d+),(r\d+)$')
_RE_BIT_REG  = re.compile(r'^(and|or|eor) (r\d+),(r\d+)$')
_RE_EXT      = re.compile(r'^(extsb|extub|extsh|extuh) (r\d+)$')
_RE_LD_IND   = re.compile(r'^(ld|lduh|ldub) @(r\d+),(r\d+)$')
_RE_LD_R13   = re.compile(r'^(ld|lduh|ldub) @\(r13,(r\d+)\),(r\d+)$')
_RE_LD_FP    = re.compile(r'^(ld|lduh|ldub) @\((r14|r15),(-?(?:0x[0-9a-f]+|\d+))\),(r\d+)$')
_RE_ST_FP    = re.compile(r'^(st|sth|stb) (r\d+),@\((r14|r15),(-?(?:0x[0-9a-f]+|\d+))\)$')
_RE_ST_IND   = re.compile(r'^(st|sth|stb) (r\d+),@(r\d+)$')
_RE_ST_R13   = re.compile(r'^(st|sth|stb) (r\d+),@\(r13,(r\d+)\)$')
_RE_CALL_DIR = re.compile(r'^call(?::d)? (?:0x)?([0-9a-f]+)')
_RE_CALL_REG = re.compile(r'^call(?::d)? @(r\d+)$')
_RE_JMP_REG  = re.compile(r'^jmp(?::d)? @(r\d+)$')
_RE_DST_REG  = re.compile(r',(r\d+)$')

TOP = ('TOP',)
BOT = ('BOT',)

def _reg_val(R, r):
    if r == 'r15': return ('STK', 'r15', 0)
    if r == 'r14' and 'r14' in R and R['r14'] == ('STK', 'r14', 0): return ('STK', 'r14', 0)
    return R.get(r, BOT)

def _ext_imm(op, v):
    v &= 0xffffffff
    if op == 'extub': return v & 0xff
    if op == 'extuh': return v & 0xffff
    if op == 'extsb':
        b = v & 0xff
        return (b - 0x100 if b & 0x80 else b) & 0xffffffff
    if op == 'extsh':
        h = v & 0xffff
        return (h - 0x10000 if h & 0x8000 else h) & 0xffffffff
    return v & 0xffffffff

def _shift_imm(op, v, k):
    k &= 31
    if op == 'lsl': return (v << k) & 0xffffffff
    if op == 'lsr': return (v & 0xffffffff) >> k
    if op == 'asr': return (_s32(v) >> k) & 0xffffffff
    return v & 0xffffffff

def _slot_store(slots, base, off, sop, rv):
    if sop == 'st':
        slots[(base, off)] = rv
        if rv and rv[0] == 'IMM':
            v = rv[1] & 0xffffffff
            slots[(base, off, 2)] = ('IMM', (v >> 16) & 0xffff)
            slots[(base, off + 2, 2)] = ('IMM', v & 0xffff)
            slots[(base, off, 1)] = ('IMM', (v >> 24) & 0xff)
            slots[(base, off + 1, 1)] = ('IMM', (v >> 16) & 0xff)
            slots[(base, off + 2, 1)] = ('IMM', (v >> 8) & 0xff)
            slots[(base, off + 3, 1)] = ('IMM', v & 0xff)
        else:
            for k in ((base, off, 2), (base, off+2, 2), (base, off, 1), (base, off+1, 1), (base, off+2, 1), (base, off+3, 1)):
                slots[k] = BOT
    elif sop == 'sth':
        v_s = ('IMM', rv[1] & 0xffff) if (rv and rv[0] == 'IMM') else BOT
        slots[(base, off, 2)] = v_s
        if (off & 3) == 2: slots[(base, off & ~3)] = v_s
        elif (off & 3) == 0: slots[(base, off)] = v_s
        if v_s[0] == 'IMM':
            slots[(base, off, 1)] = ('IMM', (v_s[1] >> 8) & 0xff)
            slots[(base, off + 1, 1)] = ('IMM', v_s[1] & 0xff)
        else:
            slots[(base, off, 1)] = BOT
            slots[(base, off + 1, 1)] = BOT
    elif sop == 'stb':
        v_s = ('IMM', rv[1] & 0xff) if (rv and rv[0] == 'IMM') else BOT
        slots[(base, off, 1)] = v_s
        if (off & 3) == 3: slots[(base, off & ~3)] = v_s
        else: slots[(base, off & ~3)] = BOT

def _slot_load(slots, base, off, lop):
    if lop == 'ld': sv = slots.get((base, off))
    elif lop == 'lduh': sv = slots.get((base, off, 2))
    elif lop == 'ldub': sv = slots.get((base, off, 1))
    else: sv = None
    if sv is not None and sv != TOP and sv != BOT:
        return sv
    return ('LOAD',)

def _step_insn(t, R, slots, cmp_state):
    op = t.split()[0]
    m = _RE_CMP_IMM.match(t)
    if m:
        return (m.group(2), _parse_imm(m.group(1)) & 0xffffffff)
    m = _RE_CMP_REG.match(t)
    if m:
        r1, r2 = m.group(1), m.group(2)
        v1, v2 = R.get(r1), R.get(r2)
        if v1 and v1[0] == 'IMM' and not (v2 and v2[0] == 'IMM'): return (r2, v1[1])
        if v2 and v2[0] == 'IMM' and not (v1 and v1[0] == 'IMM'): return (r1, v2[1])
        return None
    preserves_flags = op in ('mov', 'ldi:8', 'ldi:20', 'ldi:32', 'ld', 'lduh', 'ldub',
                             'st', 'sth', 'stb', 'addn', 'addn2', 'subn', 'nop',
                             'stm0', 'stm1', 'ldm0', 'ldm1', 'extsb', 'extub', 'extsh', 'extuh')
    next_cmp = cmp_state if preserves_flags else None

    if op == 'enter':
        R['r14'] = ('STK', 'r14', 0)
        for k in [k for k in slots if k[0] in ('r14', 'r15')]: del slots[k]
        return None
    if op == 'leave':
        R.pop('r14', None)
        return None
    m = _RE_LDI.match(t)
    if m:
        dst = m.group(2)
        R[dst] = ('IMM', _parse_imm(m.group(1)) & 0xffffffff)
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_MOV.match(t)
    if m:
        dst = m.group(2)
        R[dst] = _reg_val(R, m.group(1))
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_EXT.match(t)
    if m:
        eop, dst = m.group(1), m.group(2)
        cur = R.get(dst)
        if cur and cur[0] == 'IMM': R[dst] = ('IMM', _ext_imm(eop, cur[1]))
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_ADD_IMM.match(t)
    if m:
        imm, dst = _parse_imm(m.group(1)), m.group(2)
        if dst == 'r15':
            for k in [k for k in slots if k[0] == 'r15']: del slots[k]
            return next_cmp
        cur = _reg_val(R, dst)
        if cur[0] == 'IMM': R[dst] = ('IMM', (cur[1] + imm) & 0xffffffff)
        elif cur[0] == 'STK': R[dst] = ('STK', cur[1], cur[2] + imm)
        else: R[dst] = BOT
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_ADD_REG.match(t)
    if m:
        src, dst = m.group(1), m.group(2)
        vs, vd = _reg_val(R, src), _reg_val(R, dst)
        if vs[0] == 'IMM' and vd[0] == 'IMM': R[dst] = ('IMM', (vd[1] + vs[1]) & 0xffffffff)
        elif vs[0] == 'IMM' and vd[0] == 'STK': R[dst] = ('STK', vd[1], vd[2] + _s32(vs[1]))
        elif vd[0] == 'IMM' and vs[0] == 'STK': R[dst] = ('STK', vs[1], vs[2] + _s32(vd[1]))
        else: R[dst] = BOT
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_SUB_REG.match(t)
    if m:
        src, dst = m.group(1), m.group(2)
        vs, vd = _reg_val(R, src), _reg_val(R, dst)
        if vs[0] == 'IMM' and vd[0] == 'IMM': R[dst] = ('IMM', (vd[1] - vs[1]) & 0xffffffff)
        elif src == dst: R[dst] = ('IMM', 0)
        else: R[dst] = BOT
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_SHIFT_I.match(t)
    if m:
        sop, sh, dst = m.group(1), int(m.group(2)), m.group(3)
        if t.startswith(sop + '2 '): sh += 16
        cur = R.get(dst)
        R[dst] = ('IMM', _shift_imm(sop, cur[1], sh)) if (cur and cur[0] == 'IMM') else BOT
        return None
    m = _RE_SHIFT_R.match(t)
    if m:
        sop, src, dst = m.group(1), m.group(2), m.group(3)
        vs, vd = R.get(src), R.get(dst)
        R[dst] = ('IMM', _shift_imm(sop, vd[1], vs[1])) if (vs and vs[0] == 'IMM' and vd and vd[0] == 'IMM') else BOT
        return None
    m = _RE_BIT_REG.match(t)
    if m:
        bop, src, dst = m.group(1), m.group(2), m.group(3)
        vs, vd = R.get(src), R.get(dst)
        if bop == 'eor' and src == dst: R[dst] = ('IMM', 0)
        elif vs and vs[0] == 'IMM' and vd and vd[0] == 'IMM':
            if bop == 'and': R[dst] = ('IMM', (vd[1] & vs[1]) & 0xffffffff)
            elif bop == 'or': R[dst] = ('IMM', (vd[1] | vs[1]) & 0xffffffff)
            elif bop == 'eor': R[dst] = ('IMM', (vd[1] ^ vs[1]) & 0xffffffff)
        else: R[dst] = BOT
        return None
    m = _RE_LD_FP.match(t)
    if m:
        lop, rB, disp_s, dst = m.group(1), m.group(2), m.group(3), m.group(4)
        R[dst] = _slot_load(slots, rB, _parse_imm(disp_s), lop)
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_LD_IND.match(t)
    if m:
        lop, rB, dst = m.group(1), m.group(2), m.group(3)
        bv = _reg_val(R, rB)
        R[dst] = _slot_load(slots, bv[1], bv[2], lop) if bv[0] == 'STK' else ('LOAD',)
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_LD_R13.match(t)
    if m:
        lop, rB, dst = m.group(1), m.group(2), m.group(3)
        r13v = R.get('r13')
        bv = _reg_val(R, rB)
        if bv[0] == 'STK' and r13v and r13v[0] == 'IMM':
            R[dst] = _slot_load(slots, bv[1], bv[2] + _s32(r13v[1]), lop)
        else:
            R[dst] = ('LOAD',)
        if next_cmp and next_cmp[0] == dst: next_cmp = None
        return next_cmp
    m = _RE_ST_FP.match(t)
    if m:
        sop, rS, rB, disp_s = m.group(1), m.group(2), m.group(3), m.group(4)
        _slot_store(slots, rB, _parse_imm(disp_s), sop, R.get(rS, BOT))
        return next_cmp
    m = _RE_ST_IND.match(t)
    if m:
        sop, rS, rB = m.group(1), m.group(2), m.group(3)
        bv = _reg_val(R, rB)
        if bv[0] == 'STK': _slot_store(slots, bv[1], bv[2], sop, R.get(rS, BOT))
        return next_cmp
    m = _RE_ST_R13.match(t)
    if m:
        sop, rS, rB = m.group(1), m.group(2), m.group(3)
        r13v = R.get('r13')
        off = _s32(r13v[1]) if (r13v and r13v[0] == 'IMM') else None
        bv = _reg_val(R, rB)
        if bv[0] == 'STK' and off is not None: _slot_store(slots, bv[1], bv[2] + off, sop, R.get(rS, BOT))
        return next_cmp
    if op == 'int':
        for sk in list(slots.keys()):
            if slots[sk] and slots[sk][0] == 'IMM': slots[sk] = BOT
        return None
    if op == 'addsp':
        for k in [k for k in slots if k[0] == 'r15']: del slots[k]
        return next_cmp
    if op in ('st', 'sth', 'stb', 'stm0', 'stm1', 'cmp', 'cmp2', 'btst', 'nop', 'ldm0', 'ldm1'):
        return next_cmp
    m = _RE_DST_REG.search(t)
    if m and not op.startswith(('st', 'b', 'cmp')):
        R[m.group(1)] = BOT
    return None

def _join_map(dst, src):
    changed = False
    for k in set(dst) | set(src):
        a = dst.get(k, TOP)
        b = src.get(k, TOP)
        if a == b: continue
        if a == TOP: dst[k] = b; changed = True
        elif b == TOP: continue
        elif a and b and a[0] == 'RET' and b[0] == 'RET':
            # still a return value, as when RET carried no producer; only the producer becomes unknown
            if dst.get(k) != ('RET', None): dst[k] = ('RET', None); changed = True
        else:
            if dst.get(k) != BOT: dst[k] = BOT; changed = True
    return changed

def _worker_init(bin_path):
    os.environ['K10D_BIN'] = bin_path
    global frdis, _BIN_BYTES
    if 'frdis' in sys.modules: del sys.modules['frdis']
    import frdis as _frdis
    frdis = _frdis
    _BIN_BYTES = open(bin_path, 'rb').read()

def _resolve_veneer(a):
    if a is None or not (0x10000000 <= a < 0x11000000): return a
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
    if not insns: return []
    n = len(insns)

    leaders = {0}
    last_ldi = {}
    i = 0
    while i < n:
        ipc, t, sz, k, tgt = insns[i]
        op = t.split()[0]
        m = _RE_LDI.match(t)
        if m: last_ldi[m.group(2)] = _parse_imm(m.group(1)) & 0xffffffff
        has_delay = op.endswith(':d')
        step = 2 if (has_delay and i + 1 < n and k != 'other') else 1
        if k in ('bra', 'bcc', 'jmp', 'ret'):
            if tgt is not None and tgt in pc_to_idx: leaders.add(pc_to_idx[tgt])
            if k == 'jmp':
                mj = _RE_JMP_REG.match(t)
                if mj:
                    jt = last_ldi.get(mj.group(1))
                    if jt is not None and jt in pc_to_idx: leaders.add(pc_to_idx[jt])
            if i + step < n: leaders.add(i + step)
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
    in_C = [TOP] * len(blocks)
    in_R[0] = {'r4': ('PARAM', 0), 'r5': ('PARAM', 1), 'r6': ('PARAM', 2), 'r7': ('PARAM', 3)}
    in_S[0] = {}
    in_C[0] = None

    prologue_R = {}
    prologue_S = {}
    visits = [0] * len(blocks)
    calls_by_pc = {}
    edge_calls = {}

    def run_wl(seed_blocks):
        wl = collections.deque(seed_blocks)
        while wl:
            bi = wl.popleft()
            if visits[bi] > 8: continue
            visits[bi] += 1
            R = dict(in_R[bi])
            slots = dict(in_S[bi])
            cmp_state = None if (in_C[bi] == TOP or in_C[bi] == BOT) else in_C[bi]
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
                int_jmp_tgt = None

                if is_call:
                    if tgt is not None and 0x10000000 <= tgt < 0x20000000:
                        call_tgt = _resolve_veneer(tgt)
                    else:
                        m = _RE_CALL_DIR.match(t)
                        if m: call_tgt = _resolve_veneer(int(m.group(1), 16))
                        else:
                            m = _RE_CALL_REG.match(t)
                            if m:
                                rv = R.get(m.group(1))
                                if rv and rv[0] == 'IMM' and 0x10000000 <= rv[1] < 0x20000000:
                                    call_tgt = _resolve_veneer(rv[1])
                elif op.startswith('jmp'):
                    m = _RE_JMP_REG.match(t)
                    if m:
                        rv = R.get(m.group(1))
                        if rv and rv[0] == 'IMM':
                            if rv[1] in pc_to_idx: int_jmp_tgt = rv[1]
                            elif 0x10000000 <= rv[1] < 0x20000000 and not (start <= rv[1] < end):
                                is_tail_jmp = True; call_tgt = _resolve_veneer(rv[1])
                elif k == 'bra' and tgt is not None and not (start <= tgt < end) and 0x10000000 <= tgt < 0x20000000:
                    is_tail_jmp = True; call_tgt = _resolve_veneer(tgt)

                if is_call or is_tail_jmp:
                    if has_delay and i + 1 < n:
                        _step_insn(insns[i + 1][1], R, slots, None)
                    reg_args = tuple(R.get(f'r{4+ri}') for ri in range(4))
                    stk_args = tuple(slots.get(('r15', 4 * si)) for si in range(4))
                    calls_by_pc[ipc] = (call_tgt, reg_args + stk_args)
                    i += 2 if has_delay else 1
                    cmp_state = None
                    if is_call:
                        stk_esc = any(a and a[0] == 'STK' for a in reg_args + stk_args) or \
                                  any(R.get(rk) and R[rk][0] == 'STK' for rk in ('r8','r9','r10','r11'))
                        if stk_esc:
                            for sk in list(slots.keys()):
                                if sk[0] == 'r14' or (sk[0] == 'r15' and sk[1] >= 0):
                                    if slots[sk] and slots[sk][0] == 'IMM':
                                        slots[sk] = BOT
                        for rk in ('r0','r1','r2','r3','r5','r6','r7','r12','r13'): R[rk] = BOT
                        R['r4'] = ('RET', call_tgt)   # which callee produced it (None: indirect)
                    else:
                        terminated = True; break
                    continue

                if k in ('bra', 'bcc', 'jmp', 'ret'):
                    saved_cmp = cmp_state
                    d_t = insns[i + 1][1] if (has_delay and i + 1 < n) else None
                    i += 2 if d_t is not None else 1
                    if k == 'bcc':
                        op_base = op.split(':')[0]
                        R_taken = dict(R); S_taken = dict(slots)
                        R_fall = dict(R);  S_fall = dict(slots)
                        if saved_cmp is not None:
                            creg, cval = saved_cmp
                            oldv = R.get(creg)
                            def _narrow(Rm, Sm):
                                Rm[creg] = ('IMM', cval)
                                if oldv and oldv[0] == 'PARAM':
                                    for rk, rv in list(Rm.items()):
                                        if rv == oldv: Rm[rk] = ('IMM', cval)
                                    for sk, sv in list(Sm.items()):
                                        if sv == oldv: Sm[sk] = ('IMM', cval)
                            if op_base == 'beq': _narrow(R_taken, S_taken)
                            elif op_base == 'bne': _narrow(R_fall, S_fall)
                        c_taken = saved_cmp
                        c_fall = saved_cmp
                        if d_t is not None:
                            c_taken = _step_insn(d_t, R_taken, S_taken, saved_cmp)
                            c_fall  = _step_insn(d_t, R_fall,  S_fall,  saved_cmp)
                        if bi == 0 and not prologue_R:
                            for rk in ('r8', 'r9', 'r10', 'r11', 'r14'):
                                if rk in R_fall: prologue_R[rk] = R_fall[rk]
                            prologue_S.update(S_fall)
                        if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                            succs.append((blk_of[pc_to_idx[tgt]], R_taken, S_taken, c_taken))
                        if i < n and i in blk_of:
                            succs.append((blk_of[i], R_fall, S_fall, c_fall))
                    else:
                        c_out = saved_cmp
                        if d_t is not None:
                            c_out = _step_insn(d_t, R, slots, saved_cmp)
                        if bi == 0 and not prologue_R:
                            for rk in ('r8', 'r9', 'r10', 'r11', 'r14'):
                                if rk in R: prologue_R[rk] = R[rk]
                            prologue_S.update(slots)
                        if k == 'bra':
                            if tgt in pc_to_idx and pc_to_idx[tgt] in blk_of:
                                succs.append((blk_of[pc_to_idx[tgt]], R, slots, c_out))
                        elif k == 'jmp' and int_jmp_tgt is not None:
                            if int_jmp_tgt in pc_to_idx and pc_to_idx[int_jmp_tgt] in blk_of:
                                succs.append((blk_of[pc_to_idx[int_jmp_tgt]], R, slots, c_out))
                    terminated = True; break

                cmp_state = _step_insn(t, R, slots, cmp_state)
                i += 1

            if bi == 0 and not prologue_R:
                for rk in ('r8', 'r9', 'r10', 'r11', 'r14'):
                    if rk in R: prologue_R[rk] = R[rk]
                prologue_S.update(slots)

            if not terminated and en < n and en in blk_of:
                succs.append((blk_of[en], R, slots, cmp_state))

            for sb, R_e, S_e, C_e in succs:
                sb_st = blocks[sb][0]
                if sb_st < n:
                    s_ipc, s_t, s_sz, s_k, s_tgt = insns[sb_st]
                    s_op = s_t.split()[0]
                    if (s_k == 'call') or s_op.startswith('call'):
                        e_ct = None
                        if s_tgt is not None and 0x10000000 <= s_tgt < 0x20000000:
                            e_ct = _resolve_veneer(s_tgt)
                        else:
                            mm = _RE_CALL_DIR.match(s_t)
                            if mm: e_ct = _resolve_veneer(int(mm.group(1), 16))
                            else:
                                mm = _RE_CALL_REG.match(s_t)
                                if mm:
                                    rv = R_e.get(mm.group(1))
                                    if rv and rv[0] == 'IMM' and 0x10000000 <= rv[1] < 0x20000000:
                                        e_ct = _resolve_veneer(rv[1])
                        if e_ct is not None:
                            Re2 = dict(R_e); Se2 = dict(S_e)
                            if s_op.endswith(':d') and sb_st + 1 < n:
                                _step_insn(insns[sb_st + 1][1], Re2, Se2, None)
                            r_a = tuple(Re2.get(f'r{4+ri}') for ri in range(4))
                            s_a = tuple(Se2.get(('r15', 4 * si)) for si in range(4))
                            edge_calls[(bi, s_ipc)] = (e_ct, r_a + s_a)
                if in_R[sb] is None:
                    in_R[sb] = dict(R_e)
                    in_S[sb] = dict(S_e)
                    in_C[sb] = C_e
                    wl.append(sb)
                else:
                    c1 = _join_map(in_R[sb], R_e)
                    c2 = _join_map(in_S[sb], S_e)
                    c3 = False
                    if in_C[sb] != C_e and in_C[sb] != BOT:
                        in_C[sb] = BOT; c3 = True
                    if c1 or c2 or c3: wl.append(sb)

    run_wl([0])
    for bi in range(len(blocks)):
        if in_R[bi] is None:
            in_R[bi] = dict(prologue_R)
            in_S[bi] = dict(prologue_S)
            in_C[bi] = None
            run_wl([bi])

    edge_pcs = {ipc for (_, ipc) in edge_calls}
    out_calls = []
    for ipc, v in sorted(calls_by_pc.items()):
        if ipc in edge_pcs:
            ec_list = [(pbi, ev) for (pbi, epc), ev in sorted(edge_calls.items()) if epc == ipc]
            if v[0] is None or len({ev[0] for _, ev in ec_list}) > 1:
                for pbi, ev in ec_list:
                    out_calls.append((ipc, ev[0], ev[1]))
            else:
                out_calls.append((ipc, v[0], v[1]))
        else:
            out_calls.append((ipc, v[0], v[1]))
    return out_calls

def _scan_chunk(jobs):
    return {name: _analyze_func(start, length) for name, start, length in jobs}

def _run_parallel(bin_path, jobs, nproc=32):
    chunks = [jobs[i::nproc] for i in range(nproc)]
    chunks = [c for c in chunks if c]
    res = {}
    with mp.Pool(len(chunks), initializer=_worker_init, initargs=(bin_path,)) as pool:
        for part in pool.map(_scan_chunk, chunks): res.update(part)
    return res

_REG_PATS = [re.compile(r'\br' + str(4+ri) + r'\b') for ri in range(4)]

def _insn_rw_r47(t):
    if t.startswith('int '): return 0xf, 0
    if t.startswith('stm0 '):
        m = re.search(r'\((0x[0-9a-f]+)\)', t)
        if m:
            bits = int(m.group(1), 16)
            rm = 0
            for ri in range(4):
                if bits & (1 << (3 - ri)): rm |= (1 << ri)
            return rm, 0
        rm = 0
        for ri in range(4):
            if _REG_PATS[ri].search(t): rm |= (1 << ri)
        return rm, 0
    op = t.split(None, 1)[0]
    ops = t.split(None, 1)[1] if ' ' in t else ''
    parts = [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []
    srcs, dst = (parts[:-1], parts[-1]) if len(parts) > 1 else (parts, None)
    rm, wm = 0, 0
    for ri in range(4):
        rn = f'r{4+ri}'
        rp = _REG_PATS[ri]
        is_src = any(rp.search(x) for x in srcs) or (dst is not None and '@' in dst and rp.search(dst))
        is_rmw = (dst == rn and op.split(':')[0] in (
            'cmp', 'cmp2', 'btst', 'and', 'or', 'eor', 'add', 'add2', 'addn', 'addn2',
            'addc', 'sub', 'subn', 'subc', 'lsl', 'lsl2', 'lsr', 'lsr2', 'asr', 'asr2',
            'mul', 'mulu', 'mulh', 'muluh', 'extsb', 'extub', 'extsh', 'extuh', 'div0s', 'div0u', 'div1', 'div2'))
        is_wr = (dst == rn and not op.startswith(('st', 'cmp', 'btst')))
        if is_src or is_rmw: rm |= (1 << ri)
        if is_wr and not is_rmw: wm |= (1 << ri)
    return rm, wm

def _callee_info_chunk(vas_lens):
    out = {}
    for va, max_len in vas_lens:
        end = va + min(max_len, 0x800)
        insns = []
        pc_to_i = {}
        pc = va
        while pc < end:
            try:
                t, sz = frdis.dis1(pc)
                k, tgt, _, _ = frdis.flow(pc)
            except Exception: break
            pc_to_i[pc] = len(insns)
            insns.append((pc, t, sz, k, tgt))
            pc += max(sz, 2)
        if not insns:
            out[va] = (0, 0, None); continue
        read_mask = 0
        seen = {}
        q = collections.deque([(0, 0xf)])
        steps = 0
        while q and steps < 2000:
            idx, alive = q.popleft()
            if idx >= len(insns) or alive == 0: continue
            prev = seen.get(idx, 0)
            if not (alive & ~prev): continue
            seen[idx] = prev | alive
            steps += 1
            ipc, t, sz, k, tgt = insns[idx]
            op = t.split()[0]
            has_delay = op.endswith(':d')
            rm, wm = _insn_rw_r47(t)
            read_mask |= (rm & alive)
            alive &= ~wm
            if has_delay and idx + 1 < len(insns) and k != 'other':
                rm2, wm2 = _insn_rw_r47(insns[idx + 1][1])
                read_mask |= (rm2 & alive)
                alive &= ~wm2
                nxt = idx + 2
            else:
                nxt = idx + 1
            if k in ('ret', 'call', 'jmp'): continue
            if k == 'bra':
                if tgt in pc_to_i: q.append((pc_to_i[tgt], alive))
                continue
            if k == 'bcc':
                if tgt in pc_to_i: q.append((pc_to_i[tgt], alive))
                if nxt < len(insns): q.append((nxt, alive))
                continue
            if nxt < len(insns): q.append((nxt, alive))

        r13, pushed, entered, need = None, 0, False, 0
        for ipc, t, sz, k, tgt in insns[:256]:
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
        out[va] = (read_mask, min(need, 4), _const_leaf(insns))
    return out


_RE_LDI_R4 = re.compile(r'ldi:(?:8|20|32) #(0x[0-9a-f]+),r4$')

def _const_leaf(insns):
    """K when the function is exactly `ret:d ; ldi #K,r4` or `ldi #K,r4 ; ret` -- returns K, stores
    nothing, calls nothing -- else None"""
    if len(insns) < 2: return None
    t0, t1 = insns[0][1], insns[1][1]
    if t0 == 'ret:d':
        m = _RE_LDI_R4.match(t1)
        return int(m.group(1), 16) if m else None
    m = _RE_LDI_R4.match(t0)
    return int(m.group(1), 16) if m and t1 == 'ret' else None

def _callee_info_batch(stock_bin, vas_lens, nproc=32):
    chunks = [vas_lens[i::nproc] for i in range(nproc)]
    chunks = [c for c in chunks if c]
    res = {}
    with mp.Pool(len(chunks), initializer=_worker_init, initargs=(stock_bin,)) as pool:
        for part in pool.map(_callee_info_chunk, chunks): res.update(part)
    return res

def _load_proto_info():
    import glob
    info = {}
    hdrs = [os.path.join(ROOT, 'cpu/include/funcs.h')] + sorted(
        p for p in glob.glob(os.path.join(ROOT, 'cpu/include/*.h'))
        if os.path.basename(p) != 'funcs.h'
    )
    for hp in hdrs:
        for line in open(hp, errors='replace'):
            m = re.match(r'^[^/]*?\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*;', line.strip())
            if not m: continue
            nm, args = m.group(1), m.group(2).strip()
            if nm in info: continue
            if not args or args == 'void': info[nm] = (0, [])
            else:
                parts = []; depth = 0; cur = []
                for ch in args:
                    if ch == '(': depth += 1; cur.append(ch)
                    elif ch == ')': depth -= 1; cur.append(ch)
                    elif ch == ',' and depth == 0: parts.append(''.join(cur).strip()); cur = []
                    else: cur.append(ch)
                if cur: parts.append(''.join(cur).strip())
                widths = []
                for p in parts:
                    pl = p.lower()
                    if '*' in pl: widths.append(32)
                    elif any(x in pl for x in ('uint8_t', 'int8_t', 'byte', 'char', 'bool')): widths.append(8)
                    elif any(x in pl for x in ('uint16_t', 'int16_t', 'ushort', 'short')): widths.append(16)
                    else: widths.append(32)
                info[nm] = (len(parts), widths)
    return info

def _arg_label(idx):
    return f'r{4+idx}' if idx < 4 else f'stk{idx-4}'

def main():
    ap = argparse.ArgumentParser(description='Binary-vs-stock call constant-argument gate check')
    ap.add_argument('--cand', required=True, help='Candidate .BIN image')
    ap.add_argument('--map', default=None, help='Candidate .map file (defaults to <cand>.map)')
    ap.add_argument('--stock', default=DEFAULT_STOCK, help='Stock FWDC162B.BIN')
    args = ap.parse_args()

    map_path = args.map or os.path.splitext(args.cand)[0] + '.map'
    if not os.path.isfile(args.cand) or not os.path.isfile(map_path):
        print(f'FAIL: missing candidate ({args.cand}) or map ({map_path})')
        return 1

    stock_at = {}
    sname = {}
    va_to_cname = {}
    for nm, va, p in k10d_headers.all_entries():
        stock_at[nm] = (va, os.path.relpath(p, ROOT))
        sname[va] = nm
    for cf in k10d_headers.all_c_functions():
        if cf.c_name:
            va_to_cname[cf.orig_va] = cf.c_name
            if cf.c_name not in stock_at:
                stock_at[cf.c_name] = (cf.orig_va, os.path.relpath(cf.path, ROOT))
        if cf.orig_va not in sname and cf.c_name:
            sname[cf.orig_va] = cf.c_name

    rom = open(args.stock, 'rb').read()
    sorted_vas = sorted(sname.keys())
    dup_interior = set()
    for i in range(1, len(sorted_vas)):
        gap = sorted_vas[i] - sorted_vas[i-1]
        if gap <= 6:
            off = sorted_vas[i-1] - 0x10000000
            if 0 <= off and off + gap <= len(rom):
                all_push = True
                for p in range(off, off + gap, 2):
                    hw = struct.unpack('>H', rom[p:p+2])[0]
                    if not (hw == 0x1781 or (hw & 0xfe00) == 0x8e00 or (hw & 0xfff0) == 0x1700):
                        all_push = False; break
                if all_push:
                    dup_interior.add(sname[sorted_vas[i]])

    stubs = set(dup_interior)
    for nm, (va, rel) in stock_at.items():
        txt = open(os.path.join(ROOT, rel), errors='replace').read()
        if re.search(r'\bcaller_r(?:[89]|1[0-4])\b|\bin_ZF\b|\br1_in\b', txt):
            stubs.add(nm)

    def _is_interior_pad(va):
        off = va - 0x10000000
        if not (0 <= off <= len(rom) - 8): return False
        hw0 = struct.unpack('>H', rom[off:off+2])[0]
        # Pure branch/jump pads (bra / bra:d / ldi:32 r12 + jmp(:d) @r12) are interior switch-case stubs, not boundaries
        if (hw0 & 0xf000) in (0xe000, 0xf000) and (hw0 & 0x0f00) == 0x0000:
            return True
        if hw0 == 0x9f8c:
            hw3 = struct.unpack('>H', rom[off+6:off+8])[0]
            if hw3 in (0x970c, 0x9f0c):
                return True
        return False

    # Stock function start boundaries: exclude interior/dup stubs and pure branch/jump pads
    real_starts = set()
    for nm, (va, _) in stock_at.items():
        if nm not in stubs and not _is_interior_pad(va):
            real_starts.add(va)

    name_to_stock = {nm: va for nm, (va, _) in stock_at.items()}
    for line in open(os.path.join(HERE, 'data', 'lib911_in_stock.tsv')):
        if line.startswith('#') or '\t' not in line: continue
        parts = line.strip().split('\t')
        if len(parts) >= 2 and re.match(r'^(0x)?[0-9a-fA-F]+$', parts[0]):
            lva = int(parts[0], 16)
            lnm = parts[1].strip()
            real_starts.add(lva)
            if lnm.startswith('_') and not lnm.startswith('__'):
                name_to_stock.setdefault(lnm[1:], lva)
                sname.setdefault(lva, lnm[1:])
    for line in open(os.path.join(HERE, 'data', 'stock_functions.tsv')):
        if line.startswith('#'): continue
        parts = line.rstrip('\n').split('\t')
        if len(parts) >= 2 and re.match(r'^(0x)?[0-9a-fA-F]+$', parts[0]):
            va = int(parts[0], 16)
            if len(parts) >= 4 and parts[3]:
                name_to_stock.setdefault(parts[3], va)
                sname.setdefault(va, parts[3])
            off = va - 0x10000000
            if 0 <= off < len(rom) - 2:
                hw = struct.unpack('>H', rom[off:off+2])[0]
                if hw == 0x1781 or (hw & 0xfe00) == 0x8e00 or (hw & 0xff00) == 0x0f00 or (hw & 0xfff0) == 0x1700:
                    real_starts.add(va)

    rs_list = sorted(real_starts)
    def stock_len(va):
        idx = bisect.bisect_right(rs_list, va)
        return min((rs_list[idx] - va) if idx < len(rs_list) else 0x400, 0x4000)

    cand_at = {}
    cand_addrs = []
    for line in open(map_path, errors='replace'):
        m = re.match(r'^\s*([0-9A-Fa-f]+)\(ABS\)\s+Addr\.\s+\S+\s+@?_(\S+)', line)
        if m:
            va, nm = int(m.group(1), 16), m.group(2)
            if nm.startswith('.'): continue
            cand_at[nm] = va
            cand_addrs.append((va, nm))
    cand_addrs.sort()
    c_len = {}
    for i, (va, nm) in enumerate(cand_addrs):
        nxt = cand_addrs[i+1][0] if i + 1 < len(cand_addrs) else va + 0x400
        c_len[nm] = min(nxt - va, 0x4000)

    names = sorted(n for n in stock_at if n in cand_at and n not in stubs)
    back = {}
    for nm, cva in cand_at.items():
        sva = name_to_stock.get(nm)
        if sva is None:
            mm = re.match(r'(?:FUN|thunk_FUN|isr_stub)_([0-9a-fA-F]{8})$', nm)
            if mm: sva = int(mm.group(1), 16)
        if sva is not None: back[cva] = sva
    ra_path = os.path.join(ROOT, 'gnu-compat/runtime_aliases.c')
    if os.path.exists(ra_path):
        for line in open(ra_path):
            m = re.search(r'\b([A-Za-z_]\w*)\s*\([^)]*\)\s*\{\s*return\s+([A-Za-z_]\w*)\s*\(', line)
            if m:
                old_nm, new_nm = m.group(1), m.group(2)
                if old_nm in cand_at and new_nm in name_to_stock:
                    back.setdefault(cand_at[old_nm], name_to_stock[new_nm])
                    sname.setdefault(name_to_stock[new_nm], old_nm)

    S = _run_parallel(args.stock, [(n, stock_at[n][0], stock_len(stock_at[n][0])) for n in names])
    C = _run_parallel(args.cand, [(n, cand_at[n], c_len[n]) for n in names])

    all_targets = set()
    for calls in S.values():
        for _, tgt, _ in calls:
            if tgt is not None and 0x10000000 <= tgt < 0x11000000:
                all_targets.add(tgt)
    cinfo = _callee_info_batch(args.stock, [(va, stock_len(va)) for va in sorted(all_targets)])
    pinfo = _load_proto_info()

    def norm_imm(v, is_cand, width):
        if is_cand and v in back: v = back[v]
        elif is_cand and 0x10800000 <= v < 0x11000000: return None
        if width == 8: return v & 0xff
        if width == 16: return v & 0xffff
        return v & 0xffffffff

    findings = []
    cand_va_set = {va for va, _ in cand_addrs}
    for n in names:
        path = stock_at[n][1]
        s_by_t = collections.defaultdict(list)
        c_by_t = collections.defaultdict(list)
        for ipc, tgt, a in S[n]:
            if tgt is not None: s_by_t[tgt].append(a)
        for ipc, tgt, a in C[n]:
            if tgt is not None:
                if tgt in back:
                    c_by_t[back[tgt]].append(a)
                elif tgt not in cand_va_set:
                    c_by_t[tgt].append(a)

        for tgt in sorted(set(s_by_t) & set(c_by_t)):
            rmask, nstk, _ = cinfo.get(tgt, (0, 0, None))
            cname = sname.get(tgt, f'0x{tgt:08x}')
            alt_nm = va_to_cname.get(tgt)
            na, widths = pinfo.get(alt_nm, pinfo.get(cname, (8, [32]*8)))
            idxs = [ri for ri in range(min(4, na)) if (rmask & (1 << ri))] + [4 + si for si in range(nstk)]
            for idx in idxs:
                w = widths[idx] if idx < len(widths) else 32
                s_raw = [a[idx] for a in s_by_t[tgt] if a[idx] is not None and a[idx] != BOT]
                c_raw = [a[idx] for a in c_by_t[tgt] if a[idx] is not None and a[idx] != BOT]
                if not s_raw or not c_raw: continue

                s_imms = [norm_imm(v[1], False, w) for v in s_raw if v[0] == 'IMM']
                c_imms = [norm_imm(v[1], True, w) for v in c_raw if v[0] == 'IMM']
                if any(x is None for x in c_imms): continue

                if s_imms and c_imms and len(s_imms) == len(s_by_t[tgt]):
                    sc = collections.Counter(s_imms)
                    cc = collections.Counter(c_imms)
                    only_s = set(sc) - set(cc)
                    only_c = set(cc) - set(sc)
                    if only_s and only_c and len(c_imms) == len(c_by_t[tgt]):
                        findings.append(('BOTH_UNIQUE', path, cname, _arg_label(idx),
                                         f'S={{{", ".join(f"0x{k:x}:{v}" for k,v in sorted(sc.items()))}}} '
                                         f'C={{{", ".join(f"0x{k:x}:{v}" for k,v in sorted(cc.items()))}}}'))
                    elif only_c:
                        findings.append(('CAND_ONLY', path, cname, _arg_label(idx),
                                         f'S={{{", ".join(f"0x{k:x}:{v}" for k,v in sorted(sc.items()))}}} '
                                         f'C={{{", ".join(f"0x{k:x}:{v}" for k,v in sorted(cc.items()))}}}'))

                s_tags = {v[0] for v in s_raw}
                c_tags = {v[0] for v in c_raw}
                if s_tags == {'IMM'} and c_tags == {'PARAM'}:
                    findings.append(('CONST_VS_PARAM', path, cname, _arg_label(idx),
                                     f'S={sorted({hex(x) for x in s_imms})} C=param_{sorted({v[1] for v in c_raw})}'))
                elif s_tags == {'PARAM'} and c_tags == {'IMM'}:
                    findings.append(('PARAM_VS_CONST', path, cname, _arg_label(idx),
                                     f'S=param_{sorted({v[1] for v in s_raw})} C={sorted({hex(x) for x in c_imms})}'))
                elif s_tags == {'RET'} and c_tags == {'IMM'} and len(s_raw) == len(s_by_t[tgt]) and len(c_imms) == len(c_by_t[tgt]):
                    # stock passes what a constant-return leaf returned (ret:d ; ldi #K,r4) and the
                    # candidate the same K: the same leaf inlined in the candidate's translation unit
                    ks = {cinfo.get(v[1], (0, 0, None))[2] if len(v) > 1 and v[1] is not None else None
                          for v in s_raw}
                    leaf = None if None in ks or len(ks) != 1 else norm_imm(next(iter(ks)), False, w)
                    if leaf is not None and all(x == leaf for x in c_imms):
                        continue
                    if all(not _is_abs_addr(x) for x in c_imms):
                        findings.append(('RET_VS_CONST', path, cname, _arg_label(idx),
                                         f'S=RET C={sorted({hex(x) for x in c_imms})}'))

    if findings:
        print(f'FAIL: check_call_const_args: {len(findings)} constant-argument mismatch(es) across {len(names)} standalone functions:')
        for kind, path, cname, arg, detail in findings:
            print(f'  [{kind}] {path} -> {cname} {arg}: {detail}')
        return 1
    print(f'PASS: check_call_const_args: 0 constant-argument mismatches across {len(names)} standalone functions ({len(stubs)} interior/dup stubs excluded)')
    return 0

if __name__ == '__main__':
    sys.exit(main())
