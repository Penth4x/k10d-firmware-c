#!/usr/bin/env python3
"""fasm2gas.py — convert FASM911S-syntax gen/*.asm to gas (fr30-elf-as) syntax.

The gen files are byte-faithful harvests: the body is raw bytes via .DATA.B / .DATA.L,
with a small number of symbolic LDI:32 / CALL:D references to known functions. The
converter maps FASM directives to gas equivalents and keeps byte literals as .byte/.long.

FASM -> gas mapping:
  .SECTION CODE, CODE, ALIGN=2     -> .text  (or .section with align)
  .SECTION NAME, CODE, LOCATE=0xX  -> .section "NAME","ax"  (absolute placement handled by ld)
  .GLOBAL sym                      -> .globl sym
  .EQU name, val                   -> .equ name, val   (gas native)
  .DATA.B b1,b2,...                -> .byte b1,b2,...
  .DATA.L w1,w2,...                -> .long w1,w2,...
  .END                             -> (drop)
  LDI:32 sym, rN                   -> ldi:32 sym, rN   (gas FR30 accepts this? verify)
  CALL:D target                    -> call target      (gas pc-relative call)
  Bcc:D target                     -> bcc target

Byte-identity is guaranteed for the .DATA.B/.DATA.L body because we emit the same bytes.
The symbolic LDI:32/CALL become relocations in both assemblers; the *displacement* encoding
is what frdis_roundtrip-style verification checks.
"""
import re, sys

def convert_line(line):
    s = line.rstrip('\n')
    # Strip leading whitespace for matching, preserve for output
    m = re.match(r'^(\s*)(.*)$', s)
    indent, body = (m.group(1), m.group(2)) if m else ('', s)
    b = body.strip()
    if not b or b.startswith(';'):
        return line  # keep comments / blank
    low = b.lower()
    # .SECTION variants — preserve the section NAME so ld can place it.
    #   .SECTION CODE, CODE, ALIGN=2          ->  .text
    #   .SECTION NAME, CODE, LOCATE=0xADDR    ->  .section "NAME","ax"  (ld places via --section-start)
    #   .SECTION NAME, CONST, LOCATE=0xADDR   ->  .section "NAME","a"   (rodata, no exec)
    #   .SECTION NAME, DATA, ...              ->  .section "NAME","aw"  (writable)
    m = re.match(r'\.SECTION\s+(\w+),\s*(\w+)', b, re.I)
    if m:
        name, stype = m.group(1), m.group(2).upper()
        if name.upper() == 'CODE':
            return indent + '.text'
        # map FASM section type to gas flags
        flags = {'CODE': 'ax', 'CONST': 'a', 'DATA': 'aw'}.get(stype, 'a')
        return indent + '.section "%s","%s"' % (name, flags)
    if low.startswith('.global'):
        return indent + '.globl ' + b[7:].strip()
    if low.startswith('.equ'):
        return indent + b  # .equ is native to gas
    # FASM symbol-first EQU: `sym .EQU val` -> gas `sym = val`
    m = re.match(r'^(\S+)\s+\.EQU\s+(.+)$', b, re.I)
    if m:
        return indent + '%s = %s' % (m.group(1), m.group(2).strip())
    if low.startswith('.data.b'):
        args = b[7:].strip()
        return indent + '.byte ' + args
    if low.startswith('.data.l'):
        args = b[7:].strip()
        return indent + '.long ' + args
    if low == '.end' or low.startswith('.program'):
        return ''  # drop (.PROGRAM is an fcc program-name directive, no gas equivalent)
    # Instructions: LDI:32, CALL:D, Bcc:D — gas FR30 mnemonic forms.
    # Keep as-is for now; verify gas accepts them in the byte-identity test.
    return line

def convert(src):
    out = []
    for line in src.split('\n'):
        c = convert_line(line)
        if c is not None:
            out.append(c)
    return '\n'.join(out) + '\n'

if __name__ == '__main__':
    if len(sys.argv) > 2:
        open(sys.argv[2], 'w').write(convert(open(sys.argv[1]).read()))
    else:
        sys.stdout.write(convert(sys.stdin.read()))
