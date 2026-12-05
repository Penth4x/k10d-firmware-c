#!/usr/bin/env python3
"""io_volatile.py — make every IO/MMIO global in cpu/include/globals.h `volatile`.

Device registers are side effects: a store sequence (UART LCR 0x00 -> 0x80 -> 0x83) or a polling
read must happen exactly as written. Without volatile, fcc may merge repeated stores and hoist reads
out of loops — and the Ghidra project had no IO/MMIO memory blocks, so even the decompiler had
already merged them (d338: uart_init lost 3 of its writes). Ranges match the Ghidra volatile blocks:
IO 0x000..0x7ff, MMIO 0x40000000..0x5fffffff. Idempotent.
  io_volatile.py [--apply]
"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
G = os.path.join(ROOT, 'cpu', 'include', 'globals.h')
def is_io(a): return a <= 0x7ff or 0x40000000 <= a <= 0x5fffffff
rx = re.compile(r'^extern\s+(?!volatile\b)(.+?)\s+((?:_?DAT_|[a-z]+Ram)([0-9a-f]{8}))\s*(\[[^\]]*\])?\s*;', re.M)
text = open(G, encoding='utf-8').read(); n = 0
def rep(m):
    global n
    if not is_io(int(m.group(3), 16)): return m.group(0)
    n += 1
    return 'extern volatile %s %s%s;' % (m.group(1), m.group(2), m.group(4) or '')
new = rx.sub(rep, text)
print('io_volatile: %d IO/MMIO declarations %s' % (n, 'made volatile' if '--apply' in sys.argv else 'to make volatile (dry run)'))
if '--apply' in sys.argv and new != text: open(G, 'w', encoding='utf-8').write(new)
