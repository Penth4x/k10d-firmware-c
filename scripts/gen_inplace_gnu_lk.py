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

LETTER = {'SEC0': 'K', 'BOOT': 'B', 'MLO': 'L', 'MHI': 'M'}
PINNED = re.compile(r'^(DP_|FP_|VT_)[0-9a-fA-F]{8}$|^(CRT0|ENTRY)$')
SHF_ALLOC, SHT_NOBITS = 2, 8
FLASHER_ROM, FLASHER_SLOT = 0x10000200, 0x15B4

def stock_va(obj):
    """an object's stock address, from its source's @k10d header (C under cpu/src, harvested asm under cpu/gen)"""
    m = re.search(r'/(?:obj|genobj)/(.+)\.o$', obj)
    if not m: return None
    base = m.group(1)
    for src in (os.path.join(ROOT, 'cpu', 'src', base + '.c'), os.path.join(ROOT, 'cpu', 'gen', os.path.basename(base) + '.asm')):
        if os.path.exists(src):
            h = re.search(r'@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)', open(src, errors='replace').read(3000))
            if h: return int(h.group(1), 16)
    return None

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
    a = ap.parse_args()
    fw = open(IM.FW, 'rb').read()
    # the RAM flasher's ROM image (AT 0x10000200): its whole stock slot, whatever size ours is
    cuts = pinned_ranges(a.elf, a.objdump) + list(IM.NOT_OURS) + [(FLASHER_ROM, FLASHER_ROM + FLASHER_SLOT - 1)]
    per = holes(fw, cuts)
    # movable allocatable flash sections, per area
    items = {n: [] for n in per}
    bss, flasher = [], []
    for o in (l.strip() for l in open(a.objects)):
        if not o: continue
        area = area_of(stock_va(o))
        for name, size, align, flags, typ in ES.sections(o):
            if not size or not (flags & SHF_ALLOC) or PINNED.match(name): continue
            if name == '.flasher': flasher.append((o, name)); continue
            if typ == SHT_NOBITS or name.startswith('.bss'): bss.append((o, name)); continue
            items[area].append((size, max(align, 1), o, name))
    if not flasher:
        sys.exit('in-place: no .flasher input section (the RAM flasher objects were not renamed): refusing to link')
    # first-fit decreasing within each area
    placed = {}                                   # (area, hole index) -> [(addr, obj, sec)]
    errors = []
    for n, its in items.items():
        hs = per[n]
        cur = [h[0] for h in hs]                  # next free address per hole
        for size, al, o, name in sorted(its, key=lambda t: (-t[0], t[2], t[3])):
            for i, (lo, hi) in enumerate(hs):
                at = (cur[i] + al - 1) & ~(al - 1)
                if at + size <= hi:
                    placed.setdefault((n, i), []).append((at, o, name)); cur[i] = at + size; break
            else:
                errors.append('%s: no hole for %s(%s) size %d' % (n, o, name, size))
    if errors:
        print('\n'.join(errors[:20]), file=sys.stderr)
        sys.exit('in-place: %d sections do not fit their stock area' % len(errors))
    L = ['/* GENERATED by scripts/gen_inplace_gnu_lk.py -- do not edit */', 'ENTRY(_reset_entry)',
         'INCLUDE "%s"' % os.path.join(os.path.dirname(os.path.abspath(a.objects)), 'syms_linker.inc'),
         'MEMORY', '{', '    KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000',
         '    FLASHER_RAM (rwx) : ORIGIN = 0x80000448, LENGTH = 0x15B4', '}', 'SECTIONS', '{']
    for (n, i) in sorted(placed, key=lambda k: per[k[0]][k[1]][0]):
        lo, hi = per[n][i]
        lst = sorted(placed[(n, i)])
        L.append('    .ip_%s%03d 0x%08x : {' % (LETTER[n], i, lo))
        for at, o, name in lst:
            L.append('        %s(%s)' % (o, name))
        L.append('    }')
        L.append('    ASSERT(. <= 0x%08x, "in-place hole %s%03d overflows 0x%08x")' % (hi, LETTER[n], i, hi))
    L += ['    .flasher : AT(0x10000200) { %s } > FLASHER_RAM' % ' '.join('%s(%s)' % f for f in flasher),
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
    open(a.out_cmd, 'w').write(' '.join(['-T', os.path.abspath(a.out_lk), '--orphan-handling=warn'] + keep + ['@' + os.path.abspath(a.objects)]) + '\n')
    for n in per:
        tot = sum(h[1] - h[0] for h in per[n]); use = sum(s for s, *_ in items[n])
        print('%-4s %4d holes %8d B, %5d sections %8d B (%.0f%%), %d holes used' % (n, len(per[n]), tot, len(items[n]), use, 100.0 * use / max(tot, 1), sum(1 for k in placed if k[0] == n)))
    print('pinned ranges: %d; bss %d, flasher %d input sections' % (len(cuts), len(bss), len(flasher)))

if __name__ == '__main__':
    main()
