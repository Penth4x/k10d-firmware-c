#!/usr/bin/env python3
"""make_fat_card.py -- an SD card image (FAT16) holding files in its root directory, for qemu-frn's
FRN_SD=<image>. Uses mkfs.fat for the format; writes the files itself (no mtools / mount needed).

Usage: make_fat_card.py [--mbr] OUT.img SIZE_MB FILE[=NAME] [FILE[=NAME] ...]
  NAME is the 8.3 name on the card (default: the file's basename, upper-cased),
  e.g. make_fat_card.py card.img 64 /path/FWDC162B.BIN
  --mbr: a partition table in sector 0 with the FAT volume in one partition from sector 2048 (as a
  card formatted in a PC / sold new). Without it the volume starts at sector 0 ("superfloppy").
  K10D firmware 1.10 only reads an MBR card; 1.20 and later read both.
"""
import os, struct, subprocess, sys


def to_83(name):
    base, _, ext = name.upper().partition('.')
    if not (1 <= len(base) <= 8 and len(ext) <= 3):
        raise SystemExit('not an 8.3 name: %s' % name)
    return base.ljust(8).encode() + ext.ljust(3).encode()


def main():
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    args = sys.argv[1:]
    mbr = '--mbr' in args
    args = [a for a in args if a != '--mbr']
    if len(args) < 3:
        raise SystemExit(__doc__)
    out, size_mb, specs = args[0], int(args[1]), args[2:]
    start = 2048 if mbr else 0                      # first sector of the FAT volume
    vol = out + '.vol' if mbr else out
    with open(vol, 'wb') as f:
        f.truncate((size_mb << 20) - start * 512)
    subprocess.run(['mkfs.fat', '-F', '16', '-n', 'K10D', '-h', str(start), vol], check=True,
                   stdout=subprocess.DEVNULL)
    img = bytearray(open(vol, 'rb').read())
    bps, spc, rsv, nfat, nroot, _, _, spf = struct.unpack_from('<HBHBHHBH', img, 11)
    fat0 = rsv * bps
    root = (rsv + nfat * spf) * bps
    data = root + ((nroot * 32 + bps - 1) // bps) * bps
    csize = spc * bps
    nclus = (len(img) - data) // csize
    next_clus, slot = 2, 0
    for spec in specs:
        path, _, name = spec.partition('=')
        body = open(path, 'rb').read()
        need = max(1, (len(body) + csize - 1) // csize)
        if next_clus + need > nclus + 2:
            raise SystemExit('card too small for %s' % path)
        first = next_clus
        for i in range(need):
            c = first + i
            nxt = 0xffff if i == need - 1 else c + 1
            for k in range(nfat):
                struct.pack_into('<H', img, fat0 + k * spf * bps + 2 * c, nxt)
        off = data + (first - 2) * csize
        img[off:off + len(body)] = body
        ent = to_83(name or os.path.basename(path)) + bytes([0x20]) + bytes(14) + \
            struct.pack('<HI', first, len(body))
        img[root + 32 * slot:root + 32 * slot + 32] = ent
        slot += 1
        next_clus += need
        print('%-12s %9d bytes, clusters %d..%d' % ((name or os.path.basename(path)).upper(), len(body),
                                                   first, first + need - 1))
    if mbr:
        os.unlink(vol)
        nsec = len(img) // 512
        part = bytearray(16)
        part[0] = 0x00                              # not bootable
        part[1:4] = b'\xfe\xff\xff'                # CHS: use LBA
        part[4] = 0x04 if nsec < 65536 else 0x06    # FAT16 <32M / FAT16B
        part[5:8] = b'\xfe\xff\xff'
        struct.pack_into('<II', part, 8, start, nsec)
        head = bytearray(start * 512)
        head[446:462] = part
        head[510:512] = b'\x55\xaa'
        img = head + img
    open(out, 'wb').write(img)


if __name__ == '__main__':
    main()
