#!/usr/bin/env python3
"""fix_stk_frame_alias.py — `stk_frame` reads that are really another frame local.

fix_stack_refs turned Ghidra's untyped `stack0xNNNNNNNN` frame slots into a local `stk_frame[]`
buffer. Where the function only READS stk_frame, the slots it reads are stock frame memory that a
NAMED local covers: Ghidra gave the same frame bytes two names. copy_four_words_to_param1 fills
auStack_18 (at entry SP - 0x18) through a helper, then copies 8 bytes out through stk_frame
(stack0xffffffe4 = entry SP - 0x1c) + 8 / + 4, i.e. auStack_18 + 4 / + 0. As a separate buffer
stk_frame is never written, and the copy returns garbage.

Ghidra stack names encode their offset below the entry SP: auStack_18, aiStack_1c, local_10,
uStack_14 ... -> -0x18, -0x1c, -0x10, -0x14. stk_frame's base is in its declaration comment
(stack0xffffffe4.. -> -0x1c). Each `(uint8_t *)stk_frame + K` / `stk_frame` use becomes the same
address through the single named local that overlaps stk_frame's range:
    ((uint8_t *)stk_frame + 0x0) + iVar2  ->  ((uint8_t *)auStack_18 + -0x4) + iVar2
Functions with no overlapping local (the frame writes were dropped: pop_stack_frame_and_swap) or
more than one are REPORTED for a fix from stock.

Also the WRITE form: Ghidra's word-copy loop into stk_frame (wait_and_copy_status_word copies the
popped event to the frame words local_1c / uStack_18 and loops on local_1c != 0xffff; as a separate
buffer local_1c was never written and t2 spun ~725k times). Each copied word lands on the named local
at that frame offset, so the loop becomes explicit assignments in stock's order.
  fix_stk_frame_alias.py [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined': 1, 'undefined1': 1, 'bool': 1,
      'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'undefined2': 2,
      'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4, 'uintptr_t': 4, 'float': 4}

COPY = re.compile(r'(?P<ind>[ \t]*)(?P<a>iVar\d+) = (?P<n>\d+|0x[0-9a-f]+);\n'
                  r'[ \t]*do \{\n'
                  r'[ \t]*(?P<b>iVar\d+) = (?P=a) \+ -4;\n'
                  r'[ \t]*\*\(uint32_t \*\)\(\(\(uint8_t \*\)stk_frame \+ (?P<k>0x[0-9a-f]+|\d+)\) \+ (?P=a)\) = '
                  r'\*\(uint32_t \*\)\((?P<src>[^;]+?) \+ (?P<si>iVar\d+)\);\n'
                  r'[ \t]*(?P=a) = (?P=b);\n'
                  r'[ \t]*\} while \((?P=b) != 0\);\n')

def frame_locals(body):
    """name -> (offset below entry SP as a negative int, element size, element count)"""
    out = {}
    for m in re.finditer(r'^\s*([A-Za-z_][\w ]*?)\s+(\w*?(?:Stack|local)_([0-9a-f]+))\s*(?:\[\s*(\d+|0x[0-9a-f]+)\s*\])?\s*;', body, re.M):
        ty = m.group(1).split()[-1]
        if ty in SZ: out[m.group(2)] = (-int(m.group(3), 16), SZ[ty], int(m.group(4), 0) if m.group(4) else None)
    return out

def word_at(locs, addr):
    """the C lvalue for the 32-bit frame word at addr (exact scalar, or an element of a 4-byte array)"""
    for name, (off, es, n) in locs.items():
        if n is None and off == addr and es == 4: return name
        if n is not None and es == 4 and off <= addr < off + 4 * n and (addr - off) % 4 == 0:
            return '%s[%d]' % (name, (addr - off) // 4)
    return None

def fix_copy_loops(body, base, report, fname):
    """Ghidra's word-copy loop INTO stk_frame (the popped event copied to frame words): explicit
    assignments to the named locals that occupy those frame words, in stock's order"""
    locs = frame_locals(body); n = 0
    for m in reversed(list(COPY.finditer(body))):
        N, K = int(m.group('n'), 0), int(m.group('k'), 0)
        after = body[m.end():]
        if m.group('si') not in (m.group('a'), m.group('b')): continue
        stmts = []
        for a in range(N, 0, -4):
            lv = word_at(locs, base + K + a)
            if lv is None: stmts = None; break
            so = a if m.group('si') == m.group('a') else a - 4      # source indexed by either counter
            stmts.append('%s%s = *(uint32_t *)(%s + %d);\n' % (m.group('ind'), lv, m.group('src'), so))
        if stmts is None:
            report.append('%s: copy-loop word not on a named local' % fname); continue
        # the loop leaves both counters 0; keep that if anything reads them afterwards
        tail = ''
        for v in (m.group('a'), m.group('b')):
            if re.search(r'\b%s\b(?!\s*=(?!=))' % v, after):
                tail += '%s%s = 0;\n' % (m.group('ind'), v)
        body = body[:m.start()] + ''.join(stmts) + tail + body[m.end():]; n += 1
    return body, n

def read_only(body):
    for s in re.split(r'[;{}]', body):
        if 'stk_frame' not in s or 'uint32_t stk_frame[' in s: continue
        m = re.match(r'\s*(.*?)(?<![=!<>])=(?!=)(.*)$', s, re.S)
        lhs, rhs = (m.group(1), m.group(2)) if m else ('', s)
        if 'stk_frame' in lhs: return False
        if re.search(r'\w\s*\([^;]*stk_frame', rhs) and not re.search(r'\(\s*\w+\s*\*\s*\)\s*\(\s*\(uint8_t \*\)stk_frame', rhs):
            return False
    return True

def main():
    apply = '--apply' in sys.argv; nfix = 0; report = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        d = re.search(r'^\s*uint32_t stk_frame\[(\d+)\];\s*/\*[^*]*stack0x([0-9a-f]{8})', t, re.M)
        if not d: continue
        start = t.find('@end */'); body = t[start:]
        base0 = int(d.group(2), 16) - (1 << 32)
        body, ncopy = fix_copy_loops(body, base0, report, os.path.basename(p))
        if ncopy:
            nfix += 1
            if len(re.findall(r'\bstk_frame\b', body)) < 2:      # only the declaration is left
                body = re.sub(r'^\s*uint32_t stk_frame\[\d+\];[^\n]*\n', '', body, flags=re.M)
            if apply: open(p, 'w', encoding='utf-8').write(t[:start] + body)
            t = t[:start] + body
            continue
        if len(re.findall(r'\bstk_frame\b', body)) < 2 or not read_only(body): continue   # unused, or written
        base = int(d.group(2), 16) - (1 << 32)               # negative offset from the entry SP
        lo, hi = base, base + 4 * int(d.group(1))
        locs = []
        for m in re.finditer(r'^\s*([A-Za-z_][\w ]*?)\s+(\w*?(?:Stack|local)_([0-9a-f]+))\s*(?:\[\s*(\d+|0x[0-9a-f]+)\s*\])?\s*;', body, re.M):
            ty, name, off, n = m.group(1).split()[-1], m.group(2), int(m.group(3), 16), m.group(4)
            if ty not in SZ: continue
            size = SZ[ty] * (int(n, 0) if n else 1)
            if -off < hi and -off + size > lo: locs.append((name, -off, size))
        if len(locs) != 1:
            report.append('%s: %s' % (os.path.basename(p), 'no named local overlaps stk_frame (frame writes dropped: fix from stock)'
                                      if not locs else 'ambiguous: %s' % ', '.join(l[0] for l in locs)))
            continue
        name, loff, _ = locs[0]
        delta = base - loff                                   # stk_frame byte k == name byte (k + delta)
        def rep(m):
            k = int(m.group(1), 0) if m.group(1) else 0
            return '((uint8_t *)%s + %s)' % (name, hex(k + delta))
        b2 = re.sub(r'\(\(uint8_t \*\)stk_frame(?:\s*\+\s*(0x[0-9a-f]+|\d+))?\)', rep, body)
        b2 = re.sub(r'\(uint8_t \*\)stk_frame\b', '((uint8_t *)%s + %s)' % (name, hex(delta)), b2)
        if 'stk_frame[' in re.sub(r'uint32_t stk_frame\[\d+\];[^\n]*', '', b2) or re.search(r'\bstk_frame\b(?!\[\d+\];)', re.sub(r'uint32_t stk_frame\[\d+\];[^\n]*', '', b2)):
            report.append('%s: unrecognised stk_frame use left' % os.path.basename(p)); continue
        b2 = re.sub(r'^\s*uint32_t stk_frame\[\d+\];[^\n]*\n', '', b2, flags=re.M)
        nfix += 1
        if apply: open(p, 'w', encoding='utf-8').write(t[:start] + b2)
    for r in report: print('  REPORT ' + r)
    print('fix_stk_frame_alias: %d function(s) rewritten, %d reported%s' % (nfix, len(report), '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
