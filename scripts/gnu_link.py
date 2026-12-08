#!/usr/bin/env python3
"""gnu_link.py — mode-A packed-overlay link for the K10D firmware using fr30-elf-gcc/as/ld.
Converts gen/*.asm (FASM->gas), assembles each, then links with --section-start placing every
LOCATEd section at its original address, CODE at the configurable base, ENTRY/CRT0 ABS.
SYSTRAP (REL) flows after CODE — not pinned.

Outputs: a linked ELF + S-record spans (for overlay_fr.py) + a symbol map (firmware.map format).
"""
import os, re, subprocess, sys, glob

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GEN = os.path.join(HERE, 'cpu', 'gen')
OUT = os.path.join(HERE, 'gnu-out')
TOOLCHAIN = os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain')
AS = os.path.join(TOOLCHAIN, 'bin', 'fr30-elf-as')
LD = os.path.join(TOOLCHAIN, 'bin', 'fr30-elf-ld')
OBJCOPY = os.path.join(TOOLCHAIN, 'bin', 'fr30-elf-objcopy')
CODEBASE = int(os.environ.get('CODEBASE', '0x10840000'), 16)

def convert_and_assemble(asm_path, out_dir):
    """Convert FASM->gas, assemble to .o. Return .o path or None on failure."""
    base = os.path.splitext(os.path.basename(asm_path))[0]
    s = os.path.join(out_dir, base + '.s')
    o = os.path.join(out_dir, base + '.o')
    sys.path.insert(0, os.path.join(HERE, 'scripts'))
    import fasm2gas
    open(s, 'w').write(fasm2gas.convert(open(asm_path).read()))
    r = subprocess.run([AS, '-o', o, s], capture_output=True, text=True)
    if r.returncode != 0:
        return None, r.stderr
    return o, ''

def collect_located_sections(gen_files):
    """Map section-name -> locate-address from the gen asm .SECTION ... LOCATE=0xADDR lines."""
    loc = {}
    for f in gen_files:
        for line in open(f, errors='replace'):
            m = re.match(r'\s*\.SECTION\s+(\w+),\s*\w+,\s*LOCATE=0x([0-9a-fA-F]+)', line)
            if m:
                loc[m.group(1)] = int(m.group(2), 16)
    return loc

def main():
    os.makedirs(os.path.join(OUT, 'obj'), exist_ok=True)
    gen_files = sorted(glob.glob(os.path.join(GEN, '*.asm')))
    print('gen files: %d' % len(gen_files))
    objs = []
    nfail = 0
    for f in gen_files:
        o, err = convert_and_assemble(f, os.path.join(OUT, 'obj'))
        if o: objs.append(o)
        else:
            nfail += 1
            print('ASSEMBLE FAIL %s: %s' % (os.path.basename(f), err.split('\n')[0][:80]))
    print('assembled %d/%d (%d failed)' % (len(objs), len(gen_files), nfail))

    loc = collect_located_sections(gen_files)
    print('located sections: %d' % len(loc))

    # Build ld command: --section-start for each located section, CODE base, entry.
    ld_args = [LD, '-Ttext', '%x' % CODEBASE, '-e', '_reset_entry']
    for name, addr in sorted(loc.items()):
        ld_args += ['--section-start', '%s=%x' % (name, addr)]
    ld_args.append('-o')
    ld_args.append(os.path.join(OUT, 'firmware_gnu.elf'))
    ld_args += objs
    r = subprocess.run(ld_args, capture_output=True, text=True)
    print('link exit: %d' % r.returncode)
    if r.stderr.strip():
        print(r.stderr[:1500])

if __name__ == '__main__':
    main()
