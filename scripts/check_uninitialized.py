#!/usr/bin/env python3
"""Find C variables read before they are written (clang -Wuninitialized / -Wsometimes-uninitialized).

A decompile that reads a variable before writing it has lost the value stock had in that register or
stack slot: an argument passed from a variable assigned only later (process_event_queue_entry_1047b4d8
passed uVar4 where stock passes the queued record), a return value the decompiler did not tie to its
call (extraout_r4), a register the caller forwards (caller_r5, r13_in), a stack argument (in_stack_*).
fcc does not warn about any of these; it compiles them to whatever the register or slot happens to hold.

Usage: check_uninitialized.py [--report FILE] [paths...]   (default: every .c under cpu/src)
Prints one line per finding grouped by class; plain locals (class 'local') first, they are the
unexplained ones. Exit status 0 always; this is a worklist, not a gate.
"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Placeholder names the decompiler gives to values it could not trace, by class. Anything else is 'local'.
CLASSES = [
    ('return', re.compile(r'^(extraout_\w+)$')),
    ('stack-arg', re.compile(r'^(in_stack_\w+|stack_ptr|saved_retaddr)$')),
    ('forwarded-reg', re.compile(r'^(caller_r\d+\w*|r\d+_in\w*|reg_r\d+\w*|dropped_r\d+\w*|saved_r\d+\w*|ev_call_arg_r\d+\w*)$')),
    ('flag', re.compile(r'^in_[A-Z]F$')),
]
WARN = re.compile(r"^(.*?):(\d+):\d+: warning: variable '([^']+)' (is uninitialized when used here|is used uninitialized whenever .*?) \[(-W[\w-]+)\]")


def classify(var):
    for name, rx in CLASSES:
        if rx.match(var):
            return name
    return 'local'


def main():
    args = sys.argv[1:]
    report = None
    if '--report' in args:
        i = args.index('--report'); report = args[i + 1]; del args[i:i + 2]
    files = []
    for p in args or [os.path.join(ROOT, TREE, 'src')]:
        if os.path.isdir(p):
            for d, _, fs in os.walk(p):
                files += [os.path.join(d, f) for f in fs if f.endswith('.c')]
        else:
            files.append(p)
    files.sort()
    with tempfile.TemporaryDirectory() as shim:
        # cpu/include/stdint.h pulls in the host string.h; a 64-bit host without 32-bit glibc lacks this header
        os.makedirs(os.path.join(shim, 'gnu'))
        open(os.path.join(shim, 'gnu', 'stubs-32.h'), 'w').close()
        flags = ['clang', '-fsyntax-only', '-m32', '-Wno-everything', '-Wuninitialized', '-Wsometimes-uninitialized',
                 '-I' + shim, '-I' + os.path.join(ROOT, TREE, 'include'), '-I' + os.path.join(ROOT, TREE, 'src')]
        chunks = [files[i:i + 40] for i in range(0, len(files), 40)]
        with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
            outs = list(ex.map(lambda c: subprocess.run(flags + c, capture_output=True, text=True).stderr, chunks))
    found, errors = [], []
    for out in outs:
        for line in out.splitlines():
            m = WARN.match(line)
            if m:
                path, ln, var, how, flag = m.groups()
                found.append((classify(var), os.path.relpath(path, ROOT), int(ln), var, flag))
            elif ': error:' in line:
                errors.append(line)
    order = ['local', 'forwarded-reg', 'stack-arg', 'flag', 'return']
    found.sort(key=lambda f: (order.index(f[0]), f[1], f[2]))
    lines = ['%-13s %s:%d  %s  [%s]' % f for f in found]
    summary = ['%d findings in %d files' % (len(found), len({f[1] for f in found}))]
    summary += ['  %-13s %d' % (c, sum(f[0] == c for f in found)) for c in order]
    if errors:
        summary.append('%d clang errors (files not checked past them):' % len(errors))
        summary += ['  ' + e for e in errors[:20]]
    text = '\n'.join(summary + [''] + lines) + '\n'
    if report:
        open(report, 'w').write(text)
    sys.stdout.write(text if not report else '\n'.join(summary) + '\n')


if __name__ == '__main__':
    main()
