#!/usr/bin/env python3
"""cast_scalar_ptr_args.py -- cast SCALAR arguments passed at a POINTER parameter to the param's
exact pointer type, so fcc (C89) accepts them. Companion to fix_int_ptr_casts.py, which only handled
args that already carried a Ghidra `(int)`/`(uint32_t)` cast. This handles the BARE scalar args
(`iVar1`, `param_1->field_0xc`, `param_1[4]`, `*(int *)(x+8)`, `singleton_id`) that fcc rejects with
E4167B once the callee's param was retyped to a pointer by the sweep.

Codegen-identical: a pointer and an int are the same 32-bit value on FR; `(cls_X *)scalar` emits no
code. type-correct: the cast is to the param's EXACT type, so no implicit-conversion warning either.

Precision (avoids over-casting the whole tree): an arg is cast ONLY when it is scalar-valued --
i.e. it is NOT `&expr`, NOT a bare name declared as a pointer in this function, and NOT already a
cast. Pointer-typed locals/params passed correctly are left untouched.

  cast_scalar_ptr_args.py           # report
  cast_scalar_ptr_args.py --write   # apply + touch for rebuild
"""
import os, re, glob, argparse

ROOT  = "/home/memorai/k10d-firmware-c"
FUNCS = os.path.join(ROOT, "cpu/include/funcs.h")

def load_protos():
    """callee -> [param type strings] (positional), each normalised like 'cls_X *' or 'void *'."""
    proto = {}
    for ln in open(FUNCS, errors="ignore"):
        m = re.match(r'\s*[\w\* ]+?\b(\w+)\s*\(([^;]*)\)\s*;', ln)
        if not m:
            continue
        raw = [p.strip() for p in m.group(2).split(",")]
        if raw == ["void"] or raw == [""]:
            raw = []
        types = []
        for p in raw:
            # drop the parameter name: everything up to and including the last identifier, keep '*'
            t = re.sub(r'\b[A-Za-z_]\w*\s*$', '', p).strip() if '*' not in p else \
                (p[:p.rfind('*')+1]).strip()
            types.append(t)
        proto[m.group(1)] = types
    return proto

CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')

def split_args(s):
    spans, depth, start = [], 0, 0
    for i, ch in enumerate(s):
        if ch in "([{": depth += 1
        elif ch in ")]}": depth -= 1
        elif ch == "," and depth == 0:
            spans.append((start, i)); start = i + 1
    spans.append((start, len(s)))
    return spans

def pointer_locals(txt):
    """names declared as pointers in this file (so we DON'T cast them)."""
    names = set()
    # 'cls_X *foo', 'void *bar', 'int *baz', with optional multiple '*'
    for m in re.finditer(r'\b[A-Za-z_]\w*\s+\*+\s*([A-Za-z_]\w*)\s*[;,=\)]', txt):
        names.add(m.group(1))
    return names

CAST_HEAD = re.compile(r'^\(\s*[A-Za-z_]')      # already starts with a (Type) cast
_changes = [0]

def is_scalar_arg(arg, ptrnames):
    s = arg.strip()
    if not s: return False
    if s.startswith("&"): return False          # address-of -> already a pointer
    if CAST_HEAD.match(s): return False          # already cast (fix_int_ptr_casts handled those)
    if re.fullmatch(r'[A-Za-z_]\w*', s) and s in ptrnames:
        return False                             # a pointer-typed local/param passed as-is
    if re.fullmatch(r'0|0x0|NULL', s): return False
    return True                                  # iVar1 / ->field / [idx] / *(int*)... / scalar expr

def fix_text(txt, proto):
    ptrnames = pointer_locals(txt)
    out = []; i = 0; n = len(txt)
    while i < n:
        m = CALL.search(txt, i)
        if not m:
            out.append(txt[i:]); break
        callee = m.group(1); op = m.end() - 1
        out.append(txt[i:op+1])
        depth = 1; j = op + 1
        while j < n and depth:
            c = txt[j]
            if c in "([{": depth += 1
            elif c in ")]}": depth -= 1
            if depth == 0: break
            j += 1
        if j >= n:
            out.append(txt[op+1:]); break
        inner = txt[op+1:j]
        ptypes = proto.get(callee)
        if ptypes:
            spans = split_args(inner)
            parts = []
            for idx, (a, b) in enumerate(spans):
                arg = inner[a:b]
                pt = ptypes[idx] if idx < len(ptypes) else ""
                if pt.endswith("*") and is_scalar_arg(arg, ptrnames):
                    ws = arg[:len(arg)-len(arg.lstrip())]; e = arg.strip()
                    arg = f"{ws}({pt}){e}"
                    _changes[0] += 1
                parts.append(arg)
            inner = ",".join(parts) if len(spans) > 1 else (parts[0] if parts else inner)
        out.append(inner); out.append(txt[j]); i = j + 1
    return "".join(out)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    proto = load_protos()
    files = 0; touched = []
    for f in glob.glob(os.path.join(ROOT, "cpu/src", "*", "*.c")):
        txt = open(f, errors="ignore").read()
        before = _changes[0]
        new = fix_text(txt, proto)
        if _changes[0] != before:
            files += 1; touched.append(os.path.basename(f))
            if a.write:
                open(f, "w").write(new); os.utime(f, None)
    print(f"{_changes[0]} scalar->pointer-param casts across {files} files"
          + (" [WRITTEN + touched]" if a.write else " [report only]"))
    if not a.write:
        print("  sample:", ", ".join(touched[:10]))

if __name__ == "__main__":
    main()
