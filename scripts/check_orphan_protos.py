#!/usr/bin/env python3
"""check_orphan_protos.py -- HARD gate: no orphaned / duplicated prototypes in funcs.h.

A consolidation moves / renames functions. Two failure modes leave a stale prototype
in the shared cpu/include/funcs.h and slip EVERY other gate (a dangling declaration
compiles cleanly):

  1. ORPHAN   -- a function that a commit RENAMED or MOVED-AWAY leaves its OLD-name
                 prototype behind in funcs.h (old .c deleted / name changed, callers
                 updated) -> declared, never defined, never called (e.g. AsicIrqRegs
                 ae2dfdceb: 12 dangling old-name protos).
  2. DUPLICATE-- a kept-name function's prototype stays in funcs.h AND is also declared
                 in its per-class module header (e.g. the ConsoleUart leftover class).

Whole-tree "every funcs.h proto must have a defined symbol" does NOT work here: this is
a PACKED OVERLAY recompile, so funcs.h legitimately declares stock-ROM functions that
have no .o/ELF symbol (resolved to stock addresses at the final overlay link). That
over-fires ~659x on legit stock forward-decls. The viable, overlay-immune signal is
DIFF-BASED:

  Rule 1 (orphan): removed_defs = C_defs(touched .c @ base) - C_defs(touched .c @ head).
                   FAIL if any removed name is still declared in funcs.h @ head.
    - Phase A verbatim move (old .c deleted + new .c with SAME names): removed empty -> 0 FP
    - one-pass rename (old names gone, new names added):     removed = old names -> CAUGHT
    - Phase B in-place rename (file modified, 0 deletes):    removed = old names -> CAUGHT
    - stock-ROM forward-decls (never touched):               not in removed -> 0 FP
  Rule 2 (duplicate): any funcs.h proto also declared in a per-class module header
                   (cpu/include/*.h minus the shared headers) -> FAIL.

Run:  python3 scripts/check_orphan_protos.py --repo <dir> --base HEAD~1 --head HEAD
      python3 scripts/check_orphan_protos.py --self-test
"""
import argparse
import os
import re
import subprocess
import sys

_SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if _SCRIPT_DIR not in sys.path:
    sys.path.insert(0, _SCRIPT_DIR)
import k10d_headers as kh  # noqa: E402  (canonical @k10d / C-def parser)

FUNCS_H = "cpu/include/funcs.h"
# shared / non-per-class headers that are NOT consolidation targets
SHARED_HEADERS = {
    "funcs.h", "globals.h", "structs.h", "frv_intrinsics.h",
    "syscall_traps.h", "runtime_decls.h",
}

_BLOCK_COMMENT = re.compile(r"/\*.*?\*/", re.DOTALL)
_LINE_COMMENT = re.compile(r"//[^\n]*")
_FN_NAME = re.compile(r"([A-Za-z_]\w*)\s*\(")


# ---------------------------------------------------------------- pure helpers

def defs_from_text(text: str) -> set:
    """C function-definition names in a .c file's text, via @k10d slices + k10d_headers.

    Returns the ACTUAL defined name per @k10d slice (rename-robust: extract_c_def_name
    reads the real declarator, not the @k10d header name)."""
    names = set()
    matches = list(kh.C_DECL_HDR.finditer(text))
    for i, m in enumerate(matches):
        start = m.start()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(text)
        nm = kh.extract_c_def_name(text[start:end], m.group(1))
        if nm:
            names.add(nm)
    return names


def parse_prototype_names(text: str) -> set:
    """Top-level C function-prototype names from a header's text (multi-line aware;
    skips preprocessor directives, typedefs, static inline, definitions with bodies)."""
    text = _LINE_COMMENT.sub("", _BLOCK_COMMENT.sub("", text))
    kept = [ln for ln in text.splitlines() if not ln.lstrip().startswith("#")]
    names = set()
    for stmt in "\n".join(kept).split(";"):
        s = stmt.strip()
        if not s or "(" not in s or "{" in s:
            continue
        if re.match(r"(typedef|static|extern\s+inline)\b", s):
            continue
        m = _FN_NAME.search(s)
        if m and s[: m.start()].strip():
            names.add(m.group(1))
    return names


def orphans_from_diff(base_defs: set, head_defs: set, funcs_protos: set) -> list:
    """Names whose definition was removed (base - head) but still declared in funcs.h."""
    removed = base_defs - head_defs
    return sorted(removed & funcs_protos)


def find_duplicates(funcs_protos: set, header_protos: dict) -> list:
    """funcs.h names also declared in a module header. header_protos: name -> [files]."""
    return [(n, header_protos[n]) for n in sorted(funcs_protos) if n in header_protos]


# ---------------------------------------------------------------- git plumbing

def _git_show(repo: str, ref: str, path: str) -> str:
    r = subprocess.run(["git", "-C", repo, "show", f"{ref}:{path}"],
                       capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else ""


def _touched_c_files(repo: str, base: str, head: str) -> list:
    r = subprocess.run(
        ["git", "-C", repo, "diff", "--name-only", base, head, "--", "cpu/src"],
        capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(f"ERROR: git diff {base}..{head} failed: {r.stderr[:200]}\n")
        sys.exit(2)
    return [f for f in r.stdout.splitlines() if f.endswith(".c")]


def _module_header_protos(repo: str, head: str) -> dict:
    r = subprocess.run(["git", "-C", repo, "ls-tree", "-r", "--name-only", head, "cpu/include"],
                       capture_output=True, text=True)
    name_to_files = {}
    for path in r.stdout.splitlines():
        base = os.path.basename(path)
        if not base.endswith(".h") or base in SHARED_HEADERS:
            continue
        for nm in parse_prototype_names(_git_show(repo, head, path)):
            name_to_files.setdefault(nm, []).append(base)
    return name_to_files


def run_check(repo: str, base: str, head: str, max_report: int = 40) -> int:
    touched = _touched_c_files(repo, base, head)
    base_defs, head_defs = set(), set()
    for f in touched:
        base_defs |= defs_from_text(_git_show(repo, base, f))
        head_defs |= defs_from_text(_git_show(repo, head, f))
    funcs_protos = parse_prototype_names(_git_show(repo, head, FUNCS_H))
    orphans = orphans_from_diff(base_defs, head_defs, funcs_protos)
    dups = find_duplicates(funcs_protos, _module_header_protos(repo, head))

    rc = 0
    if orphans:
        rc = 1
        print(f"ORPHAN prototypes in {FUNCS_H} (definition removed {base}->{head}, "
              f"proto left behind): {len(orphans)}")
        for n in orphans[:max_report]:
            print(f"  ORPHAN: {n}")
        if len(orphans) > max_report:
            print(f"  ... ({len(orphans) - max_report} more)")
    if dups:
        rc = 1
        print(f"DUPLICATE prototypes in {FUNCS_H} also declared in a module header: {len(dups)}")
        for n, files in dups[:max_report]:
            print(f"  DUPLICATE: {n}  (also in {', '.join(files)})")
        if len(dups) > max_report:
            print(f"  ... ({len(dups) - max_report} more)")
    if rc == 0:
        print(f"PASS: check_orphan_protos: 0 orphaned/duplicated prototypes "
              f"({len(touched)} touched .c, {len(base_defs - head_defs)} removed defs, "
              f"{len(funcs_protos)} funcs.h protos)")
    else:
        print(f"FAIL: check_orphan_protos: {len(orphans)} orphan + {len(dups)} duplicate "
              f"prototype issue(s) in {FUNCS_H}")
    return rc


def run_self_test() -> int:
    # defs_from_text: multi-func @k10d slices, rename-robust (actual declarator name)
    old_c = (
        "/* @k10d set_mmio_flag_bit15 @ 0x10452000\n * @end */\n"
        "void set_mmio_flag_bit15(uint32_t p, int q) { (void)p; (void)q; }\n"
        "/* @k10d read_4004_status @ 0x10452040\n * @end */\n"
        "uint32_t read_4004_status(uint32_t base) { return *(volatile uint32_t*)base; }\n"
    )
    # new_c keeps the ORIGINAL @k10d ROM names above the RENAMED defs, so
    # extract_c_def_name exercises the orig_name != declarator path and must
    # return the actual (renamed) declarator -- proving rename-robustness.
    new_c = (
        "/* @k10d set_mmio_flag_bit15 @ 0x10452000\n * @end */\n"
        "void asic_irq_4004_set_mask(uint32_t p, int q) { (void)p; (void)q; }\n"
        "/* @k10d read_4004_status @ 0x10452040\n * @end */\n"
        "uint32_t asic_irq_4004_get_status(uint32_t base) { return *(volatile uint32_t*)base; }\n"
    )
    old_defs = defs_from_text(old_c)
    new_defs = defs_from_text(new_c)
    assert old_defs == {"set_mmio_flag_bit15", "read_4004_status"}, f"old {old_defs}"
    assert new_defs == {"asic_irq_4004_set_mask", "asic_irq_4004_get_status"}, f"new {new_defs}"

    funcs_with_old = {"set_mmio_flag_bit15", "read_4004_status", "some_stock_fn"}
    funcs_clean = {"some_stock_fn"}

    # 1. BAD one-pass renamed orphan: old .c deleted (defs in base only) + new names;
    #    old names still in funcs.h -> caught.
    assert orphans_from_diff(old_defs, new_defs, funcs_with_old) == \
        ["read_4004_status", "set_mmio_flag_bit15"], "case1 one-pass orphan"

    # 2. BAD Phase B in-place rename: same file modified, old names -> new names,
    #    0 deletes; removed = old names, still in funcs.h -> caught (identical delta math).
    assert orphans_from_diff(old_defs, new_defs, {"set_mmio_flag_bit15"}) == \
        ["set_mmio_flag_bit15"], "case2 phase-B in-place orphan"

    # 3. BAD kept-name duplicate: proto in funcs.h AND module header.
    assert find_duplicates({"uart_init", "x"}, {"uart_init": ["console_uart.h"]}) == \
        [("uart_init", ["console_uart.h"])], "case3 duplicate"

    # 4. GOOD Phase A verbatim move: old .c deleted + new .c ADDED with SAME names;
    #    base_defs == head_defs (names re-added) -> removed empty -> 0 FP.
    assert orphans_from_diff(old_defs, old_defs, funcs_with_old) == [], "case4 verbatim move"

    # 5. GOOD clean: no removed names left in funcs.h, no duplicate.
    assert orphans_from_diff(old_defs, new_defs, funcs_clean) == [], "case5 clean orphan"
    assert find_duplicates({"some_stock_fn"}, {"uart_init": ["console_uart.h"]}) == [], \
        "case5 clean dup"

    print("check_orphan_protos --self-test: PASS (5/5: BAD one-pass orphan + "
          "BAD phase-B in-place orphan + BAD kept-name duplicate + GOOD verbatim move + "
          "GOOD clean; rename-robust multi-func defs_from_text)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=".")
    ap.add_argument("--base", default="HEAD~1")
    ap.add_argument("--head", default="HEAD")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--max-report", type=int, default=40)
    args = ap.parse_args()
    if args.self_test:
        rc = run_self_test()
        if rc != 0:
            return rc
        if subprocess.run(["git", "-C", args.repo, "rev-parse", args.base],
                          capture_output=True).returncode == 0:
            return run_check(args.repo, args.base, args.head, args.max_report)
        return 0
    return run_check(args.repo, args.base, args.head, args.max_report)


if __name__ == "__main__":
    sys.exit(main())
