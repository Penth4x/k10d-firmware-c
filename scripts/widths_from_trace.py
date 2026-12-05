#!/usr/bin/env python3
"""widths_from_trace.py — derive struct-field and IO/MMIO-global ACCESS WIDTHS from the stock
effect trace and rewrite the declarations that disagree.

Why: the recovered C types fields and globals with the wrong width (uint8_t where the original
does sth, uint32_t on a byte IO register...). The candidate then stores 8 bits where stock stores
16, or does a 32-bit store across four byte registers. These were fixed one field per commit
(B-12s). The stock trace records the true width of every access, so derive them all at once.

Evidence (stock run only, own accesses of each call frame):
  struct field  : a function whose FIRST C parameter is `cls_X *` — each load/store it makes in
                  [r4, r4 + sizeof(cls_X)) is an access to cls_X at offset (addr - r4)
  IO/MMIO global: absolute accesses below 0x1000 or in 0x40000000..0x5fffffff -> DAT_<addr>

Applied only when every stock access at that (struct, offset) / address has ONE width and the
declaration names exactly that field. Multi-width offsets, accesses landing in padding or inside a
wider field are REPORTED (they need a layout change, not a type swap).

  widths_from_trace.py <stock.etr> [--apply]
"""
import collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

STRUCTS = os.path.join(ROOT, 'cpu', 'include', 'structs.h')
GLOBALS = os.path.join(ROOT, 'cpu', 'include', 'globals.h')
TY = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
SIZE = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'uint16_t': 2, 'int16_t': 2, 'short': 2,
        'uint32_t': 4, 'int32_t': 4, 'int': 4}

def parse_structs():
    """{name: (size, {off: (line_index, type)})} — pointer/array/struct members are kept as
    opaque (type None) so they are never retyped."""
    lines = open(STRUCTS, encoding='utf-8').read().split('\n')
    out, cur, off, fields = {}, None, 0, {}
    for i, l in enumerate(lines):
        m = re.match(r'typedef struct (\w+) \{', l)
        if m: cur, off, fields = m.group(1), 0, {}; continue
        if cur and re.match(r'\} (\w+);', l):
            out[cur] = (off, fields); cur = None; continue
        if not cur: continue
        mp = re.match(r'\s*uint8_t _pad_0x([0-9a-f]+)\[0x([0-9a-f]+)\];', l)
        if mp: off = int(mp.group(1), 16) + int(mp.group(2), 16); continue
        mf = re.match(r'\s*([\w ]+?)\s*(\*?)\s*(field\d*)_0x([0-9a-f]+)(\[[^\]]*\])?;', l)
        if mf:
            o = int(mf.group(4), 16); ty = mf.group(1).strip()
            plain = not mf.group(2) and not mf.group(5) and ty in SIZE
            sz = SIZE[ty] if plain else None
            fields[o] = (i, ty if plain else None, sz, '%s_0x%x' % (mf.group(3), o))
            off = o + (sz or 4)
    return lines, out

def field_users():
    """{origVA: {offset: {struct names}}} — which struct types each function's source uses at each
    field offset, via a cls_X-typed variable `v->field_0xNN` or a cast `((cls_X *)e)->field_0xNN`.
    Inherited fields are written through base-class casts, so the parameter type alone is not enough."""
    sys.path.insert(0, HERE); import k10d_headers
    res = {}
    cast = re.compile(r'\(\s*(cls_\w+)\s*\*\s*\)\s*[\w.\[\]]+\s*\)\s*->\s*field\d*_0x([0-9a-f]+)')
    var = re.compile(r'\b(\w+)\s*->\s*field\d*_0x([0-9a-f]+)')
    decl = re.compile(r'\b(cls_\w+)\s*\*\s*(\w+)\s*[,;)=]')
    for n, va, p in k10d_headers.all_entries(asm=False):
        t = open(p, encoding='utf-8', errors='replace').read()
        types = {v: ty for ty, v in decl.findall(t)}
        d = res.setdefault(va, {})
        for ty, off in cast.findall(t): d.setdefault(int(off, 16), set()).add(ty)
        for v, off in var.findall(t):
            if v in types: d.setdefault(int(off, 16), set()).add(types[v])
    return res

def first_param_types():
    """{origVA: struct name} for functions whose first parameter is `cls_X *`."""
    sys.path.insert(0, HERE); import k10d_headers
    res = {}
    for n, va, p in k10d_headers.all_entries(asm=False):
        t = open(p, encoding='utf-8', errors='replace').read()
        m = re.search(r'\b%s\s*\(\s*(?:struct\s+)?(cls_\w+)\s*\*' % re.escape(n), t)
        if m: res[va] = m.group(1)
    return res

def naming_functions():
    """function va -> {absolute address: set of the NAMES its source uses for it} (DAT_x / _DAT_x /
    <p>Ram<x>). A global's declared width is the width the code that names it uses; accesses from
    code that does not name it (crt0's RAM clear, fill/copy helpers, reused heap) say nothing about
    its type. Per NAME, not per address: Ghidra's `_DAT_x` exists because some code accesses x
    wider than the byte `DAT_x` -- a byte store by a DAT_x user is no evidence about _DAT_x
    (_DAT_8001053c, the pending-key word, was narrowed to uint8_t that way and the rear buttons died)."""
    sys.path.insert(0, HERE); import k10d_headers
    out = {}
    rx = re.compile(r'\b((?:_?DAT_|[a-z]+Ram)([0-9a-f]{8}))\b')
    for n, va, p in k10d_headers.all_entries(asm=False):
        if k10d_headers.entries(p)[0][1] != va: continue
        d = collections.defaultdict(set)
        for name, a in rx.findall(open(p, encoding='utf-8', errors='replace').read()):
            d[int(a, 16)].add(name)
        out[va] = d
    return out

def address_arith_uses():
    """(struct, field) pairs / globals whose ADDRESS is indexed or offset without an explicit pointer
    cast: `(&p->field_0x70)[i]`, `&p->field_0x70 + i`, `(&DAT_x)[i]`, `&DAT_x + n`. Their stride is
    the declared type, so retyping them would silently change the array step — skip and report.
    The base variable's struct type is resolved from its declaration in the same file
    (`cls_X *name`); an unresolvable base marks the field name in EVERY struct (conservative)."""
    pairs, anyname, globs = set(), set(), set()
    cast = r'(?<!\*\))'
    rf = re.compile(cast + r'\(?\s*&\s*\(?\s*(\w+)\s*->\s*(field\d*_0x[0-9a-f]+)\s*\)?\s*\)?\s*(\[|\+|-(?!>))')
    # an inline region tag (&DAT_x/*SDRAM*/ + n) must not hide the use
    rg = re.compile(cast + r'\(?\s*&\s*((?:_?DAT_|[a-z]+Ram)[0-9a-f]{8})(?:\s*/\*\w+\*/)?\s*\)?\s*(\[|\+|-(?!>))')
    decl = re.compile(r'\b(cls_\w+)\s*\*\s*(\w+)\s*[,;)=]')
    for p in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')):
        t = open(p, encoding='utf-8', errors='replace').read()
        types = {v: ty for ty, v in decl.findall(t)}
        for m in rf.finditer(t):
            ty = types.get(m.group(1))
            if ty: pairs.add((ty, m.group(2)))
            else: anyname.add(m.group(2))
        globs.update(m.group(1) for m in rg.finditer(t))
    return pairs, anyname, globs

def main():
    path = sys.argv[1]; apply = '--apply' in sys.argv
    arith_pairs, arith_any, arith_globs = address_arith_uses()
    M = etr.Maps()
    lines, structs = parse_structs()
    fp = first_param_types()
    users = field_users()
    fnoff = collections.defaultdict(collections.Counter)    # (func va, offset) -> Counter(width)
    fld = collections.defaultdict(collections.Counter)     # (struct, off) -> Counter(width)
    glb = collections.defaultdict(collections.Counter)     # global name -> Counter(width)
    # ctx -> stack of [struct, base, size, pending]  (None = not a cls_X method). A constructor called
    # with this == NULL allocates the object itself: its base is only known at RET (the return value),
    # so its own accesses are buffered in `pending` and mapped to offsets when it returns.
    open_ = collections.defaultdict(list)
    names = naming_functions()
    fstack = collections.defaultdict(list)                 # ctx -> stack of function vas
    for r in etr.decode(path):
        t, ctx = r[2], r[1]
        if t == 0x20:
            f, _ = M.fn(r[3], False)
            fstack[ctx].append(f)
            s = fp.get(f)
            open_[ctx].append([s, r[5], structs[s][0], [] if r[5] == 0 else None, f] if s in structs else None)
        elif t == 0x21:
            if fstack[ctx]: fstack[ctx].pop()
            if open_[ctx]:
                fr = open_[ctx].pop()
                if fr and fr[3] is not None and r[4]:
                    for a, w in fr[3]:
                        if r[4] <= a < r[4] + 0x1000: fnoff[(fr[4], a - r[4])][w] += 1
        elif t < 0x20:
            a, w = r[3], t & 0xf
            # absolute addresses (IO/MMIO, internal RAM, SDRAM globals): only accesses made by a
            # function whose source names that address count
            if fstack[ctx]:
                for nm in names.get(fstack[ctx][-1], {}).get(a, ()):
                    glb[nm][w] += 1
            top = open_[ctx][-1] if open_[ctx] else None
            if top and top[3] is not None:
                top[3].append((a, w))
            elif top and top[1] <= a < top[1] + 0x1000:
                fnoff[(top[4], a - top[1])][w] += 1
    # attribute each (function, offset) observation to the struct types that function uses there
    for (f, off), ws in fnoff.items():
        for st in users.get(f, {}).get(off, ()) or ((fp.get(f),) if off < structs.get(fp.get(f), (0,))[0] else ()):
            if st in structs: fld[(st, off)].update(ws)
    if '--sites' in sys.argv:
        # SITE-LEVEL widths for base-class aliasing: a function writes/reads its own field through a
        # cast to a shared base struct whose declaration at that offset has another width (other
        # derived classes use it differently). The struct cannot be retyped (multi-width), so the
        # function's own accesses get the width the trace observed, as an explicit cast.
        sys.path.insert(0, HERE); import k10d_headers
        src = {va: p for n, va, p in k10d_headers.all_entries(asm=False) if k10d_headers.entries(p)[0][1] == va}
        TYN = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
        edits = skipped = 0; touched = {}
        for (f, off), ws in sorted(fnoff.items()):
            if len(ws) != 1 or f not in src: continue
            w = next(iter(ws))
            for st in users.get(f, {}).get(off, ()):
                if st not in structs or off not in structs[st][1]: continue
                li, ty, sz, fname = structs[st][1][off]
                multi = len(fld.get((st, off), {})) > 1
                if sz is None or sz == w or not multi: continue
                text = touched.get(src[f]) or open(src[f], encoding='utf-8', errors='replace').read()
                # ((cls_ST *)expr)->fname  not preceded by & or an existing (T *)& cast, not followed by [ .
                rx = re.compile(r'(?<![&\w])(?<!\*\)&)(\(\(%s \*\)[\w.\[\]]+\)->%s)(?![\w\[.])' % (st, re.escape(fname)))
                new, n = rx.subn(lambda m: '*(%s *)&%s' % (TYN[w], m.group(1)), text)
                if n:
                    touched[src[f]] = new; edits += n
                else:
                    skipped += 1
        print('site widths: %d access(es) cast in %d file(s), %d (function,offset) with no matching site%s'
              % (edits, len(touched), skipped, '' if '--apply' in sys.argv else ' (dry run)'))
        for p_ in list(touched)[:15]: print('   ' + os.path.relpath(p_, ROOT))
        if '--apply' in sys.argv:
            for p_, t_ in touched.items(): open(p_, 'w', encoding='utf-8').write(t_)
        return
    if '--show' in sys.argv:
        st, off = sys.argv[sys.argv.index('--show') + 1].split(':'); off = int(off, 16)
        print('evidence %s+0x%x: %s' % (st, off, dict(fld.get((st, off), {}))))
        for (f, o), ws in sorted(fnoff.items()):
            if o == off and (st in users.get(f, {}).get(o, ()) or fp.get(f) == st):
                print('   from %08x (first param %s): %s' % (f, fp.get(f), dict(ws)))
        return
    # ---- struct fields
    edits, report = [], collections.Counter()
    for (s, off), ws in sorted(fld.items()):
        size, fields = structs[s]
        if len(ws) > 1: report['multi-width offset'] += 1; continue
        w = next(iter(ws))
        if off not in fields:
            report['access inside padding / a wider field'] += 1; continue
        li, ty, sz, fname = fields[off]
        if ty is None: report['opaque member (pointer/array/struct)'] += 1; continue
        if (s, fname) in arith_pairs or fname in arith_any:
            report['address-arithmetic (array-style) use: needs review'] += 1; continue
        if sz == w: continue
        if w > sz and off % w:
            report['widening would be misaligned'] += 1; continue
        edits.append((li, s, off, ty, TY[w], sum(ws.values())))
    print('struct fields: %d accessed (struct,offset) pairs, %d width corrections, skipped: %s'
          % (len(fld), len(edits), dict(report)))
    for li, s, off, old, new, n in edits[:40]:
        print('   %-18s +0x%-4x %s -> %s   (%d stock accesses)' % (s, off, old, new, n))
    # ---- IO / MMIO globals
    gtext = open(GLOBALS, encoding='utf-8').read()
    gedits, gskip = [], collections.Counter()
    # parse globals.h ONCE: address -> [(declared type, name)] (scanning the text per traced address
    # was quadratic once every RAM/SDRAM address became a candidate)
    decls = collections.defaultdict(list)
    for m in re.finditer(r'^extern\s+(?:volatile\s+)?(uint8_t|uint16_t|uint32_t)\s+((?:_?DAT_|[a-z]+Ram)([0-9a-f]{8}));', gtext, re.M):
        decls[int(m.group(3), 16)].append((m.group(1), m.group(2)))
    byname = {name: ty for lst in decls.values() for ty, name in lst}
    if '--dump-globals' in sys.argv:
        import json
        json.dump({n: {str(w): c for w, c in ws.items()} for n, ws in glb.items()},
                  open(sys.argv[sys.argv.index('--dump-globals') + 1], 'w'), indent=0, sort_keys=True)
    for name, ws in sorted(glb.items()):
        if name not in byname: continue
        if len(ws) > 1: gskip['multi-width'] += 1; continue
        w = next(iter(ws)); ty = byname[name]
        if name in arith_globs:
            gskip['address-arithmetic (array-style) use'] += 1; continue
        if ty != TY[w]: gedits.append((name, ty, TY[w], sum(ws.values())))
    print('address-named globals: %d traced names declared, %d declaration corrections, skipped: %s' % (sum(1 for n in glb if n in byname), len(gedits), dict(gskip)))
    for g in gedits[:40]: print('   %-16s %s -> %s   (%d stock accesses)' % g)
    if apply:
        # OFFSET-PRESERVING rewrite: only the field line and the padding right after it change.
        # widen  s->w: the next line must be `_pad_0x{off+s}[n]` with n >= w-s; it shrinks/vanishes
        # narrow s->w: insert `_pad_0x{off+w}[s-w]` (merged with a following pad at off+s)
        PAD = re.compile(r'(\s*)uint8_t _pad_0x([0-9a-f]+)\[0x([0-9a-f]+)\];')
        TAIL = re.compile(r'(\s*)uint8_t _tail\[0x([0-9a-f]+)\];')
        applied = skipped = 0
        new_lines = {i: [l] for i, l in enumerate(lines)}
        edited = {e[0] for e in edits}
        # (struct, field) pairs any source could be using: a file that names the struct AND the field
        refs = set()
        snames = {e[1] for e in edits}
        for p_ in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')):
            t_ = open(p_, encoding='utf-8', errors='replace').read()
            fs_ = set(re.findall(r'\bfield\w*_0x[0-9a-f]+\b', t_))
            for s_ in snames:
                if s_ in t_: refs.update((s_, f_) for f_ in fs_)
        for li, sname, off, old, new, n in sorted(edits, reverse=True):
            s_old, s_new = SIZE[old], SIZE[new]
            ind = re.match(r'\s*', lines[li]).group(0)
            nxt = lines[li + 1] if li + 1 < len(lines) else ''
            pm = PAD.match(nxt)
            tm = TAIL.match(nxt)
            if s_new > s_old and tm and int(tm.group(2), 16) >= s_new - s_old:
                # the struct's trailing `_tail[n]` starts right after the field: same absorption
                rest = int(tm.group(2), 16) - (s_new - s_old)
                new_lines[li] = [lines[li].replace(old, new, 1)]
                new_lines[li + 1] = ['%suint8_t _tail[0x%x];' % (tm.group(1), rest)] if rest else []
                applied += 1; continue
            if s_new > s_old and not (pm and int(pm.group(2), 16) == off + s_old and int(pm.group(3), 16) >= s_new - s_old):
                # the bytes a widening needs are held by a following FIELD (Ghidra split one stock word
                # into two halves, e.g. cls_105b73a8 +0x18/+0x1a under a single `st` at +0x18). Absorb
                # following pads and fields only when that field has NO stock access and NO source file
                # naming the struct uses it; anything else is a real layout question -> skip.
                need, j, absorbed = s_new - s_old, li + 1, []
                while need > 0 and j < len(lines):
                    l = lines[j]; p_ = PAD.match(l)
                    fm = re.match(r'\s*(\w+)\s+(field\w*_0x([0-9a-f]+))\s*;', l)
                    if p_:
                        sz_ = int(p_.group(3), 16)
                    elif fm and fm.group(1) in SIZE and not fld.get((sname, int(fm.group(3), 16))) \
                            and (sname, fm.group(2)) not in refs and j not in edited:
                        sz_ = SIZE[fm.group(1)]
                    else:
                        break
                    absorbed.append(j); need -= sz_; j += 1
                if need > 0:
                    skipped += 1; continue
                new_lines[li] = [lines[li].replace(old, new, 1)]
                for k in absorbed: new_lines[k] = []
                if need < 0:
                    new_lines[absorbed[-1]] = ['%suint8_t _pad_0x%x[0x%x];' % (ind, off + s_new, -need)]
                applied += 1; continue
            if s_new > s_old:
                rest = int(pm.group(3), 16) - (s_new - s_old)
                new_lines[li] = [lines[li].replace(old, new, 1)]
                new_lines[li + 1] = ['%suint8_t _pad_0x%x[0x%x];' % (pm.group(1), off + s_new, rest)] if rest else []
            else:
                gap = s_old - s_new
                new_lines[li] = [lines[li].replace(old, new, 1)]
                if pm and int(pm.group(2), 16) == off + s_old:
                    new_lines[li + 1] = ['%suint8_t _pad_0x%x[0x%x];' % (pm.group(1), off + s_new, gap + int(pm.group(3), 16))]
                else:
                    new_lines[li].append('%suint8_t _pad_0x%x[0x%x];' % (ind, off + s_new, gap))
            applied += 1
        out = [x for i in range(len(lines)) for x in new_lines[i]]
        open(STRUCTS, 'w', encoding='utf-8').write('\n'.join(out))
        print('struct edits: %d applied offset-preserving, %d skipped (no padding to absorb a widening)' % (applied, skipped))
        for name, old, new, n in gedits:
            gtext = re.sub(r'^(extern\s+(?:volatile\s+)?)%s(\s+%s;)' % (old, name), r'\g<1>%s\g<2>' % new, gtext, flags=re.M)
        open(GLOBALS, 'w', encoding='utf-8').write(gtext)
        print('applied %d global corrections' % len(gedits))

if __name__ == '__main__':
    main()
