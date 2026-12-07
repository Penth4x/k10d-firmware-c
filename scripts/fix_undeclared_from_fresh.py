#!/usr/bin/env python3
"""fix_undeclared_from_fresh.py -- repair "undeclared identifier" errors a re-decompile merge leaves behind.

redecomp_merge.py three-way merges the old decompile, the current tree file and a fresh decompile. When the
fresh decompile renames or retypes a local, the merged BODY can take the fresh name while the declaration
block keeps the old one (or loses the new declaration). gcc then reports 'X' undeclared. Two shapes:

  rename   gcc suggests Y ("did you mean 'Y'"), Y is declared in the merged file but not in the fresh
           decompile, and X is declared in the fresh one: one variable under two names. Unify on the fresh
           name: rename Y -> X throughout the function and take X's declaration (its type) from the fresh one.
  missing  X is declared in the fresh decompile and not in the merged file (and it is not the rename case:
           gcc's suggestion may just be a near spelling of another local): add that declaration.

Anything else (no fresh declaration, conflicting types, ...) is left and reported. After a repair the file
is re-checked with gcc, including -Wuninitialized for the repaired names; a repair that leaves a repaired
name possibly uninitialised is rolled back and reported.

  fix_undeclared_from_fresh.py <fresh_dir> <file list> [--apply]
    fresh_dir: decompile_clone.py --out-dir output (0x<va>.c); file list: cpu/src/.../*.c, one per line
"""
import os, re, sqlite3, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, '/home/memorai/k10d-re/harness2'); sys.path.insert(0, HERE)
import clean as C, emit_tree as E
import redecomp_merge as R

GCC = ['/home/memorai/fr30-toolchain/bin/fr30-elf-gcc', '-fsyntax-only', '-std=gnu89', '-ffreestanding',
       '-funsigned-char', '-fleading-underscore', '-Wno-implicit-function-declaration', '-Wno-int-conversion',
       '-Wno-incompatible-pointer-types', '-I', '/home/memorai/k10d-firmware-gnu/gnu-compat/include',
       '-I', 'cpu/include']
UNDECL = re.compile(r":(\d+):\d+: error: '(\w+)' undeclared[^;]*(?:; did you mean '(\w+)')?")
# a local declaration line -- never a statement such as `return x;` or `goto lab;` (same shape)
DECL = re.compile(r'^(\s+)(?!(?:return|goto|case|else|break|continue|sizeof|typedef|extern)\b)'
                  r'((?:(?:const|volatile|unsigned|signed|struct)\s+)*\w+\s*\**)\s*(\w+)\s*(\[[^\]]*\])?\s*;\s*$')


def gcc(rel, extra=()):
    r = subprocess.run(GCC + list(extra) + [rel], capture_output=True, text=True, cwd=ROOT)
    return r.stderr


def decls(text):
    """local declarations: name -> full line (only indented single-name declarations)"""
    return {m.group(3): line for line in text.split('\n') for m in [DECL.match(line)] if m}


def main():
    fresh_dir, lst = sys.argv[1], sys.argv[2]; apply = '--apply' in sys.argv
    conn = sqlite3.connect(R.DB); named = C.load_named_map(conn); names = R.declared_names()
    clean = lambda raw: E.post_clean(C.apply_all(R.normalise(raw, names), named))
    done = residue = 0
    for rel in [l.strip() for l in open(lst) if l.strip()]:
        text = open(os.path.join(ROOT, rel), encoding='latin-1').read()
        m = re.search(r'@k10d \S+ @ 0x([0-9a-f]+)', text)
        fp = os.path.join(fresh_dir, '0x%s.c' % m.group(1)) if m else None
        if not fp or not os.path.exists(fp):
            print('NO FRESH  %s' % rel); residue += 1; continue
        fresh = decls(clean(open(fp, encoding='latin-1').read()))
        errs = UNDECL.findall(gcc(rel))
        if not errs:
            other = [l for l in gcc(rel).splitlines() if ': error:' in l]
            print('%-9s %s%s' % ('OK' if not other else 'OTHER', rel, ('  ' + other[0].split('error: ')[-1]) if other else ''))
            residue += bool(other); continue
        new, plan, left, repaired = text, [], [], set()
        for _ln, x, y in sorted(set(errs)):
            cur = decls(new)
            if x in cur:
                continue
            if y and y in cur and y not in fresh and x in fresh:
                new = re.sub(r'\b%s\b' % re.escape(y), x, new)
                new = new.replace(cur[y].replace(y, x), fresh[x], 1)
                plan.append('rename %s -> %s (%s)' % (y, x, fresh[x].strip())); repaired.add(x)
            elif x in fresh:            # no suggestion, or gcc's suggestion is only a near spelling of another live local
                last = list(cur.values())[-1] if cur else None
                if last is None:
                    left.append('%s: no declaration block to extend' % x); continue
                new = new.replace(last, last + '\n' + fresh[x], 1)
                plan.append('declare %s' % fresh[x].strip()); repaired.add(x)
            else:
                left.append('%s%s: %s' % (x, (' (gcc suggests %s)' % y) if y else '',
                                          'not declared in the fresh decompile' if x not in fresh else 'shape not handled'))
        status = 'PLAN'
        if plan and apply:
            open(os.path.join(ROOT, rel), 'w', encoding='latin-1').write(new)
            out = gcc(rel, ['-Wuninitialized', '-Wmaybe-uninitialized', '-O1'])
            uninit = [x for x in repaired if re.search(r"'%s' (?:is|may be) used uninitialized" % re.escape(x), out)]
            still = [l for l in out.splitlines() if ': error:' in l]
            if uninit:
                open(os.path.join(ROOT, rel), 'w', encoding='latin-1').write(text)
                status = 'ROLLED BACK'; left.append('repaired name(s) %s may be used uninitialised' % ', '.join(uninit))
            else:
                status = 'FIXED' if not still and not left else 'PARTIAL'
                left += [l.split('error: ')[-1] for l in still]
        done += status in ('FIXED',); residue += status not in ('FIXED', 'PLAN') or bool(left)
        print('%-11s %s\n    %s%s' % (status, rel, '\n    '.join(plan) or '(no repair)',
                                     ''.join('\n    LEFT: ' + l for l in left)))
    print('\n%d fixed, %d with residue (left for the model)' % (done, residue))


if __name__ == '__main__':
    main()
