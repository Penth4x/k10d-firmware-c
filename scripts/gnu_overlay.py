#!/usr/bin/env python3
"""
gnu_overlay.py — Create a flashable candidate image by overlaying GNU code onto the original firmware.

Usage: gnu_overlay.py <original.BIN> <gnu.elf> <output.BIN>

The original .BIN provides all non-code bytes (header, rodata, data, etc.).
The GNU ELF's code sections (.text, SYSTRAP, CRT0, ENTRY) are overlaid at their
link addresses.
"""
import sys
import struct

def main():
    if len(sys.argv) != 4:
        print(f"Usage: {sys.argv[0]} <original.BIN> <gnu.elf> <output.BIN>", file=sys.stderr)
        sys.exit(1)
    
    orig_path, elf_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    
    # Read the original firmware
    with open(orig_path, 'rb') as f:
        image = bytearray(f.read())
    print(f"Original: {len(image)} bytes")
    
    # Parse the ELF to find code sections
    with open(elf_path, 'rb') as f:
        elf = f.read()
    
    # ELF header (32-bit, big-endian for FR30)
    e_shoff = struct.unpack_from('>I', elf, 32)[0]  # Section header table offset
    e_shentsize = struct.unpack_from('>H', elf, 46)[0]  # Section header entry size
    e_shnum = struct.unpack_from('>H', elf, 48)[0]  # Number of section headers
    
    # Parse section headers
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh_name = struct.unpack_from('>I', elf, off)[0]
        sh_type = struct.unpack_from('>I', elf, off + 4)[0]
        sh_flags = struct.unpack_from('>I', elf, off + 8)[0]
        sh_addr = struct.unpack_from('>I', elf, off + 12)[0]
        sh_offset = struct.unpack_from('>I', elf, off + 16)[0]
        sh_size = struct.unpack_from('>I', elf, off + 20)[0]
        sections.append((sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size))
    
    # Section name string table
    shstrtab_idx = struct.unpack_from('>H', elf, 62)[0]  # e_shstrndx
    shstrtab = sections[shstrtab_idx]
    shstrtab_data = elf[shstrtab[4]:shstrtab[4]+shstrtab[5]]
    
    # Overlay code sections
    overlaid = 0
    for sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size in sections:
        if sh_type != 1:  # SHT_PROGBITS
            continue
        if sh_flags & 6 == 0:  # Not alloc
            continue
        
        # Get section name
        name_end = shstrtab_data.find(b'\0', sh_name)
        name = shstrtab_data[sh_name:name_end].decode('ascii', errors='replace')
        
        # Only overlay code sections
        if name not in ['.text', 'SYSTRAP', 'CRT0', 'ENTRY']:
            continue
        
        # Calculate offset in the image
        base_addr = 0x10000000
        img_offset = sh_addr - base_addr
        
        if img_offset < 0 or img_offset + sh_size > len(image):
            print(f"WARNING: {name} at {sh_addr:#x} (offset {img_offset}) doesn't fit in image", file=sys.stderr)
            continue
        
        # Copy the section data
        image[img_offset:img_offset+sh_size] = elf[sh_offset:sh_offset+sh_size]
        print(f"Overlaid {name}: {sh_addr:#x} ({sh_size} bytes)")
        overlaid += 1
    
    if overlaid == 0:
        print("ERROR: No sections overlaid", file=sys.stderr)
        sys.exit(1)
    
    # Write the output
    with open(out_path, 'wb') as f:
        f.write(image)
    print(f"Output: {out_path} ({len(image)} bytes)")

if __name__ == '__main__':
    main()
