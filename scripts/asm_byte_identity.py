#!/usr/bin/env python3
"""asm_byte_identity.py — prove fr30-elf-as matches FASM911S byte-for-byte on cpu/gen/*.asm.

For each gen file:
  1. Assemble with FASM911S (oracle), parse the -lf listing to get emitted code bytes.
  2. Convert FASM->gas via fasm2gas.py, assemble with fr30-elf-as, objcopy -O binary for .text.
  3. Compare the byte streams. Report pass/fail + first divergence offset per file.

The gen bodies are raw .DATA.B/.DATA.L so identity should hold for the bulk; symbolic
LDI:32/CALL:D become relocations in both — the *immediate* field of an LDI:32 to an
external symbol will differ (FASM emits 0 placeholder + reloc, gas emits 0 + reloc) but
the surrounding bytes must match. We compare full .text and flag any non-reloc-slot diff.

Usage: SOFTUNE=... WINEPREFIX=... asm_byte_identity.py [file...]
"""
import os, re, subprocess, sys, glob, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fasm2gas

SOFTUNE = os.environ.get('SOFTUNE', '/home/memorai/k10d-re/softune')
WP = os.environ.get('WINEPREFIX') or os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'cpu', 'out', 'wp_golden')
AS = os.environ.get('FR30_AS', '/home/memorai/fr30-toolchain/bin/fr30-elf-as')
OBJCOPY = os.environ.get('FR30_OBJCOPY', '/home/memorai/fr30-toolchain/bin/fr30-elf-objcopy')

def fasm_bytes(src_path, tag):
    """Assemble with FASM911S, return (code_bytes, err_text). Uses -lf listing."""
    d = tempfile.mkdtemp(prefix='bi_fasm.')
    a = os.path.join(d, tag + '.asm'); l = os.path.join(d, tag + '.lst')
    # Copy source so FASM sees a stable path
    open(a, 'w').write(open(src_path).read())
    env = dict(os.environ, WINEPREFIX=WP, WINEDEBUG='-all')
    r = subprocess.run(['timeout', '120', 'wine', os.path.join(SOFTUNE, 'BIN', 'FASM911S.EXE'),
                        '-cpu', 'MB91F128', '-Xo', '-lf', 'Z:' + l, '-pl', '0', '-pw', '255',
                        '-lsec', 'OFF', '-linf', 'OFF', 'Z:' + a],
                       env=env, capture_output=True, text=True)
    code = b''
    if os.path.exists(l):
        # FASM listing byte line: "CO <addr8> <XX>  <XX>  ...   <line#>  <source>"
        # Bytes are 2-hex groups each separated by exactly 2 spaces, immediately after the addr.
        # Label lines have many spaces after addr then a bare line number (no byte field).
        for line in open(l, errors='replace'):
            # Byte field is either compact "9F8C00000000" (LDI:32) or spaced "17  81" (.DATA.B).
            # Both appear right after the 8-hex addr with a single space.
            # Section prefix is 2 letters derived from section name (CO=CODE, CR=CRT0, etc.)
            # Long byte lines WRAP: continuation lines have "CR <addr> <bytes>" with no source text.
            # Match any line that has addr + byte field, whether or not source follows.
            m = re.match(r'^\s*[A-Z]{2}\s[0-9A-Fa-f]{8} ((?:[0-9A-Fa-f]{2,})+(?:  [0-9A-Fa-f]{2,})*)', line)
            if m:
                # Reject section-header lines (dashes) — they have no hex byte field, so won't match.
                code += bytes.fromhex(re.sub(r'\s+', '', m.group(1)))
    return code, (r.stdout + r.stderr)

def gas_bytes(src_path, tag):
    """Convert + assemble with gas, objcopy -O binary. Return (code_bytes, err_text)."""
    d = tempfile.mkdtemp(prefix='bi_gas.')
    s = os.path.join(d, tag + '.s'); o = os.path.join(d, tag + '.o'); b = os.path.join(d, tag + '.bin')
    open(s, 'w').write(fasm2gas.convert(open(src_path).read()))
    r = subprocess.run([AS, '-o', o, s], capture_output=True, text=True)
    if r.returncode != 0:
        return b'', (r.stdout + r.stderr)
    r2 = subprocess.run([OBJCOPY, '-O', 'binary', '--only-section=.text', o, b], capture_output=True, text=True)
    code = open(b, 'rb').read() if os.path.exists(b) else b''
    return code, (r.stdout + r.stderr)

def first_div(a, b):
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            return i
    if len(a) != len(b):
        return min(len(a), len(b))
    return None

def main():
    files = sys.argv[1:] or sorted(glob.glob('cpu/gen/*.asm'))
    npass = nfail = 0
    for f in files:
        tag = os.path.basename(f).replace('.asm', '')
        fc, ferr = fasm_bytes(f, 'f_' + tag)
        gc, gerr = gas_bytes(f, 'g_' + tag)
        if not fc and not gc:
            print('SKIP %-50s (no code either side)' % f); continue
        div = first_div(fc, gc)
        if div is None and len(fc) == len(gc):
            npass += 1
            print('PASS %-50s %d bytes' % (f, len(fc)))
        else:
            nfail += 1
            print('FAIL %-50s fasm=%d gas=%d first_div=%s' % (f, len(fc), len(gc), div))
            if div is not None and div < 200:
                print('   fasm[%d]=%s gas[%d]=%s' % (div, fc[div:div+8].hex(), div, gc[div:div+8].hex()))
            if gerr.strip():
                print('   gas err: ' + gerr.strip().split('\n')[0][:120])
    print('\n%d/%d byte-identical, %d divergent' % (npass, npass+nfail, nfail))
    sys.exit(1 if nfail else 0)

if __name__ == '__main__':
    main()
