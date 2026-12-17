#!/usr/bin/env python3
"""gnu_inplace_pack.py -- the in-place gcc ELF (scripts/gen_inplace_gnu_lk.py) -> a candidate firmware image.

Starts from stock, ERASES (0xff) every in-place hole first -- stock code a hole held is replaced, not left
behind for a wild branch to land in -- then writes every loadable section at its load address, and refuses
any section that would write outside the holes, the pinned ranges or the flasher's slot (stock data islands
stay byte-identical). Fixes both partition checksums.

  gnu_inplace_pack.py <inplace.elf> <stock.BIN> <inplace.lk> <out.BIN>
"""
import os, re, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from gnu_overlay_fixed import fix_checksum
import inplace_main as IM
import gen_inplace_gnu_lk as G

BASE = 0x10000000
BOOT_LO, BOOT_HI = 0x100F0000, 0x10100000
SHT_PROGBITS = 1

def loadable(elf):
    """(name, lma, bytes) of every PROGBITS alloc section, LMA from objdump -h, contents from the section headers"""
    b = open(elf, 'rb').read()
    shoff, = struct.unpack_from('>I', b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', b, 0x2e)
    hdr = [struct.unpack_from('>IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    stroff = hdr[shstrndx][4]
    lma = {}
    txt = subprocess.check_output([os.path.join(os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain'), 'bin', 'fr30-elf-objdump'), '-h', elf], text=True)
    for m in re.finditer(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', txt, re.M):
        lma[m.group(1)] = int(m.group(4), 16)
    out = []
    for name, typ, flags, addr, off, size, *_ in hdr[1:]:
        n = b[stroff + name: b.index(b'\0', stroff + name)].decode()
        if typ == SHT_PROGBITS and flags & 2 and size:
            out.append((n, lma.get(n, addr), b[off:off + size]))
    return out

def main():
    elf, stock, lk, out = sys.argv[1:5]
    img = bytearray(open(stock, 'rb').read())
    holes = [(int(m.group(1), 16), int(m.group(2), 16)) for m in
             re.finditer(r'\.ip_\w+ 0x([0-9a-f]+) :.*?ASSERT\(\. <= 0x([0-9a-f]+)', open(lk).read(), re.S)]
    # every hole the generator computed, used or not: recompute from stock exactly as the generator does
    pins = G.pinned_ranges(elf, os.path.join(os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain'), 'bin', 'fr30-elf-objdump'))
    cuts = pins + list(IM.NOT_OURS) + [(G.FLASHER_ROM, G.FLASHER_ROM + G.FLASHER_SLOT - 1)]
    allholes = [h for n, hs in G.holes(bytes(img), cuts).items() if n != 'BOOT' for h in hs]      # [start, end)
    # Refuse any hole that starts with non-erased 0x0000 / 0xffff bytes in stock: that signature catches
    # Ghidra false-disassembly of factory-default data tables (e.g. 0x1000cd58..0x1000cd97) before they
    # can be silently wiped to 0xff.
    suspicious_holes = []
    for lo, hi in allholes:
        sl = img[lo - BASE:hi - BASE]
        if len(sl) >= 2 and sl[:2] in (b'\x00\x00', b'\xff\xff') and not all(b == 0xff for b in sl):
            suspicious_holes.append((lo, hi, sl[:8].hex()))
    if suspicious_holes:
        for lo, hi, hx in suspicious_holes[:10]:
            print(f'FATAL: non-erased hole [{lo:#x},{hi:#x}) starts with data-like bytes {hx}')
        sys.exit('FATAL: %d hole(s) start with non-FF 0x0000/0xffff data bytes (check cpu_code_extents.tsv / NOT_OURS)' % len(suspicious_holes))
    erased = 0
    for lo, hi in allholes:
        img[lo - BASE:hi - BASE] = b'\xff' * (hi - lo); erased += hi - lo
    # ABI pins and stubs (.abi_*, .abistub_*) sit at stock entry addresses, some in catalogue gaps rather than
    # holes; the generator placed them clear of every fixed range -- re-check that here
    import bisect
    fixed = sorted((x, y + 1) for x, y in cuts)
    fstart = [x for x, y in fixed]
    abi = [(l, l + len(d)) for nm, l, d in loadable(elf) if nm.startswith(('.abi_', '.abistub_'))]
    for x, y in abi:
        k = bisect.bisect_right(fstart, y - 1) - 1          # the last fixed range starting before y
        while k >= 0 and fixed[k][0] < y:
            if fixed[k][1] > x: sys.exit('FATAL: ABI section [%#x,%#x) overlaps fixed range [%#x,%#x)' % (x, y) + fixed[k])
            k -= 1
            if k >= 0 and fixed[k][1] <= x and fixed[k][0] < x - 0x10000: break
    ok = abi + [tuple(h) for h in allholes] + [(x, y + 1) for x, y in pins] + [(G.FLASHER_ROM, G.FLASHER_ROM + G.FLASHER_SLOT)]
    ok = [(x, y + 1) for x, y in IM.merge([(x, y - 1) for x, y in ok])]      # one range may span two areas (an ABI pin)
    def inside(lo, hi):
        return any(a <= lo and hi <= b for a, b in ok)
    bad, n, tot, skipped = [], 0, 0, []
    for name, l, data in loadable(elf):
        if BOOT_LO <= l < BOOT_HI or BOOT_LO < l + len(data) <= BOOT_HI:
            # a user update never writes the boot block: the camera keeps stock's, so the image must too. CRT0 (the
            # emulator-era reset stub) is dropped; anything else there would be code a real update never installs
            if name == 'CRT0': skipped.append(name); continue
            bad.append('%s [%#x,%#x) is in the boot block' % (name, l, l + len(data))); continue
        if not (BASE <= l and l + len(data) <= BASE + len(img)):
            bad.append('%s @%#x outside the image' % (name, l)); continue
        if not inside(l, l + len(data)):
            bad.append('%s [%#x,%#x) is not inside one hole / pinned range / the flasher slot' % (name, l, l + len(data))); continue
        img[l - BASE:l - BASE + len(data)] = data; n += 1; tot += len(data)
    if bad:
        print('\n'.join(bad[:20])); sys.exit('FATAL: %d section(s) would write outside the in-place areas' % len(bad))
    cm, vm = fix_checksum(img, 0, 0x800000, 0xfc)
    cd, vd = fix_checksum(img, 0x800000, 0x840000, 0x80007c)
    open(out, 'wb').write(img)
    rv = struct.unpack_from('>I', img, 0xffffc)[0]
    print('erased %d holes (%d B); wrote %d sections (%d B); kept the stock boot block (dropped %s); reset vector -> %08x; checksums %s -> %s'
          % (len(allholes), erased, n, tot, ','.join(skipped) or 'nothing', rv, 'VALID' if vm == 0 and vd == 0 else 'BAD', out))
    if img[BOOT_LO - BASE:BOOT_HI - BASE] != open(stock, 'rb').read()[BOOT_LO - BASE:BOOT_HI - BASE]: sys.exit('FATAL: boot block differs from stock')
    if len(img) != os.path.getsize(stock): sys.exit('FATAL: image size changed')

if __name__ == '__main__':
    main()
