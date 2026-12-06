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


def is_ram(v):
    return v is not None and (0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000)


def snapshots(trace, requests, nwords=8, image=None):
    """one forward pass over `trace`: for each (pos, addr) in `requests`, the `nwords` words at addr as they
    were just before record #pos, plus -- one level -- the first 4 words of every RAM pointer among them.
    Returns {(pos, addr): (words, {ptr: words4})}. For comparing many pointer arguments cheaply (etr diff)."""
    want = sorted(set(requests))
    out = {}
    if not want: return out
    m = Mem.__new__(Mem); m.trace = trace
    m.rom = open(image, 'rb').read() if image and os.path.exists(image) else b''
    m._reset()
    for pos, addr in want:
        m.at(pos)
        ws = m.words(addr, nwords)
        out[(pos, addr)] = (ws, {w: m.words(w, 4) for w in ws if is_ram(w)})
    return out


def same_object(sa, sb, norm_a=None, norm_b=None, min_known=0.5):
    """do two snapshots (words, nested) describe the same object?
    norm_a / norm_b map a word to a comparable key (code pointer -> its function, stack address -> 'stk');
    words that are RAM pointers on both sides compare by the 4 words THEY point to.
    Unknown words (never written in the trace) are NOT treated as equal: the answer is True only with no
    mismatch AND at least `min_known` of the words known on both sides (else False -- not provably the same)."""
    na_ = norm_a or (lambda v: v); nb_ = norm_b or (lambda v: v)
    def same_word(a, b, nested_a, nested_b, depth):
        if a is None or b is None: return None
        ka, kb = na_(a), nb_(b)
        if ka == kb: return True
        if depth and is_ram(a) and is_ram(b) and ka == a and kb == b:      # plain RAM pointers on both sides
            pa, pb = nested_a.get(a), nested_b.get(b)
            if not pa or not pb: return None
            r = [same_word(x, y, {}, {}, 0) for x, y in zip(pa, pb)]
            known = [x for x in r if x is not None]
            if False in known: return False
            return True if len(known) >= 2 else None
        return False
    (wa, da), (wb, db) = sa, sb
    res = [same_word(a, b, da, db, 1) for a, b in zip(wa, wb)]
    known = [r for r in res if r is not None]
    if False in known: return False
    return len(known) >= max(2, min_known * len(res))
