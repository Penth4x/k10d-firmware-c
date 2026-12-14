#!/usr/bin/env python3
"""companion_image.py -- images for the recompiled companion CPU.

  companion_image.py <companion.mhx> <stock FWDC162B.BIN> <out candidate.BIN> <out xrom.bin>

The linked companion (FLNK911S .abs -> F2MS S-records) has two parts:
  - below 0x100000: the interrupt vector table (INTVECT at 0xffc00). It is written into the companion
    partition of a copy of the stock image (file 0x800000 + VA - 0xC0000), whose checksum is then fixed.
    The main firmware is left byte-for-byte stock.
  - from 0x100000: all of the recompiled code and its constants -> xrom.bin, loaded by qemu-frn with
    FRN_COMPANION_XROM=<xrom.bin> (an emulator-only ROM: the recompiled code does not fit the 256 KiB flash).
Nothing else in the companion flash changes: its data (tables the code reads) stays where stock has it,
and qemu halts if the companion ever executes an instruction from that flash.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from overlay_fr import fix_checksum

def parse_srec(path):
    """Motorola S-records -> [(addr, bytes)]: S1/S2/S3 (16/24/32-bit addresses). The companion's
    addresses fit in 24 bits, so F2MS writes S2 (overlay_fr.parse_srec reads only S3)."""
    out = []
    for line in open(path):
        line = line.strip()
        if line[:2] not in ('S1', 'S2', 'S3'): continue
        al = {'S1': 2, 'S2': 3, 'S3': 4}[line[:2]]
        n = int(line[2:4], 16)
        addr = int(line[4:4 + 2 * al], 16)
        out.append((addr, bytes.fromhex(line[4 + 2 * al:4 + 2 * al + (n - al - 1) * 2])))
    return out

FLASH_LO, FLASH_HI = 0x000C0000, 0x00100000
PART = 0x800000
XROM_LO, XROM_MAX = 0x00100000, 0x00100000

def main():
    mhx, stock, out_bin, out_xrom = sys.argv[1:5]
    img = bytearray(open(stock, 'rb').read())
    xrom = bytearray(b'\xff' * XROM_MAX); xhi = 0
    flash_bytes = 0
    for addr, data in parse_srec(mhx):
        for i, b in enumerate(data):
            a = addr + i
            if FLASH_LO <= a < FLASH_HI:
                img[PART + a - FLASH_LO] = b; flash_bytes += 1
            elif XROM_LO <= a < XROM_LO + XROM_MAX:
                xrom[a - XROM_LO] = b; xhi = max(xhi, a - XROM_LO + 1)
            else:
                sys.exit('companion_image: byte at 0x%08x is outside the companion flash and the XROM' % a)
    fix_checksum(img, PART, PART + (FLASH_HI - FLASH_LO), PART + 0x7c)
    open(out_bin, 'wb').write(img)
    open(out_xrom, 'wb').write(xrom[:xhi])
    print('companion_image: %d bytes into the companion flash (vectors), %d bytes of XROM code -> %s, %s'
          % (flash_bytes, xhi, out_bin, out_xrom))

if __name__ == '__main__':
    main()
