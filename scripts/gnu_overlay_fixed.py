#!/usr/bin/env python3
"""gnu_overlay_fixed.py — build a candidate from the GNU ELF, mirroring fcc's overlay_fr.py.
Copies ALL PROGBITS sections (original-addr vtables/pointers/crt0 + packed .text/.rodata/SYSTRAP)
onto the stock image, GROWS the image past stock size to hold spans that extend beyond 0x840000
(0xff ROM-erase fill), GUARDS that relocated code (>=0x10622400) only lands on erased bytes,
fixes both partition checksums, verifies the reset vector.
Usage: gnu_overlay_fixed.py <firmware_gnu.elf> <stock_FWDC162B.BIN> <out.bin>
"""
import os, struct, sys, subprocess, re

CODE_HI = 0x10622400   # end of original code; spans >= this are relocated packed code/data

def parse_sections(elf_path):
    """Parse ELF section headers -> list of (name, vaddr, laddr, file_off, size).
    laddr is the LMA (load address); for sections with AT() it differs from vaddr."""
    tc = os.path.join(os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain'), 'bin')
    # Get VMA+LMA from objdump -h (format: Idx Name Size VMA LMA Fileoff Algn)
    out2 = subprocess.check_output([os.path.join(tc, 'fr30-elf-objdump'),'-h',elf_path], text=True)
    lma_map = {}
    for m in re.finditer(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', out2, re.MULTILINE):
        name, size, vma, lma, foff = m.group(1), int(m.group(2),16), int(m.group(3),16), int(m.group(4),16), int(m.group(5),16)
        lma_map[name] = lma
    # Get file offsets from readelf -S
    out = subprocess.check_output([os.path.join(tc, 'fr30-elf-readelf'),'-S',elf_path], text=True)
    secs=[]
    for m in re.finditer(r'\[\s*\d+\]\s+(\S+)\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', out):
        name, vaddr, off, size = m.group(1), int(m.group(2),16), int(m.group(3),16), int(m.group(4),16)
        if size == 0: continue
        laddr = lma_map.get(name, vaddr)
        secs.append((name, vaddr, laddr, off, size))
    return secs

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
    elf_path, stock_path, out_path = sys.argv[1:4]
    BASE = 0x10000000
    img = bytearray(open(stock_path,'rb').read())
    secs = parse_sections(elf_path)
    elf_data = open(elf_path,'rb').read()

    # Grow the image if any section extends past stock size (packed code links past 0x840000).
    # Use LMA (load address) for the file offset — sections with AT() have VMA != LMA.
    stock_size = len(img)
    max_end = max((l - BASE + sz) for _, _, l, _, sz in secs) if secs else 0
    if max_end > len(img):
        img.extend(b'\xff' * (max_end - len(img)))
        print('extended image %d -> %d bytes to hold spans past stock ROM end 0x%x'
              % (stock_size, len(img), stock_size))

    # GUARD: relocated code/data (LMA >= CODE_HI) must land only on ERASED stock bytes (0xff).
    clobber = []
    for name, vaddr, laddr, off, size in secs:
        if laddr >= CODE_HI and (laddr - BASE) < stock_size:
            seg = img[laddr-BASE : min(laddr-BASE+size, stock_size)]
            if any(x != 0xff for x in seg):
                clobber.append((name, laddr))
    if clobber:
        print('FATAL %d relocated span(s) overwrite LIVE stock data above 0x%x, first %s @ %#x'
              ' — move CODEBASE' % (len(clobber), CODE_HI, clobber[0][0], clobber[0][1]))
        sys.exit(1)

    n=0; tot=0; orig_cnt=0; packed_cnt=0; skipped=0
    for name, vaddr, laddr, off, size in secs:
        data = elf_data[off:off+size]
        file_off = laddr - BASE  # Use LMA, not VMA
        if 0 <= file_off and file_off + size <= len(img):
            img[file_off:file_off+size] = data
            n+=1; tot+=size
            if laddr < CODE_HI: orig_cnt+=1
            else: packed_cnt+=1
        else:
            skipped+=1

    print('overlaid %d sections, %d bytes (%d original-addr + %d packed)'%(n,tot,orig_cnt,packed_cnt))
    if skipped:
        print('WARN %d section(s) SKIPPED (negative offset / unmappable) — NOT silently ok'%skipped)

    # Verify reset vector
    RESET = 0xffffc
    rv = struct.unpack_from('>I', img, RESET)[0]
    entry_touched = any(l <= 0x100f0000 < l+sz for _,_,l,_,sz in secs)
    print('reset vector @0xffffc -> %08x (crt0 overlaid=%s)'%(rv, entry_touched))

    # Fix checksums
    cm, vm = fix_checksum(img, 0, 0x800000, 0xfc)
    cd, vd = fix_checksum(img, 0x800000, 0x840000, 0x80007c)
    print('checksums: MAIN corr=0x%08x sum=0x%08x ; companion-CPU corr=0x%08x sum=0x%08x'%(cm,vm,cd,vd))

    open(out_path,'wb').write(img)
    print('wrote', out_path, len(img), 'bytes', '(checksums VALID)' if vm==0 and vd==0 else '(CHECKSUM BAD)')

if __name__=='__main__':
    main()
