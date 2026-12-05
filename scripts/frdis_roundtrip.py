#!/usr/bin/env python3
"""frdis_roundtrip.py — prove frdis.py against Fujitsu's own assembler.

Every DISTINCT instruction encoding in the catalogued code is disassembled by frdis, mechanically
converted to FASM syntax (case, sr0..5 -> TBR/RP/SSP/USP/MDH/MDL, stm/ldm masks -> register lists,
<name> annotations dropped — NO semantic correction), assembled by FASM911S, and the bytes compared
with the original. PC-relative forms (bra/bcc/call label) are assembled in a section LOCATEd at
their original address with the absolute target, so condition AND displacement are both checked.

Why: frdis's branch-condition table was scrambled from its creation (cc 2..7) and its dmov
addresses were unscaled; both went unnoticed for weeks and fed wrong mnemonics to the C-fix
tooling (d338). Ghidra's FR spec is not an oracle either (ghidra-fr has had bugs). The vendor
assembler is. Run after ANY change to frdis.py. Exit 1 on any mismatch, rejection or undecoded form.

  SOFTUNE=... frdis_roundtrip.py [--wineprefix DIR]
"""
import collections, os, re, sqlite3, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frdis

DB = "/home/memorai/k10d-re/harness2/catalog.sqlite"
SOFTUNE = os.environ.get("SOFTUNE", "/home/memorai/k10d-re/softune")
WP = sys.argv[sys.argv.index("--wineprefix") + 1] if "--wineprefix" in sys.argv else \
     os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "cpu", "out", "wp_golden")
SR = {'sr0': 'TBR', 'sr1': 'RP', 'sr2': 'SSP', 'sr3': 'USP', 'sr4': 'MDH', 'sr5': 'MDL'}

def to_fasm(t):
    t = re.sub(r'\s*<[^>]*>', '', t)
    m = re.match(r'(stm|ldm)([01]) \(0x([0-9a-f]+)\)$', t)
    if m:
        mask, base, ld = int(m.group(3), 16), (8 if m.group(2) == '1' else 0), m.group(1) == 'ldm'
        rs = ['R%d' % (base + k) for k in range(8) if mask >> (k if ld else 7 - k) & 1]
        return '%s%s\t(%s)' % (m.group(1).upper(), m.group(2), ','.join(rs))
    m = re.match(r'(\w+)(:d)?[: ]\s*(0x[0-9a-f]+)$', t)            # pc-relative: absolute target
    if m and frdis_rel(t):
        return '%s%s\t0x%s' % (m.group(1).upper(), ':D' if m.group(2) else '', m.group(3)[2:].upper())
    for k, v in SR.items(): t = re.sub(r'\b%s\b' % k, v, t)
    p = t.split(None, 1)
    return p[0].upper() + ('\t' + p[1].upper().replace('0X', '0x') if len(p) > 1 else '')
def frdis_rel(t): return bool(re.match(r'(b[a-z]+|call)(:d)?[: ]', t))

def fasm(src, tag):
    d = tempfile.mkdtemp(prefix='frdis_rt.')
    a, l = os.path.join(d, tag + '.asm'), os.path.join(d, tag + '.lst')
    open(a, 'w').write('\n'.join(src) + '\n')
    env = dict(os.environ, WINEPREFIX=WP, WINEDEBUG='-all')
    r = subprocess.run(['timeout', '900', 'wine', os.path.join(SOFTUNE, 'BIN', 'FASM911S.EXE'), '-cpu', 'MB91F128',
                        '-Xo', '-lf', 'Z:' + l, '-pl', '0', '-pw', '255', '-lsec', 'OFF', '-linf', 'OFF', 'Z:' + a],
                       env=env, capture_output=True, text=True)
    errs = {int(m.group(1)): m.group(2) for m in re.finditer(r'%s\.asm\((\d+)\)\s+(E\d+\w:[^\n]*)' % tag, r.stdout + r.stderr)}
    got = {}
    for line in open(l, errors='replace'):
        m = re.match(r'\w\w \w{8} ([0-9A-F]+)\s+(\d+)\s', line)
        if m: got[int(m.group(2))] = bytes.fromhex(m.group(1))
    return errs, got

def main():
    rows = sqlite3.connect(DB).execute('SELECT body_start, body_end FROM ranges WHERE body_start < 0x10622400').fetchall()
    flat, rel, undec = {}, {}, collections.Counter()
    for s, e in rows:
        pc = s
        while pc <= e:
            k, _, _, L = frdis.flow(pc)
            raw = frdis.FW[pc - frdis.BASE: pc - frdis.BASE + L]
            t, _ = frdis.dis1(pc)
            if t.startswith('.word'): undec[raw.hex()] += 1
            elif k in ('bra', 'bcc', 'call'): rel.setdefault(raw, (pc, t))
            else: flat.setdefault(raw, (pc, t))
            pc += L
    bad = 0
    fl = list(flat.items())
    errs, got = fasm(['\t.SECTION\tCODE, CODE, ALIGN=2'] + [x for raw, (a, t) in fl for x in ('\t' + to_fasm(t), '\tNOP')] + ['\t.END'], 'flat')
    for i, (raw, (a, t)) in enumerate(fl):
        ln = 2 + 2 * i
        if ln in errs or got.get(ln) != raw:
            bad += 1
            if bad <= 20: print('FAIL %x %-28s fasm=%-28s orig=%s got=%s %s' % (a, t, to_fasm(t), raw.hex(), (got.get(ln) or b'').hex(), errs.get(ln, '')))
    rl = list(rel.items())
    src = []
    for i, (raw, (a, t)) in enumerate(rl): src += ['\t.SECTION\tS%d, CODE, LOCATE=0x%X' % (i, a), '\t' + to_fasm(t), '\tNOP']
    errs, got = fasm(src + ['\t.END'], 'rel')
    for i, (raw, (a, t)) in enumerate(rl):
        ln = 3 * i + 2
        if ln in errs or got.get(ln) != raw:
            bad += 1
            if bad <= 20: print('FAIL %x %-28s fasm=%-28s orig=%s got=%s %s' % (a, t, to_fasm(t), raw.hex(), (got.get(ln) or b'').hex(), errs.get(ln, '')))
    print('frdis round-trip: %d flat + %d pc-relative distinct forms, %d failures, %d undecoded encodings %s'
          % (len(fl), len(rl), bad, len(undec), dict(undec.most_common(5)) if undec else ''))
    sys.exit(1 if bad or undec else 0)

if __name__ == '__main__':
    main()
