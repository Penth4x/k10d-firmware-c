#!/usr/bin/env python3
"""check_typing_codegen.py -- Phase-B typing must not change what GCC emits.

Typing a unit (raw casts -> typed struct fields, renames) is meant to be a pure refactor.  This compiles every
.c file the change touches at --base and at --head with the real CFLAGS, pairs each function by its
`@k10d <name> @ 0x...` stock-address anchor (so renames pair up), and classifies it:

  IDENTICAL          same instructions (call targets mapped through the renames)
  REGISTER-ALLOCATION same ordered memory accesses, calls and returns, same constants; differs only in
                     register choice, delay-slot placement, label numbering or instruction scheduling
  CHANGED            anything else -- printed with a diff for review

An extra or missing dereference (#127B: **(int **)self->x for *(int *)self->x) adds or drops a load and
lands in CHANGED.  So do benign rewrites (adjacent zero byte stores merged into a word, a loop rewritten,
GCC inlining a helper that is now in the same file, base+K1+K2 folded to base+K, basic blocks reordered),
which is why this step informs and never fails the gate.

Usage: check_typing_codegen.py [--repo DIR] [--base REV] [--head REV] [--self-test]
"""
import argparse, difflib, os, re, shutil, subprocess, sys, tarfile, tempfile, io

def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)

def cflags(repo):
    """The build's own CFLAGS, as an argument list (no shell: -D'x=__attribute__((y))' stays one token)."""
    out = run(['make', '-s', '-f', 'Makefile.gnu', '--eval', 'printcflags: ; @echo $(CFLAGS)', 'printcflags'], cwd=repo)
    if out.returncode != 0 or not out.stdout.strip():
        sys.exit('cannot read CFLAGS from Makefile.gnu: ' + out.stderr.strip()[:200])
    return out.stdout.split()

def toolchain(repo):
    out = run(['make', '-s', '-f', 'Makefile.gnu', '--eval', 'printcc: ; @echo $(CC)', 'printcc'], cwd=repo)
    cc = out.stdout.strip() or 'fr30-elf-gcc'
    return cc, re.sub(r'gcc$', 'objdump', cc)

def export(repo, rev, paths, dest):
    data = subprocess.run(['git', '-C', repo, 'archive', '--format=tar', rev] + paths, capture_output=True)
    if data.returncode != 0:
        sys.exit('git archive %s failed: %s' % (rev, data.stderr.decode(errors='replace')[:200]))
    tarfile.open(fileobj=io.BytesIO(data.stdout)).extractall(dest, filter='data')

def strip_attributes(line):
    """drop every __attribute__((...)) from a line, matching parentheses so aligned(4) or
    section("x") inside the attribute does not leave a stray `)` behind"""
    while True:
        i = line.find('__attribute__')
        if i < 0: return line
        j = line.find('(', i)
        if j < 0: return line
        depth = 0
        for k in range(j, len(line)):
            depth += {'(': 1, ')': -1}.get(line[k], 0)
            if depth == 0: break
        else:
            return line
        line = line[:i] + line[k + 1:].lstrip()

def anchors(src):
    """function name -> stock address, from the `@k10d <name> @ 0x...` comment before each definition"""
    m, pending = {}, None
    for l in open(src, errors='replace'):
        a = re.search(r'@k10d \S+ @ (0x1[0-9a-f]{7})', l)
        if a: pending = a.group(1); continue
        # `__attribute__((noinline)) int f(` / `int __attribute__((noinline)) f(`: the attribute's own `((`
        # would otherwise be read as the definition, naming every attributed function `__attribute__`
        l = strip_attributes(l)
        # the name may follow its return type on the same line, or stand alone when the type is on the line above
        d = re.match(r'^(?:[A-Za-z_][\w \*]*?[\s\*])?([A-Za-z_]\w*)\s*\([^;]*$', l)
        if d and pending and not l.startswith(('if', 'while', 'for', 'return', 'typedef')):
            m[d.group(1)] = pending; pending = None
    return m

def functions(objdump, obj):
    """.text.<name> section -> instructions (addresses dropped, relocations as their symbol)"""
    out = run([objdump, '-d', '-r', '--no-show-raw-insn', obj]).stdout
    fs, cur = {}, None
    for l in out.splitlines():
        s = re.match(r'^Disassembly of section \.text\.(\S+):', l)
        if s: cur = s.group(1).lstrip('_'); fs[cur] = []; continue
        if cur is None: continue
        r = re.match(r'^\s+[0-9a-f]+: (R_\S+)\s+(\S+)', l)
        if r:
            fs[cur].append('  reloc %s %s' % (r.group(1), re.sub(r'\+0x[0-9a-f]+$', '', r.group(2)).lstrip('_'))); continue
        i = re.match(r'^\s+[0-9a-f]+:\s+(.*)$', l)
        if i:
            t = re.sub(r'\s+<[^>]*>', '', i.group(1)).strip()
            if re.match(r'(b\w*|call|bra)(:d)? ', t): t = re.sub(r'\b[0-9a-f]+$', 'ADDR', t)
            fs[cur].append(t)
    return fs

def signature(code):
    """register-blind: ordered memory accesses (stack frame excluded), calls, branches, returns and
    relocations; arithmetic as a multiset; constants as a set."""
    code = list(code); k = 0
    while k < len(code) - 1:                      # a delay-slot instruction executes before its branch
        if not code[k].startswith('  reloc') and ':d ' in code[k] + ' ':
            j = k + 1
            while j < len(code) and code[j].startswith('  reloc'): j += 1
            if j < len(code): code[k:j + 1] = [code[j]] + code[k:j]; k = j + 1; continue
        k += 1
    ops, arith, consts = [], [], set()
    for x in code:
        if x.startswith('  reloc'):
            x = re.sub(r'\.L\S*$', '.L', x); x = re.sub(r'CSWTCH\.\d+$', 'CSWTCH', x)
            ops.append(x); continue
        op = x.split()[0].replace(':d', '')
        consts.update(re.findall(r'(?<![:r\w])-?0x[0-9a-f]+\b', x))
        if re.match(r'(ld|lduh|ldub|st|sth|stb)$', op):
            # stack-frame traffic: anything via r15 (sp) and r14 displacement slots; a plain @r14 is GCC using
            # r14 as an ordinary register and stays in
            if not (re.search(r'\br15\b', x) or re.search(r'@\(r14,', x)): ops.append(op)
        elif op.startswith(('call', 'jmp', 'ret', 'b')):
            ops.append(op)
        elif op.startswith(('mul', 'div', 'ext', 'lsl', 'lsr', 'asr', 'and', 'or', 'eor', 'sub', 'cmp')):
            arith.append(op)
    return ops + ['--arith'] + sorted(arith) + ['--consts'] + sorted(consts)

def compare(repo, base, head, verbose=True):
    files = run(['git', '-C', repo, 'diff', '--name-only', '--diff-filter=M', base, head, '--', 'cpu/src/*.c']).stdout.split()
    if not files:
        print('check_typing_codegen: no modified cpu/src .c files between %s and %s' % (base, head)); return None
    flags = cflags(repo); cc, objdump = toolchain(repo)
    tmp = tempfile.mkdtemp(prefix='typing_codegen_')
    try:
        side = {}
        for name, rev in (('base', base), ('head', head)):
            d = os.path.join(tmp, name); os.makedirs(d)
            export(repo, rev, ['cpu/include', 'gnu-compat'] + files, d)
            for f in files:
                r = run([cc] + flags + ['-c', '-o', f[:-2] + '.o', f], cwd=d)
                if r.returncode != 0:
                    print('  compile failed (%s) %s: %s' % (name, f, r.stderr.strip().splitlines()[-1:] or ''))
            side[name] = d
        pairs = []
        for f in files:
            per = {}
            for name in ('base', 'head'):
                obj = os.path.join(side[name], f[:-2] + '.o')
                if not os.path.exists(obj): break
                a = anchors(os.path.join(side[name], f)); fn = functions(objdump, obj)
                per[name] = {a[n]: (n, fn[n]) for n in fn if n in a}
            else:
                pairs.append((f, per['base'], per['head']))
        ren = {}
        for f, b, h in pairs:
            for va in set(b) & set(h):
                if b[va][0] != h[va][0]: ren[b[va][0]] = h[va][0]
        def rn(sym):
            r = re.match(r'^(\.rodata\.)(\S+)$', sym)
            return r.group(1) + ren.get(r.group(2), r.group(2)) if r else ren.get(sym, sym)
        def norm(code):
            return [re.sub(r'^(  reloc \S+ )(\S+)$', lambda m: m.group(1) + rn(m.group(2)), x) for x in code]
        n = {'paired': 0, 'identical': 0, 'regalloc': 0, 'changed': 0, 'unpaired': 0}; changed = []
        for f, b, h in pairs:
            for va in sorted(set(b) | set(h)):
                if va not in b or va not in h: n['unpaired'] += 1; continue
                n['paired'] += 1
                bc, hc = norm(b[va][1]), h[va][1]
                if bc == hc: n['identical'] += 1; continue
                if signature(bc) == signature(hc): n['regalloc'] += 1; continue
                n['changed'] += 1
                d = [x for x in difflib.unified_diff(signature(bc), signature(hc), lineterm='', n=1)
                     if not x.startswith(('---', '+++'))]
                changed.append(b[va][0])
                if verbose:
                    print('  CHANGED %s  %s -> %s  (%s)' % (va, b[va][0], h[va][0], os.path.basename(f)))
                    for x in d[:12]: print('      ' + x)
        print('check_typing_codegen: %(paired)d functions paired: %(identical)d identical, %(regalloc)d register-allocation only, '
              '%(changed)d CHANGED (review), %(unpaired)d unpaired' % n)
        return n, changed
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

def self_test(repo):
    """the #127B commits: 585b99e10 put an extra dereference in read_exposure_params; a8a10602f fixed it"""
    for rev, must in (('585b99e10', True), ('a8a10602f', False)):
        if run(['git', '-C', repo, 'cat-file', '-e', rev + '^{commit}']).returncode != 0:
            print('self-test: %s not in this repo, skipped' % rev); return True
        res = compare(repo, rev + '^', rev, verbose=False)
        got = res is not None and any('read_exposure_params' in c for c in res[1])
        print('self-test: %s read_exposure_params %s (expect %s)' % (rev, 'CHANGED' if got else 'not changed',
                                                                    'CHANGED' if must else 'not changed'))
        if got != must: return False
    return True

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--repo', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    ap.add_argument('--base', default='HEAD~1'); ap.add_argument('--head', default='HEAD')
    ap.add_argument('--self-test', action='store_true')
    a = ap.parse_args()
    if a.self_test and not self_test(a.repo):
        print('check_typing_codegen: SELF-TEST FAILED (informational step; gate not failed)')
    compare(a.repo, a.base, a.head)
    return 0          # informational: never fails the gate

if __name__ == '__main__':
    sys.exit(main())
