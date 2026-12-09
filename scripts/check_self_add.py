#!/usr/bin/env python3
"""check_self_add.py — FAIL on any GCC backend bug pattern (ldi negative-constant + self-add)."""
import re, subprocess, sys

def main():
    elf = sys.argv[1] if len(sys.argv) > 1 else 'gnu-out/firmware_gnu.elf'
    import os
    objdump = os.path.join(os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain'), 'bin', 'fr30-elf-objdump')
    
    result = subprocess.run([objdump, '-d', elf], capture_output=True, text=True)
    lines = result.stdout.splitlines()
    
    prev = ''
    count = 0
    for line in lines:
        m = re.search(r'addn (r\d+),\1\s*$', line)
        if m and re.search(r'ldi', prev):
            ldi_m = re.search(r'ldi:\d+\s+(0x[0-9a-f]+)', prev)
            if ldi_m:
                val = int(ldi_m.group(1), 16)
                if val > 0x7fffffff:  # negative in signed interpretation
                    count += 1
                    print(f'BUG: {prev.strip()}')
                    print(f'     {line.strip()}')
        prev = line
    
    if count == 0:
        print('PASS: No bug-pattern ldi+self-add pairs found')
        sys.exit(0)
    else:
        print(f'FAIL: {count} bug-pattern ldi+self-add pairs found')
        sys.exit(1)

if __name__ == '__main__':
    main()
