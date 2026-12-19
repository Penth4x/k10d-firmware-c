#!/usr/bin/env python3
"""gen_inplace_gnu_lk.py -- GNU ld script that places the gcc main firmware IN PLACE, in stock's own flash layout.

No relocation: every code/const input section lands in the flash AREA its stock original lives in (sector 0, boot
block, main below / above the boot block), inside the holes stock's code left there (stock code extents + erased
runs, scripts/inplace_main.py), never on stock data and never on a section the link pins at a fixed address
(LOCATEd tables DP_/FP_/VT_, .entry, crt0). The same rules as the fcc in-place link, expressed for GNU ld.

The placement is decided HERE (first-fit decreasing per area, by input section, honouring alignment) and written
as one output section per used hole with an explicit address and an explicit, wildcard-free input list, so ld
does no searching (GNU ld's --enable-non-contiguous-regions over ~800 regions x 16k objects did not finish in
30 min). Linker relaxation only shrinks code, so a placement computed from pre-relax sizes still fits.

An area that cannot hold its own sections is an ERROR (nothing silently moves to another area), except objects
with no stock address, which go to MHI.

  gen_inplace_gnu_lk.py <objects.lst> <relocated.elf> <link.cmd> <out.lk> <out.cmd>
    objects.lst    the link's object list (Makefile.gnu writes it)
    relocated.elf  a normal link of the same objects (its pinned sections are the fixed ones)
    link.cmd       the relocated link's ld arguments (its --section-start list is kept; -T/-Ttext are dropped)
    out.lk/.cmd    the in-place link script and the ld argument file that uses it
"""
import argparse, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import inplace_main as IM
import elf_sections as ES
import k10d_headers as KH

LETTER = {'SEC0': 'K', 'BOOT': 'B', 'MLO': 'L', 'MHI': 'M'}
PINNED = re.compile(r'^(DP_|FP_|VT_)[0-9a-fA-F]{8}$|^(CRT0|ENTRY)$')
SHF_ALLOC, SHF_EXECINSTR, SHT_NOBITS = 2, 4, 8
STUB = 8                                    # LDI:32 #fn,R12 ; JMP @R12
FLASHER_ROM, FLASHER_SLOT = 0x10000200, 0x15B4
FLASHER_RUN, FLASHER_RAM_LEN = 0x80000448, 0x15B4

def flasher_entries(fw):
    """RAM-flasher addresses stock MAIN firmware names (ldi:32 operands): the main -> flasher ABI"""
    import struct
    out = set()
    for o in range(0x10000, 0x800000, 2):
        if 0xF0000 <= o < 0x100000: continue
        if fw[o] == 0x9f and fw[o + 1] & 0xf0 == 0x80:
            v = struct.unpack_from('>I', fw, o + 2)[0]
            if FLASHER_RUN <= v < FLASHER_RUN + FLASHER_RAM_LEN: out.add(v)
    return out

def stock_entry_pairs(obj):
    """[(name, va), ...] declared by an object's source (@k10d headers)."""
    m = re.search(r'/(?:obj|genobj)/(.+)\.o$', obj)
    if not m: return []
    base = m.group(1)
    for src in (os.path.join(ROOT, 'cpu', 'src', base + '.c'), os.path.join(ROOT, 'cpu', 'gen', os.path.basename(base) + '.asm')):
        if os.path.exists(src):
            return KH.entries(src)
    return []

def stock_entries(obj):
    """every stock address an object's source declares (@k10d lines: the entry, and interior entries of a harvest)"""
    return {va for _n, va in stock_entry_pairs(obj)}

def stock_va(obj):
    """an object's primary stock address, from its source's first @k10d header."""
    pairs = stock_entry_pairs(obj)
    return pairs[0][1] if pairs else None

def entry_symbol(obj, nm):
    """the global code symbol at offset 0 of an object's only code section (its function)"""
    out = subprocess.run([nm, '--defined-only', '-g', obj], capture_output=True, text=True, check=True).stdout.split('\n')
    s = [p[2] for p in (l.split() for l in out) if len(p) == 3 and p[1] in 'Tt' and int(p[0], 16) == 0]
    if len(s) != 1: sys.exit('in-place: %s: cannot tell its entry symbol (%s)' % (obj, s))
    return s[0]

def data_abi(fw):
    """functions one layer reaches through a POINTER held in another layer's data, which flash_abi.tsv (code
    references only) does not list: the interrupt vector table in sector 0 (TBR 0x10003C00) pointing at handlers
    in main, and pointer tables in main data pointing at sector-0 functions. Those targets must also be at their
    stock addresses, or a mixed sector 0 / main pair dispatches into the wrong code."""
    import bisect, struct
    ext = [tuple(int(x, 16) for x in l.split()[:2]) for l in open(os.path.join(HERE, 'data', 'cpu_code_extents.tsv')) if not l.startswith('#')]
    starts = sorted(a for a, b in ext); end = dict(ext)
    def incode(x):
        k = bisect.bisect_right(starts, x) - 1
        return k >= 0 and x <= end[starts[k]]
    def layer(x):
        if 0x10000000 <= x < 0x10010000: return 'sector0'
        if 0x100F0000 <= x < 0x10100000: return 'boot'
        if 0x10010000 <= x < 0x10800000: return 'main'
    out = {}
    for o in range(0x3C00, 0x4000, 4):                       # the vector table
        v = struct.unpack_from('>I', fw, o)[0]
        if layer(v) == 'main': out[v] = 'vector %#x' % (0x10000000 + o)
    S = set(starts)
    for o in range(0, 0x800000, 4):                          # pointer words in data, to the other layer's functions
        x = 0x10000000 + o
        if incode(x): continue
        v = struct.unpack_from('>I', fw, o)[0]
        # any code address, not only catalogued starts: kernel tables in main hold interior entries of sector-0
        # code (0x10011c20 -> 0x10008098, the continuation of initialize_rtos_kernel)
        if not v & 1 and incode(v) and layer(x) and layer(v) and {layer(x), layer(v)} == {'sector0', 'main'}:
            out.setdefault(v, 'pointer at %#x' % x)
    return out

def area_of(va):
    if va is not None:
        for n, L, lo, hi in IM.AREAS:
            if lo <= va <= hi: return n
    return 'MHI'

def pinned_ranges(elf, objdump):
    txt = subprocess.run([objdump, '-h', elf], capture_output=True, text=True, check=True).stdout
    out = []
    for m in re.finditer(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', txt, re.M):
        name, size, lma = m.group(1), int(m.group(2), 16), int(m.group(4), 16)
        if size and PINNED.match(name) and 0x10000000 <= lma < 0x10800000:
            out.append((lma, lma + size - 1))
    return out

def holes(fw, cuts):
    per = {n: [] for n, L, lo, hi in IM.AREAS}
    for lo, hi in IM.merge(IM.free_ranges(fw)):
        for n, L, alo, ahi in IM.AREAS:
            if hi < alo or lo > ahi: continue
            for x, y in IM.subtract(max(lo, alo), min(hi, ahi), cuts):
                if y - x + 1 >= 4: per[n].append([x, y + 1])      # [start, end)
    return per

def main():
    ap = argparse.ArgumentParser()
    for a in ('objects', 'elf', 'linkcmd', 'out_lk', 'out_cmd'): ap.add_argument(a)
    ap.add_argument('--objdump', default='/home/memorai/fr30-toolchain/bin/fr30-elf-objdump')
    ap.add_argument('--nm', default='/home/memorai/fr30-toolchain/bin/fr30-elf-nm')
    ap.add_argument('--as', dest='as_', default='/home/memorai/fr30-toolchain/bin/fr30-elf-as')
    ap.add_argument('--objcopy', default='/home/memorai/fr30-toolchain/bin/fr30-elf-objcopy')
    a = ap.parse_args()
    fw = open(IM.FW, 'rb').read()
    # the RAM flasher's ROM image (AT 0x10000200): its whole stock slot, whatever size ours is
    cuts = pinned_ranges(a.elf, a.objdump) + list(IM.NOT_OURS) + [(FLASHER_ROM, FLASHER_ROM + FLASHER_SLOT - 1)]
    per = holes(fw, cuts)
    # movable allocatable flash sections, per area
    # the fixed-address ABI between flash layers (docs/flash_layout.md section 2): a function one layer calls in
    # another stays at its stock address, so stock sector 0 + our main firmware (mid-update: the camera's old
    # flasher and sector 0 drive the writing of the new main; a power cut before sector 0 is written) and our
    # sector 0 + stock main both work. boot->main 0x10010000 is a flash sector base, not a call.
    abi = {}
    for l in open(os.path.join(ROOT, 'docs', 'data', 'flash_abi.tsv')):
        f = l.rstrip('\n').split('\t')
        if l.startswith('#') or len(f) < 5 or f[2] != 'function' or f[0] == f[1] or (f[0], f[1]) == ('boot', 'main'): continue
        abi[int(f[3], 16)] = f[4] or f[3]
    dab = data_abi(fw)
    vectors = {v for v, why in dab.items() if why.startswith('vector')}
    for v, why in dab.items():
        abi.setdefault(v, why)
    # where a pin may go: all stock code and erased space minus the fixed cuts, with no minimum size (a 2-byte
    # 'bra self' is a real function) and across area boundaries (a harvest can straddle sector 0 / main)
    free = [r for lo, hi in IM.merge(IM.free_ranges(fw)) for r in IM.subtract(lo, hi, cuts)]
    free = IM.merge(free)
    fstarts = sorted(x for x, y in free)
    import bisect
    def faithful(o, name, va, size):
        # the object's section bytes equal stock's at va, ignoring relocated fields: pinning it there rewrites
        # stock's own code with the same code, whatever the catalogue says about that span (stock's per-vector
        # ISR stubs are split into an 8-byte "gap" and a 32-byte extent)
        if any(c0 <= va + size - 1 and va <= c1 for c0, c1 in cuts): return False
        blob = subprocess.run([a.objcopy, '-O', 'binary', '--only-section=' + name, o, '/dev/stdout'], capture_output=True, check=True).stdout
        if len(blob) != size: return False
        rel = subprocess.run([a.objdump, '-r', '-j', name, o], capture_output=True, text=True).stdout
        mask = bytearray(size)
        for m in re.finditer(r'^([0-9a-f]{8})\s+R_FR30_(\w+)', rel, re.M):
            off = int(m.group(1), 16); w = {'48': 6, '32': 4, '20': 4, '24': 4}.get(m.group(2), 4)
            for i in range(max(0, off - 2), min(size, off + w)): mask[i] = 1
        st = fw[va - 0x10000000: va - 0x10000000 + size]
        return all(mask[i] or blob[i] == st[i] for i in range(size))

    def fits(va, size):
        # in free space, or in a catalogue gap that a header-declared entry owns: ends before the next
        # catalogued/free range and touches no fixed range (pinned tables, per-unit areas, flasher slot)
        if any(x <= va and va + size - 1 <= y for x, y in free): return True
        k = bisect.bisect_right(fstarts, va)
        nxt = fstarts[k] if k < len(fstarts) else 1 << 32
        return va + size <= nxt and not any(c0 <= va + size - 1 and va <= c1 for c0, c1 in cuts)
    items = {n: [] for n in per}
    bss, flasher, pins, stubs, seen, cands = [], [], [], [], set(), []
    for o in (l.strip() for l in open(a.objects)):
        if not o: continue
        va = stock_va(o)
        area = area_of(va)
        if area == 'BOOT': area = 'MHI'        # a user update never writes the boot block: it stays stock
        code = []
        for name, size, align, flags, typ in ES.sections(o):
            if not size or not (flags & SHF_ALLOC) or PINNED.match(name): continue
            if name == '.flasher': flasher.append((o, name)); continue
            if typ == SHT_NOBITS or name.startswith('.bss'): bss.append((o, name)); continue
            if flags & SHF_EXECINSTR: code.append((size, max(align, 1), o, name))
            else: items[area].append((size, max(align, 1), o, name, False))
        # an object whose code covers an ABI address: pinned whole at its stock address if it fits there
        # (required when the address is an interior entry of a byte-faithful harvest); an ABI address that is
        # only the object's ENTRY may instead get a jump stub there, with the function placed like any other.
        # Multi-function class .c objects (-ffunction-sections -> .text.<fn>) match ABI entries per-section.
        pairs = stock_entry_pairs(o)
        inside = sorted(va_e for _nm, va_e in pairs if va_e in abi) if code else []
        if inside:
            if len(code) == 1:
                cands.append((va, inside, code[0], area, o, None)); code = []
            else:
                name_to_va = {nm: va_e for nm, va_e in pairs}
                rem_code = []
                matched_inside = set()
                for c_sec in code:
                    sec_nm = c_sec[3]
                    fn_nm = sec_nm[6:] if sec_nm.startswith('.text.') else None
                    sec_va = name_to_va.get(fn_nm)
                    if sec_va is not None and sec_va in abi:
                        sec_area = area_of(sec_va)
                        if sec_area == 'BOOT': sec_area = 'MHI'
                        cands.append((sec_va, [sec_va], c_sec, sec_area, o, '_' + fn_nm))
                        matched_inside.add(sec_va)
                    else:
                        sec_area = area_of(sec_va) if sec_va is not None else area
                        if sec_area == 'BOOT': sec_area = 'MHI'
                        items[sec_area].append(c_sec + (True,))
                unmatched = sorted(set(inside) - matched_inside)
                if unmatched:
                    sys.exit('in-place: ABI function(s) %s in multi-section %s could not be matched to .text.<fn>' % (unmatched, o))
                code = rem_code
        elif len(code) > 1 and len(pairs) > 1:
            name_to_va = {nm: va_e for nm, va_e in pairs}
            for c_sec in code:
                sec_nm = c_sec[3]
                fn_nm = sec_nm[6:] if sec_nm.startswith('.text.') else None
                sec_va = name_to_va.get(fn_nm)
                sec_area = area_of(sec_va) if sec_va is not None else area
                if sec_area == 'BOOT': sec_area = 'MHI'
                items[sec_area].append(c_sec + (True,))
            code = []
        items[area] += [c + (True,) for c in code]
    # resolve: one claimant per stock address (a byte-faithful harvest beats a decompile of the same address:
    # the catalog has both for some functions, task #37); pin whole where it ends before the next claimed
    # address and fits the free space (required for interior entries), else an entry stub
    byva = {}
    for c in cands:
        byva.setdefault(c[0], []).append(c)
    dups = []
    for v, cs in sorted(byva.items()):
        if len(cs) > 1:
            h = [c for c in cs if '/genobj/' in c[4]]
            if len(h) != 1: sys.exit('in-place: %d objects claim stock %#x: %s' % (len(cs), v, [c[4] for c in cs]))
            dups += ['%#x: %s over %s' % (v, os.path.basename(h[0][4]), ', '.join(os.path.basename(c[4]) for c in cs if c is not h[0]))]
            for c in cs:
                if c is not h[0]: items[c[3]].append(c[2] + (True,))      # the loser stays an ordinary function
            byva[v] = h
    order = sorted(byva)
    for k, v in enumerate(order):
        va, inside, (size, al, o, name), area, _, sym_override = byva[v][0]
        nxt = order[k + 1] if k + 1 < len(order) else 1 << 32
        if va + size <= nxt and (fits(va, size) or ('/genobj/' in o and faithful(o, name, va, size))):
            pins.append((va, size, o, name)); seen.update(inside)
        elif inside == [va] and va + STUB <= nxt and va in vectors:
            sys.exit('in-place: interrupt handler %s (%#x) must be pinned whole: an LDI:32/JMP @R12 stub would clobber '
                     'R12 of the interrupted code' % (o, va))
        elif inside == [va] and va + STUB <= nxt:
            stubs.append((va, o, sym_override or entry_symbol(o, a.nm), area)); seen.add(va)
            items[area].append((size, al, o, name, True))
        else:
            sys.exit('in-place: %s (%#x, %d B, ABI entries %s) fits neither its stock slot nor a stub'
                     % (o, va, size, ', '.join('%#x' % x for x in inside)))
    # a stubbed function's symbol must BE the stock address, so every reference -- a call from the other layer,
    # a pointer in our vector table or data -- resolves to the stub: rename the body in a copy of its object
    stubdir = os.path.splitext(a.out_lk)[0] + '_abiobj'
    flstub_o = os.path.splitext(a.out_lk)[0] + '_flstubs.o'
    os.makedirs(stubdir, exist_ok=True)
    ren = {}
    redefs_by_obj = {}
    for va, o, sym, area in stubs:
        redefs_by_obj.setdefault(o, []).append((va, sym))
    for o, sym_list in redefs_by_obj.items():
        new = os.path.join(stubdir, '%08x_%s' % (sym_list[0][0], os.path.basename(o)))
        cmd = [a.objcopy]
        for _va, sym in sym_list:
            cmd += ['--redefine-sym', '%s=%s__abi_body' % (sym, sym)]
        cmd += [o, new]
        subprocess.run(cmd, check=True)
        ren[o] = new
    for k, (va, o, sym, area) in enumerate(stubs):
        stubs[k] = (va, ren[o], sym, area)
    if ren:
        fix = lambda o: ren.get(o, o)
        for n in items: items[n] = [(s, al, fix(o), nm, c) for s, al, o, nm, c in items[n]]
        bss = [(fix(o), nm) for o, nm in bss]; flasher = [(fix(o), nm) for o, nm in flasher]
        pins = [(va, s, fix(o), nm) for va, s, o, nm in pins]
    objlist = os.path.splitext(a.out_lk)[0] + '_objects.lst'
    with open(objlist, 'w') as f:
        for l in open(a.objects):
            if l.strip(): f.write(ren.get(l.strip(), l.strip()) + '\n')
    if dups: print('duplicate claims (harvest pinned, the other placed as an ordinary function): ' + '; '.join(dups))
    if not flasher:
        sys.exit('in-place: no .flasher input section (the RAM flasher objects were not renamed): refusing to link')
    missing = sorted(set(abi) - seen - {0x10008000})          # 0x10008000: the ENTRY section, pinned by the link
    loose = [v for v in missing if v in dab and not dab[v].startswith('vector')]
    if loose:
        print('WARNING: %d data-pointer ABI target(s) claimed by no object (interior label or stray value), not pinned: %s'
              % (len(loose), ', '.join('%#x (%s)' % (v, dab[v]) for v in loose)))
        missing = [v for v in missing if v not in loose]
    if missing:
        sys.exit('in-place: %d ABI functions have no object of ours to pin: %s' % (len(missing), ', '.join('%s@%#x' % (abi[v], v) for v in missing[:10])))
    # jump stubs: LDI:32 #fn,R12 ; JMP @R12 (8 bytes, stock's own veneer shape; R12 is the call-scratch register)
    stub_s = os.path.splitext(a.out_lk)[0] + '_abistubs.s'
    with open(stub_s, 'w') as f:
        for va, o, sym, area in stubs:
            f.write('\t.section .abistub_%08x,"ax"\n\t.globl %s\n\t.globl _abi_stub_%08x\n%s:\n_abi_stub_%08x:\n\tldi:32 #%s__abi_body, r12\n\tjmp @r12\n'
                    % (va, sym, va, sym, va, sym))
    stub_o = stub_s[:-2] + '.o'
    if stubs:
        subprocess.run([a.as_, '-o', stub_o, stub_s], check=True)
    used = [(va, size) for va, size, o, name in pins] + [(va, STUB) for va, *_ in stubs]
    okpin = {va for va, size, o, name in pins}
    for va, size in used:
        if va not in okpin and not fits(va, size):
            sys.exit('in-place: no room for the ABI stub at %#x' % va)
    u = sorted(used)
    for (a0, s0), (a1, s1) in zip(u, u[1:]):
        if a0 + s0 > a1:
            sys.exit('in-place: ABI pins overlap: %#x+%d runs into %#x' % (a0, s0, a1))
    per = {n: [list(x) for h in hs for x in IM.subtract(h[0], h[1] - 1, [(va, va + size - 1) for va, size in used])] for n, hs in per.items()}
    per = {n: [[x, y + 1] for x, y in hs if y - x + 1 >= 4] for n, hs in per.items()}
    per['BOOT'] = []
    # first-fit decreasing within each area: all code first, then the data after it (a hole holds one code
    # output section and one data output section, so code checkers never disassemble data)
    placed = {}                                   # (area, hole index, is_code) -> [(addr, obj, sec)]
    errors = []
    for n, its in items.items():
        hs = per[n]
        cur = [h[0] for h in hs]
        for is_code in (True, False):
            for size, al, o, name, c in sorted((x for x in its if x[4] == is_code), key=lambda t: (-t[0], t[2], t[3])):
                for i, (lo, hi) in enumerate(hs):
                    at = (cur[i] + al - 1) & ~(al - 1)
                    if at + size <= hi:
                        placed.setdefault((n, i, is_code), []).append((at, o, name)); cur[i] = at + size; break
                else:
                    errors.append('%s: no hole for %s(%s) size %d' % (n, o, name, size))
    if errors:
        print('\n'.join(errors[:20]), file=sys.stderr)
        sys.exit('in-place: %d sections do not fit their stock area' % len(errors))
    L = ['/* GENERATED by scripts/gen_inplace_gnu_lk.py -- do not edit */', 'ENTRY(_reset_entry)',
         'INCLUDE "%s"' % os.path.join(os.path.dirname(os.path.abspath(a.objects)), 'syms_linker.inc'),
         'MEMORY', '{', '    KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000',
         '    FLASHER_RAM (rwx) : ORIGIN = 0x80000448, LENGTH = 0x15B4', '}', 'SECTIONS', '{']
    for (n, i, is_code) in sorted(placed, key=lambda k: (per[k[0]][k[1]][0], not k[2])):
        lo, hi = per[n][i]
        lst = sorted(placed[(n, i, is_code)])
        L.append('    .ip%s_%s%03d 0x%08x : {' % ('' if is_code else 'd', LETTER[n], i, lst[0][0] if not is_code else lo))
        for at, o, name in lst:
            L.append('        %s(%s)' % (o, name))
        L.append('    }')
        L.append('    ASSERT(. <= 0x%08x, "in-place hole %s%03d overflows 0x%08x")' % (hi, LETTER[n], i, hi))
    for va, size, o, name in sorted(pins):
        L.append('    .abi_%08x 0x%08x : { %s(%s) }' % (va, va, o, name))
    for va, *_ in sorted(stubs):
        L.append('    .abistub_%08x 0x%08x : { %s(.abistub_%08x) }' % (va, va, stub_o, va))
    # the RAM flasher keeps stock's layout: main calls its entry points at fixed RAM addresses (stock main:
    # ldi:32 #0x8000046e / 0x8000048e / 0x80000610 / 0x80000646 / 0x8000067e), and each sector 0 brings its own
    # flasher, so a sector 0 and a main from different builds must agree on them. Each routine goes at
    # MAX(., its stock RAM address); the entries main calls are ASSERTed to land exactly there.
    flentries = sorted(flasher_entries(fw))
    byva_fl = {stock_va(o): (o, nm) for o, nm in flasher}
    missing_fl = [v for v in flentries if v not in byva_fl]
    if missing_fl: sys.exit('in-place: flasher entries main calls have no routine of ours: %s' % ', '.join(map(hex, missing_fl)))
    # relaxed sizes from the relocated link of the same objects (pre-relaxation sizes overstate by ~250 B)
    relaxed = {}
    for l in subprocess.run([a.nm, '-S', a.elf], capture_output=True, text=True, check=True).stdout.splitlines():
        q = l.split()
        if len(q) == 4 and q[3].startswith('_ramflash_'): relaxed[q[3]] = int(q[1], 16)
    # each entry: an 8-byte stub at its stock RAM address carrying the routine's name; the body is renamed
    flstubs = []
    for v in flentries:
        o, nm = byva_fl[v]
        sym = entry_symbol(o, a.nm)
        new = os.path.join(stubdir, 'fl_%08x_%s' % (v, os.path.basename(o)))
        subprocess.run([a.objcopy, '--redefine-sym', '%s=%s__abi_body' % (sym, sym), o, new], check=True)
        ren[o] = new
        flasher = [(new if x == o else x, y) for x, y in flasher]
        flstubs.append((v, sym))
    with open(objlist, 'w') as f:
        for l in open(a.objects):
            if l.strip(): f.write(ren.get(l.strip(), l.strip()) + '\n')
    # gaps between the stubs, then first-fit decreasing by relaxed size (2-byte aligned)
    edges = [FLASHER_RUN] + [x for v in flentries for x in (v, v + STUB)] + [FLASHER_RUN + FLASHER_RAM_LEN]
    gaps = [[edges[i], edges[i + 1]] for i in range(0, len(edges), 2)]
    cur = [g[0] for g in gaps]; packs = [[] for g in gaps]
    def rsize(o):
        sym = entry_symbol(o, a.nm)
        sym = sym[:-len('__abi_body')] if sym.endswith('__abi_body') else sym
        if sym not in relaxed: sys.exit('in-place: no relaxed size for flasher routine %s' % sym)
        return (relaxed[sym] + 1) & ~1
    def psize(o):                                   # pre-relaxation size: what ld counts before it relaxes
        return sum((s + 1) & ~1 for n, s, al, fl, ty in ES.sections(o) if n == '.flasher')
    for o, nm in sorted(flasher, key=lambda f: -rsize(f[0])):
        for i, g in enumerate(gaps):
            # a gap that ends at a fixed stub must hold the routine at its unrelaxed size (ld places with those
            # before relaxing); the last gap ends at the section end and may count relaxed sizes
            z = rsize(o) if i == len(gaps) - 1 else psize(o)
            if cur[i] + z <= g[1]:
                packs[i].append((o, nm)); cur[i] += z; break
        else:
            sys.exit('in-place: the RAM flasher does not fit around its %d fixed entries (routine %s, %d B)' % (len(flentries), o, rsize(o)))
    body = []
    for i, g in enumerate(gaps):
        body.append('. = 0x%x;' % (g[0] - FLASHER_RUN))
        body += ['%s(%s)' % f for f in packs[i]]
        body.append('ASSERT(ABSOLUTE(.) <= 0x%x, "RAM flasher gap %d overflows into the entry stub at 0x%x");' % (g[1], i, g[1]))
        if i < len(flstubs):
            body.append('. = 0x%x;' % (flstubs[i][0] - FLASHER_RUN))
            body.append('%s(.flstub_%08x)' % (flstub_o, flstubs[i][0]))
    flstub_s = os.path.splitext(a.out_lk)[0] + '_flstubs.s'
    with open(flstub_s, 'w') as f:
        for v, sym in flstubs:
            f.write('\t.section .flstub_%08x,"ax"\n\t.globl %s\n%s:\n\tldi:32 #%s__abi_body, r12\n\tjmp @r12\n' % (v, sym, sym, sym))
    subprocess.run([a.as_, '-o', flstub_o, flstub_s], check=True)
    L += ['    .flasher : AT(0x10000200) { %s } > FLASHER_RAM' % ' '.join(body),
          '    _ROM_FLASHER = LOADADDR(.flasher);',
          '    .bss (NOLOAD) : { %s *(COMMON) } > KERNEL_RAM' % ' '.join('%s(%s)' % b for b in bss),
          '    /DISCARD/ : { *(.comment) }', '}']
    open(a.out_lk, 'w').write('\n'.join(L) + '\n')
    # ld args: the relocated link's --section-start pins, without its script / text base / movable SYSTRAP pin
    args = open(a.linkcmd).read().split()
    keep, i = [], 0
    while i < len(args):
        if args[i] in ('-T', '-Ttext'): i += 2; continue
        if args[i] == '--section-start' and args[i + 1].startswith('SYSTRAP='): i += 2; continue
        keep.append(args[i]); i += 1
    open(a.out_cmd, 'w').write(' '.join(['-T', os.path.abspath(a.out_lk), '--orphan-handling=warn'] + keep + ([stub_o] if stubs else []) + [flstub_o] + ['@' + os.path.abspath(objlist)]) + '\n')
    for n in per:
        tot = sum(h[1] - h[0] for h in per[n]); use = sum(x[0] for x in items[n])
        print('%-4s %4d holes %8d B, %5d sections %8d B (%.0f%%), %d holes used' % (n, len(per[n]), tot, len(items[n]), use, 100.0 * use / max(tot, 1), len({k[1] for k in placed if k[0] == n})))
    print('pinned ranges: %d; ABI: %d objects pinned at their stock address, %d jump stubs; bss %d, flasher %d input sections' % (len(cuts), len(pins), len(stubs), len(bss), len(flasher)))

if __name__ == '__main__':
    main()
