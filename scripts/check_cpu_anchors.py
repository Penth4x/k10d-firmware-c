#!/usr/bin/env python3
"""check_cpu_anchors.py -- HARD gate: main-CPU @k10d anchor immutability vs base.

Port of companion Check 2c to cpu/src/:
Every function in cpu/src/ carries a leading `/* @k10d <orig_name> @ 0x<VA>` anchor
that binds the C function to its stock ROM address and Ghidra symbol for etr.py,
check_call_targets.py, check_orphan_protos.py, and the in-place overlay linker.

Renaming the C function definition and its callers is expected during cleanup;
renaming or deleting the `@k10d` anchor comment is a Rule 2 violation (it silently
drifts cross-tool identity and has historically slipped past review).

Diff-based check across all touched `cpu/src/**/*.c` files between `--base` and `--head`:
  1. IMMUTABLE ANCHOR NAME: for every VA present in touched files at both base and head,
     head's `@k10d` anchor name MUST equal base's (C-name renames & cross-file moves are
     allowed; new VAs are exempt).
  2. NO SILENT DROPS: every VA present in touched files at base MUST still be present in
     touched files at head (catches accidental function deletion when rewriting a file).
  3. NO DUPLICATE VAs: no VA may appear more than once across touched head files.

Run:  python3 scripts/check_cpu_anchors.py --repo <dir> --base HEAD~1 --head HEAD
      python3 scripts/check_cpu_anchors.py --self-test
"""
import argparse
import os
import subprocess
import sys

_SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if _SCRIPT_DIR not in sys.path:
    sys.path.insert(0, _SCRIPT_DIR)
import k10d_headers as kh  # noqa: E402  (canonical C_DECL_HDR parser)


# ---------------------------------------------------------------- pure helpers

def extract_anchors(text: str, path: str = "<mem>") -> tuple:
    """Parse all `/* @k10d <name> @ 0x<VA>` anchors in C source text.

    Returns (anchors_by_va: dict[int, (name, path)], dups: list[(va, first, dup)]).
    """
    by_va = {}
    dups = []
    for m in kh.C_DECL_HDR.finditer(text):
        name = m.group(1)
        va = int(m.group(2), 16)
        if va in by_va:
            dups.append((va, by_va[va], (name, path)))
        else:
            by_va[va] = (name, path)
    return by_va, dups


def collect_anchors(file_texts: dict) -> tuple:
    """Aggregate anchors across {path: text}. Returns (by_va, dups)."""
    by_va = {}
    dups = []
    for path in sorted(file_texts):
        f_by_va, f_dups = extract_anchors(file_texts[path], path)
        dups.extend(f_dups)
        for va, entry in f_by_va.items():
            if va in by_va:
                dups.append((va, by_va[va], entry))
            else:
                by_va[va] = entry
    return by_va, dups


def diff_anchors(base_texts: dict, head_texts: dict) -> dict:
    """Compare @k10d anchors between base and head file maps.

    Returns dict with keys:
      shared_count: int
      added_count: int
      renamed: list[(va, base_name, head_name, base_path, head_path)]
      dropped: list[(va, base_name, base_path)]
      head_dups: list[(va, first_entry, dup_entry)]
    """
    base_va, _ = collect_anchors(base_texts)
    head_va, head_dups = collect_anchors(head_texts)

    renamed = []
    dropped = []
    shared_count = 0

    for va in sorted(base_va):
        b_name, b_path = base_va[va]
        if va not in head_va:
            dropped.append((va, b_name, b_path))
        else:
            shared_count += 1
            h_name, h_path = head_va[va]
            if h_name != b_name:
                renamed.append((va, b_name, h_name, b_path, h_path))

    added_count = len(set(head_va) - set(base_va))
    return {
        "shared_count": shared_count,
        "added_count": added_count,
        "renamed": renamed,
        "dropped": dropped,
        "head_dups": head_dups,
    }


# ---------------------------------------------------------------- git plumbing

def _git_show(repo: str, ref: str, path: str) -> str:
    r = subprocess.run(
        ["git", "-C", repo, "show", f"{ref}:{path}"],
        capture_output=True, text=True, errors="replace",
    )
    return r.stdout if r.returncode == 0 else ""


def _touched_c_files(repo: str, base: str, head: str) -> list:
    r = subprocess.run(
        ["git", "-C", repo, "diff", "--name-only", base, head, "--", "cpu/src"],
        capture_output=True, text=True,
    )
    if r.returncode != 0:
        sys.stderr.write(f"ERROR: git diff {base}..{head} failed: {r.stderr[:200]}\n")
        sys.exit(2)
    return [f for f in r.stdout.splitlines() if f.endswith(".c")]


# ---------------------------------------------------------------- self-test

def run_self_test() -> None:
    # 1. Pure C-name rename (anchor verbatim) -> PASS
    b1 = {"cpu/src/imaging/a.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid FUN_104c6e54(void) {}\n"}
    h1 = {"cpu/src/imaging/a.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid process_readout(void) {}\n"}
    r1 = diff_anchors(b1, h1)
    assert r1["shared_count"] == 1 and not r1["renamed"] and not r1["dropped"] and not r1["head_dups"], r1

    # 2. Cross-file verbatim move + C rename -> PASS
    b2 = {"cpu/src/999_unassigned/FUN_104c6e54.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid FUN_104c6e54(void) {}\n"}
    h2 = {"cpu/src/imaging/viewport_ops.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid process_readout(void) {}\n"}
    r2 = diff_anchors(b2, h2)
    assert r2["shared_count"] == 1 and not r2["renamed"] and not r2["dropped"], r2

    # 3. Renamed @k10d anchor in-place -> CAUGHT
    b3 = {"cpu/src/imaging/a.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid FUN_104c6e54(void) {}\n"}
    h3 = {"cpu/src/imaging/a.c": "/* @k10d process_readout @ 0x104c6e54 */\nvoid process_readout(void) {}\n"}
    r3 = diff_anchors(b3, h3)
    assert len(r3["renamed"]) == 1 and r3["renamed"][0][:3] == (0x104c6e54, "FUN_104c6e54", "process_readout"), r3

    # 4. Renamed @k10d anchor during cross-file move -> CAUGHT
    b4 = {"cpu/src/999_unassigned/FUN_104c6e54.c": "/* @k10d FUN_104c6e54 @ 0x104c6e54 */\nvoid FUN_104c6e54(void) {}\n"}
    h4 = {"cpu/src/imaging/viewport_ops.c": "/* @k10d process_readout @ 0x104c6e54 */\nvoid process_readout(void) {}\n"}
    r4 = diff_anchors(b4, h4)
    assert len(r4["renamed"]) == 1 and r4["renamed"][0][0] == 0x104c6e54, r4

    # 5. Silently dropped @k10d function -> CAUGHT
    b5 = {
        "cpu/src/imaging/a.c": (
            "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n"
            "/* @k10d fn_b @ 0x10400010 */\nvoid fn_b(void) {}\n"
        )
    }
    h5 = {"cpu/src/imaging/a.c": "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n"}
    r5 = diff_anchors(b5, h5)
    assert len(r5["dropped"]) == 1 and r5["dropped"][0][:2] == (0x10400010, "fn_b"), r5

    # 6. Duplicate @k10d VA introduced in head -> CAUGHT
    b6 = {"cpu/src/imaging/a.c": "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n"}
    h6 = {
        "cpu/src/imaging/a.c": "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n",
        "cpu/src/imaging/b.c": "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a_dup(void) {}\n",
    }
    r6 = diff_anchors(b6, h6)
    assert len(r6["head_dups"]) == 1 and r6["head_dups"][0][0] == 0x10400000, r6

    # 7. New @k10d VA added -> PASS (exempt from Rule 1)
    b7 = {"cpu/src/imaging/a.c": "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n"}
    h7 = {
        "cpu/src/imaging/a.c": (
            "/* @k10d fn_a @ 0x10400000 */\nvoid fn_a(void) {}\n"
            "/* @k10d fn_new @ 0x10400020 */\nvoid fn_new(void) {}\n"
        )
    }
    r7 = diff_anchors(b7, h7)
    assert r7["shared_count"] == 1 and r7["added_count"] == 1 and not r7["renamed"] and not r7["dropped"], r7

    print("check_cpu_anchors.py: self-test PASS (7/7 cases)")


# ---------------------------------------------------------------- CLI

def main() -> int:
    ap = argparse.ArgumentParser(description="HARD gate: main-CPU @k10d anchor immutability vs base.")
    ap.add_argument("--self-test", action="store_true", help="Run built-in unit tests before checking repo (or alone if --repo omitted)")
    ap.add_argument("--repo", default=None, help="Git repository root to check")
    ap.add_argument("--base", default="HEAD~1", help="Base git ref (default: HEAD~1)")
    ap.add_argument("--head", default="HEAD", help="Head git ref (default: HEAD)")
    args = ap.parse_args()

    if args.self_test:
        run_self_test()
        if args.repo is None:
            return 0

    repo = args.repo or os.path.dirname(_SCRIPT_DIR)
    touched = _touched_c_files(repo, args.base, args.head)
    if not touched:
        print(f"check_cpu_anchors.py: PASS (0 touched cpu/src/*.c files between {args.base} and {args.head})")
        return 0

    base_texts = {}
    head_texts = {}
    for rel in touched:
        bt = _git_show(repo, args.base, rel)
        if bt:
            base_texts[rel] = bt
        ht = _git_show(repo, args.head, rel)
        if ht:
            head_texts[rel] = ht

    res = diff_anchors(base_texts, head_texts)
    fails = 0

    if res["renamed"]:
        fails += len(res["renamed"])
        print(f"FAIL: {len(res['renamed'])} @k10d anchor name(s) renamed vs {args.base} (Rule 2 violation):")
        for va, bn, hn, bp, hp in res["renamed"][:20]:
            loc = hp if hp == bp else f"{bp} -> {hp}"
            print(f"  0x{va:08x}: {bn} -> {hn}  ({loc})")
        if len(res["renamed"]) > 20:
            print(f"  ... ({len(res['renamed']) - 20} more)")

    if res["dropped"]:
        fails += len(res["dropped"])
        print(f"FAIL: {len(res['dropped'])} @k10d anchor(s) dropped vs {args.base}:")
        for va, bn, bp in res["dropped"][:20]:
            print(f"  0x{va:08x}: {bn}  (was in {bp})")
        if len(res["dropped"]) > 20:
            print(f"  ... ({len(res['dropped']) - 20} more)")

    if res["head_dups"]:
        fails += len(res["head_dups"])
        print(f"FAIL: {len(res['head_dups'])} duplicate @k10d VA(s) in touched head files:")
        for va, first, dup in res["head_dups"][:20]:
            print(f"  0x{va:08x}: {first[0]} ({first[1]}) vs {dup[0]} ({dup[1]})")

    if fails:
        return 1

    print(
        f"check_cpu_anchors.py: PASS ({len(touched)} touched file(s), "
        f"{res['shared_count']} shared VAs, 0 renamed anchors, 0 dropped, "
        f"+{res['added_count']} new)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
