#!/usr/bin/env python3
"""Airtight Phase-A landing helper for OG K10D master.

Enforces the Keel+Ferro master landing invariant:
  1. Cherry-picks <sha> cleanly (exact ';'-terminated declaration-level funcs.h
     merge if conflicted; caller #include resolution on modified files).
  2. Sweeps ALL cpu/src/**/*.c on master for ANY file referencing symbols in
     <new_hdr> without #include "<new_hdr>" (catches cross-branch newly
     consolidated files landed after <sha> branched).
  3. Sweeps <cfile> for ANY header added to cpu/include/ since merge-base whose
     symbols <cfile> references, adding the missing #include.
  4. Verifies fr30-elf-gcc -Werror=implicit-function-declaration on <cfile> and
     all swept files before committing.
  5. Commits with Andrew Thompson author (0 Co-authored-by trailers).
  6. Runs check_moved_codegen.py on the landed commit: any moved function whose call list changed, or any
     deleted-file function left unpaired, fails the landing (the commit is undone) unless that function is
     named in --reviewed-call-changes.  Then check_copy_loop_oob.py, check_orphan_protos.py,
     check_text_sources.py.
  7. Cleans orphaned .o / .o.d (and any .o missing its .o.d) under gnu-out/obj/,
     runs `make -f Makefile.gnu -j 6 inplace` on master, and verifies
     check_stale_objects.py (0 stale/orphaned objects).
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile


def parse_funcs_h_decls(text: str):
    """Split header text into chunks where each prototype is a single ';'-terminated decl."""
    lines = text.splitlines(keepends=True)
    chunks = []
    i = 0
    n = len(lines)
    while i < n:
        ln = lines[i]
        s = ln.strip()
        if not s or s.startswith("#") or s.startswith("//") or s.startswith("/*") or s.startswith("*"):
            chunks.append(("other", ln, None))
            i += 1
            continue
        buf = [ln]
        while ";" not in buf[-1] and i + 1 < n:
            i += 1
            buf.append(lines[i])
        decl = "".join(buf)
        clean_decl = re.sub(r"__attribute__\s*\(\([^)]*\)\)", "", decl)
        m = re.search(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", clean_decl)
        fn = m.group(1) if m else None
        chunks.append(("decl", decl, fn))
        i += 1
    return chunks


def insert_include(src: str, header_name: str) -> str:
    """Insert #include "<header_name>" after the last top-of-file #include."""
    inc_line = f'#include "{header_name}"\n'
    if inc_line in src or f'#include "{header_name}"' in src:
        return src
    lines = src.splitlines(keepends=True)
    last_inc = -1
    for i, ln in enumerate(lines):
        if re.match(r"^\s*#\s*include\s+", ln):
            last_inc = i
        elif i > 40 and last_inc >= 0:
            break
    if last_inc >= 0:
        lines.insert(last_inc + 1, inc_line)
        return "".join(lines)
    return inc_line + src


def clean_orphaned_objs(repo: str) -> tuple[int, int]:
    """Delete .o / .o.d under gnu-out/obj/ whose source .c no longer exists,
    and any .o whose companion .o.d is missing so make tracks header deps."""
    obj_root = os.path.join(repo, "gnu-out", "obj")
    if not os.path.isdir(obj_root):
        return 0, 0
    removed_orphan = 0
    removed_nodep = 0
    for rd, _, fns in os.walk(obj_root):
        fn_set = set(fns)
        for f in list(fns):
            full = os.path.join(rd, f)
            if f.endswith(".o.d"):
                rel_noext = os.path.relpath(full, obj_root)[:-4]
                if not os.path.exists(os.path.join(repo, "cpu", "src", rel_noext + ".c")):
                    os.unlink(full)
                    removed_orphan += 1
            elif f.endswith(".o"):
                rel_noext = os.path.relpath(full, obj_root)[:-2]
                if not os.path.exists(os.path.join(repo, "cpu", "src", rel_noext + ".c")):
                    os.unlink(full)
                    removed_orphan += 1
                elif (f + ".d") not in fn_set:
                    os.unlink(full)
                    removed_nodep += 1
    return removed_orphan, removed_nodep


def self_test():
    # 1. Multi-line decl parsing + __attribute__ decl parsing
    sample = (
        "#ifndef FOO_H\n"
        "int alpha(int a,\n"
        "          int b);\n"
        "__attribute__((noinline)) void *beta(void);\n"
        "#endif\n"
    )
    fns = [fn for k, _, fn in parse_funcs_h_decls(sample) if k == "decl"]
    assert fns == ["alpha", "beta"], f"parse_funcs_h_decls failed: {fns}"

    # 2. insert_include idempotency and placement
    src = '/* @k10d f @ 0x1 */\n#include "funcs.h"\nint f(void) { return 0; }\n'
    out = insert_include(src, "foo.h")
    assert '#include "funcs.h"\n#include "foo.h"\n' in out, out
    assert insert_include(out, "foo.h") == out

    # 3. clean_orphaned_objs preserves live .o + .o.d, deletes dead .o + .o.d,
    #    and deletes live .o missing its .o.d
    with tempfile.TemporaryDirectory() as td:
        os.makedirs(os.path.join(td, "cpu/src/mod"))
        os.makedirs(os.path.join(td, "gnu-out/obj/mod"))
        open(os.path.join(td, "cpu/src/mod/live.c"), "w").close()
        open(os.path.join(td, "cpu/src/mod/nodep.c"), "w").close()
        for name in ["live.o", "live.o.d", "dead.o", "dead.o.d", "nodep.o"]:
            open(os.path.join(td, "gnu-out/obj/mod", name), "w").close()
        rem_o, rem_n = clean_orphaned_objs(td)
        assert rem_o == 2 and rem_n == 1, f"unexpected counts: {rem_o}, {rem_n}"
        left = sorted(os.listdir(os.path.join(td, "gnu-out/obj/mod")))
        assert left == ["live.o", "live.o.d"], f"unexpected remaining objs: {left}"
    print("land_unit --self-test: PASS (3/3: decl parser, insert_include, .o/.o.d orphan cleanup)")


def run(cmd, cwd, check=True):
    return subprocess.run(cmd, cwd=cwd, text=True, capture_output=True, check=check)


def main():
    ap = argparse.ArgumentParser(description="Land a verified Phase-A unit onto master cleanly.")
    ap.add_argument("--self-test", action="store_true", help="Run built-in self-tests and exit")
    ap.add_argument("--repo", default="/home/memorai/k10d-firmware-c")
    ap.add_argument("--sha", help="Unit commit SHA to cherry-pick onto master")
    ap.add_argument("--hdr", help="New module header path, e.g. cpu/include/core_descriptor_ops.h")
    ap.add_argument("--cfile", help="New module C path, e.g. cpu/src/common/core_descriptor_ops.c")
    ap.add_argument("--expect", type=int, help="Expected number of moved prototypes")
    ap.add_argument("--msg", help="Commit message for master")
    ap.add_argument("--jobs", type=int, default=6, help="Parallel make jobs (default 6)")
    ap.add_argument("--no-build", action="store_true", help="Skip master make inplace")
    ap.add_argument("--reviewed-call-changes", default="",
                    help="comma-separated moved functions whose call-list change (or unpairing) was reviewed "
                         "against stock and accepted; any other such function fails the landing")
    args = ap.parse_args()

    if args.self_test:
        self_test()
        return

    for req in ("sha", "hdr", "cfile", "expect", "msg"):
        if getattr(args, req) is None:
            ap.error(f"--{req} is required unless --self-test is given")

    repo = args.repo
    hdr_base = os.path.basename(args.hdr)
    run(["git", "checkout", "master"], cwd=repo)

    # Guard against untracked or dirty source/gen/header files sneaking into Makefile.gnu wildcards
    dirty_cpu = run(
        ["git", "status", "--porcelain", "--untracked-files=all", "--", "cpu/src", "cpu/gen", "cpu/include"],
        cwd=repo,
    ).stdout.strip()
    if dirty_cpu:
        raise RuntimeError(
            "Refusing to land onto dirty/untracked cpu/{src,gen,include} tree:\n" + dirty_cpu
        )

    # Extract moved symbol set from the unit's new header
    unit_h = run(["git", "show", f"{args.sha}:{args.hdr}"], cwd=repo).stdout
    moved_fns = {fn for k, _, fn in parse_funcs_h_decls(unit_h) if k == "decl" and fn}
    assert len(moved_fns) == args.expect, (
        f"Expected {args.expect} protos in {args.hdr}, got {len(moved_fns)}"
    )

    cp = subprocess.run(
        ["git", "cherry-pick", "--no-commit", args.sha],
        cwd=repo, text=True, capture_output=True,
    )
    if cp.returncode != 0:
        unmerged = run(["git", "diff", "--name-only", "--diff-filter=U"], cwd=repo).stdout.splitlines()
        print(f"Resolving {len(unmerged)} conflicted path(s) for {args.sha}...")
        if "cpu/include/funcs.h" in unmerged:
            head_h = run(["git", "show", "HEAD:cpu/include/funcs.h"], cwd=repo).stdout
            out, rem = [], set()
            for k, txt, fn in parse_funcs_h_decls(head_h):
                if k == "decl" and fn in moved_fns:
                    rem.add(fn)
                else:
                    out.append(txt)
            assert rem == moved_fns, f"Missing from funcs.h: {sorted(moved_fns - rem)}"
            with open(os.path.join(repo, "cpu/include/funcs.h"), "w") as fp:
                fp.write("".join(out))
            run(["git", "add", "cpu/include/funcs.h"], cwd=repo)
            unmerged.remove("cpu/include/funcs.h")

        if args.cfile in unmerged:
            csrc = run(["git", "show", f"{args.sha}:{args.cfile}"], cwd=repo).stdout
            with open(os.path.join(repo, args.cfile), "w") as fp:
                fp.write(csrc)
            run(["git", "add", args.cfile], cwd=repo)
            unmerged.remove(args.cfile)

        for cf in unmerged:
            if subprocess.run(["git", "cat-file", "-e", f"HEAD:{cf}"], cwd=repo, capture_output=True).returncode == 0:
                if subprocess.run(["git", "cat-file", "-e", f"{args.sha}:{cf}"], cwd=repo, capture_output=True).returncode != 0:
                    run(["git", "rm", "-f", cf], cwd=repo)
                else:
                    orig = run(["git", "show", f"HEAD:{cf}"], cwd=repo).stdout
                    updated = insert_include(orig, hdr_base)
                    with open(os.path.join(repo, cf), "w") as fp:
                        fp.write(updated)
                    run(["git", "add", cf], cwd=repo)
            else:
                run(["git", "rm", "-f", cf], cwd=repo)

    # Bidirectional sweep 1: ALL cpu/src/**/*.c referencing moved_fns get #include "<hdr_base>"
    id_re = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
    swept = []
    for rootd, _, fnames in os.walk(os.path.join(repo, "cpu/src")):
        for fname in fnames:
            if not fname.endswith(".c"):
                continue
            fpath = os.path.join(rootd, fname)
            with open(fpath, errors="ignore") as fp:
                src = fp.read()
            if f'#include "{hdr_base}"' in src:
                continue
            if set(id_re.findall(src)) & moved_fns:
                updated = insert_include(src, hdr_base)
                with open(fpath, "w") as fp:
                    fp.write(updated)
                rel = os.path.relpath(fpath, repo)
                run(["git", "add", rel], cwd=repo)
                swept.append(rel)
    if swept:
        print(f'Tree-wide include sweep added #include "{hdr_base}" to {len(swept)} file(s): {swept}')

    # Bidirectional sweep 2: <cfile> gets any header added to cpu/include/ since merge-base
    mb = run(["git", "merge-base", "HEAD", args.sha], cwd=repo).stdout.strip()
    new_hdrs = run(
        ["git", "diff", "--name-only", "--diff-filter=A", mb, "HEAD", "--", "cpu/include/*.h"],
        cwd=repo,
    ).stdout.splitlines()
    if new_hdrs:
        cabs = os.path.join(repo, args.cfile)
        with open(cabs) as fp:
            csrc = fp.read()
        ctoks = set(id_re.findall(csrc))
        added_h = []
        for nh in new_hdrs:
            nh_base = os.path.basename(nh)
            if f'#include "{nh_base}"' in csrc:
                continue
            with open(os.path.join(repo, nh), errors="ignore") as fp:
                nh_txt = fp.read()
            nh_fns = {fn for k, _, fn in parse_funcs_h_decls(nh_txt) if k == "decl" and fn}
            if ctoks & nh_fns:
                csrc = insert_include(csrc, nh_base)
                added_h.append(nh_base)
        if added_h:
            with open(cabs, "w") as fp:
                fp.write(csrc)
            run(["git", "add", args.cfile], cwd=repo)
            print(f"Added post-branch headers to {args.cfile}: {added_h}")

    # Syntax-check <cfile> + all swept files with -Werror=implicit-function-declaration
    cc = os.path.join(os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"), "bin", "fr30-elf-gcc")
    to_check = [args.cfile] + swept
    r = subprocess.run(
        [cc, "-std=gnu99", "-Os", "-Werror=implicit-function-declaration", "-fsyntax-only",
         "-I", "cpu/include", "-I", "gnu-compat/include"] + to_check,
        cwd=repo, text=True, capture_output=True,
    )
    if r.returncode != 0:
        print("SYNTAX CHECK FAILED:\n" + r.stderr, file=sys.stderr)
        sys.exit(1)

    run(["git", "commit", "--author=Andrew Thompson <andrew@hijacked.us>", "-m", args.msg], cwd=repo)
    new_sha = run(["git", "rev-parse", "--short", "HEAD"], cwd=repo).stdout.strip()

    # Moved-function codegen gate: a consolidation must move code, not rewrite it.  A changed call list
    # (callee removed from the C, or a same-TU callee GCC can now fold) or an unpaired function needs an
    # explicit review against stock before it may land.
    mr = subprocess.run(["python3", "scripts/check_moved_codegen.py", "--base", "HEAD~1", "--head", "HEAD"],
                        cwd=repo, text=True, capture_output=True)
    print(mr.stdout.strip().splitlines()[-1] if mr.stdout.strip() else mr.stderr.strip())
    reviewed = {x for x in args.reviewed_call_changes.split(",") if x}
    flagged = re.findall(r"^\s+CALLS CHANGED \S+ (\S+):", mr.stdout, re.M) + \
              re.findall(r"^\s+UNPAIRED \(deleted, no head anchor\) \S+ (\S+)", mr.stdout, re.M)
    unreviewed = sorted(set(flagged) - reviewed)
    if not mr.stdout.strip() or (mr.returncode not in (0, 1)) or unreviewed:
        print("MOVED-CODEGEN GATE FAILED (landing undone): unreviewed call-list changes / unpaired: %s\n%s%s"
              % (unreviewed, mr.stdout, mr.stderr), file=sys.stderr)
        run(["git", "reset", "--hard", "HEAD~1"], cwd=repo)
        sys.exit(1)
    if reviewed - set(flagged):
        print("note: --reviewed-call-changes names not flagged this time: %s" % sorted(reviewed - set(flagged)))

    # Fast static gates on committed master
    for script in ["scripts/check_copy_loop_oob.py", "scripts/check_orphan_protos.py", "scripts/check_text_sources.py"]:
        sr = subprocess.run(["python3", script], cwd=repo, text=True, capture_output=True)
        if sr.returncode != 0:
            print(f"FAILED {script}:\n{sr.stdout}\n{sr.stderr}", file=sys.stderr)
            sys.exit(1)
        print(sr.stdout.strip().splitlines()[-1])

    # Master build + inplace pack + stale-object verify
    if not args.no_build:
        rem_o, rem_n = clean_orphaned_objs(repo)
        if rem_o or rem_n:
            print(f"Cleaned {rem_o} orphaned obj/dep file(s), {rem_n} dep-less .o file(s)")
        br = subprocess.run(["make", "-f", "Makefile.gnu", f"-j{args.jobs}", "inplace"], cwd=repo)
        if br.returncode != 0:
            print("MASTER BUILD FAILED!", file=sys.stderr)
            sys.exit(1)
        so = subprocess.run(["python3", "scripts/check_stale_objects.py"], cwd=repo, text=True, capture_output=True)
        if so.returncode != 0:
            print("STALE OBJECTS AFTER MASTER BUILD:\n" + so.stdout + so.stderr, file=sys.stderr)
            sys.exit(1)
        print(so.stdout.strip().splitlines()[-1])
        md5 = run(["md5sum", "gnu-out/candidate_inplace.BIN"], cwd=repo).stdout.strip()
        print(f"MASTER INPLACE VERIFIED: {md5}")

    c_cnt = sum(1 for _, _, fs in os.walk(os.path.join(repo, "cpu/src")) for f in fs if f.endswith(".c"))
    with open(os.path.join(repo, "cpu/include/funcs.h")) as fp:
        p_cnt = sum(1 for l in fp if l.rstrip().endswith(");"))
    print(f"LANDED {new_sha} | C_FILES={c_cnt} PROTOS={p_cnt}")


if __name__ == "__main__":
    main()
