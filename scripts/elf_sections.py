#!/usr/bin/env python3
"""elf_sections.py -- (name, size, align, flags) of every section of an ELF32 object, straight from its section
headers (no objdump text to parse). Importable: sections(path)."""
import struct, sys

def sections(path):
    b = open(path, 'rb').read()
    if b[:4] != b'\x7fELF' or b[4] != 1: raise ValueError('%s: not ELF32' % path)
    e = '>' if b[5] == 2 else '<'
    shoff, = struct.unpack_from(e + 'I', b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(e + 'HHH', b, 0x2e)
    hdr = [struct.unpack_from(e + 'IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    stroff = hdr[shstrndx][4]
    out = []
    for name, typ, flags, addr, off, size, link, info, align, entsize in hdr[1:]:
        n = b[stroff + name: b.index(b'\0', stroff + name)].decode()
        out.append((n, size, align, flags, typ))
    return out

if __name__ == '__main__':
    for p in sys.argv[1:]:
        for n, size, align, flags, typ in sections(p):
            print(p, n, size, align, flags, typ)
