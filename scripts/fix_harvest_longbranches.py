#!/usr/bin/env python3
"""fix_harvest_longbranches.py -- long branches inside byte-faithful harvested asm, made position-independent.

cpu/gen/*.asm holds functions fcc cannot recompile, harvested from stock byte for byte (harvest_asm.py makes
ldi:32 loads of known FUNCTIONS symbolic; every other byte is literal). A stock long branch inside the same
function is  LDI:32 #<stock address>,Ri ; JMP @Ri  -- and its target is an interior address, so it stayed a
literal. Wherever the function is linked except its stock address, that jump lands in stock code (the
appended layout ran stock's copy of the rest of the function, invisibly) or, in place, in unrelated code.

For every literal  .DATA.B 0x9f,0x8N / .DATA.B hi / .DATA.B lo  (LDI:32 #imm,RN) whose immediate lies inside the
file's own function (stock start from the @k10d header .. end of the harvested bytes), this rewrites it to
LDI:32 #<label>,RN and puts <label> at that byte offset. Everything else stays byte-identical.

  python3 scripts/fix_harvest_longbranches.py [--apply] [files...]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)

def parse(lines):
    """[(line index, byte offset, bytes or None for a 6-byte symbolic LDI:32)] for the code after the entry label"""
    out = []; off = None
    for i, l in enumerate(lines):
        s = l.strip()
        if off is None:
            if re.match(r'^_\w+:$', s): off = 0
            continue
        m = re.match(r'\.DATA\.B\s+(.*)', s)
        if m:
            b = bytes(int(x, 0) for x in re.findall(r'0x[0-9a-fA-F]+|\d+', m.group(1).split(';')[0]))
            out.append((i, off, b)); off += len(b)
        elif re.match(r'LDI:32\s', s):
            out.append((i, off, None)); off += 6
        elif re.match(r'CALL(:D)?\s', s) or re.match(r'JMP(:D)?\s+@R\d+', s):   # 2-byte instructions
            out.append((i, off, None)); off += 2
        elif re.match(r'^\w+:\s*(;.*)?$', s) or s.startswith(('.GLOBAL', ';')) or not s:
            continue
        elif s.startswith('.END'):
            break
        else:
            raise ValueError('unexpected line %d: %s' % (i + 1, s))
    return out, off

def fix(path, apply):
    lines = open(path).read().split('\n')
    head = '\n'.join(lines[:20])
    m = re.search(r'@k10d (\S+) @ 0x([0-9a-fA-F]+)', head)
    if not m or 'byte-faithful harvest' not in head: return 0      # only harvested (literal-byte) files
    base = int(m.group(2), 16)
    try:
        items, size = parse(lines)
    except ValueError as e:
        print('SKIPPED (cannot parse, check by hand): %s' % e); return 0
    at = {o: (i, b) for i, o, b in items}
    edits = []; labels = {}
    for k in range(len(items) - 2):
        (i0, o0, b0), (i1, o1, b1), (i2, o2, b2) = items[k], items[k + 1], items[k + 2]
        if b0 is None or b1 is None or b2 is None: continue
        if len(b0) != 2 or len(b1) != 2 or len(b2) != 2: continue
        if b0[0] != 0x9F or (b0[1] & 0xF0) != 0x80: continue
        v = int.from_bytes(b1 + b2, 'big'); off = v - base
        if not (0 <= off < size): continue
        if off not in at:
            raise ValueError('%s: target 0x%x (+0x%x) is not on a line boundary' % (path, v, off))
        reg = 'R%d' % (b0[1] & 0x0F)
        lab = 'LB_%08x' % v
        labels[off] = lab
        edits.append((i0, i1, i2, lab, reg, v))
    if not edits: return 0
    for i0, i1, i2, lab, reg, v in edits:
        lines[i0] = '\tLDI:32\t#%s, %s\t\t; was a literal LDI:32 #0x%08x (this function\'s stock address)' % (lab, reg, v)
        lines[i1] = lines[i2] = None
    for off, lab in sorted(labels.items(), reverse=True):
        i = at[off][0]
        lines.insert(i, lab + ':')
    out = '\n'.join(l for l in lines if l is not None)
    print('%s: %d long branch(es) -> local labels %s' % (os.path.basename(path), len(edits), sorted(labels.values())))
    if apply: open(path, 'w').write(out)
    return len(edits)

def main():
    apply = '--apply' in sys.argv
    files = [a for a in sys.argv[1:] if a.endswith('.asm')] or sorted(glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm')))
    n = sum(fix(p, apply) for p in files if not p.endswith('syms.asm'))
    print('%d literal in-function long branches%s' % (n, ' (fixed)' if apply else ''))

if __name__ == '__main__':
    main()
