#!/usr/bin/env python3
"""Lost-write check for the RAM update flasher: every flasher routine must make at least as many non-frame stores
as the stock routine at the same address.

The decompiler keeps only the LAST store to an address it believes is ordinary memory, so a flash command
sequence that writes one command address twice (AA 55 80 AA 55 30) comes out short (AA 55 30) and compiles
cleanly. Nothing else in the pipeline sees it: the update just programs over an unerased sector. This counts,
per routine, the stores whose address is not stack/frame (r14/r15-based) in stock's disassembly and in the
candidate ELF, and fails when the candidate has FEWER. More is allowed (gcc spills, unrolls and lays out
switches differently); fewer is what a lost write looks like.

Routine boundaries are the stock addresses named by cpu/src/000_ram_flasher/ramflash_<addr>.c, plus the stock
routines with no source file (DEAD_IN_STOCK, referenced nowhere in the stock ROM) so their stores are not
charged to the routine before them.

usage: check_flasher_stores.py ELF [--stock FWDC162B.BIN] [--src-dir DIR] [--objdump PATH] [--nm PATH]
"""
import argparse, glob, os, re, subprocess, sys, tempfile

FLASHER_ROM = 0x10008154          # stock: the flasher image in ROM ...
FLASHER_VMA = 0x80000448          # ... is copied to and runs at this RAM address
FLASHER_LEN = 0x1a00
FLASHER_CODE_END = 0x800019fa     # after the last routine's ret: from 0x800019fc on is the 0x80000ccc switch's
                                  # offset table (data, not code)
DEAD_IN_STOCK = (0x80000574,      # AA 55 90, read manufacturer ID
                 0x80000596)      # AA 55 90, read device ID + two CFI words
STORE = re.compile(r'\t(st|sth|stb)\s+(r\d+|rp|ps),(@\S+)')
FRAME = re.compile(r'r1[45]\b')


def stores(disasm):
    out = []
    for line in disasm.splitlines():
        m = STORE.search(line)
        if m and not FRAME.search(m.group(3)):
            out.append(line.split('\t')[-1].strip())
    return out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    tc = os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain')
    ap = argparse.ArgumentParser()
    ap.add_argument('elf')
    ap.add_argument('--stock', default='/home/memorai/k10d-re/FWDC162B.BIN')
    ap.add_argument('--src-dir', default=os.path.join(here, '..', 'cpu', 'src', '000_ram_flasher'))
    ap.add_argument('--objdump', default=os.path.join(tc, 'bin', 'fr30-elf-objdump'))
    ap.add_argument('--nm', default=os.path.join(tc, 'bin', 'fr30-elf-nm'))
    a = ap.parse_args()

    named = sorted(int(re.search(r'ramflash_([0-9a-f]{8})\.c$', f).group(1), 16)
                   for f in glob.glob(os.path.join(a.src_dir, 'ramflash_*.c')))
    if not named:
        sys.exit('check_flasher_stores: no ramflash_*.c under %s' % a.src_dir)
    bounds = sorted(set(named) | set(DEAD_IN_STOCK)) + [FLASHER_CODE_END]

    rom = open(a.stock, 'rb').read()
    off = FLASHER_ROM - 0x10000000
    with tempfile.NamedTemporaryFile(suffix='.bin') as tf:
        tf.write(rom[off:off + FLASHER_LEN]); tf.flush()
        sdis = subprocess.run([a.objdump, '-D', '-b', 'binary', '-m', 'fr30', '-EB',
                               '--adjust-vma=%#x' % FLASHER_VMA, tf.name],
                              capture_output=True, text=True, check=True).stdout
    by_addr = {}
    for line in sdis.splitlines():
        m = re.match(r'\s*([0-9a-f]{8}):', line)
        if m: by_addr.setdefault(int(m.group(1), 16), line)

    syms = {}
    for line in subprocess.run([a.nm, '-nS', a.elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = line.split()
        if len(p) == 4:
            m = re.match(r'_ramflash_([0-9a-f]{8})(__abi_body)?$', p[3])
            if m: syms[int(m.group(1), 16)] = (int(p[0], 16), int(p[1], 16))

    bad = 0
    for addr in named:
        end = bounds[bounds.index(addr) + 1]
        s = stores('\n'.join(l for k, l in by_addr.items() if addr <= k < end))
        if addr not in syms:
            print('FAIL %08x: no candidate symbol _ramflash_%08x' % (addr, addr)); bad += 1; continue
        va, sz = syms[addr]
        g = stores(subprocess.run([a.objdump, '-d', '--start-address=%#x' % va, '--stop-address=%#x' % (va + sz),
                                   a.elf], capture_output=True, text=True, check=True).stdout)
        if len(g) < len(s):
            bad += 1
            print('FAIL %08x: stock %d non-frame stores, candidate %d (a lost write?)' % (addr, len(s), len(g)))
            print('     stock:     ' + ' | '.join(s))
            print('     candidate: ' + ' | '.join(g))
    print('check_flasher_stores: %d routines, %d with fewer stores than stock' % (len(named), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
