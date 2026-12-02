#!/usr/bin/env python3
"""fix_int_ptr_casts.py -- repair `callee((int)X, ...)` where the callee's parameter is a POINTER.

The sweep's "funcs.h-follows-the-C" retypes a de-souped function's params to their real pointer types
(e.g. heap_free(void*)), but the callers still pass Ghidra-style `(int)X` casts. fcc (C89) rejects
int->pointer at a call (E4167B), so every un-re-swept caller fails to compile -- masked until a
rebuild touches the file. This rewrites each such argument's `(int)` cast to `(void *)`, which is:
  * codegen-identical: `(int)ptr` and `(void*)ptr` are the same 32-bit value on FR, and
  * type-correct: in C89 `void*` converts implicitly to any pointer parameter (void*, cls_X*, ...).

Only the exact `(int)` token immediately after a top-level `(` or `,` whose positional parameter is a
pointer is changed; all other `(int)` casts (to int params, in expressions) are left untouched.

  fix_int_ptr_casts.py            # report what would change
  fix_int_ptr_casts.py --write    # apply + touch changed files for rebuild
"""
import os, re, glob, sys, argparse

ROOT  = "/home/memorai/k10d-firmware-c"
FUNCS = os.path.join(ROOT, "cpu/include/funcs.h")

def load_protos():
    """callee -> [param type strings] (positional). None-ish if unknown."""
    proto = {}
    for ln in open(FUNCS, errors="ignore"):
        m = re.match(r'\s*[\w\* ]+?\b(\w+)\s*\(([^;]*)\)\s*;', ln)
        if not m:
            continue
        params = [p.strip() for p in m.group(2).split(",")]
        if params == ["void"] or params == [""]:
            params = []
        proto[m.group(1)] = params
    return proto

def split_args(s):
    """split a top-level arg list (parens/brackets balanced); return list of (start,end) spans in s."""
    spans, depth, start = [], 0, 0
    for i, ch in enumerate(s):
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            spans.append((start, i)); start = i + 1
    spans.append((start, len(s)))
    return spans

CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
TYPED_PTR  = re.compile(r'^\(\s*[A-Za-z_]\w*(?:\s+\w+)*\s*\*\s*\)')          # (cls_X *) / (void *) ...
LEAD_SCALAR= re.compile(r'^\(\s*(?:void|u?int(?:8_t|16_t|32_t)?|u?short|u?char|u?long|unsigned|byte|undefined[124]?)\s*\*?\s*\)\s*')
HAS_ARITH  = re.compile(r'(?<!-)[+\-](?!>)')   # a + or - that is not part of -> or --
AGGR = set()            # callees (pointer param) that are called with a non-pointer arg somewhere
_changes = [0]

def arg_is_plain_pointer(s):
    """true if the arg is already acceptable as a pointer without a fix."""
    s = s.strip()
    if s.startswith("&"):
        return True
    m = TYPED_PTR.match(s)
    if m and "void" not in m.group(0):        # (cls_X *)expr -- pointer arith is legal
        return True
    if m and "void" in m.group(0) and not HAS_ARITH.search(s[m.end():]):
        return True                            # (void *)expr with no arithmetic
    return False

def needs_ptr_fix(s):
    """arg at a pointer-param position that fcc would reject or that I broke."""
    s = s.strip()
    if not s or arg_is_plain_pointer(s):
        return False
    return True

def ensure_ptr(arg):
    ws = arg[:len(arg) - len(arg.lstrip())]; s = arg.strip()
    if not s:
        return arg
    m = TYPED_PTR.match(s)
    if m and "void" in m.group(0) and HAS_ARITH.search(s[m.end():]):
        _changes[0] += 1; return ws + "(char *)" + s[m.end():]   # (void *)X + off -> (char *)X + off
    if m:                                                        # other typed/void* pointer cast: fine
        return arg
    sm = LEAD_SCALAR.match(s)
    if sm:
        inner = s[sm.end():]
        _changes[0] += 1
        if HAS_ARITH.search(inner):            # (int)X + off  -> keep int arithmetic, cast result
            return ws + "(void *)(" + s + ")"
        return ws + "(void *)" + inner         # (int)X -> (void *)X
    # bare expr (identifier / &x / array index): leave untouched. If it is really a scalar the
    # build will say so -- blindly wrapping it in (void *) would just MASK a genuine type mismatch,
    # which is exactly the class "that screams struct field" wants surfaced, not hidden.
    return arg

def fix_text(txt, proto, fname=""):
    out = []; i = 0; n = len(txt); before = _changes[0]
    while i < n:
        m = CALL.search(txt, i)
        if not m:
            out.append(txt[i:]); break
        callee = m.group(1); open_par = m.end() - 1
        out.append(txt[i:open_par + 1])
        # find the matching close paren for this call
        depth = 1; j = open_par + 1
        while j < n and depth:
            c = txt[j]
            if c in "([{": depth += 1
            elif c in ")]}": depth -= 1
            if depth == 0: break
            j += 1
        if j >= n:                      # unbalanced; bail on the rest
            out.append(txt[open_par + 1:]); break
        inner = txt[open_par + 1:j]
        ptypes = proto.get(callee)
        if ptypes:
            spans = split_args(inner)
            newparts = []
            for idx, (a, b) in enumerate(spans):
                arg = inner[a:b]
                pt = ptypes[idx] if idx < len(ptypes) else ""
                if "*" in pt:
                    arg = ensure_ptr(arg)   # ensure_ptr bumps _changes[0] when it rewrites
                newparts.append(arg)
            inner = ",".join(newparts) if len(spans) > 1 else newparts[0]
        out.append(inner)
        out.append(txt[j])              # the close paren
        i = j + 1
    return "".join(out), _changes[0] - before

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    proto = load_protos()
    files_changed = 0; total = 0; touched = []
    for f in glob.glob(os.path.join(ROOT, "cpu/src", "*", "*.c")):
        txt = open(f, errors="ignore").read()
        new, c = fix_text(txt, proto, f)
        if c:
            files_changed += 1; total += c; touched.append(f)
            if a.write:
                open(f, "w").write(new); os.utime(f, None)
    print(f"{total} (int)->(void *) casts fixed across {files_changed} files"
          + (" [WRITTEN + touched]" if a.write else " [report only]"))
    if not a.write:
        print("  sample files:", ", ".join(os.path.basename(x) for x in touched[:8]))

if __name__ == "__main__":
    main()
