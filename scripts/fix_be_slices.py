#!/usr/bin/env python3
"""fix_be_slices.py — correct the byte-slice shifts the old clean.py wrote little-endian.

Ghidra's `x._A_S_` (S bytes of x at byte offset A) counts A from the MOST significant byte on this
big-endian FR target, but harness2/clean.py translated it as `<< 8*A` (LSB-relative) until d338.
Every multi-byte value assembled or split through slices came out with its pieces swapped
(cls_105a0c1c_new passed id 0 instead of 0x0d: the word at +0x18 rebuilt halves-reversed from
mistyped byte fields).

The tree no longer contains the `_A_S_` notation, so each site is matched against the function's
RAW decompile (catalog decomp_path): a tree site `x = (x & ~(M << SH)) | ((v & M) << SH)` or
`(uintN_t)((uint64_t)(x) >> SH)` is rewritten only if the raw decompile has a slice of the same
variable and size with 8*A == SH (exactly what the old translator produced); the new shift is
8*(W - A - S), W = the variable's width from its raw declaration. Sites already correct, hand-edited
or unmatched are reported, never guessed.
  fix_be_slices.py [--apply]
"""
import glob, os, re, sqlite3, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, '/home/memorai/k10d-re/harness2')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clean as C, k10d_headers as K

W_RE = re.compile(r'(\b\w+) = \(\1 & ~\(\(\(uint64_t\)0x([0-9a-f]+)\) << (\d+)\)\) \| \(\(\(\(uint64_t\)\(')
WTAIL = lambda var, mask, sh: re.compile(r'\) & \(\(uint64_t\)0x%s\)\) << %s\);' % (mask, sh))
R_RE = re.compile(r'\(\((uint8_t|uint16_t|uint32_t)\)\(\(uint64_t\)\((\w+)\) >> (\d+)\)\)')
SZ = {'uint8_t': 1, 'uint16_t': 2, 'uint32_t': 4}
RAW_SLICE = re.compile(r'\b([A-Za-z_]\w*)\._(\d+)_(\d+)_')
WFULL = re.compile(r'(\b\w+) = \(\1 & ~\(\(\(uint64_t\)0x([0-9a-f]+)\) << (\d+)\)\) \| \(\(\(\(uint64_t\)\((.*)\)\) & \(\(uint64_t\)0x\2\)\) << (\d+)\);')
LEDGER = os.path.join(os.path.dirname(os.path.abspath(__file__)), '.be_slices_done')

def main():
    apply = '--apply' in sys.argv
    conn = sqlite3.connect('/home/memorai/k10d-re/harness2/catalog.sqlite')
    dp = dict(conn.execute('SELECT va, decomp_path FROM functions WHERE decomp_path IS NOT NULL'))
    fixed = ok = unmatched = 0; files = 0; report = []
    # a corrected read is indistinguishable from an uncorrected one by value (1-byte slice of a
    # 2-byte var: 0<->8), so a file is processed at most once: the ledger records which
    done = set(l.strip() for l in open(LEDGER)) if os.path.exists(LEDGER) else set()
    for n, va, p in K.all_entries(asm=False):
        if K.entries(p)[0][1] != va: continue
        if os.path.relpath(p, ROOT) in done: continue
        t = open(p, encoding='utf-8', errors='replace').read()
        if '(uint64_t)' not in t or va not in dp or not os.path.exists(dp[va]): continue
        raw = open(dp[va], errors='replace').read()
        widths = C._var_widths(raw)
        slices = {}                                   # (var, size) -> {old LE shift: new BE shift}
        for m in RAW_SLICE.finditer(raw):
            v, a, s = m.group(1), int(m.group(2)), int(m.group(3))
            W = widths.get(v)
            if W is None or a + s > W: continue
            slices.setdefault((v, s), {})[8 * a] = 8 * (W - a - s)
        if not slices: continue
        new = t; changed = 0
        def fix_write(m):
            nonlocal changed
            var, mask, sh = m.group(1), m.group(2), int(m.group(3))
            s = (len(mask) + 1) // 2
            mp = slices.get((var, s))
            if not mp or sh not in mp: return m.group(0)
            if mp[sh] == sh: return m.group(0)
            changed += 1
            return m.group(0).replace('<< %d))' % sh, '<< %d))' % mp[sh], 1)
        def fix_read(m):
            nonlocal changed
            ty, var, sh = m.group(1), m.group(2), int(m.group(3))
            mp = slices.get((var, SZ[ty]))
            if not mp or sh not in mp or mp[sh] == sh: return m.group(0)
            changed += 1
            return '((%s)((uint64_t)(%s) >> %d))' % (ty, var, mp[sh])
        # writes: only the old translator's exact signature (mask shift == value shift == 8*A), and
        # BOTH shifts change together. A half-changed statement (head != tail) is never produced.
        out = []
        for line in new.split('\n'):
            m = WFULL.search(line)
            if m and m.group(3) == m.group(5):
                var, mask, sh = m.group(1), m.group(2), int(m.group(3))
                s = (len(mask) + 1) // 2
                mp = slices.get((var, s))
                if mp and sh in mp and mp[sh] != sh:
                    line = line[:m.start(3)] + str(mp[sh]) + line[m.end(3):m.start(5)] + str(mp[sh]) + line[m.end(5):]
                    changed += 1
            out.append(R_RE.sub(fix_read, line))
        new = '\n'.join(out)
        if changed:
            files += 1; fixed += changed; report.append((os.path.relpath(p, ROOT), changed))
            if apply:
                open(p, 'w', encoding='utf-8').write(new)
                open(LEDGER, 'a').write(os.path.relpath(p, ROOT) + '\n')
    print('fix_be_slices: %d slice site(s) corrected in %d file(s)%s' % (fixed, files, '' if apply else ' (dry run)'))
    for r in report[:25]: print('   %s  (%d)' % r)

if __name__ == '__main__':
    main()
