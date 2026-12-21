#!/usr/bin/env python3
"""check_raw_stock_addrs.py -- HARD gate check for task #24 (raw stock-address references).

Verifies zero raw stock-code-address references survive in the GCC firmware image
(both relocated and in-place builds):
  1. ELF code ldi:32 / ldi:20: no instruction immediate in any SHF_EXECINSTR
     section may land in scripts/data/cpu_code_extents.tsv unless it equals a
     non-ABS symbol address in the ELF, points inside an ELF non-exec ALLOC
     data section (in-place .ipd_* rodata), or is the NOR flash sector 1
     hardware boundary 0x10010000 NOT used as a call/jmp target.
  2. ELF data sections: no 4-byte aligned word in any non-exec SHF_ALLOC ELF
     section may land in cpu_code_extents.tsv unless it equals a non-ABS ELF
     symbol address (or falls in .ipd_* rodata).
  3. Live ROM pointer tables & Cfront vtables (when --bin is given):
     - No ROM table base loaded by ldi:32 in the ELF may start with unrelocated
       stock code-extent pointers (catches test_task_state_bit 0x10011d84 and
       dispatch_kernel_service_100119d8 0x10011db8).
     - No Cfront vtable referenced by cls_*_new / cls_*_delete may contain an
       unrelocated stock code pointer slot (both in cpu_code_extents.tsv and
       uncatalogued code gaps in 0x10008000..0x10547370; catches missed slots
       like 0x105626ac -> 0x103915d2 and 0x105d54f4 -> 0x1050b102).
     - The NOR flash sector boundary table DAT_105a0f88 (0x105a0f88..0x105a119c)
       must remain byte-identical to stock (prevents rodata_fnptrs.asm from
       corrupting flash sector addresses 0x10008000/0x1000e000/0x10010000).
"""
import argparse
import bisect
import collections
import glob
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
DEFAULT_EXTENTS = os.path.join(HERE, 'data', 'cpu_code_extents.tsv')

FLASH_SECTOR1_ADDR = 0x10010000
FLASH_TBL_LO = 0x105a0f88
FLASH_TBL_HI = 0x105a119c


def load_extents(path):
    ext = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            lo, hi = line.split()[:2]
            ext.append((int(lo, 16), int(hi, 16)))
    ext.sort()
    los = [a for a, _ in ext]
    return ext, los


def in_extents(addr, ext, los):
    i = bisect.bisect_right(los, addr) - 1
    return i >= 0 and ext[i][0] <= addr <= ext[i][1]


def parse_elf(elf_path):
    data = open(elf_path, 'rb').read()
    e_shoff = struct.unpack_from('>I', data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('>HHH', data, 46)
    shs = [struct.unpack_from('>IIIIIIIIII', data, e_shoff + i * e_shentsize)
           for i in range(e_shnum)]
    str_off = shs[e_shstrndx][4]

    def shname(idx):
        end = data.index(b'\x00', str_off + idx)
        return data[str_off + idx:end].decode('ascii', 'replace')

    sym_addrs = set()
    funcs = []
    out = subprocess.check_output(['readelf', '-sW', elf_path], text=True)
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].endswith(':') and p[6] not in ('UND', 'ABS'):
            try:
                val = int(p[1], 16)
            except ValueError:
                continue
            sym_addrs.add(val)
            if p[3] in ('FUNC', 'NOTYPE') and not p[7].startswith('.'):
                funcs.append((val, p[7]))
    funcs.sort()
    fvas = [x[0] for x in funcs]

    def owner(pc):
        i = bisect.bisect_right(fvas, pc) - 1
        return f'{funcs[i][1]}+0x{pc - funcs[i][0]:x}' if i >= 0 else f'0x{pc:08x}'

    # Collect ELF non-exec ALLOC data ranges (in-place .ipd_* rodata placed in holes)
    ipd_ranges = []
    exec_ranges = []
    sections = []
    for sh in shs:
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size = sh[:6]
        if sh_type != 1 or sh_size == 0 or not (sh_flags & 2):
            continue
        nm = shname(sh_name)
        buf = data[sh_offset:sh_offset + sh_size]
        sections.append((nm, sh_flags, sh_addr, buf))
        if sh_flags & 4:
            exec_ranges.append((sh_addr, sh_addr + sh_size - 1))
        elif nm.startswith('.ipd_') or nm == '.rodata':
            ipd_ranges.append((sh_addr, sh_addr + sh_size - 1))

    ipd_ranges.sort()
    ipd_los = [a for a, _ in ipd_ranges]
    exec_ranges.sort()
    exec_los = [a for a, _ in exec_ranges]

    def in_ipd(addr):
        i = bisect.bisect_right(ipd_los, addr) - 1
        return i >= 0 and ipd_ranges[i][0] <= addr <= ipd_ranges[i][1]

    def in_elf_exec(addr):
        i = bisect.bisect_right(exec_los, addr) - 1
        return i >= 0 and exec_ranges[i][0] <= addr <= exec_ranges[i][1]

    return sections, sym_addrs, owner, in_ipd, in_elf_exec


def check(elf_path, bin_path, root, stock_bin, extents_path):
    ext, ext_los = load_extents(extents_path)
    sections, sym_addrs, owner, in_ipd, in_elf_exec = parse_elf(elf_path)
    issues = []
    n_ldi = 0
    n_elf_data = 0
    gcc_rom_imms = collections.defaultdict(list)

    # 1 & 2: Scan ELF code & data sections
    for nm, sh_flags, sh_addr, buf in sections:
        if sh_flags & 4:  # SHF_EXECINSTR
            pos = 0
            while pos + 2 <= len(buf):
                w = (buf[pos] << 8) | buf[pos + 1]
                if (w & 0xfff0) == 0x9f80 and pos + 6 <= len(buf):
                    n_ldi += 1
                    reg = w & 0xf
                    imm = struct.unpack_from('>I', buf, pos + 2)[0]
                    if 0x10000000 <= imm < 0x10800000:
                        gcc_rom_imms[imm].append((nm, owner(sh_addr + pos)))
                    if in_extents(imm, ext, ext_los) and imm not in sym_addrs and not in_ipd(imm):
                        # Check if hardware NOR flash sector 1 base 0x10010000 used as non-call/non-jmp data
                        is_flash_base = False
                        if imm == FLASH_SECTOR1_ADDR:
                            # Inspect next 12 bytes to ensure reg is NOT immediately called/jumped
                            win = buf[pos + 6:min(len(buf), pos + 18)]
                            called = any(
                                (((win[j] << 8) | win[j + 1]) & 0xf7e0) == 0x9700
                                and (win[j + 1] & 0xf) == reg
                                for j in range(0, len(win) - 1, 2)
                            )
                            if not called:
                                is_flash_base = True
                        if not is_flash_base:
                            issues.append((
                                'ELF_CODE_LDI',
                                sh_addr + pos,
                                f'{nm} {owner(sh_addr + pos)}: ldi:32 #0x{imm:08x} lands in stock code extent (not an ELF symbol)',
                            ))
                    pos += 6
                elif (w & 0xff00) == 0x9b00 and pos + 4 <= len(buf):
                    n_ldi += 1
                    imm = ((w & 0x00f0) << 12) | ((buf[pos + 2] << 8) | buf[pos + 3])
                    if in_extents(imm, ext, ext_los) and imm not in sym_addrs and not in_ipd(imm):
                        issues.append((
                            'ELF_CODE_LDI20',
                            sh_addr + pos,
                            f'{nm} {owner(sh_addr + pos)}: ldi:20 #0x{imm:08x} lands in stock code extent (not an ELF symbol)',
                        ))
                    pos += 4
                else:
                    pos += 2
        else:
            for pos in range(0, len(buf) - 3, 4):
                n_elf_data += 1
                val = struct.unpack_from('>I', buf, pos)[0]
                if in_extents(val, ext, ext_los) and val not in sym_addrs and not in_ipd(val):
                    issues.append((
                        'ELF_DATA_U32',
                        sh_addr + pos,
                        f'{nm} @ 0x{sh_addr + pos:08x}: word 0x{val:08x} lands in stock code extent (not an ELF symbol)',
                    ))

    # 3: Packed BIN checks (live ROM tables, Cfront vtables, NOR flash sector table)
    n_vt = 0
    if bin_path and os.path.exists(bin_path):
        rom = open(bin_path, 'rb').read()
        stock = open(stock_bin, 'rb').read()

        # 3a. Live-loaded ROM jump / fn-ptr tables
        seen_tbl = set()
        for base, users in sorted(gcc_rom_imms.items()):
            if in_extents(base, ext, ext_los) or (base & 3) != 0:
                continue
            if FLASH_TBL_LO <= base < FLASH_TBL_HI:
                continue
            off = base - 0x10000000
            if off < 0 or off + 4 > len(rom):
                continue
            v0 = struct.unpack_from('>I', rom, off)[0]
            if in_extents(v0, ext, ext_los) and v0 not in sym_addrs and (v0 & 1) == 0:
                # Walk consecutive code-extent words in this live table
                a = base
                while a + 4 <= 0x10800000:
                    v = struct.unpack_from('>I', rom, a - 0x10000000)[0]
                    if in_extents(v, ext, ext_los) and v not in sym_addrs and (v & 1) == 0:
                        if a in seen_tbl:
                            break
                        seen_tbl.add(a)
                        issues.append((
                            'LIVE_ROM_TABLE',
                            a,
                            f'table 0x{base:08x}+0x{a - base:x} (used by {users[0][1]}) -> raw stock code 0x{v:08x}',
                        ))
                        a += 4
                    else:
                        break

        # 3b. All Cfront vtables referenced by *_new / *_delete (multi-function class aware)
        sys.path.insert(0, HERE)
        import k10d_headers
        vt_bases = set()
        rx_vt = re.compile(r'0x(105[5-9a-fA-F][0-9a-fA-F]{4}|106[0-2][0-9a-fA-F]{4})')
        for fn in k10d_headers.all_c_functions(os.path.join(root, 'cpu', 'src')):
            if fn.c_name.endswith(('_new', '_delete')) or fn.orig_name.endswith(('_new', '_delete')):
                for m in rx_vt.finditer(fn.text):
                    a = int(m.group(1), 16)
                    if (a & 3) == 0:
                        vt_bases.add(a)
        n_vt = len(vt_bases)
        for base in sorted(vt_bases):
            off0 = base - 0x10000000
            if off0 < 0 or off0 + 8 > len(rom):
                continue
            d0, i0, f0 = struct.unpack_from('>hHI', rom, off0)
            if i0 != 0 or f0 != 0:
                continue
            a = base + 8
            while a + 8 <= 0x10630000:
                d, i, fn = struct.unpack_from('>hHI', rom, a - 0x10000000)
                if i != 0 or fn == 0:
                    break
                if fn in sym_addrs:
                    a += 8
                    continue
                if 0x10008000 <= fn < 0x10547370 and (fn & 1) == 0 and abs(d) <= 0x4000:
                    # Reject adjacent dead fcc switch table whose next word is also a code ptr
                    nxt = struct.unpack_from('>I', rom, a + 8 - 0x10000000)[0]
                    if in_extents(nxt, ext, ext_los) and (nxt & 1) == 0:
                        break
                    issues.append((
                        'MISSED_VTABLE_SLOT',
                        a + 4,
                        f'vtable 0x{base:08x}+0x{a + 4 - base:x} (d={d}) -> raw stock code 0x{fn:08x}',
                    ))
                    a += 8
                    continue
                break

        # 3c. NOR flash sector boundary table DAT_105a0f88 integrity
        for a in range(FLASH_TBL_LO, FLASH_TBL_HI, 4):
            off = a - 0x10000000
            vs = struct.unpack_from('>I', stock, off)[0]
            vc = struct.unpack_from('>I', rom, off)[0]
            if vs != vc:
                issues.append((
                    'FLASH_SECTOR_TBL_CORRUPT',
                    a,
                    f'DAT_105a0f88+0x{a - FLASH_TBL_LO:x}: stock=0x{vs:08x} corrupted to 0x{vc:08x}',
                ))

    return issues, n_ldi, n_elf_data, n_vt


def main():
    ap = argparse.ArgumentParser(description='Check for raw stock-address references in ELF and packed BIN.')
    ap.add_argument('elf', help='Path to firmware_gnu.elf')
    ap.add_argument('--bin', default=None, help='Optional path to packed candidate .BIN')
    ap.add_argument('--root', default=DEFAULT_ROOT, help='Repository root')
    ap.add_argument('--stock', default=DEFAULT_STOCK, help='Stock FWDC162B.BIN')
    ap.add_argument('--extents', default=DEFAULT_EXTENTS, help='cpu_code_extents.tsv')
    args = ap.parse_args()

    issues, n_ldi, n_elf_data, n_vt = check(args.elf, args.bin, args.root, args.stock, args.extents)
    if issues:
        counts = collections.Counter(x[0] for x in issues)
        print(f'FAIL: check_raw_stock_addrs: {len(issues)} issue(s) '
              f'(scanned {n_ldi} ldi, {n_elf_data} ELF data words, {n_vt} vtables; {dict(counts)})')
        for kind, va, desc in issues[:40]:
            print(f'  [{kind}] 0x{va:08x}: {desc}')
        if len(issues) > 40:
            print(f'  ... ({len(issues) - 40} more)')
        sys.exit(1)

    print(f'PASS: check_raw_stock_addrs: 0 raw stock-address refs '
          f'(scanned {n_ldi} ldi, {n_elf_data} ELF data words, {n_vt} vtables)')
    sys.exit(0)


if __name__ == '__main__':
    main()
