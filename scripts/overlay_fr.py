#!/usr/bin/env python3
"""overlay_fr.py — build a candidate FWDC162B.BIN: start from the stock image (inert data
kept byte-identical), overlay the relinked recompiled code + symbolic vtables (from the
FLNK911S .abs via F2MS S-records), redirect the reset vector to the recompiled entry, and
fix both partition checksums.

  overlay_fr.py <firmware.abs.mhx> <stock FWDC162B.BIN> <entry_va> <recompiled_entry> <out.bin>

Checksum: each partition's u32 big-endian word-sum must be 0. MAIN [0:0x800000] correction
word at 0xfc; companion-CPU image [0x800000:0x840000] (the "0xC0000 CPU", not a DSP) at 0x80007c. Procedure: zero the correction word, sum,
set it to (-sum)&0xffffffff.
"""
import struct, sys

def parse_srec(path):
    """Motorola S-records -> list of (addr, bytes). S3 = 32-bit address."""
    out = []
    for line in open(path):
        line = line.strip()
        if not line.startswith('S3'):
            continue
        n = int(line[2:4], 16)          # byte count: addr(4) + data + csum(1)
        addr = int(line[4:12], 16)
        data = bytes.fromhex(line[12:12 + (n - 5) * 2])
        out.append((addr, data))
    return out

def fix_checksum(img, lo, hi, corr_off):
    img[corr_off:corr_off+4] = b'\x00\x00\x00\x00'
    s = 0
    for o in range(lo, hi, 4):
        s = (s + struct.unpack_from('>I', img, o)[0]) & 0xffffffff
    corr = (-s) & 0xffffffff
    struct.pack_into('>I', img, corr_off, corr)
    # verify
    s = 0
    for o in range(lo, hi, 4):
        s = (s + struct.unpack_from('>I', img, o)[0]) & 0xffffffff
    return corr, s

def main():
    mhx, stock, entry_va, rec_entry, out = sys.argv[1:6]
    entry_va = int(entry_va, 16); rec_entry = int(rec_entry, 16)
    img = bytearray(open(stock, 'rb').read())
    BASE = 0x10000000
    recs = parse_srec(mhx)
    # Only the flash window is image content. A RAM section the link places (lib911's INIT / DATA at stock's
    # 0x8001xxxx / 0x8005xxxx) also appears as S-records; written into the image it stretched the file from
    # 0x10000000 to 0x8005xxxx -- 1.8 GB -- and filled the disk. Its contents come from stock's startup copy.
    ROM_END = 0x11000000
    off_rom = [(a, d) for a, d in recs if not (BASE <= a and a + len(d) <= ROM_END)]
    if off_rom:
        spans = sorted({(a & ~0xfff) for a, d in off_rom})
        print('skipped %d S-record(s) outside flash (%d bytes; RAM sections): %s' % (
            len(off_rom), sum(len(d) for a, d in off_rom), ', '.join('0x%08x' % s for s in spans[:6])))
    recs = [(a, d) for a, d in recs if BASE <= a and a + len(d) <= ROM_END]
    # Grow the image if any linked span extends past the stock ROM size. The recompiled CODE +
    # CONST + SYSTRAP thunks link contiguously past 0x840000 (end-room); the stock-sized image
    # truncates there, so spans above it (e.g. the int#0x40 trap thunks at 0x840830+) would be
    # SILENTLY dropped — a call into a missing thunk then sleds through blank ROM and goes wild.
    # A bigger blob is intended: 0xff-fill (ROM erase value) out to the highest span end.
    stock_size = len(img)
    max_end = max((addr - BASE + len(data)) for addr, data in recs) if recs else 0
    if max_end > len(img):
        img.extend(b'\xff' * (max_end - len(img)))
        print('extended image %d -> %d bytes to hold spans past stock ROM end 0x%x'
              % (stock_size, len(img), stock_size))
    # GUARD: a linked span at/above the end of original code (0x10622400) is RELOCATED code/data and
    # must land only on ERASED stock bytes (0xff). Stock keeps live data up there — flash data blocks
    # at 0x107d0000/0x107e0000 and the companion-CPU image at 0x10800000 (whose checksum word at 0x1080007c
    # then got stamped into our code) — and the packed block silently grew over all of it (d338).
    # Spans below 0x10622400 are pointer/vector relocations at original slots: intended overwrites.
    clobber = []
    for addr, data in recs:
        off = addr - BASE
        if addr >= 0x10622400 and off < stock_size:
            seg = img[off:min(off + len(data), stock_size)]
            if any(x != 0xff for x in seg): clobber.append(addr)
    if clobber:
        print('FATAL %d relocated span(s) overwrite LIVE stock data above 0x10622400, first at %#x '
              '(flash data blocks / companion-CPU image) — move CODEBASE' % (len(clobber), clobber[0]))
        sys.exit(1)
    n = tot = skipped = 0
    for addr, data in recs:
        off = addr - BASE
        if 0 <= off and off + len(data) <= len(img):
            img[off:off+len(data)] = data; n += 1; tot += len(data)
        else:
            skipped += 1
    print('overlaid %d S-record spans, %d bytes (code@packed + vtables@addr)' % (n, tot))
    if skipped:
        print('WARN %d S-record span(s) SKIPPED (negative offset / unmappable) — NOT silently ok'
              % skipped)
    # crt0 is LOCATEd at its original address (0x100f0000), so the relinked entry bytes are
    # overlaid IN PLACE above and the reset vector (file 0xffffc = addr 0x100ffffc) still points
    # at it — the linker lays the boot entry out without a vector patch. We only VERIFY, and the
    # overlay must have touched the entry (crt0 span present) so boot enters recompiled code.
    RESET = 0xffffc
    rv = struct.unpack_from('>I', img, RESET)[0]
    entry_touched = any(a <= entry_va < a + len(d) for a, d in recs)
    if rv == entry_va and entry_touched:
        print('reset vector @0xffffc -> %08x (crt0 relinked in place: OK)' % rv)
    elif rv == entry_va and rec_entry != entry_va:
        struct.pack_into('>I', img, RESET, rec_entry)   # fallback: crt0 placed elsewhere
        print('reset vector @0xffffc: %08x -> %08x (redirected)' % (entry_va, rec_entry))
    else:
        print('WARN reset vector @0xffffc = %08x (expected %08x); crt0 overlaid=%s'
              % (rv, entry_va, entry_touched))
    cm, vm = fix_checksum(img, 0, 0x800000, 0xfc)
    cd, vd = fix_checksum(img, 0x800000, 0x840000, 0x80007c)
    print('checksum MAIN corr=0x%08x sum=0x%08x ; companion-CPU corr=0x%08x sum=0x%08x' % (cm, vm, cd, vd))
    open(out, 'wb').write(img)
    print('wrote', out, len(img), 'bytes', '(checksums VALID)' if vm == 0 and vd == 0 else '(CHECKSUM BAD)')

if __name__ == '__main__':
    main()
