#!/usr/bin/env python3
"""fix_stack_refs.py — turn Ghidra's `stack0xNNNNNNNN` frame references into a real local buffer.

Ghidra names a frame slot it could not type by its offset from the entry SP: `&stack0xffffffec` is
SP-0x14, typically the outgoing 5th-argument slot or an untyped local. The tree declared every such
name as a GLOBAL (`extern uint8_t stack0xffffffec;`), so the candidate stored to absolute 0xffffffec
(t1 #21545, write_structured_data_blocks: `piVar2 = (int *)&stack0xffffffec; *piVar2 = 0;`).

Per function, every NEGATIVE-offset name (this function's own frame) maps into ONE aligned local
    uint32_t stk_frame[n];      covering [lowest offset, highest offset + 8)
preserving their relative layout:  &stack0xNN -> ((uint8_t *)stk_frame + k),  stack0xNN -> ((uint8_t *)stk_frame)[k].
Positive offsets (stack-passed incoming arguments) are left for hand repair and reported.
  fix_stack_refs.py [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = re.compile(r'\bstack0x([0-9a-f]{8})\b')

def s32(h):
    v = int(h, 16)
    return v - (1 << 32) if v & 0x80000000 else v

def code_only(text):
    """the text with comments blanked (same length): the tool's own declaration comment names the
    original stack0x range, and must never be read back as a reference (re-runs must be no-ops)"""
    return re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)

def fix(text, fname):
    offs = sorted({s32(h) for h in NAME.findall(code_only(text))})
    neg = [o for o in offs if o < 0]
    if not neg: return text, 0, [o for o in offs if o >= 0]
    lo, hi = neg[0], neg[-1]
    words = ((hi - lo) + 8 + 3) // 4
    m = re.search(r'^[\w \*]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(fname), text, re.M | re.S)
    if not m: return text, -1, []
    body = text[m.end():]
    code = code_only(body)
    def amp(k): return '((uint8_t *)stk_frame + 0x%x)' % (s32(k.group(1)) - lo)
    def bare(k): return '((uint8_t *)stk_frame)[0x%x]' % (s32(k.group(1)) - lo)
    n = len(re.findall(r'&\s*stack0xf[0-9a-f]{7}\b', code)) + len(re.findall(r'(?<!&)\bstack0xf[0-9a-f]{7}\b', code))
    # rewrite only occurrences OUTSIDE comments
    spans = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/|//[^\n]*', body, re.S)]
    incom = lambda i: any(a <= i < b for a, b in spans)
    body = re.sub(r'&\s*stack0x(f[0-9a-f]{7})\b', lambda k: k.group(0) if incom(k.start()) else amp(k), body)
    body = re.sub(r'(?<![&\w])stack0x(f[0-9a-f]{7})\b', lambda k: k.group(0) if incom(k.start()) else bare(k), body)
    decl = '\n  uint32_t stk_frame[%d];   /* frame slots Ghidra left untyped (stack0x%08x..) */' % (words, lo & 0xffffffff)
    return text[:m.end()] + decl + body, n, [o for o in offs if o >= 0]

def main():
    apply = '--apply' in sys.argv
    tot = files = 0; pos = []; bad = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if 'stack0x' not in t: continue
        new, n, positive = fix(t, os.path.splitext(os.path.basename(p))[0])
        if positive: pos.append(os.path.relpath(p, ROOT))
        if n < 0: bad.append(os.path.relpath(p, ROOT)); continue
        if n:
            tot += n; files += 1
            if apply: open(p, 'w', encoding='utf-8').write(new)
    print('fix_stack_refs: %d reference(s) in %d file(s) -> local stk_frame%s' % (tot, files, '' if apply else ' (dry run)'))
    for p in pos: print('  POSITIVE offset (incoming stack arg), hand repair: ' + p)
    for p in bad: print('  no function definition found: ' + p)

if __name__ == '__main__':
    main()
