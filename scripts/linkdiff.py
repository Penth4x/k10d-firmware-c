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
PRE = re.compile(r'link main preloads 0x([0-9a-f]+) main ic (\d+) pc 0x([0-9a-f]+) rp 0x([0-9a-f]+)')


def load_pairs(path):
    """[(main_byte, comp_byte, companion_icount, main_icount)] from a UARTLOG log. main_icount is the
    main CPU's icount when it preloaded that byte (0 for logs from emulators that do not record it);
    the effect trace indexes calls by the main's icount, so it ties a message to the code sending it."""
    out, pre = [], 0
    with open(path, errors='replace') as fh:
        for line in fh:
            m = PRE.search(line)
            if m: pre = int(m.group(2)); continue
            m = PAT.search(line)
            if m: out.append((int(m.group(1), 16), int(m.group(2), 16), int(m.group(3)), pre))
    return out


def messages(pairs, side):
    """side 'm' (main -> companion commands) or 'c' (companion -> main reports):
    [(companion icount, type, payload, main icount at its first byte)]"""
    idx = 0 if side == 'm' else 1
    ok = (lambda t: 0x01 <= t <= 0x20) if side == 'm' else (lambda t: 0x40 <= t <= 0x5A)
    out, i = [], 0
    while i < len(pairs) - 1:
        t, n = pairs[i][idx], pairs[i + 1][idx]
        if ok(t) and 0 < n <= 0x40 and i + 2 + n <= len(pairs):
            out.append((pairs[i][2], t, bytes(p[idx] for p in pairs[i + 2:i + 2 + n]), pairs[i][3] if len(pairs[i]) > 3 else 0))
            i += 2 + n
        else:
            i += 1
    return out


def label(t, side):
    return ('%02x' % t) if side == 'm' else ("%02x '%s'" % (t, chr(t)))


def first_difference(s, c):
    """index of the first message that differs by type + payload (timing ignored)"""
    n = min(len(s), len(c))
    return next((i for i in range(n) if s[i][1:3] != c[i][1:3]), n)


def match_messages(s, c, slack=3):
    """pair stock and candidate messages by type + payload, letting a message move up to `slack` places (the
    two builds' timing differs, so independent messages can swap order). -> (pairs [(i, j)], stock
    indices with no candidate counterpart, candidate indices with no stock counterpart)"""
    used, pairs, s_only = set(), [], []
    off = 0                                   # running index shift between the streams
    for i, m in enumerate(s):
        lo = max(0, i + off - slack); hi = min(len(c), i + off + slack + 1)
        j = next((j for j in range(lo, hi) if j not in used and c[j][1:3] == m[1:3]), None)
        if j is None: s_only.append(i); off -= 1; continue
        used.add(j); pairs.append((i, j)); off = j - i
    c_only = [j for j in range(len(c)) if j not in used]
    return pairs, s_only, c_only


def command_divergences(s_pairs, c_pairs):
    """the earliest command only stock sends ('missing') and the earliest only the candidate sends ('extra'),
    up to small reorderings: [(kind, message, its index in its stream, last common (stock msg, cand msg))]
    in stream order, empty when the command streams match. Between the last common command and the
    divergent one lies the code that decided differently."""
    s, c = messages(s_pairs, 'm'), messages(c_pairs, 'm')
    pairs, s_only, c_only = match_messages(s, c)
    out = []
    if s_only:
        k = s_only[0]; prev = [(i, j) for i, j in pairs if i < k]
        out.append(('missing', s[k], k, (s[prev[-1][0]], c[prev[-1][1]]) if prev else (None, None)))
    if c_only:
        k = c_only[0]; prev = [(i, j) for i, j in pairs if j < k]
        out.append(('extra', c[k], k, (s[prev[-1][0]], c[prev[-1][1]]) if prev else (None, None)))
    return out


def compare(s_pairs, c_pairs, ctx=6, width=24):
    rc = 0
    for side, title in (('m', 'main -> companion (commands)'), ('c', 'companion -> main (reports)')):
        s, c = messages(s_pairs, side), messages(c_pairs, side)
        hs = collections.Counter(m[1] for m in s); hc = collections.Counter(m[1] for m in c)
        print('== %s: stock %d messages, candidate %d' % (title, len(s), len(c)))
        for t in sorted(set(hs) | set(hc)):
            mark = '' if hs[t] == hc[t] else ('   <-- candidate never' if not hc[t] else ('   <-- only in candidate' if not hs[t] else '   <--'))
            print('   %-9s stock %5d  cand %5d%s' % (label(t, side), hs[t], hc[t], mark))
        n = min(len(s), len(c))
        k = first_difference(s, c)
        if k == len(s) == len(c):
            print('   streams identical (%d messages)' % n)
            continue
        rc = 1
        print('   identical for the first %d messages; first difference at message #%d:' % (k, k))
        for i in range(max(0, k - ctx), min(max(len(s), len(c)), k + ctx)):
            def f(lst):
                if i >= len(lst): return '-'
                ic, t, p, mic = lst[i]
                when = ('main %d' % mic) if (side == 'm' and mic) else ('%d' % ic)
                return '%15s %s [%s]' % (when, label(t, side), ' '.join('%02x' % b for b in p[:width // 2]))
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
