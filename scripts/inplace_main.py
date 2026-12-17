#!/usr/bin/env python3
"""inplace_main.py -- link the recompiled main-CPU firmware IN PLACE: every function in the flash layer stock has
it in (docs/flash_layout.md), in stock's code space or the erased flash of that layer, never appended.

Areas (one per layer, minus what must not move):
  SEC0  0x10000000-0x1000FFFF   sector 0 (its header words and tables are islands; the per-unit area is excluded)
  BOOT  0x100F0000-0x100FFFFF   the boot block (crt0 stays at 0x100F0000, LOCATE'd)
  MAIN  0x10010000-0x107FFFFF   the main firmware, minus the boot block and the per-unit area 0x107E0000-0x107EFFFF
Inside an area, code may go where stock had code or erased flash (runs of >= ERASED_MIN 0xFF bytes); everything
else -- resources, strings, tables, the per-unit area -- is an island: an absolute reserved section, so the
linker (-AL 1) allocates code around it. Our own absolute sections (vtables, function-pointer slots, crt0, the
kernel ENTRY) are not islands: they are already in the link.

Each object's CODE section gets its own name (fcc output .SECTION CODE renamed to <layer letter><index>), so the
linker can place each one separately; same-named sections are merged into one block. Objects are re-assembled
from the kept fcc .asm, batched (local labels made unique per file) so that FASM runs ~40 times, not 16,000.
A function's layer is the layer of its stock address (@k10d header of its C source; for the hand-written
cpu/gen sources the address in its name or the catalog entry of its name); no address -> MAIN.

After the link, every stock code byte that our code did not overwrite is erased (0xFF): a call into stale stock
code then fails visibly instead of running stock code silently.

  python3 scripts/inplace_main.py asm      # batches -> cpu/out/inplace/*.obj
  python3 scripts/inplace_main.py link     # islands, link, overflow check, image -> cpu/out/inplace/candidate_FWDC162B.BIN
"""
import bisect, glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
CPU = os.path.join(ROOT, 'cpu'); OBJ = os.path.join(CPU, 'out', 'obj'); OUT = os.path.join(CPU, 'out', 'inplace')
SOFTUNE = os.environ.get('SOFTUNE', '/home/memorai/k10d-re/softune')
FW = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
ENV = dict(os.environ, WINEPREFIX=os.path.join(CPU, 'out', 'wp_golden'), WINEDEBUG='-all', SOFTUNE=SOFTUNE)
ENV.setdefault('XDG_RUNTIME_DIR', '/tmp/xdg-%d' % os.getuid())
BATCH = int(os.environ.get('BATCH', '400')); ERASED_MIN = 4096
# The main layer is two areas around the boot block (an area must not contain another: its islands would cover it).
AREAS = [('SEC0', 'K', 0x10000000, 0x1000FFFF), ('BOOT', 'B', 0x100F0000, 0x100FFFFF),
         ('MLO', 'L', 0x10010000, 0x100EFFFF), ('MHI', 'M', 0x10100000, 0x107FFFFF)]
# the per-unit areas: blank in the update file, but they hold each camera's own data and no software path writes
# them -- never code, even where the image shows erased flash
NOT_OURS = [(0x10006000, 0x10007FFF), (0x107E0000, 0x107EFFFF),
            # factory-default 64-byte user-data block for SDRAM 0x8001eb20 (copied by
            # copy_sixteen_words_to_dat_block_10438116 during USR DAT CLEAR): never code,
            # even though Ghidra's bogus dispatch_task_event_state @ 0x1000cd5a overlapped it
            (0x1000CD58, 0x1000CD97),
            # the boot-time .data image (initialize_rtos_kernel copies 0x10830 bytes from here to RAM 0x800042EC):
            # never code, even where the catalog has "functions" in it (Ghidra disassembled its start)
            (0x10011FE4, 0x10011FE4 + 0x10830 - 1)]
SPECIAL = {'vtables', 'rodata_fnptrs', 'syms', 'crt0', 'rom_template_data', '__frv_stub', 'named_data',
           'syscall_traps', 'initialize_rtos_kernel',              # linked as they are (no CODE to rename)
           'data_image_fnptrs'}                                    # gen_data_image_fnptrs.py (not in units.mk yet)
# the RAM update flasher (cpu/src/000_ram_flasher, #pragma section CODE=FLASHER): a ROM->RAM transfer section that runs
# at 0x80000448. The LINKER places its ROM image in sector 0 (-sc @FLASHER=SEC0): pinned at a fixed address it was not
# counted as occupied, and -AL put a code section on top of it (FLASHER_SIZE: the RAM span the copy routines copy,
# up to the font + strings at 0x800019FC). That range is ours (not an island) and not free for code.
FLASHER_RUN, FLASHER_SIZE = 0x80000448, 0x15B4   # RAM up to 0x800019FB: the font + strings follow

def w(p): return 'Z:' + p.replace('/', '\\')

def layer_of(a):
    if a is None: return 'M'
    for n, L, lo, hi in AREAS:
        if lo <= a <= hi and not any(x <= a <= y for x, y in NOT_OURS): return L
    return 'M'

def linked_objects():
    t = open(os.path.join(CPU, 'out', 'units.mk')).read()
    return [os.path.basename(p)[:-4] for p in re.findall(r'(\S+\.obj)', t)]

def stock_addresses():
    idx = {}
    for p in glob.glob(os.path.join(CPU, 'src', '*', '*.c')):
        m = re.search(r'@k10d (\S+) @ 0x([0-9a-fA-F]+)', open(p, errors='replace').read(400))
        if m: idx[os.path.basename(p)[:-2]] = int(m.group(2), 16)
    cat = {}
    for l in open(os.path.join(HERE, 'data', 'stock_functions.tsv')):
        if l.startswith('#'): continue
        f = l.rstrip('\n').split('\t')
        if len(f) > 3: cat.setdefault(f[3], int(f[1], 16))
    return idx, cat

def source_asm(b):
    """the source the linked object is built from: a hand-written cpu/gen file wins (out/obj can still hold a
    stale fcc .asm of the same name from before the function was written by hand)"""
    g = os.path.join(CPU, 'gen', b + '.asm')
    if os.path.exists(g): return g
    p = os.path.join(OBJ, b + '.asm')
    return p if os.path.exists(p) else None

def fasm(src, obj):
    tmp = obj + '.tmpdir'; os.makedirs(tmp, exist_ok=True)
    x = os.path.join(tmp, 'x.obj')
    r = subprocess.run(['bash', os.path.join(HERE, 'sfwine.sh'), '--out', x, '--obj', '--',
                        os.path.join(SOFTUNE, 'BIN', 'FASM911S.EXE'), '-cpu', 'MB91F128', '-o', w(x), w(src)],
                       env=ENV, capture_output=True, text=True)
    if r.returncode == 0: os.replace(x, obj)
    for f in os.listdir(tmp): os.remove(os.path.join(tmp, f))
    os.rmdir(tmp)
    return r.returncode == 0, (r.stdout + r.stderr)[-800:]

def cmd_asm():
    os.makedirs(OUT, exist_ok=True)
    idx, cat = stock_addresses()
    # build-time aggregates (cpu/build.sh AGG=1): one per module and area, placed by its first member's address
    for m in glob.glob(os.path.join(CPU, 'out', 'agg', '*.members')):
        first = open(m).readline().strip()
        if first: idx[os.path.basename(m)[:-8]] = idx.get(os.path.basename(first)[:-2])
    groups = {L: [] for n, L, lo, hi in AREAS}; n = 0
    for b in linked_objects():
        if b.lstrip('_') in SPECIAL or b in SPECIAL: continue
        src = source_asm(b)
        if not src: sys.exit('no .asm for linked object %s' % b)
        a = idx.get(b)
        if a is None:
            m = re.search(r'([0-9a-f]{8})$', b)
            a = int(m.group(1), 16) if m else cat.get(b)
        groups[layer_of(a)].append((b, src))
    # batches of an earlier run (it may have had more of them) must not be linked with this run's
    for f in glob.glob(os.path.join(OUT, 'B*.obj')) + glob.glob(os.path.join(OUT, 'B*.asm')): os.remove(f)
    jobs = []; k = 0
    for L, items in groups.items():
        for i in range(0, len(items), BATCH):
            part = items[i:i + BATCH]; globs = []; seen = set(); body = []
            for b, src in part:
                t = open(src, errors='replace').read()
                if not re.search(r'^\t\.SECTION\tCODE, CODE, ALIGN=\d+$', t, re.M):
                    if not re.search(r'^\t\.SECTION\tFLASHER, CODE', t, re.M):
                        sys.exit('%s: no plain CODE section to rename' % src)
                k += 1; sec = '%s%05d' % (L, k)
                t = re.sub(r'^\t\.SECTION\tCODE, CODE,', '\t.SECTION\t%s, CODE,' % sec, t, flags=re.M)
                # file-static functions/objects (a static in a header is compiled into every file that uses it,
                # under the same name): defined here but not .GLOBAL -> unique per file
                defined = set(re.findall(r'^(_\w+):', t, re.M))
                exported = set(re.findall(r'^\t\.GLOBAL\t(_\w+)', t, re.M))
                for s in defined - exported:
                    t = re.sub(r'(?<![\w$])%s(?![\w$])' % re.escape(s), 'Q%d%s' % (k, s), t)
                # fcc's local labels: L_12, L_12_N, LI_1, LS_0 (C symbols all start with '_')
                t = re.sub(r'\b(L[A-Z]{0,2}_\d\w*)\b', lambda m: 'Q%d%s' % (k, m.group(1)), t)
                for line in t.split('\n'):
                    s = line.strip()
                    if s.startswith(('.PROGRAM', '.LIBRARY', '.END')) and not s.startswith('.ENDM'): continue
                    if s.startswith('.GLOBAL') or s.startswith('.IMPORT'):
                        if s not in seen: seen.add(s); globs.append(line)
                        continue
                    body.append(line)
            name = 'B%s%03d' % (L, i // BATCH)
            src = os.path.join(OUT, name + '.asm')
            with open(src, 'w') as f:
                f.write('\t.PROGRAM\t"%s"\n\t.LIBRARY\t"lib911.lib"\n' % name)
                f.write('\n'.join(globs) + '\n' + '\n'.join(body) + '\n\t.END\n')
            jobs.append((src, os.path.join(OUT, name + '.obj'), len(part)))
    print('%d objects in %d batches (%s)' % (sum(j[2] for j in jobs), len(jobs),
          ', '.join('%s %d' % (L, len(v)) for L, v in groups.items())))
    with ThreadPoolExecutor(int(os.environ.get('J', '6'))) as ex:
        res = list(ex.map(lambda j: (j, fasm(j[0], j[1])), jobs))
    bad = [(j[0], r[1]) for j, r in res if not r[0]]
    for s, e in bad: print('FASM FAILED', s, e)
    if bad: sys.exit(1)
    print('assembled', len(jobs), 'batches ->', OUT)

def our_abs_ranges():
    out = []
    # absolute sections of generated asm that the appended build's map does not have yet
    for g in ('data_image_fnptrs',):
        src = os.path.join(CPU, 'gen', g + '.asm')
        if os.path.exists(src):
            for m in re.finditer(r'LOCATE=0x([0-9a-fA-F]+)\n\t\.DATA\.L', open(src).read()):
                a = int(m.group(1), 16); out.append((a, a + 3))
    for l in open(os.path.join(CPU, 'out', 'firmware.map'), errors='replace'):
        m = re.match(r'^([0-9A-F]{8})-([0-9A-F]{8})\s+[0-9A-F]{8}\s+\w+\s+\S+\s+\S+\s+\S+\s+ABS\s+(\S+)', l)
        if m: out.append((int(m.group(1), 16), int(m.group(2), 16)))
    return out

def free_ranges(fw):
    """stock code (scripts/data/cpu_code_extents.tsv) plus erased runs >= ERASED_MIN: where our code may go."""
    r = [tuple(int(x, 16) for x in l.split()[:2]) for l in open(os.path.join(HERE, 'data', 'cpu_code_extents.tsv'))
         if not l.startswith('#')]
    for n, L, lo, hi in AREAS:
        a = lo
        while a <= hi:
            if fw[a - 0x10000000] == 0xFF:
                b = a
                while b <= hi and fw[b - 0x10000000] == 0xFF: b += 1
                if b - a >= ERASED_MIN: r.append((a, b - 1))
                a = b
            else: a += 1
    return r

def merge(rs):
    out = []
    for a, b in sorted(rs):
        if out and a <= out[-1][1] + 1: out[-1] = (out[-1][0], max(out[-1][1], b))
        else: out.append((a, b))
    return out

def subtract(lo, hi, cuts):
    """[lo,hi] minus the cut ranges -> list of ranges"""
    out = []; cur = lo
    for a, b in sorted(cuts):
        if b < cur or a > hi: continue
        if a > cur: out.append((cur, a - 1))
        cur = max(cur, b + 1)
        if cur > hi: break
    if cur <= hi: out.append((cur, hi))
    return out

def cmd_link():
    fw = open(FW, 'rb').read()
    free = free_ranges(fw)
    ours = our_abs_ranges()
    islands = []
    for n, L, lo, hi in AREAS:
        holes = [(x, y) for x, y in NOT_OURS if x <= hi and y >= lo]
        # not ours to fill: everything that is neither stock code nor erased flash, plus the holes; merged
        blocked = merge(subtract(lo, hi, free) + [(max(a, lo), min(b, hi)) for a, b in holes])
        for a, b in blocked:
            for c, d in subtract(a, b, ours):                 # our own absolute sections are already in the link
                islands.append((n, c, d))
    islands.sort(key=lambda x: x[1])
    room = {n: (hi - lo + 1) - sum(d - c + 1 for m, c, d in islands if m == n) for n, L, lo, hi in AREAS}
    with open(os.path.join(OUT, 'islands.asm'), 'w') as f:
        f.write('\t.PROGRAM\t"islands"\n')
        for k, (n, a, b) in enumerate(islands):
            f.write("\t.SECTION\tI%06d, CONST, LOCATE=H'%08X\n\t.RES.B\t%d\n" % (k, a, b - a + 1))
        f.write('\t.END\n')
    ok, err = fasm(os.path.join(OUT, 'islands.asm'), os.path.join(OUT, 'islands.obj'))
    if not ok: sys.exit('islands: ' + err)
    objs = sorted(glob.glob(os.path.join(OUT, 'B*.obj'))) + [os.path.join(OUT, 'islands.obj')]
    objs += [os.path.join(OBJ, s + '.obj') for s in sorted(SPECIAL) if os.path.exists(os.path.join(OBJ, s + '.obj'))]
    opt = ['-cpu MB91F128', '-a', '-e _reset_entry', '-AL 1',
           '-ro ' + ','.join('%s=0x%08X/0x%08X' % (n, lo, hi) for n, L, lo, hi in AREAS),
           '-sc INIT=0x80014a60', '-sc DATA=0x8005b2b4',
           '-sc FLASHER=0x%08X' % FLASHER_RUN, '-sc @FLASHER=SEC0',
           ] + ['-sc %s*=%s' % (L, n) for n, L, lo, hi in AREAS] + ['-sc CODE+CONST+SYSTRAP=MHI',   # CODE: the runtime library's modules (lib911.lib), not renamed
           '-dt', '-pw 1023', '-m ' + w(os.path.join(OUT, 'firmware.map')), '-o ' + w(os.path.join(OUT, 'firmware.abs'))]
    opt += [w(o) for o in objs]
    open(os.path.join(OUT, 'link.opt'), 'w').write('\n'.join(opt) + '\n')
    absf = os.path.join(OUT, 'firmware.abs')
    if os.path.exists(absf): os.remove(absf)
    r = subprocess.run(['wine', os.path.join(SOFTUNE, 'BIN', 'FLNK911S.EXE'), '-f', w(os.path.join(OUT, 'link.opt'))],
                       env=ENV, capture_output=True, text=True)
    log = r.stdout + r.stderr; open(os.path.join(OUT, 'link.log'), 'w').write(log)
    errs = re.findall(r'.*E\d{4}L:.*|.*unresolved.*', log, re.I)
    over = re.findall(r'W1305L: Section \((\S+)\) located on out of ROM/RAM area \((\S+)\)', log)
    print('room per area:', room)
    if errs: print('LINK ERRORS:'); print('\n'.join(errs[:15]))
    if over:
        print('NOT PLACED (overflow): %d sections, e.g. %s' % (len(over), over[:5]))
    if errs or over or not os.path.exists(absf): sys.exit(1)
    mhx = os.path.join(OUT, 'firmware.mhx')
    subprocess.run(['wine', os.path.join(SOFTUNE, 'BIN', 'F2MS.EXE'), '-o', w(mhx), w(absf)], env=ENV, capture_output=True)
    if not os.path.exists(mhx): sys.exit('F2MS produced nothing')
    sys.path.insert(0, HERE); import overlay_fr
    cand = os.path.join(OUT, 'candidate_FWDC162B.BIN')
    subprocess.run([sys.executable, os.path.join(HERE, 'overlay_fr.py'), mhx, FW, '0x100f0000', '0x100f0000', cand], check=True)
    img = bytearray(open(cand, 'rb').read())
    written = set()
    for a, d in overlay_fr.parse_srec(mhx):
        if 0x10000000 <= a < 0x10800000: written.update(range(a, a + len(d)))
    blanked = 0
    for a, b in [tuple(int(x, 16) for x in l.split()[:2]) for l in open(os.path.join(HERE, 'data', 'cpu_code_extents.tsv')) if not l.startswith('#')]:
        for v in range(a, b + 1):
            # never blank a protected range (the .data image, per-unit areas): the extents can claim bytes there
            if v not in written and not any(x <= v <= y for x, y in NOT_OURS):
                img[v - 0x10000000] = 0xFF; blanked += 1
    overlay_fr.fix_checksum(img, 0, 0x800000, 0xfc)
    open(cand, 'wb').write(img)
    used = {n: 0 for n, L, lo, hi in AREAS}
    for l in open(os.path.join(OUT, 'firmware.map'), errors='replace'):
        m = re.match(r'^([0-9A-F]{8})-([0-9A-F]{8})\s+([0-9A-F]{8})\s+CODE\s+\S+\s+\S+\s+\S+\s+REL\s+([KBLM]\d+|SYSTRAP)\s*$', l)
        if m:
            a = int(m.group(1), 16)
            for n, L, lo, hi in AREAS:
                if lo <= a <= hi: used[n] += int(m.group(3), 16)
    print('code placed per area:', used)
    fl = re.search(r'^([0-9A-F]{8})-([0-9A-F]{8})\s+([0-9A-F]{8})\s+CODE\s.*#FLASHER', open(os.path.join(OUT, 'firmware.map'), errors='replace').read(), re.M)
    if fl:
        print('RAM flasher image: %d bytes at 0x%s (slot %d)' % (int(fl.group(3), 16), fl.group(1), FLASHER_SIZE))
        if int(fl.group(3), 16) > FLASHER_SIZE: sys.exit('the RAM flasher outgrew its RAM span (its font starts at 0x800019FC)')
        # no code section may share the image's flash bytes (the overlap that broke the aggregated boot)
        lo, hi = int(fl.group(1), 16), int(fl.group(2), 16)
        for l in open(os.path.join(OUT, 'firmware.map'), errors='replace'):
            m = re.match(r'^([0-9A-F]{8})-([0-9A-F]{8})\s+[0-9A-F]{8}\s+\w+\s+\S+\s+\S+\s+\S+\s+\w+\s+(\S+)\s*$', l)
            if m and m.group(3) != '#FLASHER' and int(m.group(1), 16) <= hi and int(m.group(2), 16) >= lo:
                sys.exit('section %s (%s-%s) overlaps the RAM flasher image' % (m.group(3), m.group(1), m.group(2)))
    print('stale stock code bytes erased:', blanked)
    print('candidate:', cand)

if __name__ == '__main__':
    {'asm': cmd_asm, 'link': cmd_link}[sys.argv[1]]()
