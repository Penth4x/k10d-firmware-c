#!/usr/bin/env python3
"""etr.py — decode + diff FRN_ETRACE binary effect traces (stock vs candidate).

The trace records EFFECTS (loads, stores, calls with r4-r7, returns with r4, reti, irq, int)
with raw addresses. Stock (Pentax compiler) and candidate (fcc) code differ instruction by
instruction, so everything is normalized to the ORIGINAL function address space first:

  code address in stock      -> containing catalog function (origVA)
  code address in candidate  -> packed symbol (link map) -> @k10d header origVA
                                (addresses below CODEBASE are original code = still origVA)

Inputs: ETR_MAP (link map of the candidate, default cpu/out/firmware.map), ETR_CAND (the candidate
image, for veneer resolution, default cpu/out/candidate_FWDC162B.BIN), ETR_CATALOG (optional Ghidra
catalog database; default: scripts/data/stock_functions.tsv). All three must come from ONE build.

Views:
  etr.py dump  <trace> [--cand] [--from N] [--count N]       text, normalized + named
  etr.py calls <trace> [--cand] [--task T]                    per-task call/ret tree
  etr.py tail  <trace> [--cand] [--n N]                       last N effects per task (stall)
  etr.py diff  <stock.etr> <cand.etr> [--ctx N]               first divergence per task

Stack traffic (addresses within the current task stack window) is RECORDED like everything else;
the diff view classifies it as 'stk' and compares it separately because frame layouts legitimately
differ across compilers.
"""
import mmap
import bisect, glob, os, re, sqlite3, struct, sys
from collections import defaultdict

H = os.path.dirname(os.path.abspath(__file__))
FWC = os.path.dirname(H)                             # this repository
# stock function ranges + names: the exported table in the repo; ETR_CATALOG may point at the full
# Ghidra catalog database (k10d-re harness2/catalog.sqlite) instead
FUNCS_TSV = os.path.join(H, 'data', 'stock_functions.tsv')
DB = os.environ.get('ETR_CATALOG', '')
MAPF = os.environ.get('ETR_MAP', '')
if not MAPF:
    # a candidate trace names its own map (<trace>.map, written beside it): use it, so a trace from another tree
    # (a worktree, an archived build) is not read through this tree's current map -- that gives plausible but
    # wrong names for every relocated function
    _side = [a[:-4] + '.map' for a in sys.argv[1:] if a.endswith('.etr') and os.path.exists(a[:-4] + '.map')]
    _side += [a + '.map' for a in sys.argv[1:] if a.endswith('.etr') and os.path.exists(a + '.map')]
    MAPF = _side[-1] if _side else os.path.join(FWC, 'cpu', 'out', 'firmware.map')
    if _side and __name__ == '__main__': print('etr: map %s (the trace\'s own)' % MAPF, file=sys.stderr)
CODEBASE = int(os.environ.get("ETR_CODEBASE", "0x10622400"), 16)   # in-place images: 0x10000000 (every candidate address is named from its map)
CAND_BIN = os.environ.get('ETR_CAND', os.path.join(FWC, 'cpu', 'out', 'candidate_FWDC162B.BIN'))
# a trace's own image sits beside its map (<trace>.map / <trace>.bin, divergence_harness.snapshot_map): read
# code bytes (veneers) from the image the trace ran on, not from whatever the tree was rebuilt to since
if 'ETR_CAND' not in os.environ and MAPF.endswith('.map') and os.path.exists(MAPF[:-4] + '.bin'):
    CAND_BIN = MAPF[:-4] + '.bin'
ROM_LO, ROM_HI = 0x10000000, 0x11000000   # flash window; relocated code lives past the stock image end (0x10840000+)

LEN = {0x01: 9, 0x02: 9, 0x04: 9, 0x11: 9, 0x12: 9, 0x14: 9, 0x20: 25, 0x21: 9,
       0x22: 5, 0x23: 6, 0x24: 6, 0x25: 17, 0x26: 10, 0x27: 9, 0x28: 21, 0x30: 5, 0x31: 9, 0x32: 3}


_DATA = {}
def _data(path):
    """trace bytes, cached per file + mtime (tools decode the same trace many times)"""
    k = (path, os.path.getmtime(path))
    if k not in _DATA:
        while len(_DATA) >= 2: _DATA.pop(next(iter(_DATA)))     # stock + candidate, not every trace
        # mapped, not read: the page cache holds the bytes once for every process that reads the same
        # trace (concurrent gates all decode the 3.4 GB stock trace) instead of a private copy each
        with open(path, 'rb') as fh:
            _DATA[k] = mmap.mmap(fh.fileno(), 0, access=mmap.ACCESS_READ)
    return _DATA[k]


def decode(path):
    """yield (ic, ctx, type, fields...) — ic = last instruction-count marker.

    ctx is the EXECUTION CONTEXT the effect belongs to:
      'irq<vec>'  inside a hardware interrupt handler (innermost IRQ frame), else
      't<id>'     the RTOS current task (0x32 records: the kernel's current-task variable),
      'boot'      before the kernel first sets it.
    Frames: IRQ entry pushes the vector, int #n (syscall trap) pushes None (synchronous: stays in
    the calling task's stream), reti pops. A trace without 0x32 records falls back to the stack
    page (0x30), which merges tasks that share a page — legacy only."""
    for _pos, _tok, r in decode_from(path):
        yield r


def decode_from(path, token=None, tokens=False):
    """decode() that can RESUME: yields (pos, token, record), pos = the record's index in the full
    stream. With tokens=True every CALL record carries a token (else None); decode_from(path, token)
    starts exactly at that CALL record with the decoder state it had -- tools that look at one call
    read only from there instead of the whole trace."""
    data = _data(path)
    assert data[:4] == b'ETR1', 'not an ETR1 trace'
    n = len(data)
    if token:
        i, pos, ic, task, curtask, sppg, have_task, frames, stkframes = token
        frames, stkframes = list(frames), list(stkframes)
    else:
        i, pos, ic, task = 4, 0, 0, 'boot'
        curtask, sppg, have_task, frames, stkframes = None, 0, False, [], []
    def ctxkey():
        for f in reversed(frames):
            if f is not None: return 'irq%d' % f
        if have_task: return 't%d' % curtask
        return 'boot' if not sppg else 'sp%08x' % sppg
    u = struct.unpack_from
    while i < n:
        t = data[i]
        L = LEN.get(t)
        if L is None or i + L > n:
            break
        if t < 0x20:
            a, v = u('<II', data, i + 1)
            yield pos, None, (ic, task, t, a, v)
        elif t == 0x20:
            tg, rt, r4, r5, r6, r7 = u('<6I', data, i + 1)
            tok = (i, pos, ic, task, curtask, sppg, have_task, tuple(frames), tuple(stkframes)) if tokens else None
            yield pos, tok, (ic, task, t, tg, rt, r4, r5, r6, r7, tuple([sppg] + stkframes))
        elif t == 0x21:
            to, r4 = u('<II', data, i + 1)
            yield pos, None, (ic, task, t, to, r4)
        elif t == 0x22:
            yield pos, None, (ic, task, t, u('<I', data, i + 1)[0])
            if frames: frames.pop()
            if stkframes: stkframes.pop()
            task = ctxkey()
        elif t in (0x23, 0x24):
            frames.append(data[i + 1] if t == 0x23 else None)
            stkframes.append(sppg)
            task = ctxkey()
            yield pos, None, (ic, task, t, data[i + 1], u('<I', data, i + 2)[0])
        elif t == 0x26:      # HWST: a store made by hardware (DMA, image processor, flash) -- width, addr, value
            yield pos, None, (ic, task, t, data[i + 1]) + u('<II', data, i + 2)
        elif t == 0x27:      # FRAME: a new screen was captured here (FRN_FRAMES) -- frame number, low hash
            yield pos, None, (ic, task, t) + u('<II', data, i + 1)
        elif t == 0x25:      # REGS: r8..r11 after the preceding CALL / RET (FRN_ETRACE_REGS=1)
            yield pos, None, (ic, task, t) + u('<4I', data, i + 1)
        elif t == 0x28:      # STKA: sp + the 4 words at [sp] on arrival at the preceding CALL's callee (FRN_ETRACE_STKARGS=1)
            yield pos, None, (ic, task, t) + u('<5I', data, i + 1)
        elif t == 0x30:
            sppg = u('<I', data, i + 1)[0]; task = ctxkey(); pos -= 1
        elif t == 0x32:
            curtask = u('<H', data, i + 1)[0]; have_task = True; task = ctxkey(); pos -= 1
        elif t == 0x31:
            ic = u('<Q', data, i + 1)[0]; pos -= 1
        else:
            pos -= 1
        i += L
        pos += 1          # pos counts YIELDED records only (state records are not positions)


class Maps:
    def __init__(self):
        self.name = {}
        if DB:
            c = sqlite3.connect(DB)
            rows = sorted(c.execute('SELECT f.va, r.body_start, r.body_end FROM functions f JOIN ranges r USING(va)'))
            for va, a, s in c.execute('SELECT va, name_auto, name_assigned FROM functions'):
                self.name[va] = s or a
        else:
            rows = []
            for line in open(FUNCS_TSV):
                if line.startswith('#'): continue
                va, bs, be, nm = line.rstrip('\n').split('\t')
                va = int(va, 16)
                if bs != '-': rows.append((va, int(bs, 16), int(be, 16)))
                if nm: self.name[va] = nm
            rows.sort()
        self.starts = [r[0] for r in rows]
        self.ends = [r[2] if r[2] else r[0] for r in rows]
        # @k10d headers: canonical names + origVA, and name -> origVA
        sys.path.insert(0, os.path.join(FWC, 'scripts'))
        import k10d_headers                      # root AND interior entries (merged harvests)
        n2o = {}
        for nm, va, _p in k10d_headers.all_entries():
            n2o[nm] = va; self.name[va] = nm
        # lib911 routines stock links too (scripts/data/lib911_in_stock.tsv). Two kinds:
        #  - C library functions (memcmp at 0x10545108, strlen, sprintf, ...): the C calls them by name, stock calls
        #    the same code -- a REAL call on both sides, named by its library name; ours (a LIB symbol in the link
        #    map) is mapped to stock's address below.
        #  - compiler arithmetic helpers (__udivi, __divd, __mulf, ...): whether a division or a float op is a call
        #    or inline is the compiler's choice (stock inlines most unsigned divisions with div0u/div1 and calls
        #    __udivi elsewhere), not behaviour -- TRANSPARENT on both sides, like the candidate's own runtime calls.
        lib_in_stock = {}
        self.stock_helpers = set()
        lp = os.path.join(H, 'data', 'lib911_in_stock.tsv')
        if os.path.exists(lp):
            for line in open(lp):
                f = line.split('\t')
                if len(f) < 2 or line.startswith('#'): continue
                va, sym_ = int(f[0], 16), f[1].strip()
                if sym_.startswith('__'):
                    self.stock_helpers.add(va); continue
                lib_in_stock[sym_[1:]] = va                       # link-map names drop the leading '_'
                self.name[va] = sym_[1:]                          # the C source calls it by this name
        for va, nm in list(self.name.items()):
            n2o.setdefault(nm, va)
        # link map: packed symbol addresses
        sym = re.compile(r'^\s*([0-9A-Fa-f]{8})\(ABS\)\s+Addr\.\s+\S+\s+@?_(\w+)')
        pk = {}
        # TRANSPARENT callees, skipped in call sequences on whichever side they occur (the candidate's addresses
        # are above CODEBASE and stock's below it, so one set serves both): the candidate's syscall trap thunks
        # (stock issues INT #0x40 inline; we call a LDI:32/INT/RET thunk) and its fcc runtime LIB helpers, and
        # stock's own copies of the arithmetic helpers (above)
        self.traps = set(self.stock_helpers)
        if os.path.exists(MAPF):
            for line in open(MAPF, encoding='latin-1'):
                m = sym.match(line)
                if not m: continue
                a = int(m.group(1), 16)
                if a < CODEBASE or a >= ROM_HI: continue
                nm = m.group(2)
                if nm.startswith('__trap_'): self.traps.add(a)
                # a gcc image's runtime helpers (libgcc: __modsi3, __udivsi3, __mulsi3, ...) are TRANSPARENT like fcc's
                # LIB helpers: whether arithmetic is inlined or called is the compiler's choice, not behaviour
                if re.match(r'fr60_(udivrem|divrem|\w+div\w*)$|__(u?(div|mod|mul)[sdh]i3|ashl|ashr|lshr|cmp|ucmp|neg|ffs|clz|ctz|popcount|bswap|\w+[sd]f\d)', nm):
                    self.traps.add(a)
                if re.search(r'\bAddr\.\s+LIB\b', line):
                    if nm in lib_in_stock:                   # a C library function stock calls too: a real call
                        pk.setdefault(a, lib_in_stock[nm]); continue
                    self.traps.add(a)                        # an arithmetic helper (__divi/__udivi/__divd/...)
                ov = n2o.get(nm)
                if ov is None:
                    mm = re.match(r'(?:FUN|thunk_FUN|isr_stub)_([0-9a-fA-F]{8})$', nm)
                    if mm: ov = int(mm.group(1), 16)
                pk.setdefault(a, ov)          # None = packed label we can't place
        self.pstarts = sorted(pk)
        # libgcc helpers call internal routines that have no map symbol: a call to any address between a transparent
        # helper's entry and the next map symbol is transparent too
        starts = sorted(set(self.pstarts) | self.traps)
        # A range also ends at the next STOCK function entry: in an in-place image (CODEBASE 0x10000000) the
        # candidate's traps sit among stock code, and a range bounded only by the next map symbol swept over
        # whole stock functions -- the C library functions after stock's arithmetic helpers (memcpy, strlen,
        # ...: real calls, above) and, depending on the candidate's layout, unrelated stock functions.
        self.trap_ranges = []
        for s in sorted(self.traps):
            k = bisect.bisect_right(starts, s)
            end = starts[k] if k < len(starts) else s + 0x400
            j = bisect.bisect_right(self.starts, s)
            if j < len(self.starts): end = min(end, self.starts[j])
            self.trap_ranges.append((s, end))
        self.porig = [pk[a] for a in self.pstarts]
        self.cbin = open(CAND_BIN, 'rb').read() if os.path.exists(CAND_BIN) else b''

    def is_trap(self, a):
        if a in self.traps: return True
        k = bisect.bisect_right(self.trap_ranges, (a, 1 << 40)) - 1
        return k >= 0 and self.trap_ranges[k][0] <= a < self.trap_ranges[k][1]

    def veneer(self, a):
        """harvested asm reaches out-of-range callees through a VENEER after its body:
        LDI:32 #target,R12 ; JMP @R12 (9f8c tttt tttt 970c). A call into one IS a call to target."""
        o = a - 0x10000000
        b = self.cbin[o:o + 8]
        if len(b) == 8 and b[0:2] == b'\x9f\x8c' and b[6:8] == b'\x97\x0c':
            return struct.unpack('>I', b[2:6])[0]
        return None

    def fn(self, a, cand):
        """code address -> (origVA function, exact_entry) or (None, False)."""
        if not (ROM_LO <= a < ROM_HI):
            return None, False
        if cand and a >= CODEBASE:
            v = self.veneer(a)
            if v is not None: return self.fn(v, cand)
            k = bisect.bisect_right(self.pstarts, a) - 1
            if k < 0: return None, False
            return self.porig[k], self.pstarts[k] == a
        k = bisect.bisect_right(self.starts, a) - 1
        if k < 0 or a > self.ends[k]: return None, False      # past the body: data, not code
        return self.starts[k], self.starts[k] == a

    def label(self, a, cand, entry=False):
        f, exact = self.fn(a, cand)
        if entry and not exact and not (cand and a >= CODEBASE):
            # a CALL lands on a function entry: an address the stock catalog does not start a function at is an
            # uncatalogued function, named as recovery names it (FUN_<addr>) -- never the preceding catalogued
            # function with '+?', which made one function look like two ('format_integer_as_four_digits+?' on
            # the stock side, 'FUN_1047796e' on the candidate side)
            return self.name.get(a, 'FUN_%08x' % a)
        if f is None and not cand and ROM_LO <= a < ROM_HI:
            # past a catalogued end but before the next function: the catalog stops many functions short
            # (code reached by far jumps after the body, e.g. dispatch_event_queue_items ends at 0x10514783 in
            # the catalog, at 0x10514ce1 in fact). A return address there is code of the preceding function;
            # left raw it differs from the candidate's 'name+?' and the diff reports a call divergence that is
            # not one (t21 #360 on capture hid the real argument difference 24 calls later).
            k = bisect.bisect_right(self.starts, a) - 1
            if k >= 0 and (k + 1 == len(self.starts) or a < self.starts[k + 1]):
                f, exact = self.starts[k], False
        if f is None:
            return '0x%08x' % a
        nm = self.name.get(f, 'FUN_%08x' % f)
        return nm if exact else nm + '+?'


_R4 = {}
def reads_r4(va):
    """does the ORIGINAL function at va read r4 before writing it? (entry liveness, straight-line
    from the entry up to the first transfer). Decides whether an r4 difference is a real argument
    difference or a dead leftover register."""
    if va in _R4: return _R4[va]
    sys.path.insert(0, os.path.join(FWC, 'scripts')); import frdis
    pc, res = va, False
    for _ in range(64):
        t, L = frdis.dis1(pc); k = frdis.flow(pc)[0]
        ops = t.split(None, 1)[1] if ' ' in t else ''
        parts = [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []
        srcs, dst = (parts[:-1], parts[-1]) if len(parts) > 1 else (parts, None)
        if t.startswith('int '):
            res = True; break                       # a kernel trap: the service reads its arguments from r4..r7
        if any(re.search(r'\br4\b', x) for x in srcs) or (dst and '@' in dst and re.search(r'\br4\b', dst)):
            res = True; break
        if dst and re.fullmatch(r'r4', dst) and t.startswith(('cmp', 'btst')):
            res = True; break                       # compares read their last operand
        if dst and re.fullmatch(r'r4', dst) and not t.startswith(('st ', 'sth ', 'stb ', 'cmp', 'btst')):
            break                                   # written first
        if k != 'other':
            # a delayed transfer (call:d / jmp:d / ret:d / bxx:d) runs the next instruction first
            if t.split(None, 1)[0].endswith(':d'):
                t2, _ = frdis.dis1(pc + L)
                ops2 = t2.split(None, 1)[1] if ' ' in t2 else ''
                p2 = [x.strip() for x in re.split(r',(?![^()]*\))', ops2)] if ops2 else []
                s2, d2 = (p2[:-1], p2[-1]) if len(p2) > 1 else (p2, None)
                if any(re.search(r'\br4\b', x) for x in s2) or (d2 and '@' in d2 and re.search(r'\br4\b', d2)) \
                        or (d2 and re.fullmatch(r'r4', d2) and t2.startswith(('cmp', 'btst'))):
                    res = True
            break
        pc += L
    _R4[va] = res
    return res

_SP = {}
def is_stack(task, a, sp=None):
    # stack-local = within the live stack window; uses the stack page the decoder last saw
    p = _SP.get('cur', 0)
    return p and p - 0x4000 <= a < p + 0x8000


_STOCK_IMG = []
def same_bytes(M, v, n=8):
    if not _STOCK_IMG:
        _STOCK_IMG.append(open(os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN'), 'rb').read())
    o = v - 0x10000000
    a, b = M.cbin[o:o + n], _STOCK_IMG[0][o:o + n]
    return len(a) == n and a == b

def val_fn(M, v, cand):
    """the function a stored/passed VALUE points into, or None. In an in-place image the candidate's map knows
    symbol STARTS only, so a table pinned at its stock address (a vtable, a pointer table) would take the name
    of whatever function precedes it: a non-entry value where the candidate holds stock's own bytes is the same
    object at the same address in both images, and stays a number."""
    f, exact = M.fn(v, cand)
    if f is not None and cand and not exact and CODEBASE <= v < 0x10800000 and same_bytes(M, v):
        return None
    return f

def norm_val(M, v, cand):
    """values that are code pointers normalize to function names; others stay raw."""
    if ROM_LO <= v < ROM_HI:
        f, exact = M.fn(v, cand)
        f = val_fn(M, v, cand)
        if f is not None:
            return '&' + M.name.get(f, 'FUN_%08x' % f) + ('' if exact else '+?')
    return '0x%x' % v


def fmt(M, r, cand):
    ic, task, t = r[0], r[1], r[2]
    if t < 0x20:
        a, v = r[3], r[4]
        w = t & 0xf; k = 'ST' if t & 0x10 else 'LD'
        loc = 'stk' if is_stack(task, a) else ('rom:' + M.label(a, cand) if ROM_LO <= a < ROM_HI else '0x%08x' % a)
        return '%s%d %s = %s' % (k, w * 8, loc, norm_val(M, v, cand))
    if t == 0x20:
        return 'CALL %s(%s) ret->%s' % (M.label(r[3], cand, entry=True), ', '.join(norm_val(M, x, cand) for x in r[5:9]), M.label(r[4], cand))
    if t == 0x21:
        return 'RET  ->%s r4=%s' % (M.label(r[3], cand), norm_val(M, r[4], cand))
    if t == 0x22:
        return 'RETI ->%s' % M.label(r[3], cand)
    if t == 0x23:
        return 'IRQ  vec%d -> %s' % (r[3], M.label(r[4], cand))
    if t == 0x24:
        return 'INT  #0x%x r12=%s' % (r[3], M.label(r[4], cand))
    if t == 0x26:
        return 'HWST%d 0x%08x = 0x%x (hardware)' % (r[3] * 8, r[4], r[5])
    if t == 0x27:
        return 'FRAME #%d shown (hash %08x)' % (r[3], r[4])
    if t == 0x25:
        return 'REGS r8=0x%x r9=0x%x r10=0x%x r11=0x%x' % r[3:7]
    return '?'


def arg(flag, default=None, conv=str):
    if flag in sys.argv:
        return conv(sys.argv[sys.argv.index(flag) + 1])
    return default


# TIMING-TOLERANT call alignment (`etr.py diff --timing`). Without it, call #N is compared with call #N from
# boot, and anything that shifts WHEN work happens -- the candidate needs ~9% more instructions, so timer
# ticks, polls and the scenario's idle= key presses land at other call counts -- shows up as a divergence:
# run 24 spent 40 turns on companion byte 0x80532d1f 0xf7 vs 0xff, which was UP held in the candidate
# (pressed at 51.0M) and not yet in stock (59.0M). With it, a mismatch is resynchronised when BOTH sides can
# skip ahead over calls they have been REPEATING (functions each called in its last RECENT calls: more
# iterations of a polling loop, a key handled a few polls later) to a point where the next RESYNC calls
# match. A call that is new on its side there (not in its recent history) cannot be skipped, so a real
# divergence still stops the comparison. (Cutting at the scenario's step boundaries does NOT work: a step
# fires at "settled", not at a call, so identical event-driven contexts get split at different calls --
# t3/t13/t14/t26/t35 all "diverged".)
RECENT, RESYNC, REACH = 20000, 6, 6000

def align_calls(s, c, timing):
    """s, c: one context's calls, each a tuple whose [0] is the function. Returns (pairs, div, lock): matched
    (i_s, i_c) pairs up to the first divergence; (k_s, k_c) of that divergence, None when the sequences agree
    (with timing=True: modulo repeated calls); and how many pairs precede the first resync (None: none) --
    only those compare by ARGUMENTS, after a resync the two sides did the same calls at different moments."""
    pairs = []; i = j = 0; n_s, n_c = len(s), len(c); lock = None
    while True:
        while i < n_s and j < n_c and s[i][0] == c[j][0]:
            pairs.append((i, j)); i += 1; j += 1
        if i >= n_s and j >= n_c: return pairs, None, lock
        if not timing: return pairs, (i, j), lock
        if i >= n_s or j >= n_c:
            # one side ended: its tail must be repeats (the run was cut at the same scenario point)
            side, k, n = (s, i, n_s) if i < n_s else (c, j, n_c)
            rec = {e[0] for e in side[max(0, k - RECENT):k]}
            for x in range(k, n):
                if side[x][0] not in rec: return pairs, ((x, j) if side is s else (i, x)), lock
            return pairs, None, lock
        def limit(a, ia):
            """first index from ia that is NOT a repeat on side a (a skip may not pass it)"""
            rec = {e[0] for e in a[max(0, ia - RECENT):ia]}
            x = ia
            while x < min(len(a), ia + REACH) and a[x][0] in rec: x += 1
            return x
        ls, lc = limit(s, i), limit(c, j)
        grams = {}
        for x in range(i, min(ls, n_s - RESYNC) + 1):
            grams.setdefault(tuple(e[0] for e in s[x:x + RESYNC]), x)
        best = None
        for y in range(j, min(lc, n_c - RESYNC) + 1):
            x = grams.get(tuple(e[0] for e in c[y:y + RESYNC]))
            if x is not None and (x, y) != (i, j) and (best is None or (x - i) + (y - j) < best[0]):
                best = ((x - i) + (y - j), x, y)
                if best[0] <= 1: break
        if best is None: return pairs, (i, j), lock
        if lock is None: lock = len(pairs)
        i, j = best[1], best[2]


# ---- speed: the STOCK side of a diff never changes within a case (try_fix re-runs only the candidate),
# so its call sequences and its memory snapshots are cached beside the trace, keyed by the trace's size
# and mtime and the catalog's mtime; whatever is not cached runs in a forked child IN PARALLEL with the
# candidate side. ETR_NOCACHE=1 disables both (the reference path).
import pickle
CACHE_VER = 4          # 2: call entries carry the returned r4 (RET records); 3: lib911 functions named by library name;
                       # 4: stock's arithmetic helpers transparent
def _ckey(path):
    st = os.stat(path); ct = os.stat(FUNCS_TSV).st_mtime if os.path.exists(FUNCS_TSV) else 0
    # everything the decoded labels depend on: the candidate map and image, the code base, and this file
    mt = lambda f: os.stat(f).st_mtime if os.path.exists(f) else 0
    return (CACHE_VER, st.st_size, st.st_mtime, ct, DB, MAPF, mt(MAPF), CAND_BIN, mt(CAND_BIN), CODEBASE, mt(__file__))

def _call_seqs(M, path, c):
    """per task: [(fn, CALL record, position, returned r4 or None)]. A RET goes back to the open call whose
    recorded return address it lands on (calls that never return -- tail jumps -- are skipped over)."""
    per = defaultdict(list); open_ = defaultdict(list)       # ctx -> [(return address, index or None)]
    for pos, r in enumerate(decode(path)):
        if r[2] == 0x20:
            if M.is_trap(r[3]):
                open_[r[1]].append((r[4], None)); continue
            f, _ = M.fn(r[3], c)
            per[r[1]].append([f, r, pos, None])
            open_[r[1]].append((r[4], len(per[r[1]]) - 1))
        elif r[2] == 0x21:
            st = open_[r[1]]
            for k in range(len(st) - 1, max(-1, len(st) - 9), -1):
                if st[k][0] == r[3]:
                    if st[k][1] is not None: per[r[1]][st[k][1]][3] = r[4]
                    del st[k:]
                    break
    return {k: [tuple(e) for e in v] for k, v in per.items()}

def _cache_load(fname, key):
    try:
        with open(fname, 'rb') as fh:
            k, v = pickle.load(fh)
        return v if k == key else None
    except Exception:
        return None

def _cache_save(fname, key, v):
    tmp = fname + '.%d.tmp' % os.getpid()
    with open(tmp, 'wb') as fh: pickle.dump((key, v), fh, protocol=pickle.HIGHEST_PROTOCOL)
    os.replace(tmp, fname)

def _in_child(fn):
    """run fn() in a forked child (its result goes through a temp pickle); returns a join() -> result"""
    import tempfile
    fd, out = tempfile.mkstemp(suffix='.pkl'); os.close(fd)
    pid = os.fork()
    if pid == 0:
        try:
            with open(out, 'wb') as fh: pickle.dump(fn(), fh, protocol=pickle.HIGHEST_PROTOCOL)
            os._exit(0)
        except BaseException:
            os._exit(1)
    def join():
        _, st = os.waitpid(pid, 0)
        try:
            if st != 0: raise RuntimeError('etr child failed (%d)' % st)
            with open(out, 'rb') as fh: return pickle.load(fh)
        finally:
            os.unlink(out)
    return join

def both_call_seqs(M, spath, cpath):
    """(stock per-task calls, candidate per-task calls); stock from its cache when valid"""
    if os.environ.get('ETR_NOCACHE'): return _call_seqs(M, spath, False), _call_seqs(M, cpath, True)
    fname = spath + '.calls.pkl'; key = _ckey(spath)
    S = _cache_load(fname, key)
    if S is not None: return S, _call_seqs(M, cpath, True)
    join = _in_child(lambda: _call_seqs(M, spath, False))
    C = _call_seqs(M, cpath, True)
    S = join()
    try: _cache_save(fname, key, S)
    except OSError: pass
    return S, C

def both_snapshots(spath, req_s, cpath, req_c):
    """memreplay snapshots of both sides; stock answers cached across runs, the rest in parallel"""
    import memreplay
    if os.environ.get('ETR_NOCACHE'): return memreplay.snapshots(spath, req_s), memreplay.snapshots(cpath, req_c)
    fname = spath + '.snaps.pkl'; key = _ckey(spath)
    have = _cache_load(fname, key) or {}
    miss = sorted(set(req_s) - set(have))
    join = _in_child(lambda: memreplay.snapshots(spath, miss)) if miss else None
    sc = memreplay.snapshots(cpath, req_c)
    if join:
        have.update(join())
        try: _cache_save(fname, key, have)
        except OSError: pass
    return {k: have[k] for k in set(req_s)}, sc



# ---- fdiff fast path -------------------------------------------------------------------------------
# fdiff compares, per context, the store multiset of every matched call.  Holding a record + Counter per
# call for the whole 3.4 GB stock trace cost ~12 GB per gate and a full stock decode every time.  The fast
# path keeps, per context, only each call's function and a digest of its store multiset (a frame's stores
# are complete once it is popped: stores go to the innermost open frame), caches stock's digests, and
# prints the usual "stores identical" lines when every context matches.  Any store divergence falls back
# to the full comparison below, so divergence reports are produced exactly as before.
#
# Stock frames depend on: the stock trace, the stock catalog (M.starts/ends: M.fn and val_fn with
# cand=False), the stack pages, the --task filter -- all in the cache key -- and on M.is_trap of every
# stock call target, which also reads the CANDIDATE's map: those decisions are stored with the cache and
# re-checked on every use.
import array, hashlib
from collections import Counter
FDIG_VER = 1
# the code that labels and groups records: a cache built by another worktree's identical etr.py is valid,
# one built by different code is not (mtimes differ across worktrees, content does not)
_SRC_HASH = hashlib.blake2b(open(__file__, 'rb').read(), digest_size=16).hexdigest()

def _fdig(cnt):
    return hashlib.blake2b(repr(sorted(cnt.items(), key=repr)).encode(), digest_size=16).digest()

def _frame_digests(M, path, c, pages, want):
    """{ctx: (array('Q') of call functions (None -> 0), bytearray of 16-byte store digests)}, and
    {call target: is_trap}.  Mirrors fdiff's frames() record for record."""
    in_stack = lambda a: any(p - 0x4000 <= a < p + 0x8000 for p in pages)
    fs = defaultdict(lambda: array.array('Q')); dg = defaultdict(list)
    open_ = defaultdict(list); cnt = {}; traps = {}
    for r in decode(path):
        ctx = r[1]
        if want is not None and ctx != want: continue
        t = r[2]
        if t == 0x20:
            a = r[3]
            tr = traps.get(a)
            if tr is None: tr = traps[a] = M.is_trap(a)
            if tr:
                open_[ctx].append(None); continue
            f, _ = M.fn(a, c)
            fs[ctx].append(f or 0); dg[ctx].append(None)
            i = len(dg[ctx]) - 1
            open_[ctx].append(i); cnt[(ctx, i)] = Counter()
        elif t == 0x21:
            if open_[ctx]:
                i = open_[ctx].pop()
                if i is not None: dg[ctx][i] = _fdig(cnt.pop((ctx, i)))
        elif t & 0x10 and t < 0x20:
            st = open_[ctx]; k = len(st) - 1
            while k >= 0 and st[k] is None: k -= 1
            if k < 0: continue
            if in_stack(r[3]): continue
            v = r[4]
            if ROM_LO <= v < ROM_HI:
                f = val_fn(M, v, c); v = ('fn', f) if f is not None else v
            elif in_stack(v):
                v = ('stk', 0)
            cnt[(ctx, st[k])][((t & 0xf) * 8, r[3], v)] += 1
    for (ctx, i), cc in cnt.items():                     # frames still open at the end of the trace
        dg[ctx][i] = _fdig(cc)
    return {ctx: (fs[ctx], bytearray(b''.join(dg[ctx]))) for ctx in dg}, traps

def _stock_pages(path, stack_pages):
    """stack_pages() of the stock trace, cached"""
    if os.environ.get('ETR_NOCACHE'): return stack_pages(path)
    st = os.stat(path); key = ('pages', FDIG_VER, st.st_size, st.st_mtime, _SRC_HASH)
    fname = path + '.pages.pkl'
    v = _cache_load(fname, key)
    if v is None:
        v = stack_pages(path)
        try: _cache_save(fname, key, v)
        except OSError: pass
    return v

# fdiff compares stores only over each context's ALIGNED prefix (calls until the stock and candidate call
# sequences first differ).  Interrupt/task contexts whose interleaving depends on code timing (irq41, irq50,
# t1, ...) align only a few calls on every good run, so their prefix length means nothing.  The anchor
# contexts align fully on good runs (irq24, the timer ISR: 39300 of 39300); one of them aligning far less --
# e.g. a name skew between this etr.py and the candidate map (irq24 3 of 39300) -- means stores were compared
# over almost nothing, and must not read as "stores identical".
# ETR_FDIFF_ANCHORS: comma list of anchor contexts.  A bare name must align >= 95% of its calls (irq24 always
# aligns fully on good runs); "name:N" must align at least N calls -- for contexts whose natural ceiling is
# partial (t0 aligns 211 of ~1254 on good runs, then boot timing interleaves), so a collapse (t0 3 of 1254)
# still fails without the natural 211 failing.
def _fdiff_anchor_spec(text):
    spec = {}
    for a in (x.strip() for x in text.split(',')):
        if not a: continue
        name, _, floor = a.partition(':')
        spec[name] = int(floor) if floor else None
    return spec
FDIFF_ANCHORS = _fdiff_anchor_spec(os.environ.get('ETR_FDIFF_ANCHORS', 'irq24,t0:200'))
FDIFF_MIN_CALLS = 100        # a percentage anchor this short is too small to judge
FDIFF_MIN_ALIGNED = 0.95

def _fdiff_alignment_verdict(lines, anchors=None):
    """exit status for fdiff: 0, or 3 (printed) when an anchor context aligned too little or is missing"""
    anchors = FDIFF_ANCHORS if anchors is None else anchors
    seen, bad = set(), []
    for line in lines:
        m = re.match(r'(\S+): \d+ matched calls, stores identical \(aligned (\d+) of (\d+)\)', line)
        if not m or m.group(1) not in anchors: continue
        ctx, k, n = m.group(1), int(m.group(2)), int(m.group(3))
        seen.add(ctx)
        floor = anchors[ctx]
        if floor is None:
            if n >= FDIFF_MIN_CALLS and k < FDIFF_MIN_ALIGNED * n: bad.append('%s %d/%d' % (ctx, k, n))
        elif k < floor:
            bad.append('%s %d/%d (needs >= %d)' % (ctx, k, n, floor))
    bad += ['%s missing' % a for a in anchors if a not in seen]
    if bad:
        print('fdiff: ALIGNMENT COLLAPSE (stores compared over too few calls): %s' % ', '.join(bad))
        return 3
    return 0

def _fdiff_fast(M, spath, cpath, pages, want):
    """the output lines when every context's matched calls have identical stores, else None"""
    if os.environ.get('ETR_NOCACHE'): return None
    st = os.stat(spath)
    cat = hashlib.blake2b(array.array('Q', M.starts).tobytes() + array.array('Q', M.ends).tobytes(),
                          digest_size=16).hexdigest()
    key = ('fdig', FDIG_VER, st.st_size, st.st_mtime, cat, tuple(sorted(pages)), want,
           _SRC_HASH)
    fname = spath + '.fdig.pkl'
    v = _cache_load(fname, key)
    if v is not None and any(M.is_trap(a) != tr for a, tr in v[1].items()):
        v = None                                          # a stock call's transparency changed: rebuild
    if v is None:
        v = _frame_digests(M, spath, False, pages, want)
        try: _cache_save(fname, key, v)
        except OSError: pass
    S, _ = v
    C, _ = _frame_digests(M, cpath, True, pages, want)
    ctxs = [want] if (want is not None and want in S and want in C) else sorted(set(S) & set(C))
    out = []
    for ctx in ctxs:
        (sf, sd), (cf, cd) = S[ctx], C[ctx]
        n = min(len(sf), len(cf)); k = 0
        while k < n and sf[k] == cf[k]: k += 1
        if sd[:16 * k] != cd[:16 * k]: return None       # a store divergence: the full comparison reports it
        out.append('%s: %d matched calls, stores identical (aligned %d of %d)' % (ctx, k, k, n))
    return out


def main():
    cmd = sys.argv[1]
    cand = '--cand' in sys.argv
    M = Maps()
    if cmd == 'dump':
        fr, cnt = arg('--from', 0, int), arg('--count', 10 ** 12, int)
        for k, r in enumerate(decode(sys.argv[2])):
            if k < fr: continue
            if k >= fr + cnt: break
            print('%10d %-7s %s' % (r[0], r[1], fmt(M, r, cand)))
    elif cmd == 'tail':
        N = arg('--n', 60, int)
        from collections import deque
        per = defaultdict(lambda: deque(maxlen=N)); last = 0; tot = 0
        for r in decode(sys.argv[2]):
            per[r[1]].append(r); last = r[0]; tot += 1
        print('records=%d last-icount=%d tasks=%d' % (tot, last, len(per)))
        for task, dq in sorted(per.items(), key=lambda kv: kv[1][-1][0]):
            print('=== %s  last ic=%d' % (task, dq[-1][0]))
            for r in dq:
                print('  %10d %s' % (r[0], fmt(M, r, cand)))
    elif cmd == 'stkdiff':
        # STACK-ARGUMENT diff (needs FRN_ETRACE_STKARGS=1 on both runs). r4-r7 are compared by diff; arguments 5+
        # travel on the stack, where a dropped or garbage argument is otherwise invisible. Per context, the k-th
        # call of each function in stock is paired with the k-th in the candidate; the slots compared are those
        # the STOCK callee is seen to load from [sp, sp+16) before its first nested call or its return.
        def collect(path, side_cand):
            out = defaultdict(lambda: defaultdict(list))      # ctx -> fn -> [(ic, sp, words, read-slot set)]
            open_ = {}                                        # ctx -> [fn, sp, words, reads, ic] of the innermost call
            last_call = {}
            for r in decode(path):
                ic, ctx, ty = r[0], r[1], r[2]
                if ty == 0x20:
                    if ctx in open_: out[ctx][open_[ctx][0]].append(tuple(open_.pop(ctx)[1:]))
                    last_call[ctx] = M.label(r[3], side_cand, entry=True)
                elif ty == 0x28 and ctx in last_call:
                    open_[ctx] = [last_call.pop(ctx), r[3], r[4:8], set(), ic]
                elif ty < 0x10 and ctx in open_:              # a LOAD inside the callee, before any nested call
                    sp = open_[ctx][1]
                    if sp <= r[3] < sp + 16: open_[ctx][3].add((r[3] - sp) // 4)
                elif ty == 0x21 and ctx in open_:
                    out[ctx][open_[ctx][0]].append(tuple(open_.pop(ctx)[1:]))
            return out
        S, C = collect(sys.argv[2], False), collect(sys.argv[3], True)
        shown = 0
        for ctx in sorted(S):
            first = None
            for fn, scalls in S[ctx].items():
                ccalls = C.get(ctx, {}).get(fn, [])
                for k, (sp, sw, reads, ic) in enumerate(scalls):
                    if k >= len(ccalls) or not reads: continue
                    cw = ccalls[k][1]
                    bad = [s for s in sorted(reads) if sw[s] != cw[s]]
                    if bad and (first is None or ic < first[0]):
                        first = (ic, fn, k, bad, sw, cw)
            if first:
                ic, fn, k, bad, sw, cw = first
                print('%s: first STACK-ARG divergence at stock ic %d: %s call #%d, slot(s) %s  stock [%s]  cand [%s]' % (
                    ctx, ic, fn, k, ','.join('sp+%d' % (4 * s) for s in bad),
                    ' '.join('%08x' % w for w in sw), ' '.join('%08x' % w for w in cw)))
                shown += 1
        print('stkdiff: %d context(s) with a stack-argument divergence' % shown, file=sys.stderr)
    elif cmd == 'calls':
        want = arg('--task', None)
        depth = defaultdict(int)
        for r in decode(sys.argv[2]):
            if want is not None and r[1] != want: continue
            if r[2] == 0x20:
                print('%10d %-7s %s%s' % (r[0], r[1], '  ' * min(depth[r[1]], 40), fmt(M, r, cand))); depth[r[1]] += 1
            elif r[2] == 0x21:
                depth[r[1]] = max(0, depth[r[1]] - 1)
    elif cmd == 'fdiff':
        # FRAME-LEVEL effect diff: align calls per context (by function), then compare each matched
        # call's OWN stores (excluding nested calls, which get their own frames). Stack accesses are
        # dropped (layouts differ), code-pointer values compare by function, order is ignored
        # (compilers schedule stores differently) — width, address and value are not.
        from collections import Counter
        def stack_pages(path):
            # every page the trace ever used as a stack (SPPG records): task stacks, the boot stack
            # and the SYSTEM stack a syscall switches to after the call frame was opened
            data = _data(path); pages = set(); i = 4
            while i < len(data):
                t = data[i]; L = LEN.get(t)
                if L is None: break
                if t == 0x30: pages.add(struct.unpack_from('<I', data, i + 1)[0])
                i += L
            return pages
        want = arg('--task', None)
        ALLPAGES = _stock_pages(sys.argv[2], stack_pages) | stack_pages(sys.argv[3])   # union: a stack one run never used is still a stack
        def frames(path, c):
            pages = ALLPAGES
            in_stack = lambda a: any(p - 0x4000 <= a < p + 0x8000 for p in pages)
            per = defaultdict(list)          # ctx -> [(fn, callrec, Counter(stores), ret_r4)]
            open_ = defaultdict(list)        # ctx -> stack of frame indices (None = transparent)
            for r in decode(path):
                ctx = r[1]
                if want is not None and ctx != want: continue
                if r[2] == 0x20:
                    if M.is_trap(r[3]):
                        open_[ctx].append(None); continue
                    f, _ = M.fn(r[3], c)
                    per[ctx].append([f, r, Counter(), None])
                    open_[ctx].append(len(per[ctx]) - 1)
                elif r[2] == 0x21:
                    if open_[ctx]:
                        i = open_[ctx].pop()
                        if i is not None: per[ctx][i][3] = r[4]
                elif r[2] & 0x10 and r[2] < 0x20:
                    st = [x for x in open_[ctx] if x is not None]
                    if not st: continue
                    callrec = per[ctx][st[-1]][1]
                    if in_stack(r[3]): continue
                    v = r[4]
                    if ROM_LO <= v < ROM_HI:
                        f = val_fn(M, v, c); v = ('fn', f) if f is not None else v
                    elif in_stack(v):
                        v = ('stk', 0)                 # a stack address stored as data (saved SP)
                    per[ctx][st[-1]][2][((r[2] & 0xf) * 8, r[3], v)] += 1
            return per
        fast = _fdiff_fast(M, sys.argv[2], sys.argv[3], ALLPAGES, want)
        if fast is not None:
            for line in fast: print(line)
            sys.exit(_fdiff_alignment_verdict(fast))
        S = frames(sys.argv[2], False); C = frames(sys.argv[3], True)
        ctxs = [want] if (want is not None and want in S and want in C) else sorted(set(S) & set(C))
        lines, diverged = [], False
        for ctx in ctxs:
            s, c = S[ctx], C[ctx]; n = min(len(s), len(c)); k = 0
            while k < n and s[k][0] == c[k][0]: k += 1
            for j in range(k):
                if s[j][2] != c[j][2]:
                    only_s = s[j][2] - c[j][2]; only_c = c[j][2] - s[j][2]
                    fmtst = lambda d: ', '.join('ST%d %08x=%s' % (w, a, ('stk' if v[0] == 'stk' else '&' + M.name.get(v[1], '?')) if isinstance(v, tuple) else hex(v)) for (w, a, v) in sorted(d, key=str))[:300]
                    print('%s: first STORE divergence in matched call #%d %s' % (ctx, j, fmt(M, s[j][1], False)[:70]))
                    print('     stock only: %s' % fmtst(only_s))
                    print('     cand  only: %s' % fmtst(only_c))
                    diverged = True
                    break
            else:
                line = '%s: %d matched calls, stores identical (aligned %d of %d)' % (ctx, k, k, n)
                print(line); lines.append(line)
        if diverged: sys.exit(2)
        sys.exit(_fdiff_alignment_verdict(lines))
    elif cmd == 'diff':
        ctx = arg('--ctx', 12, int)
        # --deref: an r4 that is a RAM pointer in BOTH builds diverges only if the objects it points to
        # differ (memreplay: RAM replayed from the traces' CPU + hardware stores). Without it, an equal
        # object at a different heap address (allocation order) is a divergence, and that noise could
        # become the lead or fail the boot gate.
        deref = '--deref' in sys.argv
        S, C = both_call_seqs(M, sys.argv[2], sys.argv[3])
        def argkey(v, cand, sps):
            # a pointer into ANY live stack (the current one, or one interrupted by an open trap/irq
            # frame -- a syscall passes pointers into the issuing task's stack): frame layouts differ
            # across compilers, so stack addresses compare only as 'stk'
            if any(sp and sp - 0x4000 <= v < sp + 0x8000 for sp in sps): return 'stk'
            if ROM_LO <= v < ROM_HI:
                f = val_fn(M, v, cand)
                return ('fn', f) if f is not None else v
            return v
        def ram(v): return 0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000
        timing = '--timing' in sys.argv          # see align_calls
        plan = {}; req_s = []; req_c = []
        for task in sorted(set(S) | set(C)):
            s, c = S.get(task, []), C.get(task, [])
            pairs, div, lock = align_calls(s, c, timing)
            # ARGUMENT divergences among calls that match by function: r4 only (r5..r7 are often dead
            # leftovers); stack addresses compare by stack-ness, code pointers by function. After a timing
            # resync the two sides did the same calls at different moments: their arguments (heap state,
            # counters, the key bitmap) legitimately differ, so only the lockstep prefix is compared.
            cands = []
            for js, jc in (pairs if lock is None else pairs[:lock]):
                if s[js][0] is None or not reads_r4(s[js][0]): continue
                vs, vc = s[js][1][5], c[jc][1][5]
                if vs == vc or argkey(vs, False, s[js][1][9]) == argkey(vc, True, c[jc][1][9]): continue
                both = deref and ram(vs) and ram(vc)
                cands.append((js, jc, both))
                if both:
                    req_s.append((s[js][2], vs)); req_c.append((c[jc][2], vc))
                if not both or len(cands) >= 40: break       # a non-pointer difference is final; cap the checks
            plan[task] = (s, c, div, cands)
        same = {}
        if deref and req_s:
            import memreplay
            ss, sc = both_snapshots(sys.argv[2], req_s, sys.argv[3], req_c)
            # words compare like arguments: code pointers by function, stack addresses as 'stk' (the
            # stack pages live at the call), plain values raw
            sp_of = {}
            for task in plan:
                s_, c_ = plan[task][:2]
                for e in s_: sp_of[('s', e[2])] = e[1][9]
                for e in c_: sp_of[('c', e[2])] = e[1][9]
            for (ps, vs), (pc, vc) in zip(req_s, req_c):
                same[(ps, pc)] = memreplay.same_object(ss[(ps, vs)], sc[(pc, vc)],
                                                       lambda v, _p=sp_of[('s', ps)]: argkey(v, False, _p),
                                                       lambda v, _p=sp_of[('c', pc)]: argkey(v, True, _p))
        for task in sorted(plan):
            s, c, div, cands = plan[task]
            ad = None
            for js, jc, both in cands:
                if both and same.get((s[js][2], c[jc][2])): continue    # different address, same object
                ad = (js, jc); break
            rd = None
            for js, jc in (pairs if lock is None else pairs[:lock]):
                if js is None or jc is None or js >= len(s) or jc >= len(c): break   # one side has ended
                if len(s[js]) < 4 or len(c[jc]) < 4: break
                vs, vc = s[js][3], c[jc][3]
                if vs is None or vc is None or vs == vc: continue
                if not reads_r4(s[js][1][4]): continue        # stock's caller ignores r4 after this call
                if argkey(vs, False, s[js][1][9]) == argkey(vc, True, c[jc][1][9]): continue
                rd = (js, jc, vs, vc); break
            if rd is not None:
                print('%s: first RETURN VALUE divergence at call #%d%s: %s returned 0x%x in stock, 0x%x in the '
                      'candidate (and stock\'s caller uses it)' % (task, rd[0], '' if rd[0] == rd[1] else ' (cand #%d)' % rd[1],
                                                                  fmt(M, s[rd[0]][1], False)[:70], rd[2], rd[3]))
            if ad is not None:
                print('%s: first r4 ARG divergence at call #%d%s:  S: %s   C: %s' % (
                    task, ad[0], '' if ad[0] == ad[1] else ' (cand #%d)' % ad[1],
                    fmt(M, s[ad[0]][1], False)[:80], fmt(M, c[ad[1]][1], True)[:80]))
            if div is None:
                print('%s: %d calls identical%s' % (task, len(s), '' if len(s) == len(c) else
                      ' (timing-tolerant; cand %d calls, the difference is repeated calls)' % len(c)))
                continue
            ks, kc = div
            print('%s: stock %d calls, cand %d calls, first divergence at call #%d%s' % (
                task, len(s), len(c), ks, '' if ks == kc else ' (cand #%d)' % kc))
            for d in range(-ctx, ctx):
                js, jc = ks + d, kc + d
                if js < 0 and jc < 0: continue
                a_ = fmt(M, s[js][1], False) if 0 <= js < len(s) else '-'
                b_ = fmt(M, c[jc][1], True) if 0 <= jc < len(c) else '-'
                tag = ('%6d' % js) if js == jc else ('%6d/%d' % (js, jc))
                print('  %s %s  S: %-70s  C: %s' % ('>>' if d == 0 else '  ', tag, a_[:70], b_))
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
