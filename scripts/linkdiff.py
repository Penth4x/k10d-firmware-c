#!/usr/bin/env python3
"""linkdiff.py -- compare the MESSAGES on the main <-> companion CPU link, stock vs candidate.

The two CPUs talk over a byte-synchronous serial link (qemu-frn logs each exchanged byte pair with
FRN_COMPANION_UARTLOG=1: "link main->comp 0xMM comp->main 0xCC at <companion icount>"). On it:
  main -> companion: commands   [cmd 0x01..0x20][len][len payload bytes]
  companion -> main: reports    [type 0x40..0x5A ('@'..'Z')][len][len payload bytes]
(0x00 = idle filler in either direction). A difference here -- a command the candidate never sends,
a report it never gets -- is invisible to call-level diffs until it surfaces tasks later as an
unrelated branch; this view shows it directly.

  linkdiff.py STOCK.log CAND.log                          compare two existing UARTLOG logs
  linkdiff.py --run STOCK.BIN CAND.BIN [--scenario F] [--insns N] [--work DIR] [--qemu Q]
                                                          run both (companion model on) and compare

Prints, per direction: message counts by type, then the two message streams side by side up to and
around the first difference (by type + payload; timing ignored).
"""
import argparse, collections, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PAT = re.compile(r'link main->comp 0x([0-9a-f]+) comp->main 0x([0-9a-f]+) at (\d+)')


def load_pairs(path):
    """[(main_byte, comp_byte, companion_icount)] from a UARTLOG log (or a file of those lines)"""
    with open(path, errors='replace') as fh:
        return [(int(m.group(1), 16), int(m.group(2), 16), int(m.group(3))) for m in PAT.finditer(fh.read())]


def messages(pairs, side):
    """side 'm' (main -> companion commands) or 'c' (companion -> main reports): [(icount, type, payload)]"""
    idx = 0 if side == 'm' else 1
    ok = (lambda t: 0x01 <= t <= 0x20) if side == 'm' else (lambda t: 0x40 <= t <= 0x5A)
    out, i = [], 0
    while i < len(pairs) - 1:
        t, n = pairs[i][idx], pairs[i + 1][idx]
        if ok(t) and 0 < n <= 0x40 and i + 2 + n <= len(pairs):
            out.append((pairs[i][2], t, bytes(p[idx] for p in pairs[i + 2:i + 2 + n])))
            i += 2 + n
        else:
            i += 1
    return out


def label(t, side):
    return ('%02x' % t) if side == 'm' else ("%02x '%s'" % (t, chr(t)))


def compare(s_pairs, c_pairs, ctx=6, width=24):
    rc = 0
    for side, title in (('m', 'main -> companion (commands)'), ('c', 'companion -> main (reports)')):
        s, c = messages(s_pairs, side), messages(c_pairs, side)
        hs = collections.Counter(t for _, t, _ in s); hc = collections.Counter(t for _, t, _ in c)
        print('== %s: stock %d messages, candidate %d' % (title, len(s), len(c)))
        for t in sorted(set(hs) | set(hc)):
            mark = '' if hs[t] == hc[t] else ('   <-- candidate never' if not hc[t] else ('   <-- only in candidate' if not hs[t] else '   <--'))
            print('   %-9s stock %5d  cand %5d%s' % (label(t, side), hs[t], hc[t], mark))
        n = min(len(s), len(c))
        k = next((i for i in range(n) if s[i][1:] != c[i][1:]), n)
        if k == len(s) == len(c):
            print('   streams identical (%d messages)' % n)
            continue
        rc = 1
        print('   identical for the first %d messages; first difference at message #%d:' % (k, k))
        for i in range(max(0, k - ctx), min(max(len(s), len(c)), k + ctx)):
            def f(lst):
                if i >= len(lst): return '-'
                ic, t, p = lst[i]
                return '%10d %s [%s]' % (ic, label(t, side), ' '.join('%02x' % b for b in p[:width // 2]))
            print('   %s%5d  S %-48s C %s' % ('>>' if i == k else '  ', i, f(s), f(c)))
    return rc


def run_both(a):
    work = a.work or tempfile.mkdtemp(prefix='linkdiff_', dir=os.environ.get('CLAUDE_JOB_DIR'))
    os.makedirs(work, exist_ok=True)
    steps = ('insns=%d~%d:exit' % (a.insns, a.insns + 1000000))
    if a.scenario:
        steps = ''.join(l.strip() for l in open(a.scenario) if not l.startswith('#'))
    if a.steps:
        steps = a.steps
    env = dict(os.environ, FRN_COMPANION='1', FRN_CAP_MODEL='1', FRN_COMPANION_UARTLOG='1',
               FRN_INPUT_IDLE_IGNORE=os.environ.get('FRN_INPUT_IDLE_IGNORE', '2,5,6,23'))
    procs, logs = [], []
    for tag, img in (('stock', a.stock), ('cand', a.cand)):
        out = os.path.join(work, tag)
        procs.append(subprocess.Popen(['python3', os.path.join(HERE, 'input_run.py'), img, out, steps,
                                       '--timeout', str(a.timeout), '--qemu', a.qemu],
                                      env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        logs.append(out + '.log')
    for p in procs: p.wait()
    print('(logs: %s)' % ', '.join(logs))
    return logs


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('stock'); ap.add_argument('cand')
    ap.add_argument('--run', action='store_true', help='the arguments are firmware images: run both')
    ap.add_argument('--scenario', help='input_run scenario file (with --run)')
    ap.add_argument('--steps', help='input_run steps string (with --run; overrides --scenario)')
    ap.add_argument('--insns', type=int, default=40000000, help='with --run and no scenario: run this long')
    ap.add_argument('--timeout', type=int, default=1400)
    ap.add_argument('--work'); ap.add_argument('--qemu', default=os.environ.get('HARNESS_QEMU', '/home/memorai/qemu-frn/build/qemu-system-frn'))
    ap.add_argument('--ctx', type=int, default=6)
    a = ap.parse_args()
    sl, cl = run_both(a) if a.run else (a.stock, a.cand)
    return compare(load_pairs(sl), load_pairs(cl), a.ctx)


if __name__ == '__main__':
    sys.exit(main())
