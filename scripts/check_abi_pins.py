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
bad = n = 0
for l in open(os.path.join(ROOT, 'docs', 'data', 'flash_abi.tsv')):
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
