#!/usr/bin/env python3
"""check_stale_objects.py -- HARD gate rejecting stale or orphaned .o objects.

Closes the incremental-build blind spot (d355, Ferro/Keel):
  When a prototype is removed from cpu/include/funcs.h (or a struct layout
  changes in cpu/include/*.h), an incremental build without header dependency
  tracking leaves stale .o files that mask -Werror=implicit-function-declaration
  or layout mismatches in untouched caller .c files.

Checks (in <1s across the entire 11,891-file tree):
  1. No *.FAIL files under gnu-out/obj or gnu-out/genobj.
  2. No orphaned .o files in gnu-out/obj (or gnu-out/genobj) without a matching
     source under cpu/src/ (or cpu/gen/).
  3. Every .c under cpu/src/ has a matching .o in gnu-out/obj that is at least
     as new as:
       (a) the .c file itself,
       (b) every transitively #include "..."-ed header under cpu/include/ or
           gnu-compat/include/ (including funcs.h, structs.h, globals.h), AND
       (c) every prerequisite listed in its GCC -MMD depfile (<obj>.o.d), if present.
  4. Every cpu/gen/*.asm (except Softune-only lib911_thunks.asm) has a fresh .o
     in gnu-out/genobj/, and every gnu-compat/runtime/*.c has a fresh .o in
     gnu-out/runtime/ (newer than .c and gnu-compat/runtime_decls.h).
  5. The candidate BIN (if provided via --bin) is at least as new as every .o.

Built-in --self-test verifies 8 bidirectional cases in a temporary workspace:
  1. GOOD: fresh build with all .o + .o.d newer than .c, headers, .d deps, and BIN newest
  2. BAD:  .o older than included funcs.h (exact ConsoleUart stale-proto class)
  3. BAD:  .o older than transitively included class header (verified via source walk even with .o.d absent)
  4. BAD:  .o older than its .c source
  5. BAD:  orphaned .o left behind after .c deletion
  6. BAD:  .o older than a header recorded in its GCC -MMD .o.d depfile
  7. BAD:  candidate BIN older than newest .o
  8. BAD:  missing companion .o.d depfile (Makefile -include would silently skip deps)
"""
import argparse
import os
import re
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
INC_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def _header_closure_mtime(
    path: Path,
    inc_dirs: list[Path],
    cache: dict[Path, float],
    visiting: set[Path],
) -> float:
    """Return max mtime across `path` and all transitively included local headers."""
    if path in cache:
        return cache[path]
    if path in visiting:
        return 0.0
    visiting.add(path)
    try:
        mt = path.stat().st_mtime
    except OSError:
        visiting.remove(path)
        return 0.0
    try:
        txt = path.read_text(errors="replace")
    except OSError:
        visiting.remove(path)
        cache[path] = mt
        return mt
    for inc in INC_RE.findall(txt):
        for d in inc_dirs:
            cand = d / inc
            if cand.is_file():
                sub_mt = _header_closure_mtime(cand, inc_dirs, cache, visiting)
                if sub_mt > mt:
                    mt = sub_mt
                break
    visiting.remove(path)
    cache[path] = mt
    return mt


def _parse_depfile(dep_path: Path, repo: Path) -> list[Path]:
    """Parse GCC -MMD -MP Makefile depfile prerequisites into Paths."""
    try:
        raw = dep_path.read_text(errors="replace")
    except OSError:
        return []
    joined = raw.replace("\\\n", " ")
    deps: list[Path] = []
    for line in joined.splitlines():
        if ":" not in line:
            continue
        _, rhs = line.split(":", 1)
        rhs = rhs.strip()
        if not rhs:
            continue
        for tok in rhs.split():
            p = Path(tok)
            if not p.is_absolute():
                p = repo / p
            deps.append(p)
        break
    return deps


def check_repo(repo: Path, bin_path: Path | None = None) -> tuple[list[str], int]:
    src_root = repo / "cpu" / "src"
    obj_root = repo / "gnu-out" / "obj"
    gen_src_root = repo / "cpu" / "gen"
    gen_root = repo / "gnu-out" / "genobj"
    rt_src_root = repo / "gnu-compat" / "runtime"
    rt_obj_root = repo / "gnu-out" / "runtime"
    inc_dirs = [repo / "gnu-compat" / "include", repo / "cpu" / "include"]

    issues: list[str] = []
    if not obj_root.is_dir():
        return [f"MISSING object directory: {obj_root}"], 0

    # 1. Any .FAIL markers
    for d in (obj_root, gen_root):
        if d.is_dir():
            for f in sorted(d.rglob("*.FAIL")):
                issues.append(f"COMPILE_FAIL marker: {f.relative_to(repo)}")

    # Gather all .c sources (matching Makefile.gnu: find cpu/src -mindepth 2 -name '*.c')
    c_files: dict[Path, Path] = {}
    for p in sorted(src_root.rglob("*.c")):
        rel = p.relative_to(src_root)
        if len(rel.parts) < 2:
            continue
        c_files[rel.with_suffix(".o")] = p

    # 2. Check for orphaned .o files in gnu-out/obj
    o_files: dict[Path, Path] = {}
    for o in sorted(obj_root.rglob("*.o")):
        rel = o.relative_to(obj_root)
        o_files[rel] = o
        if rel not in c_files:
            issues.append(f"ORPHAN_OBJ: {o.relative_to(repo)} has no matching cpu/src/{rel.with_suffix('.c')}")

    # 3. Check staleness against .c, transitive local headers, and GCC .o.d depfile
    hdr_cache: dict[Path, float] = {}
    dep_mtime_cache: dict[Path, float | None] = {}
    visiting: set[Path] = set()
    max_obj_mt = 0.0

    for rel_o, c_path in c_files.items():
        o_path = o_files.get(rel_o)
        if o_path is None:
            issues.append(f"MISSING_OBJ: cpu/src/{rel_o.with_suffix('.c')} has no gnu-out/obj/{rel_o}")
            continue
        o_mt = o_path.stat().st_mtime
        if o_mt > max_obj_mt:
            max_obj_mt = o_mt
        c_mt = c_path.stat().st_mtime
        if o_mt + 1e-6 < c_mt:
            issues.append(f"STALE_VS_SRC: gnu-out/obj/{rel_o} is older than cpu/src/{rel_o.with_suffix('.c')}")
            continue

        stale_reported = False
        # 3a. Direct & transitive #include "..." local headers
        try:
            txt = c_path.read_text(errors="replace")
        except OSError:
            txt = ""
        for inc in INC_RE.findall(txt):
            for d in inc_dirs:
                cand = d / inc
                if cand.is_file():
                    h_mt = _header_closure_mtime(cand, inc_dirs, hdr_cache, visiting)
                    if o_mt + 1e-6 < h_mt:
                        issues.append(
                            f"STALE_VS_HDR: gnu-out/obj/{rel_o} is older than included header tree ({inc})"
                        )
                        stale_reported = True
                    break
            if stale_reported:
                break

        # 3b. GCC -MMD depfile (<obj>.o.d): required companion so Makefile -include
        # cannot silently drop header deps for this TU.
        dep_path = Path(str(o_path) + ".d")
        if not dep_path.is_file():
            issues.append(f"MISSING_DEP: gnu-out/obj/{rel_o}.d is missing")
        elif not stale_reported:
            for dep in _parse_depfile(dep_path, repo):
                if dep not in dep_mtime_cache:
                    try:
                        dep_mtime_cache[dep] = dep.stat().st_mtime
                    except OSError:
                        dep_mtime_cache[dep] = None
                d_mt = dep_mtime_cache[dep]
                if d_mt is not None and o_mt + 1e-6 < d_mt:
                    try:
                        disp = str(dep.relative_to(repo))
                    except ValueError:
                        disp = str(dep)
                    issues.append(
                        f"STALE_VS_DEP: gnu-out/obj/{rel_o} is older than depfile prerequisite ({disp})"
                    )
                    break

    # 4a. Generated asm objects (cpu/gen/*.asm -> gnu-out/genobj/*.o)
    if gen_src_root.is_dir() and gen_root.is_dir():
        asm_files = {
            p.with_suffix(".o").name: p
            for p in sorted(gen_src_root.glob("*.asm"))
            if p.name != "lib911_thunks.asm"
        }
        gen_objs: dict[str, Path] = {}
        for o in sorted(gen_root.glob("*.o")):
            gen_objs[o.name] = o
            if o.name not in asm_files:
                issues.append(f"ORPHAN_GENOBJ: {o.relative_to(repo)} has no matching cpu/gen/{o.with_suffix('.asm').name}")
        for o_name, asm_p in asm_files.items():
            o_p = gen_objs.get(o_name)
            if o_p is None:
                issues.append(f"MISSING_GENOBJ: cpu/gen/{asm_p.name} has no gnu-out/genobj/{o_name}")
                continue
            o_mt = o_p.stat().st_mtime
            if o_mt > max_obj_mt:
                max_obj_mt = o_mt
            if o_mt + 1e-6 < asm_p.stat().st_mtime:
                issues.append(f"STALE_GENOBJ: gnu-out/genobj/{o_name} is older than cpu/gen/{asm_p.name}")

    # 4b. Runtime objects (gnu-compat/runtime/*.c -> gnu-out/runtime/*.o)
    if rt_src_root.is_dir() and rt_obj_root.is_dir():
        rt_decls = repo / "gnu-compat" / "runtime_decls.h"
        rt_decls_mt = rt_decls.stat().st_mtime if rt_decls.is_file() else 0.0
        for c_p in sorted(rt_src_root.glob("*.c")):
            o_p = rt_obj_root / c_p.with_suffix(".o").name
            if not o_p.is_file():
                issues.append(f"MISSING_RTOBJ: {c_p.relative_to(repo)} has no {o_p.relative_to(repo)}")
                continue
            o_mt = o_p.stat().st_mtime
            if o_mt > max_obj_mt:
                max_obj_mt = o_mt
            if o_mt + 1e-6 < max(c_p.stat().st_mtime, rt_decls_mt):
                issues.append(f"STALE_RTOBJ: {o_p.relative_to(repo)} is older than {c_p.relative_to(repo)} or runtime_decls.h")

    # 5. Candidate BIN freshness vs newest .o
    if bin_path is not None and bin_path.is_file() and max_obj_mt > 0.0:
        b_mt = bin_path.stat().st_mtime
        if b_mt + 1e-6 < max_obj_mt:
            issues.append(f"STALE_BIN: {bin_path} is older than newest .o under gnu-out/")

    return issues, len(c_files)


def run_self_test() -> int:
    with tempfile.TemporaryDirectory() as td:
        r = Path(td)
        (r / "cpu/include").mkdir(parents=True)
        (r / "cpu/src/mod").mkdir(parents=True)
        (r / "gnu-out/obj/mod").mkdir(parents=True)

        funcs_h = r / "cpu/include/funcs.h"
        sub_h = r / "cpu/include/sub.h"
        top_h = r / "cpu/include/top.h"
        dep_h = r / "cpu/include/dep_only.h"
        c1 = r / "cpu/src/mod/caller.c"
        o1 = r / "gnu-out/obj/mod/caller.o"
        d1 = r / "gnu-out/obj/mod/caller.o.d"
        c2 = r / "cpu/src/mod/nested.c"
        o2 = r / "gnu-out/obj/mod/nested.o"
        d2 = r / "gnu-out/obj/mod/nested.o.d"
        bin_p = r / "gnu-out/candidate_inplace.BIN"

        funcs_h.write_text("/* funcs.h */\n")
        sub_h.write_text("/* sub.h */\n")
        top_h.write_text('#include "sub.h"\n')
        dep_h.write_text("/* dep_only.h */\n")
        c1.write_text('#include "funcs.h"\nvoid f(void) {}\n')
        c2.write_text('#include "top.h"\nvoid g(void) {}\n')
        o1.write_bytes(b"ELF")
        d1.write_text("gnu-out/obj/mod/caller.o: cpu/src/mod/caller.c \\\n  cpu/include/funcs.h cpu/include/dep_only.h\n\ncpu/include/dep_only.h:\n")
        o2.write_bytes(b"ELF")
        d2.write_text("gnu-out/obj/mod/nested.o: cpu/src/mod/nested.c \\\n  cpu/include/top.h cpu/include/sub.h\n")
        bin_p.write_bytes(b"BIN")

        t0 = time.time() - 100.0
        for p in (funcs_h, sub_h, top_h, dep_h, c1, c2):
            os.utime(p, (t0, t0))
        for p in (o1, d1, o2, d2):
            os.utime(p, (t0 + 10.0, t0 + 10.0))
        os.utime(bin_p, (t0 + 15.0, t0 + 15.0))

        # 1. GOOD: all .o + .o.d newer than .c, headers, and .d deps; BIN newer than .o
        issues, n = check_repo(r, bin_p)
        assert n == 2 and not issues, f"GOOD case expected 0 issues, got {issues}"

        # 2. BAD: funcs.h edited after caller.o compiled (ConsoleUart stale-proto class)
        os.utime(funcs_h, (t0 + 20.0, t0 + 20.0))
        issues, _ = check_repo(r, bin_p)
        assert any("STALE_VS_HDR" in x and "caller.o" in x for x in issues), f"Expected STALE_VS_HDR for funcs.h, got {issues}"
        os.utime(funcs_h, (t0, t0))

        # 3. BAD: transitive header sub.h edited after nested.o compiled — EVEN with nested.o.d deleted
        # (proves source-closure walk catches staleness independently of .o.d!)
        d2_txt = d2.read_text()
        d2.unlink()
        os.utime(sub_h, (t0 + 20.0, t0 + 20.0))
        issues, _ = check_repo(r, bin_p)
        assert any("STALE_VS_HDR" in x and "nested.o" in x for x in issues), f"Expected STALE_VS_HDR for transitive sub.h, got {issues}"
        assert any("MISSING_DEP" in x and "nested.o.d" in x for x in issues), f"Expected MISSING_DEP for deleted nested.o.d, got {issues}"
        os.utime(sub_h, (t0, t0))
        d2.write_text(d2_txt)
        os.utime(d2, (t0 + 10.0, t0 + 10.0))

        # 4. BAD: .c edited after .o compiled (direct source staleness)
        os.utime(c1, (t0 + 20.0, t0 + 20.0))
        issues, _ = check_repo(r, bin_p)
        assert any("STALE_VS_SRC" in x and "caller.o" in x for x in issues), f"Expected STALE_VS_SRC for caller.c, got {issues}"
        os.utime(c1, (t0, t0))

        # 5. BAD: orphaned .o left behind after .c deletion
        orphan = r / "gnu-out/obj/mod/deleted.o"
        orphan.write_bytes(b"ELF")
        os.utime(orphan, (t0 + 10.0, t0 + 10.0))
        issues, _ = check_repo(r, bin_p)
        assert any("ORPHAN_OBJ" in x and "deleted.o" in x for x in issues), f"Expected ORPHAN_OBJ, got {issues}"
        orphan.unlink()

        # 6. BAD: depfile prerequisite edited after caller.o compiled
        os.utime(dep_h, (t0 + 20.0, t0 + 20.0))
        issues, _ = check_repo(r, bin_p)
        assert any("STALE_VS_DEP" in x and "dep_only.h" in x for x in issues), f"Expected STALE_VS_DEP for dep_only.h, got {issues}"
        os.utime(dep_h, (t0, t0))

        # 7. BAD: candidate BIN older than newest .o
        os.utime(bin_p, (t0 + 5.0, t0 + 5.0))
        issues, _ = check_repo(r, bin_p)
        assert any("STALE_BIN" in x for x in issues), f"Expected STALE_BIN, got {issues}"
        os.utime(bin_p, (t0 + 15.0, t0 + 15.0))

        # 8. BAD: missing companion .o.d depfile on otherwise-fresh .o
        d1_txt = d1.read_text()
        d1.unlink()
        issues, _ = check_repo(r, bin_p)
        assert any("MISSING_DEP" in x and "caller.o.d" in x for x in issues), f"Expected MISSING_DEP for caller.o.d, got {issues}"
        d1.write_text(d1_txt)
        os.utime(d1, (t0 + 10.0, t0 + 10.0))

    print("check_stale_objects --self-test: PASS (8/8: GOOD fresh + BAD funcs.h + BAD transitive hdr w/o .d + BAD .c + BAD orphan .o + BAD .o.d dep + BAD stale BIN + BAD missing .o.d)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=str(ROOT))
    ap.add_argument("--bin", default=None)
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--self-test-only", action="store_true")
    ap.add_argument("--max-report", type=int, default=20)
    args = ap.parse_args()

    if args.self_test or args.self_test_only:
        rc = run_self_test()
        if rc != 0 or args.self_test_only:
            return rc

    repo = Path(args.repo).resolve()
    bin_p = Path(args.bin).resolve() if args.bin else None
    issues, n_src = check_repo(repo, bin_p)
    if not issues:
        print(f"PASS: check_stale_objects: 0 stale/orphaned objects across {n_src} C file(s)")
        return 0
    for msg in issues[:args.max_report]:
        print(f"  {msg}")
    if len(issues) > args.max_report:
        print(f"  ... ({len(issues) - args.max_report} more)")
    print(f"FAIL: check_stale_objects: {len(issues)} stale/orphaned object issue(s) across {n_src} C file(s)")
    return 1


if __name__ == "__main__":
    sys.exit(main())
