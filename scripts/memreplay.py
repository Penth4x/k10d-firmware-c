#!/usr/bin/env python3
"""memreplay.py -- the contents of RAM at any point of an effect trace.

An FRN_ETRACE trace records every store an instruction makes (ST 0x11/0x12/0x14) and, since qemu-frn
04141d3e56, every store hardware makes (HWST 0x26: DMA, image processor, flash program/erase). Replaying
them in order reconstructs memory exactly. ROM (0x10000000..) is read from the build's image file.
RAM the trace never wrote reads as UNKNOWN (None) -- never guessed.

  m = Mem(trace, image)        # image = the FWDC162B.BIN-format file the trace was run on
  m.at(pos)                    # replay up to (not including) record #pos of the decode stream
  m.word(addr) / m.byte(addr)  # big-endian; None when unknown

Positions are the indices of etr.decode(trace) records (divergence_harness._seq stores them per call).
Replays forward incrementally; going backwards restarts from the beginning.
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

ROM_BASE = 0x10000000

class Mem:
    def __init__(self, trace, image):
        self.trace, self.rom = trace, open(image, 'rb').read()
        self._reset()

    def _reset(self):
        self.mem = {}          # byte address -> value, for every byte the trace stored
        self.pos = 0
        self.gen = etr.decode(self.trace)

    def _store(self, a, w, v):
        for k in range(w):                                    # big-endian: MSB at the lowest address
            self.mem[(a + k) & 0xffffffff] = (v >> (8 * (w - 1 - k))) & 0xff

    def at(self, pos):
        if pos < self.pos: self._reset()
        while self.pos < pos:
            try: r = next(self.gen)
            except StopIteration: break
            t = r[2]
            if 0x10 <= t < 0x20: self._store(r[3], t & 0xf, r[4])
            elif t == 0x26: self._store(r[4], r[3], r[5])
            self.pos += 1
        return self

    def byte(self, a):
        a &= 0xffffffff
        if a in self.mem: return self.mem[a]
        if ROM_BASE <= a < ROM_BASE + len(self.rom): return self.rom[a - ROM_BASE]
        return None

    def word(self, a):
        b = [self.byte(a + k) for k in range(4)]
        return None if None in b else struct.unpack('>I', bytes(b))[0]

    def words(self, a, n):
        return [self.word(a + 4 * k) for k in range(n)]
