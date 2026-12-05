#!/usr/bin/env python3
"""fix_frame_struct.py — a function's stack locals become ONE struct in the stock frame layout.

Ghidra splits the stock frame into independent locals, but the code still depends on where stock put
them: pointer arithmetic from the frame top (`puVar1 = (uint8_t *)stk_frame; ... puVar1[-0x44]` is
acStack_4c in stock), copy loops that run across neighbouring locals, records built field by field
in adjacent words. fcc and gcc lay independent locals out as they like, so those accesses land
elsewhere: format_and_send_message_1048f158 read random stack through stk_frame and overran its own
return address (wild `ret` to 0x18); pop_stack_frame_and_swap / wait_and_copy_status_word /
copy_setting_into_buffer lost their data flows the same way.

Ghidra's names encode the stock offset below the entry SP (auStack_18 = SP-0x18, local_10 = SP-0x10),
and `stk_frame`'s declaration comment gives its base (stack0xfffffff8.. = SP-8). For every function
that uses stk_frame, all named frame locals become members of one struct `_frm` at their stock offsets
(explicit padding between them), and stk_frame becomes a pointer into `_frm` at its own stock offset —
so every frame-relative access stays inside one object and reaches the bytes stock reaches.

Skipped and REPORTED (never guessed): two names overlapping (needs a union by hand), a local of unknown
size, or a member whose stock offset is not aligned for its type within the struct (the compiler would
insert padding and move it).
  fix_frame_struct.py [--apply] [--list]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import audit_regunset_subst as A
from check_escaped_frame_neighbours import SZ, struct_size

DECL = re.compile(r'^[ \t]+((?:const\s+)?\w+)\s*(\*+)?\s*((?:a?[a-z]{1,3}Stack|local)_([0-9a-f]+))\s*'
                  r'(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;[^\n]*\n', re.M)
SKF = re.compile(r'^[ \t]+uint32_t stk_frame\[(\d+)\];[^\n]*stack0x([0-9a-f]{8})[^\n]*\n', re.M)

def align_of(ty, ptr):
    if ptr: return 4
    s = SZ.get(ty)
    return min(s, 4) if s else 4

def plan(t):
    """(new text, None) or (None, reason)"""
    start = t.find('@end */'); body = t[start:]
    sk = SKF.search(body)
    if not sk: return None, None
    code = A.mask_comments(body)
    if len(re.findall(r'\bstk_frame\b', code)) < 2: return None, None          # declared, unused
    base = int(sk.group(2), 16) - (1 << 32); nwords = int(sk.group(1))
    if re.search(r'\bstruct\s*\{', code):
        return None, 'already has a local struct (an earlier frame merge): needs a combined layout by hand'
    locs = []
    for m in DECL.finditer(body):
        ty, ptr, name, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 16)
        n = int(m.group(6), 0) if m.group(6) else None
        es = 4 if ptr else (SZ.get(ty) if ty in SZ else struct_size(ty))
        if es is None: return None, 'unknown size: %s %s' % (ty, name)
        locs.append(dict(ty=ty, ptr=ptr or '', name=name, addr=-off, size=es * (n or 1), n=n, al=align_of(ty, ptr)))
    if not locs: return None, 'no named frame locals'
    locs.sort(key=lambda L: L['addr'])
    for a, b in zip(locs, locs[1:]):
        if a['addr'] + a['size'] > b['addr']: return None, 'overlap: %s / %s' % (a['name'], b['name'])
    lo = locs[0]['addr']
    if lo % 4: return None, 'frame struct start not word aligned (%s)' % locs[0]['name']
    hi = max(max(L['addr'] + L['size'] for L in locs), base + 4 * nwords)
    lo = min(lo, base)
    if lo % 4: return None, 'stk_frame base not word aligned'
    fields = []; at = lo
    for L in locs:
        rel = L['addr'] - lo
        if rel % L['al']: return None, 'misaligned member %s at +0x%x' % (L['name'], rel)
        if L['addr'] > at: fields.append('    uint8_t _pad_%x[%d];' % (at - lo, L['addr'] - at))
        fields.append('    %s %s%s%s;' % (L['ty'], L['ptr'], L['name'], '[%d]' % L['n'] if L['n'] else ''))
        at = L['addr'] + L['size']
    if hi > at: fields.append('    uint8_t _pad_%x[%d];' % (at - lo, hi - at))
    # rewrite: drop the separate declarations, declare _frm where stk_frame was
    names = [L['name'] for L in locs]
    b2 = DECL.sub('', body)
    decl = ('  struct {   /* the stock frame: SP%+#x .. SP%+#x, every local at its stock offset */\n%s\n  } _frm;\n'
            % (lo, hi, '\n'.join(fields)))
    b2 = SKF.sub('@@FRAME_STRUCT@@\n', b2, count=1)    # inserted after the renaming below
    # references (code only): NAME -> _frm.NAME ; stk_frame -> pointer at its stock offset inside _frm
    masked = A.mask_comments(b2)
    edits = []
    for m in re.finditer(r'(?<![.\w])(%s)\b' % '|'.join(map(re.escape, names)), masked):
        if masked[m.start():m.end()] in names: edits.append((m.start(), m.end(), '_frm.' + m.group(1)))
    skexpr = '((uint32_t *)((uint8_t *)&_frm + 0x%x))' % (base - lo)
    for m in re.finditer(r'\bstk_frame\b', masked):
        edits.append((m.start(), m.end(), skexpr))
    for a, b_, s in sorted(edits, reverse=True):
        if b2[a:b_] in names or b2[a:b_] == 'stk_frame': b2 = b2[:a] + s + b2[b_:]
    b2 = b2.replace('@@FRAME_STRUCT@@\n', decl, 1)
    return t[:start] + b2, None

def main():
    apply = '--apply' in sys.argv; n = 0; rep = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        new, why = plan(t)
        if why: rep.append('%s: %s' % (os.path.basename(p), why)); continue
        if new is None: continue
        n += 1
        if '--list' in sys.argv: print('  FRAME ' + os.path.basename(p))
        if apply: open(p, 'w', encoding='utf-8').write(new)
    for r in rep: print('  SKIP ' + r)
    print('fix_frame_struct: %d function(s)%s, %d skipped' % (n, '' if apply else ' (dry run)', len(rep)))

if __name__ == '__main__':
    main()
