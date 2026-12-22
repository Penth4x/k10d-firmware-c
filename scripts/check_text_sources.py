#!/usr/bin/env python3
"""check_text_sources.py -- every tracked firmware source under cpu/ must be plain text.

GNU grep treats a file containing a NUL byte -- or, in the UTF-8 locale the gates run in, an
invalid UTF-8 sequence -- as binary, and searches of it print nothing.  Every grep-based check
and sweep then passes over that file silently.  #127B had a raw NUL inside a char literal
(`== '<00>'` for `== '\\0'`): GCC compiled it, `file` called the source "data", and grep skipped it.

A source fails if it contains:
  - a NUL or any other C0 control byte except TAB, LF, FF and CR;
  - bytes that are not valid UTF-8.

Usage:
  check_text_sources.py [--repo DIR]      check git ls-files cpu/ (.c .h .asm .s .S .inc)
  check_text_sources.py --self-test       known-answer cases first (also accepted with --repo)
Exit 0 clean, 1 on any offending file, 2 on usage/self-test failure.
"""
import argparse, os, subprocess, sys, tempfile

EXTS = ('.c', '.h', '.asm', '.s', '.S', '.inc')
ALLOWED_CTRL = {9, 10, 12, 13}


def problems(data):
    """[(line, description)] for one file's bytes"""
    out = []
    for i, b in enumerate(data):
        if b < 0x20 and b not in ALLOWED_CTRL:
            out.append((data.count(b'\n', 0, i) + 1, 'NUL byte' if b == 0 else 'control byte 0x%02x' % b))
            break
    try:
        data.decode('utf-8')
    except UnicodeDecodeError as e:
        out.append((data.count(b'\n', 0, e.start) + 1, 'invalid UTF-8 (byte 0x%02x)' % data[e.start]))
    return out


def tracked_sources(repo):
    r = subprocess.run(['git', 'ls-files', '-z', 'cpu'], cwd=repo, capture_output=True, check=True)
    return [f for f in r.stdout.decode().split('\0') if f.endswith(EXTS)]


def check(repo):
    bad = 0
    files = tracked_sources(repo)
    for f in files:
        p = os.path.join(repo, f)
        if not os.path.exists(p):
            continue
        for line, what in problems(open(p, 'rb').read()):
            print('FAIL: %s:%d: %s -- grep treats this file as binary and skips it' % (f, line, what))
            bad += 1
    if bad:
        print('check_text_sources: FAIL (%d problem(s) in %d sources)' % (bad, len(files)))
        return 1
    print('PASS: check_text_sources: %d sources are plain text' % len(files))
    return 0


def self_test():
    cases = [
        (b"if (c == '\\0') x = 1;\n", True, 'escape sequence'),
        (b"int a;\tint b;\r\n\f\n", True, 'TAB, CR, FF'),
        (b"/* caf\xc3\xa9 */\n", True, 'valid UTF-8'),
        (b"if (c == '\x00') x = 1;\n", False, 'raw NUL in a char literal (#127B)'),
        (b"int a; \x01\n", False, 'control byte'),
        (b"/* caf\xe9 */\n", False, 'Latin-1 byte: invalid UTF-8'),
    ]
    ok = True
    for data, clean, name in cases:
        got = not problems(data)
        if got != clean:
            print('self-test FAIL: %s: expected %s' % (name, 'clean' if clean else 'flagged'))
            ok = False
    # and grep itself really skips the flagged file (the reason for this check)
    with tempfile.NamedTemporaryFile('wb', suffix='.c', delete=False) as fh:
        fh.write(b"int f(char c) {\n  return c == '\x00';\n}\n")
    env = dict(os.environ, LC_ALL='en_US.UTF-8')
    r = subprocess.run(['grep', '-n', 'return', fh.name], capture_output=True, env=env)
    os.unlink(fh.name)
    if b'return' in r.stdout:
        print('self-test NOTE: this grep printed a match from a NUL-containing file')
    else:
        print('self-test: confirmed grep prints no matching line from a NUL-containing file')
    print('self-test %s (%d cases)' % ('PASS' if ok else 'FAIL', len(cases)))
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    ap.add_argument('--self-test', action='store_true')
    a = ap.parse_args()
    if a.self_test and not self_test():
        sys.exit(2)
    sys.exit(check(os.path.abspath(a.repo)))


if __name__ == '__main__':
    main()
