#!/usr/bin/env python3
"""check_stack_arg_clobber.py -- HARD gate check for clobbered outgoing stack arguments.

Class 8 (found live in b1_raw_multishot_play Frame 19: Y-histogram drawn at y=128
instead of y=288):
  When `fix_in_stack_params.py` (or a manual outgoing-area rewrite) extracts a 5th/6th
  argument from a Ghidra outgoing-stack store like:
      *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
      tmp_c = (void *)0x7;
      arg_d = arg_c;
      ctor_ret = chain_two_helper_calls_10495d62(..., (short)((short)(intptr_t)arg_d));
  passing the RHS variable (`arg_d`) directly as a stack argument AFTER an intervening
  assignment (`arg_d = arg_c`) clobbered it silently forwards the wrong value!
  The safe form passes the stored slot `*(short *)((int)local_base + 2)` (or a saved
  temporary captured before the clobber).

This checker scans all C files in cpu/src/ for outgoing-stack-area stores
(`*(T *)((int)VAR + K) = EXPR;`) where an identifier read in EXPR is reassigned before
a subsequent function call that passes that same identifier as a >=5th (stack) argument.

Usage:
  python3 scripts/check_stack_arg_clobber.py [--self-test]
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CPU_SRC = os.path.join(ROOT, "cpu", "src")

TYPE_WORDS = {
    "int", "uint", "short", "ushort", "char", "uchar", "byte", "void", "long", "ulong",
    "signed", "unsigned", "const", "volatile", "bool", "float", "double",
    "intptr_t", "uintptr_t", "uint8_t", "uint16_t", "uint32_t", "int8_t", "int16_t", "int32_t",
}

STORE_RE = re.compile(
    r"\*\s*\([^)]+\*\s*\)\s*\(\s*\(int\)\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)\s*=\s*([^;]+);"
)
ASSIGN_RE = re.compile(r"^\s*(\w+)\s*=\s*([^=][^;]*);")
CALL_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\((.*)\)\s*;")


def split_top_args(arg_str):
    args = []
    depth = 0
    cur = []
    for ch in arg_str:
        if ch in "([":
            depth += 1
            cur.append(ch)
        elif ch in ")]":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        args.append("".join(cur).strip())
    return args


def check_source(src, rel):
    lines = src.splitlines()
    hits = []
    for i, line in enumerate(lines):
        m = STORE_RE.search(line)
        if not m:
            continue
        base_var, off_s, rhs = m.group(1), m.group(2), m.group(3).strip()
        # Only outgoing-area local pointer bases (skip param_* struct field writes)
        if base_var.startswith("param_"):
            continue
        idents = [
            x for x in re.findall(r"\b[A-Za-z_]\w*\b", rhs)
            if x not in TYPE_WORDS and x != base_var
        ]
        if not idents:
            continue
        reassigned = {}
        for j in range(i + 1, min(len(lines), i + 12)):
            lj = lines[j]
            s_lj = lj.strip()
            if s_lj in ("break;", "}", "return;") or s_lj.startswith(("return ", "case ", "default:")):
                break
            ma = ASSIGN_RE.match(lj)
            if ma and ma.group(1) in idents and "(" not in ma.group(2):
                reassigned[ma.group(1)] = (j + 1, s_lj)
                continue
            mc = CALL_RE.search(lj)
            if mc and mc.group(1) not in ("if", "while", "for", "switch"):
                if reassigned:
                    args = split_top_args(mc.group(2))
                    if len(args) >= 5:
                        stack_args = args[4:]
                        for rv, (rl, rtxt) in reassigned.items():
                            pat = re.compile(r"\b" + re.escape(rv) + r"\b")
                            for idx, a in enumerate(stack_args, start=5):
                                if pat.search(a) and base_var not in a:
                                    hits.append((
                                        rel, i + 1, rl, j + 1, mc.group(1),
                                        f"stack arg #{idx} uses `{rv}` clobbered at L{rl} (`{rtxt}`) after store at L{i+1}",
                                    ))
                break
    return hits


def run_self_test():
    bad_fixture = """
void * app_obj_factory(int *desc, void *type_tag, void *arg_c, void *arg_d) {
  int *local_base;
  int obj_fields[10];
  void *tmp_c;
  uint32_t ctor_ret;
  switch (obj_fields[6]) {
  case 0xb:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = chain_two_helper_calls_10495d62(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),(short)((short)(intptr_t)arg_d));
    break;
  case 0xc:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = chain_two_helper_calls_10495d8a(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),(short)((short)(intptr_t)arg_d));
    break;
  }
}
"""
    good_fixture = bad_fixture.replace(
        "(short)((short)(intptr_t)arg_d)",
        "*(short *)((int)local_base + 2)",
    )
    bad_hits = check_source(bad_fixture, "fixture_bad.c")
    good_hits = check_source(good_fixture, "fixture_good.c")
    ok = True
    if len(bad_hits) == 2:
        print(f"SELF-TEST PASS [app_obj_factory BAD]: fail=True ({len(bad_hits)} hit(s))")
    else:
        print(f"SELF-TEST FAIL [app_obj_factory BAD]: expected 2 hits, got {len(bad_hits)}")
        ok = False
    if len(good_hits) == 0:
        print("SELF-TEST PASS [app_obj_factory GOOD]: fail=False (0 hit(s))")
    else:
        print(f"SELF-TEST FAIL [app_obj_factory GOOD]: expected 0 hits, got {len(good_hits)}")
        ok = False
    return ok


def main():
    if "--self-test" in sys.argv:
        if not run_self_test():
            sys.exit(1)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(CPU_SRC)
    all_hits = []
    for p in files:
        rel = os.path.relpath(p, ROOT)
        src = open(p, errors="replace").read()
        all_hits.extend(check_source(src, rel))
    if all_hits:
        print(f"FAIL: {len(all_hits)} clobbered stack-arg site(s):")
        for rel, l_st, l_cl, l_call, callee, msg in all_hits:
            print(f"  {rel}:{l_call} ({callee}): {msg}")
        sys.exit(1)
    print(f"PASS: 0 clobbered outgoing stack-arg violations across {len(files)} files")


if __name__ == "__main__":
    main()
