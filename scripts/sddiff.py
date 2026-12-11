#!/usr/bin/env python3
"""sddiff.py -- compare the SD-card COMMAND streams of stock and candidate runs (qemu-frn FRN_SD_LOG=1
FRN_SD_LOG_CALLER=1): where the candidate's card traffic first differs from stock's, or where it stops.

A card bug is invisible to call-level diffs until it surfaces far downstream (a missing DCIM folder, no image
file). The command stream shows it directly: same commands with the same arguments up to some point, then a
different command or none at all.

Each logged command is "[sd] CMDn (0x..) arg A ..." followed by "[sd]    from pc P rp R [ic N]". Commands are
compared by (command, argument). Reported: counts by command both ways (reads, writes), the first differing
command with context, and the issuing code in each build (pc / rp mapped to function names: stock through the
catalog, the candidate through its link map).

  sddiff.py STOCK.log CAND.log [--map CAND.map] [--ctx N]
"""
import argparse, bisect, collections, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))

CMD = re.compile(r'\[sd\] (CMD\d+|ACMD\d+) \(0x[0-9a-f]+\) arg (0x[0-9a-f]+)[^\n]*\n\[sd\]\s+from pc (0x[0-9a-f]+) '
                 r'rp (0x[0-9a-f]+)(?: ic (\d+))?')
NAMES = {'CMD17': 'read 1', 'CMD18': 'read N', 'CMD24': 'write 1', 'CMD25': 'write N', 'CMD13': 'status',
         'CMD12': 'stop', 'CMD0': 'reset', 'CMD55': 'app', 'CMD8': 'if-cond', 'CMD2': 'cid', 'CMD3': 'rca',
         'CMD7': 'select', 'CMD9': 'csd', 'CMD16': 'blocklen', 'ACMD41': 'op-cond', 'ACMD6': 'bus-width'}

def load(path):
    """[(cmd, arg, pc, rp, ic or None)]"""
    t = open(path, errors='replace').read()
    return [(m.group(1), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16),
             int(m.group(5)) if m.group(5) else None) for m in CMD.finditer(t)]

class Names:
    def __init__(self, cand_map=None):
        self.s = sorted({(int(l.split()[1], 16), l.split()[3]) for l in open(os.path.join(HERE, 'data', 'stock_functions.tsv'))
                         if not l.startswith('#')})
        self.ss = [a for a, _ in self.s]
        self.c = []
        if cand_map and os.path.exists(cand_map):
            self.c = sorted((int(a, 16), n) for a, n in re.findall(r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)\s*$',
                                                                 open(cand_map, encoding='latin-1').read(), re.M))
        self.cs = [a for a, _ in self.c]
    def __call__(self, a, cand):
        L, S = (self.c, self.cs) if (cand and self.c and a >= 0x10840000) else (self.s, self.ss)
        k = bisect.bisect_right(S, a) - 1
        return L[k][1] if k >= 0 else '0x%x' % a

def fmt(e, nm, cand):
    if e is None: return '-'
    cmd, arg, pc, rp, ic = e
    kind = NAMES.get(cmd, '')
    where = ('sector 0x%x' % (arg // 512)) if cmd in ('CMD17', 'CMD18', 'CMD24', 'CMD25') else 'arg 0x%x' % arg
    return '%-6s %-8s %-17s by %s <- %s%s' % (cmd, kind, where, nm(pc, cand), nm(rp, cand),
                                              (' ic %d' % ic) if ic is not None else '')

def compare(s, c, nm, ctx=4):
    key = lambda e: (e[0], e[1])
    hs = collections.Counter(e[0] for e in s); hc = collections.Counter(e[0] for e in c)
    print('== SD commands: stock %d, candidate %d' % (len(s), len(c)))
    for k in sorted(set(hs) | set(hc), key=lambda x: (x[0] == 'A', int(re.sub(r'\D', '', x)))):
        mark = '' if hs[k] == hc[k] else ('   <-- candidate never' if not hc[k] else ('   <-- only in candidate' if not hs[k] else '   <--'))
        print('   %-6s %-9s stock %4d  cand %4d%s' % (k, NAMES.get(k, ''), hs[k], hc[k], mark))
    n = min(len(s), len(c))
    k = next((i for i in range(n) if key(s[i]) != key(c[i])), n)
    if k == len(s) == len(c):
        print('   streams identical (%d commands)' % n); return None
    if k == len(c):
        print('   identical for the first %d commands; then the candidate STOPS issuing commands, stock goes on with %d more'
              % (k, len(s) - k))
    elif k == len(s):
        print('   identical for the first %d commands; then the candidate issues %d more than stock' % (k, len(c) - k))
    else:
        print('   identical for the first %d commands; first difference at command #%d:' % (k, k))
    for i in range(max(0, k - ctx), min(max(len(s), len(c)), k + ctx + 2)):
        print('   %s%4d  S %-80s\n          C %s' % ('>>' if i == k else '  ', i, fmt(s[i] if i < len(s) else None, nm, False),
                                                   fmt(c[i] if i < len(c) else None, nm, True)))
    return k

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('stock'); ap.add_argument('cand'); ap.add_argument('--map'); ap.add_argument('--ctx', type=int, default=4)
    a = ap.parse_args()
    k = compare(load(a.stock), load(a.cand), Names(a.map), a.ctx)
    return 0 if k is None else 1

if __name__ == '__main__':
    sys.exit(main())
