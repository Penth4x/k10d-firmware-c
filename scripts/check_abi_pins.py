#!/usr/bin/env python3
"""check_abi_pins.py -- every cross-layer ABI function (docs/data/flash_abi.tsv) is at its STOCK address in a
linked in-place ELF, checked by symbol name, so stock sector 0 + our main firmware (mid-update, after a power cut)
and our sector 0 + stock main still call each other correctly.
  check_abi_pins.py <inplace.elf> [--nm PATH]      exit 1 on any ABI function missing or moved
"""
import argparse, os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap = argparse.ArgumentParser(); ap.add_argument('elf'); ap.add_argument('--nm', default='/home/memorai/fr30-toolchain/bin/fr30-elf-nm')
a = ap.parse_args()
at = {}
for l in subprocess.run([a.nm, a.elf], capture_output=True, text=True, check=True).stdout.splitlines():
    p = l.split()
    if len(p) == 3 and p[1] in 'Tt': at.setdefault(int(p[0], 16), []).append(p[2])
img = open(a.elf, 'rb').read()
import struct
shoff, = struct.unpack_from('>I', img, 0x20); shentsize, shnum = struct.unpack_from('>HH', img, 0x2e)
secs = [struct.unpack_from('>IIIIIIIIII', img, shoff + i * shentsize) for i in range(shnum)]
def word(addr, n):
    for s in secs:
        if s[1] == 1 and s[3] <= addr and addr + n <= s[3] + s[5]: return img[s[4] + addr - s[3]: s[4] + addr - s[3] + n]
    return None
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import gen_inplace_gnu_lk as G, inplace_main as IM
fw = open(IM.FW, 'rb').read()
rows = []
for l in open(os.path.join(ROOT, 'docs', 'data', 'flash_abi.tsv')):
    rows.append(l)
import glob, re
claimed = set()
for f in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')) + glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm')):
    claimed.update(int(x, 16) for x in re.findall(r'@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)', open(f, errors='replace').read(20000)))
for v, why in sorted(G.data_abi(fw).items()):
    if v not in claimed and not why.startswith('vector'):
        print('WARNING data-pointer target %#x (%s) is claimed by no source: an interior label or a stray value, not checked' % (v, why))
        continue
    rows.append('data\tptr\tfunction\t%#x\t%s\t1\t-\n' % (v, why.replace(' ', '_')))
bad = n = 0
# the vector table (sector 0, TBR 0x10003C00): every entry that points into MAIN must equal stock's word, since
# stock main or our main may be paired with either sector 0 (entries into sector 0 move together with their table)
for i in range(0, 0x400, 4):
    st = struct.unpack_from('>I', fw, 0x3C00 + i)[0]
    if 0x10010000 <= st < 0x10800000 and not 0x100F0000 <= st < 0x10100000:
        n += 1
        w = word(0x10003C00 + i, 4)
        if w is None or struct.unpack('>I', w)[0] != st:
            bad += 1; print('BROKEN vector %#x: %s, stock %#x' % (0x10003C00 + i, w.hex() if w else 'missing', st))
# main -> RAM flasher: every flasher address stock main names must be a code symbol of ours (an entry stub)
for v in sorted(G.flasher_entries(fw)):
    if v >= 0x800019fc: continue                     # the font, data
    n += 1
    if not at.get(v):
        bad += 1; print('BROKEN flasher entry %#x: no code symbol there' % v)
# the RAM flasher runs while main flash is rewritten: it may name no main-firmware address except the ones
# stock's own flasher (0x10008154..0x10009705) names -- flash sector bases, not code
def flasher_main_refs(blob, base):
    out = {}
    for o in range(0, len(blob) - 5, 2):
        if blob[o] == 0x9f and blob[o + 1] & 0xf0 == 0x80:
            v = struct.unpack_from('>I', blob, o + 2)[0]
            if 0x10010000 <= v < 0x10800000 and not 0x100F0000 <= v < 0x10100000: out.setdefault(v, base + o)
    return out
stock_ok = set(flasher_main_refs(fw[0x8154:0x9706], 0x80000448))
import subprocess as _sp
_fl = _sp.run([a.nm.replace('-nm', '-objcopy'), '-O', 'binary', '--only-section=.flasher', a.elf, '/dev/stdout'], capture_output=True).stdout
for v, at_ in sorted(flasher_main_refs(_fl, 0x80000448).items()):
    n += 1
    if v not in stock_ok:
        bad += 1; print('BROKEN RAM flasher names main address %#x (at %#x): it runs while main flash is rewritten' % (v, at_))
for l in rows:
    f = l.rstrip('\n').split('\t')
    if l.startswith('#') or len(f) < 5 or f[2] != 'function' or f[0] == f[1] or (f[0], f[1]) == ('boot', 'main'): continue
    va, name = int(f[3], 16), f[4]
    n += 1
    names = at.get(va, [])
    why = None
    if not names: why = 'no code symbol at the stock address'
    elif any(s.startswith('_abi_stub_') for s in names):
        b = word(va, 8)
        tgt = struct.unpack('>I', b[2:6])[0] if b and b[:2] == b'\x9f\x8c' and b[6:8] == b'\x97\x0c' else None
        if tgt is None or not at.get(tgt): why = 'stub does not jump to a function (%s)' % (b.hex() if b else None)
    if why:
        bad += 1; print('BROKEN %s->%s %s @%#x: %s' % (f[0], f[1], name, va, why))
print('ABI functions: %d checked, %d broken' % (n, bad))
sys.exit(1 if bad else 0)
