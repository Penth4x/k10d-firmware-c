#!/usr/bin/env python3
"""recovered_forwarders.py -- bisect lever for functions recovered by add_recovered_functions.py.

  recovered_forwarders.py on  LISTFILE   replace each listed function's C body by a forwarder to the stock
                                         code at its original address (originals kept in BACKUP)
  recovered_forwarders.py off            restore every original body

A forwarder calls the original code through an unprototyped pointer with the function's own parameters, so
r4.. carry exactly what the caller passed; vtable slots and call sites stay pointed at the recovered name.
With half the recovered functions forwarded, a regression that persists is in the other half.
LISTFILE: one function name per line.
"""
import glob, os, re, shutil, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
BACKUP = os.path.join(ROOT, 'cpu', 'out', 'forwarder_backup')

def path_of(name):
    m = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', name + '.c'))
    return m[0] if m else None

def forwarder(text, name):
    va = re.search(r'@k10d \w+ @ 0x([0-9a-f]+)', text).group(1)
    m = re.search(r'^([\w \t\*]+?)\s*\b%s\s*\(([^)]*)\)\s*\{' % re.escape(name), text, re.M | re.S)
    ret, params = m.group(1).strip(), m.group(2).strip()
    names = [] if params in ('', 'void') else [re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*$', p.strip())[0]
                                               for p in params.split(',')]
    call = '((%s (*)())0x%s)(%s)' % (ret, va, ', '.join(names))
    body = ('  %s;\n  return;\n' % call) if ret == 'void' else ('  return %s;\n' % call)
    return text[:m.start()] + '%s %s(%s)\n{\n  /* BISECT FORWARDER: runs the original code */\n%s}\n' % (ret, name, params, body)

def main():
    os.makedirs(BACKUP, exist_ok=True)
    if sys.argv[1] == 'off':
        n = 0
        for b in glob.glob(os.path.join(BACKUP, '*.c')):
            p = path_of(os.path.basename(b)[:-2])
            if p: shutil.copyfile(b, p); os.utime(p); n += 1
            os.remove(b)
        print('restored', n); return
    names = [l.strip() for l in open(sys.argv[2]) if l.strip()]
    n = 0
    for nm in names:
        p = path_of(nm)
        if not p: continue
        b = os.path.join(BACKUP, nm + '.c')
        if not os.path.exists(b): shutil.copyfile(p, b)
        t = open(b).read()
        try: new = forwarder(t, nm)          # build it first: opening for write truncates the file
        except Exception as e: print('skip', nm, e); continue
        open(p, 'w').write(new); n += 1
    print('forwarded', n)

if __name__ == '__main__':
    main()
