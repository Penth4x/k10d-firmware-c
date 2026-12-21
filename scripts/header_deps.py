#!/usr/bin/env python3
"""header_deps.py — targeted header dependency tracking for cpu/build.sh (and companion/fcc_build.sh: K10D_TREE=companion).

build.sh decides staleness by .c vs .obj mtime only, so a change to a shared header (structs.h,
globals.h, funcs.h, ...) recompiled NOTHING that uses it: d338's 280 struct-width + 133 global-width
corrections would have left every already-built object compiled against the old types. Rebuilding
all ~13k files on any header edit is ~2 hours, so instead:

  1. parse every cpu/include/*.h into  symbol -> declaration text
     (struct typedefs, extern globals, function prototypes, #defines);
  2. diff against the snapshot of the last build that compiled cleanly
     (cpu/out/.header_snapshot.json; first run: the git HEAD version of each header);
  3. TOUCH every cpu/src/*/*.c affected: for a struct whose member types changed, files naming the
     struct AND a changed field; for anything else, files mentioning the symbol. The existing
     .c-vs-.obj staleness then rebuilds exactly those.

  header_deps.py invalidate [--dry]  # before the compile phase: touches (or with --dry, lists) affected sources
  header_deps.py snapshot       # after a clean compile phase: records the current headers
"""
import glob, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = os.environ.get('K10D_TREE', 'cpu')            # cpu (main firmware) or companion
INC = os.path.join(ROOT, TREE, 'include')
OBJ = os.path.join(ROOT, TREE, 'out', 'obj')
SNAP = os.path.join(ROOT, TREE, 'out', '.header_snapshot.json')
MEMBER = re.compile(r'^\s*(.*?\b(field_0x[0-9a-f]+)\b.*;)', re.M)

_SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'unsigned char': 1, 'signed char': 1, 'byte': 1,
       'uint16_t': 2, 'int16_t': 2, 'short': 2, 'unsigned short': 2, 'uint32_t': 4, 'int32_t': 4,
       'int': 4, 'unsigned int': 4, 'long': 4, 'unsigned long': 4, 'float': 4, 'uintptr_t': 4}

def field_offsets(block):
    """{member name: real offset} for a typedef struct block under C layout rules (same rules as
    check_struct_offsets.py); None if a member has a type of unknown size."""
    off, res = 0, {}
    body = block[block.find('{') + 1: block.rfind('}')]
    for line in body.split('\n'):
        l = line.split('/*')[0].strip()
        if not l: continue
        m = re.match(r'([\w ]+?)\s*(\*?)\s*(\w+)\s*(\[(0x[0-9a-fA-F]+|\d+)\])?\s*;$', l)
        if not m: return None
        es = 4 if m.group(2) else _SZ.get(m.group(1).strip())
        if es is None: return None
        off = (off + es - 1) // es * es
        if not m.group(3).startswith('_pad_'): res[m.group(3)] = off
        off += es * (int(m.group(5), 0) if m.group(5) else 1)
    return res

def symbols(text):
    out = {}
    for m in re.finditer(r'typedef\s+struct\s+(\w+)\s*\{.*?\}\s*(\w+)\s*;', text, re.S):
        out[m.group(2)] = m.group(0)
    body = re.sub(r'typedef\s+struct\s+\w+\s*\{.*?\}\s*\w+\s*;', '', text, flags=re.S)
    for line in body.split('\n'):
        s = line.split('/*')[0].split('//')[0].strip()
        if not s: continue
        m = re.match(r'#define\s+(\w+)', s)
        if m: out[m.group(1)] = s; continue
        m = re.match(r'(?:extern\s+)?[\w\s\*]+?\b(\w+)\s*\(', s)            # prototype
        if m and s.endswith(';'): out[m.group(1)] = s; continue
        m = re.match(r'extern\s+.*?\b(\w+)\s*(\[[^\]]*\])?\s*;', s)         # extern global
        if m: out[m.group(1)] = s; continue
    return out

def current():
    res = {}
    for p in sorted(glob.glob(os.path.join(INC, '*.h'))):
        for k, v in symbols(open(p, encoding='utf-8', errors='replace').read()).items():
            res[os.path.basename(p) + ':' + k] = v
    return res

def baseline():
    if os.path.exists(SNAP):
        return json.load(open(SNAP))
    res = {}
    for p in sorted(glob.glob(os.path.join(INC, '*.h'))):
        rel = os.path.relpath(p, ROOT)
        r = subprocess.run(['git', '-C', ROOT, 'show', 'HEAD:' + rel], capture_output=True, text=True)
        if r.returncode: continue                               # new header: everything in it is new
        for k, v in symbols(r.stdout).items():
            res[os.path.basename(p) + ':' + k] = v
    return res

def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'invalidate'
    cur = current()
    if cmd == 'snapshot':
        json.dump(cur, open(SNAP, 'w')); print('header_deps: snapshot of %d symbols' % len(cur)); return
    base = baseline()
    # struct typedefs: narrow to the FIELDS whose declaration changed — a file is affected only if
    # it names the struct AND one of those fields (a width fix to cls_X.field_0x124 must not rebuild
    # every user of cls_X). Every other symbol kind: any mention.
    plain, fields = set(), {}
    for k in set(cur) | set(base):
        if cur.get(k) == base.get(k): continue
        sym = k.split(':', 1)[1]
        a, b = base.get(k) or '', cur.get(k) or ''
        if a.startswith('typedef struct') and b.startswith('typedef struct'):
            fa = {f: decl for decl, f in MEMBER.findall(a)}
            fb = {f: decl for decl, f in MEMBER.findall(b)}
            ch = {f for f in set(fa) | set(fb) if fa.get(f) != fb.get(f)}
            # padding lines legitimately change when a field's width changes (offset-preserving edits);
            # what matters is whether any FIELD moved. Same field->offset map: only the fields whose
            # declaration changed matter. Any field moved: every user of the struct is affected.
            oa, ob = field_offsets(a), field_offsets(b)
            if ch and oa is not None and oa == ob:
                fields.setdefault(sym, set()).update(ch); continue
        plain.add(sym)                                  # layout change / non-struct: any mention
    if not plain and not fields:
        print('header_deps: no header symbol changed'); return
    rx = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, plain), key=len, reverse=True)) + r')\b') if plain else None
    hit = []
    _here = os.path.dirname(os.path.abspath(__file__))
    if _here not in sys.path:
        sys.path.insert(0, _here)
    import k10d_headers
    for c in k10d_headers.all_c_files(os.path.join(ROOT, TREE, 'src')):
        t = open(c, encoding='utf-8', errors='replace').read()
        if (rx and rx.search(t)) or any(st in t and any(re.search(r'\b%s\b' % f, t) for f in fs)
                                        for st, fs in fields.items()):
            hit.append(c)
    # TOUCH the affected sources: the existing .c-vs-.obj staleness then rebuilds exactly these, and
    # an aborted build leaves the previous objects in place instead of holes
    if '--dry' not in sys.argv:
        for c in hit: os.utime(c, None)
    print('header_deps: %d changed symbols + %d structs with changed fields (%d fields) -> touched %d sources'
          % (len(plain), len(fields), sum(len(v) for v in fields.values()), len(hit)))

if __name__ == '__main__':
    main()
