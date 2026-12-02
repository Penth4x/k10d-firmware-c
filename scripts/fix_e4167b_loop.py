#!/usr/bin/env python3
"""fix_e4167b_loop.py -- compiler-DRIVEN repair of E4167B (scalar passed at a pointer parameter).

Precise where cast_scalar_ptr_args.py was not: it touches ONLY the exact call lines fcc rejects,
casting the scalar arg(s) sitting at a pointer parameter to that parameter's exact type
(codegen-identical, C89-valid). Iterates: fcc stops at the first error per file, so each pass
reveals the next one; it re-checks only files that failed the previous pass.

  fix_e4167b_loop.py            # report sites it WOULD cast (one pass)
  fix_e4167b_loop.py --write    # apply, loop to convergence, touch changed files
"""
import os, re, subprocess, glob, argparse

ROOT    = "/home/memorai/k10d-firmware-c"
SOFTUNE = os.environ.get("SOFTUNE", "/home/memorai/k10d-re/softune")
FUNCS   = os.path.join(ROOT, "cpu/include/funcs.h")
INC     = "-I Z:" + os.path.join(ROOT, "cpu", "include").replace("/", "\\")

def load_protos():
    proto = {}
    for ln in open(FUNCS, errors="ignore"):
        m = re.match(r'\s*[\w\* ]+?\b(\w+)\s*\(([^;]*)\)\s*;', ln)
        if not m: continue
        raw = [p.strip() for p in m.group(2).split(",")]
        if raw == ["void"] or raw == [""]: raw = []
        types = []
        for p in raw:
            t = (p[:p.rfind('*')+1]).strip() if '*' in p else ''
            types.append(t)
        proto[m.group(1)] = types
    return proto

def wpath(p): return "Z:" + p.replace("/", "\\")

def _run_fcc(f):
    env = dict(os.environ, DISPLAY=os.environ.get("DISPLAY", ":0"))
    try:
        r = subprocess.run(
            ["wine", f"{SOFTUNE}/BIN/fcc911s.exe", "-S", "-O1", "-KSIZE", "-B",
             "-cpu", "MB91F128", "-I", INC.split(None,1)[1], "-o", "Z:\\tmp\\e4167b.asm", wpath(f)],
            capture_output=True, text=True, timeout=120, env=env)
        return r.stdout + "\n" + r.stderr
    except Exception as e:
        return f"__EXC__ {e}"

def err_lines(f):
    out = _run_fcc(f)
    return sorted(set(int(m.group(1)) for m in re.finditer(r'\((\d+)\)\s*E4167B', out)))

CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
# A leading POINTER cast — (cls_X *), (void *) — means the arg is already a pointer: skip it.
# A leading SCALAR cast — (int)X, (uint32_t)X — is a Ghidra artifact that STILL needs fixing at a
# pointer param, so it must NOT be treated as "already handled". Only pointer casts are skipped.
PTR_CAST = re.compile(r'^\(\s*[A-Za-z_][\w ]*\*\s*\)')

def split_args(s):
    spans, depth, start = [], 0, 0
    for i, ch in enumerate(s):
        if ch in "([{": depth += 1
        elif ch in ")]}": depth -= 1
        elif ch == "," and depth == 0:
            spans.append((start, i)); start = i + 1
    spans.append((start, len(s)))
    return spans

def scalar(arg):
    s = arg.strip()
    if not s or s.startswith("&") or PTR_CAST.match(s): return False
    if re.fullmatch(r'0|0x0|NULL', s): return False
    return True

def fix_line(line, proto):
    """cast scalar args at pointer params on this single source line; return (newline, nfix)."""
    out = []; i = 0; n = len(line); nfix = 0
    while i < n:
        m = CALL.search(line, i)
        if not m: out.append(line[i:]); break
        callee = m.group(1); op = m.end() - 1
        out.append(line[i:op+1])
        depth = 1; j = op + 1
        while j < n and depth:
            c = line[j]
            if c in "([{": depth += 1
            elif c in ")]}": depth -= 1
            if depth == 0: break
            j += 1
        if j >= n: out.append(line[op+1:]); break
        inner = line[op+1:j]; ptypes = proto.get(callee)
        if ptypes:
            spans = split_args(inner); parts = []
            for idx, (a, b) in enumerate(spans):
                arg = inner[a:b]; pt = ptypes[idx] if idx < len(ptypes) else ""
                if pt.endswith("*") and scalar(arg):
                    ws = arg[:len(arg)-len(arg.lstrip())]
                    arg = f"{ws}({pt}){arg.strip()}"; nfix += 1
                parts.append(arg)
            inner = ",".join(parts) if len(spans) > 1 else (parts[0] if parts else inner)
        out.append(inner); out.append(line[j]); i = j + 1
    return "".join(out), nfix

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--write", action="store_true")
    ap.add_argument("--files", nargs="*", help="limit to these .c (default: all)")
    a = ap.parse_args()
    proto = load_protos()
    pool = a.files or glob.glob(os.path.join(ROOT, "cpu/src", "*", "*.c"))
    total = 0; passes = 0
    frontier = pool
    while True:
        passes += 1
        failing = []
        for f in frontier:
            lines = err_lines(f)
            if not lines: continue
            txt = open(f, errors="ignore").read().split("\n")
            changed = False
            for ln in lines:
                if 1 <= ln <= len(txt):
                    new, nf = fix_line(txt[ln-1], proto)
                    if nf:
                        print(f"[p{passes}] {os.path.relpath(f,ROOT)}:{ln}  +{nf}")
                        if a.write: txt[ln-1] = new; total += nf; changed = True
            if a.write and changed:
                open(f, "w").write("\n".join(txt)); os.utime(f, None)
                failing.append(f)       # re-check next pass for a second error
        if not a.write:
            print("[report only -- no changes applied]"); break
        if not failing:
            print(f"converged after {passes} pass(es); {total} casts"); break
        frontier = failing
        if passes > 8:
            print(f"STOP at {passes} passes; remaining: {len(failing)}"); break

if __name__ == "__main__":
    main()
