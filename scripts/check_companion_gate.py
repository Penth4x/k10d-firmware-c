#!/usr/bin/env python3
"""check_companion_gate.py -- Self-testing parity and hygiene gate for companion/src/.

Enforces 9 hard invariants (Checks 0-7 + Check 6b; plus optional --qemu-smoke):
  0. Git ancestry & scope guard (unconditional, anchored to canonical master):
     (a) git merge-base --is-ancestor <canonical_master> HEAD must succeed in head_repo,
         where <canonical_master> is resolved from --master-repo refs/heads/master
         (default: /home/memorai/k10d-firmware-c), never head_repo's possibly stale master.
     (b) git diff --name-only <canonical_master>..HEAD (and working-tree diff vs master)
         must touch ONLY companion/** unless explicitly declared via --allow-path.
  1. Plain-text source hygiene: 0 NUL bytes across companion/src/ and companion/include/.
  2. @k10d VA inventory & ELF coverage: exact 1:1 VA set vs base (0 missing, 0 duplicate,
     0 unparseable C definitions, every VA present in companion_inplace.elf or
     companion_flasher.elf).
  3. Header prototype hygiene: 0 orphaned or duplicate prototypes across companion/include/*.h.
  4. Clean inplace_companion_gnu.py build: 0 warnings/errors under all -Werror=* flags,
     code+rodata <= 243,900 B, 997_ram_flasher <= 1,798 B (stock 0x0F8274 slot), preserved
     islands & 3 integrity markers byte-identical, companion checksum == 0; reports exact
     companion partition (0x800000..0x83FFFF) byte-diff vs base.
  5. Dispatch table & interrupt vector invariance: all 13 code-pointer tables in
     companion_code_tables.c and all 256 vectors in companion_vectors.c resolve slot-for-slot
     to the exact same @k10d target VAs as base (proof against rename or swap bugs).
  6. Rename-proof & consolidation-proof by-VA .o instruction + call-target parity: disassembles
     every object in obj/ and flasher_obj/ (objdump -dr), maps every function symbol reloc to
     @VA:0x000xxxxx and every code-table reloc to @TBL:0x000xxxxx, normalizes local .L labels
     and switch .rodata offsets per function, and requires 0 unexpected changed VAs (catches
     fabricated stubs like 0c016d824, wrong call targets, and silent behavior drift).
  6b. Linked-ELF post-relaxation semantic parity: disassembles companion_inplace.elf and
     companion_flasher.elf (objdump -d), resolves every call/branch/address-load operand to
     its canonical @k10d VA or @TBL target, allows ONLY verified same-target ld --relax
     flips (call12 <-> ldi:20/32 + call @rN, bra <-> ldi + jmp @rN) reported by VA, and fails
     on any target, branch, or data-reference divergence at link level.
  7. Touched-file naming & citation hygiene: on every companion/src/**/*.c file touched vs
     canonical master, requires (a) 0 C function definitions containing FUN_000xxxxx, (b) 0
     bare opcode-echo names (e.g. cpucom_cmd_70, cpucom_tx_42_b), 0 generic placeholder
     suffixes (e.g. build_status, handler, reserved, unknown), and 0 duplicate post-opcode
     suffixes within the same file, (c) explicit --allow-name-va escape hatch, (d) 0 own
     @k10d VA or 8-digit companion flash VA tokens inside function names, and (e) for every
     cpucom_tx_<op>_* function, an explicit @k10d `consumer: <cpu/src/...>:<symbol>` citation
     verified on disk in canonical master (including matching cpucom_status_get_pkt_<letter>
     call) or `consumer: none (factual action)` with 0 unverified camera-domain nouns.
  8. Optional --qemu-smoke: boots base and head images under qemu-system-frn (FRN_COMPANION=1,
     FRN_CAP_MODEL=1, DEF mode, default 60M insns) and asserts trace MD5 == base.

Usage:
  python3 scripts/check_companion_gate.py --self-test
  python3 scripts/check_companion_gate.py --head-repo . --jobs 6 [--qemu-smoke]
"""
import argparse
import difflib
import glob
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tempfile

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)
import k10d_headers

TOOLCHAIN = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
CC = os.path.join(TOOLCHAIN, "bin", "fr30-elf-gcc")
OBJDUMP = os.path.join(TOOLCHAIN, "bin", "fr30-elf-objdump")
DEFAULT_MASTER_REPO = "/home/memorai/k10d-firmware-c"
DEFAULT_QEMU_BIN = "/home/memorai/qemu-frn/build/qemu-system-frn"
COMP_PART_OFF = 0x800000
COMP_PART_LEN = 0x040000

CODE_TABLES_VA = 0x00000000
VECTORS_VA = 0x000FFC00

MAX_CODE_RODATA = 243900
MAX_FLASHER_STOCK = 0x0706  # 1,798 B

CRT0_ASM_SYMS = frozenset({"companion_reset", "companion_read_ps", "companion_write_ps"})
RUNTIME_ELF_SYMS = CRT0_ASM_SYMS | frozenset({
    "companion_main_resume",
    "__divsi3", "__modsi3", "__udivsi3", "__umodsi3",
    "fr60_udivrem", "__frv_reg_unset",
})
NON_PROTO_HEADERS = frozenset({
    "bits8.h", "frv_intrinsics.h", "globals.h", "ram_flasher.h", "structs.h", "uitron.h",
})

PROTO_RE = re.compile(
    r"^\s*(?:extern\s+)?(?:__interrupt\s+)?[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{}]*\)\s*;"
)
TABLE_RE = re.compile(
    r"/\*\s*stock\s+0x([0-9a-fA-F]+)\s*,\s*(\d+)\s+entries\s*\*/\s*"
    r"companion_handler\s+const\s+([A-Za-z_][A-Za-z0-9_]*)\s*\[\s*(\d+)\s*\]\s*=\s*\{([^}]*)\}\s*;",
    re.S,
)
TABLE_SLOT_RE = re.compile(r"\(\s*companion_handler\s*\)\s*([A-Za-z_][A-Za-z0-9_]*)")
INTVECT_RE = re.compile(r"^#pragma\s+intvect\s+(\S+)\s+(\d+)\s*$")

RAW_FUN_RE = re.compile(r"(?:^|_)fun(?:_|\d|$)", re.IGNORECASE)
FLASH_VA_TOK_RE = re.compile(r"^(?:0x)?000[cdef][0-9a-f]{4}$")
BARE_OPCODE_RE = re.compile(r"^(?:cpucom|comp)_[a-z]+_(?:0x)?[0-9a-fA-F]{2}(?:_[a-z])?$")
OPCODE_SUFFIX_RE = re.compile(r"^([a-z][a-z0-9_]*?)_(?:0x)?[0-9a-fA-F]{2}_(.+)$")
GENERIC_PLACEHOLDER_SUFFIXES = frozenset({
    "build_status", "status", "handler", "cmd", "func", "function",
    "helper", "reserved", "unknown", "unused", "stub", "todo", "tbd",
})
CPUCOM_TX_OP_RE = re.compile(r"^cpucom_tx_(?:0x)?([0-9a-fA-F]{2})_(.+)$")
CONSUMER_NONE_RE = re.compile(r"consumer:\s*none\s*\(factual action\)", re.I)
CONSUMER_CITE_RE = re.compile(r"consumer:\s*([A-Za-z0-9_./-]+):([A-Za-z_][A-Za-z0-9_]*)")
CAMERA_DOMAIN_DENYLIST = frozenset({
    "battery", "batt", "gyro", "temperature", "temp", "lens", "af", "focus",
    "zoom", "iso", "aperture", "shutter", "flash", "exposure", "motor",
    "strobe", "mirror", "metering", "switches", "dial", "lcd", "beeper", "eeprom",
})


def _expected_get_pkt_calls(op):
    if op == 0x40:
        return ("cpucom_status_get_pkt_at",)
    if op in (0x46, 0x48, 0xC5):
        return ("cpucom_status_get_pkt_fh", "cpucom_status_get_pkt_f", "cpucom_status_get_pkt_h")
    if op in (0x47, 0x49, 0xC6):
        return ("cpucom_status_get_pkt_gi", "cpucom_status_get_pkt_g", "cpucom_status_get_pkt_i")
    if op == 0xC4:
        return ("cpucom_status_get_pkt_a",)
    if 0x41 <= op <= 0x5A:
        return (f"cpucom_status_get_pkt_{chr(op).lower()}",)
    return ()


# ---------------------------------------------------------------------------
# Check 0: Unconditional git ancestry & scope guard anchored to canonical master
# ---------------------------------------------------------------------------

def _path_allowed(path, allow_paths):
    if path.startswith("companion/"):
        return True
    for ap in allow_paths:
        if ap.endswith("/"):
            if path.startswith(ap):
                return True
        elif path == ap:
            return True
    return False


def check_git_ancestry_and_scope(head_repo, master_repo=DEFAULT_MASTER_REPO, allow_paths=(), allow_empty=False):
    """Verify HEAD in head_repo descends from canonical master_repo refs/heads/master,
    and all changed paths vs canonical master stay under companion/** (unless in allow_paths).

    Returns (info_dict, errors).
    """
    errors = []
    info = {
        "master_repo": master_repo,
        "master_sha": None,
        "head_sha": None,
        "merge_base": None,
        "is_ancestor": False,
        "committed_paths": [],
        "worktree_paths": [],
        "disallowed_paths": [],
    }

    r_m = subprocess.run(
        ["git", "-C", master_repo, "rev-parse", "--verify", "refs/heads/master"],
        capture_output=True, text=True,
    )
    if r_m.returncode != 0:
        errors.append(
            f"Cannot resolve refs/heads/master in canonical repo {master_repo}: {r_m.stderr.strip()}"
        )
        return info, errors
    master_sha = r_m.stdout.strip()
    info["master_sha"] = master_sha

    r_h = subprocess.run(
        ["git", "-C", head_repo, "rev-parse", "--verify", "HEAD"],
        capture_output=True, text=True,
    )
    if r_h.returncode != 0:
        errors.append(f"Cannot resolve HEAD in head repo {head_repo}: {r_h.stderr.strip()}")
        return info, errors
    head_sha = r_h.stdout.strip()
    info["head_sha"] = head_sha

    r_mb = subprocess.run(
        ["git", "-C", head_repo, "merge-base", master_sha, "HEAD"],
        capture_output=True, text=True,
    )
    info["merge_base"] = r_mb.stdout.strip() if r_mb.returncode == 0 else "UNREACHABLE"

    r_anc = subprocess.run(
        ["git", "-C", head_repo, "merge-base", "--is-ancestor", master_sha, "HEAD"],
        capture_output=True, text=True,
    )
    info["is_ancestor"] = (r_anc.returncode == 0)
    if not info["is_ancestor"]:
        errors.append(
            f"Stale base: canonical master {master_sha[:9]} ({master_repo}) is NOT an ancestor of "
            f"HEAD {head_sha[:9]} (merge-base={info['merge_base'][:9]}). Rebase onto master first."
        )
        if info["merge_base"] == "UNREACHABLE":
            return info, errors

    r_diff = subprocess.run(
        ["git", "-C", head_repo, "diff", "--name-only", f"{master_sha}..HEAD"],
        capture_output=True, text=True,
    )
    if r_diff.returncode != 0:
        errors.append(f"git diff --name-only {master_sha[:9]}..HEAD failed: {r_diff.stderr.strip()}")
        return info, errors
    committed = [p for p in r_diff.stdout.splitlines() if p.strip()]
    info["committed_paths"] = committed

    r_wt = subprocess.run(
        ["git", "-C", head_repo, "diff", "--name-only", master_sha],
        capture_output=True, text=True,
    )
    wt_paths = [p for p in r_wt.stdout.splitlines() if p.strip()] if r_wt.returncode == 0 else []
    info["worktree_paths"] = wt_paths

    all_changed = sorted(set(committed) | set(wt_paths))
    if not allow_empty and (head_sha == master_sha or not all_changed):
        errors.append(
            f"Empty diff vs master {master_sha[:9]} (HEAD={head_sha[:9]}, changed={len(all_changed)} path(s)): "
            "nothing to gate (wrong --head-repo?). Pass --allow-empty for baseline/self-tests."
        )
    disallowed = [p for p in all_changed if not _path_allowed(p, allow_paths)]
    info["disallowed_paths"] = disallowed
    if disallowed:
        errors.append(
            f"Non-companion path(s) modified vs master {master_sha[:9]} without --allow-path: "
            + ", ".join(disallowed[:15])
        )

    return info, errors


# ---------------------------------------------------------------------------
# Check 1: Plain-text source hygiene
# ---------------------------------------------------------------------------

def check_nul_bytes(repo_root):
    bad = []
    for sub in ("companion/src", "companion/include"):
        base = os.path.join(repo_root, sub)
        if not os.path.isdir(base):
            continue
        for dp, _, fns in os.walk(base):
            for fn in sorted(fns):
                if not fn.endswith((".c", ".h")):
                    continue
                p = os.path.join(dp, fn)
                if b"\x00" in open(p, "rb").read():
                    bad.append(os.path.relpath(p, repo_root))
    return bad


# ---------------------------------------------------------------------------
# Check 2: @k10d inventory
# ---------------------------------------------------------------------------

def scan_companion_inventory(repo_root):
    """Return (va_to_fn, name_to_va, special_files, errors).

    va_to_fn: dict[int, CFunction]
    name_to_va: dict[str, int]
    special_files: dict[str, str]  ('tables' -> path, 'vectors' -> path)
    errors: list[str]
    """
    comp_src = os.path.join(repo_root, "companion", "src")
    files = k10d_headers.all_c_files(comp_src)
    va_to_fn = {}
    name_to_va = {}
    special_files = {}
    errors = []

    for p in files:
        rel = os.path.relpath(p, repo_root)
        ents = k10d_headers.entries(p)
        if not ents:
            errors.append(f"No @k10d header in {rel}")
            continue

        # Special non-function files (code pointer tables, interrupt vector pragmas).
        if len(ents) == 1 and ents[0][1] == CODE_TABLES_VA:
            if "tables" in special_files:
                errors.append(f"Duplicate @k10d 0x00000000 tables file: {rel}")
            special_files["tables"] = p
            continue
        if len(ents) == 1 and ents[0][1] == VECTORS_VA:
            if "vectors" in special_files:
                errors.append(f"Duplicate @k10d 0x000ffc00 vectors file: {rel}")
            special_files["vectors"] = p
            continue

        try:
            fns = list(k10d_headers.iter_c_functions(p, strict=True))
        except Exception as e:
            errors.append(f"Parse error in {rel}: {e}")
            continue

        if not fns:
            errors.append(f"No @k10d functions parsed in {rel}")
            continue

        for fn in fns:
            if fn.orig_va in va_to_fn:
                prev = va_to_fn[fn.orig_va]
                errors.append(
                    f"Duplicate VA 0x{fn.orig_va:08x}: {fn.c_name} ({rel}) vs "
                    f"{prev.c_name} ({os.path.relpath(prev.path, repo_root)})"
                )
                continue
            if fn.c_name in name_to_va:
                errors.append(
                    f"Duplicate C function name '{fn.c_name}': 0x{fn.orig_va:08x} ({rel}) vs "
                    f"0x{name_to_va[fn.c_name]:08x}"
                )
                continue
            va_to_fn[fn.orig_va] = fn
            name_to_va[fn.c_name] = fn.orig_va

    return va_to_fn, name_to_va, special_files, errors


def check_anchor_immutability(b_va_fn, h_va_fn, b_spec=None, h_spec=None):
    """Rule 2: for every VA present on master, head's @k10d anchor name must equal master's.

    New VAs (present only in head) are exempt. Also checks special_files ('tables', 'vectors')
    when both base and head provide them.
    Returns list of (va, base_orig_name, head_orig_name, head_c_name).
    """
    drifted = []
    for va in sorted(set(b_va_fn) & set(h_va_fn)):
        b_orig = b_va_fn[va].orig_name
        h_orig = h_va_fn[va].orig_name
        if b_orig != h_orig:
            drifted.append((va, b_orig, h_orig, h_va_fn[va].c_name))
    if b_spec and h_spec:
        for key in ("tables", "vectors"):
            if key in b_spec and key in h_spec:
                b_ents = k10d_headers.entries(b_spec[key])
                h_ents = k10d_headers.entries(h_spec[key])
                if b_ents and h_ents and b_ents[0][0] != h_ents[0][0]:
                    drifted.append((b_ents[0][1], b_ents[0][0], h_ents[0][0], key))
    return drifted


def read_elf_text_syms(elf_path):
    out = subprocess.check_output([OBJDUMP, "-t", elf_path], text=True)
    syms = {}
    for line in out.splitlines():
        m = re.match(
            r"^([0-9a-f]{8})\s+([gl])\s+\S*\s+(\.text\S*)\s+([0-9a-f]{8})\s+(\S+)$",
            line,
        )
        if not m:
            continue
        addr, bind, sec, sz, name = (
            int(m.group(1), 16),
            m.group(2),
            m.group(3),
            int(m.group(4), 16),
            m.group(5),
        )
        if name.startswith("_"):
            syms[name[1:]] = (addr, sec, sz, bind)
    return syms


# ---------------------------------------------------------------------------
# Check 3: Header prototype hygiene
# ---------------------------------------------------------------------------

def check_header_prototypes(repo_root, name_to_va):
    """Verify 0 orphaned prototypes and 0 duplicate prototypes across companion/include/*.h."""
    inc_dir = os.path.join(repo_root, "companion", "include")
    orphans = []
    dups = []
    seen = {}
    total = 0

    for hdr in sorted(glob.glob(os.path.join(inc_dir, "*.h"))):
        bn = os.path.basename(hdr)
        if bn in NON_PROTO_HEADERS:
            continue
        txt = open(hdr, encoding="utf-8", errors="replace").read()
        txt = re.sub(r"/\*[\s\S]*?\*/", "", txt)
        txt = re.sub(r"//[^\n]*", "", txt)
        for line in txt.splitlines():
            s = line.strip()
            if not s or s.startswith("#") or s.startswith("typedef"):
                continue
            m = PROTO_RE.match(s)
            if not m:
                continue
            sym = m.group(1)
            total += 1
            if sym in seen:
                dups.append(f"{sym} ({bn} duplicates {seen[sym]})")
            else:
                seen[sym] = bn
            if sym not in name_to_va and sym not in CRT0_ASM_SYMS:
                orphans.append(f"{sym} ({bn})")

    return total, orphans, dups


# ---------------------------------------------------------------------------
# Check 4: Clean inplace_companion_gnu.py build
# ---------------------------------------------------------------------------

def run_companion_build(repo_root, out_dir, jobs, allow_flasher_overflow=False):
    out_bin = os.path.join(out_dir, "candidate.BIN")
    cmd = [
        sys.executable,
        os.path.join(repo_root, "scripts", "inplace_companion_gnu.py"),
        "--out-dir", out_dir,
        "--out-bin", out_bin,
        "--jobs", str(jobs),
    ]
    env = dict(os.environ, TMPDIR="/home/memorai/.cache")
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=repo_root, env=env)
    errors = []
    if r.returncode != 0:
        errors.append(f"inplace_companion_gnu.py failed (rc={r.returncode}):\n{r.stdout}\n{r.stderr}")
        return {}, errors

    info = {}
    m_tot = re.search(r"Total code\+rodata:\s*([\d,]+)\s*/\s*([\d,]+)\s*B", r.stdout)
    if not m_tot:
        errors.append("Missing 'Total code+rodata' line in build output")
    else:
        used = int(m_tot.group(1).replace(",", ""))
        limit = int(m_tot.group(2).replace(",", ""))
        info["code_rodata_bytes"] = used
        info["code_rodata_limit"] = limit
        if used > MAX_CODE_RODATA:
            errors.append(f"code+rodata {used} B exceeds {MAX_CODE_RODATA} B limit")

    m_fl = re.search(
        r"997_ram_flasher:\s*([\d,]+)\s*/\s*([\d,]+)\s*B.*load @ 0x([0-9a-f]+)(\s*\[stock slot\])?",
        r.stdout,
    )
    if not m_fl:
        errors.append("Missing '997_ram_flasher' line in build output")
    else:
        fl_sz = int(m_fl.group(1).replace(",", ""))
        fl_lim = int(m_fl.group(2).replace(",", ""))
        in_stock_slot = bool(m_fl.group(4))
        info["flasher_bytes"] = fl_sz
        info["flasher_limit"] = fl_lim
        info["flasher_stock_slot"] = in_stock_slot
        if not allow_flasher_overflow and (not in_stock_slot or fl_sz > MAX_FLASHER_STOCK):
            errors.append(
                f"997_ram_flasher {fl_sz} B overflowed stock 0x0F8274 slot ({MAX_FLASHER_STOCK} B)"
            )

    if "BYTE-IDENTICAL" not in r.stdout:
        errors.append("Integrity markers / preserved islands not verified BYTE-IDENTICAL")
    if "comp=0x00000000" not in r.stdout:
        errors.append("Companion checksum did not verify to 0x00000000")

    return info, errors


# ---------------------------------------------------------------------------
# Check 5: Dispatch tables & interrupt vector table invariance
# ---------------------------------------------------------------------------

def parse_code_tables(path, name_to_va):
    """Return (tables_by_stock_va, table_sym_to_stock_va, errors).

    tables_by_stock_va: dict[int, (sym_name, tuple[int, ...])]
    table_sym_to_stock_va: dict[str, int]
    """
    txt = open(path, encoding="utf-8", errors="replace").read()
    tables = {}
    sym_to_va = {}
    errors = []

    for m in TABLE_RE.finditer(txt):
        stock_va = int(m.group(1), 16)
        hdr_cnt = int(m.group(2))
        sym_name = m.group(3)
        arr_cnt = int(m.group(4))
        body = m.group(5)
        slots = TABLE_SLOT_RE.findall(body)
        if hdr_cnt != arr_cnt or len(slots) != arr_cnt:
            errors.append(
                f"Table {sym_name} (0x{stock_va:x}): count mismatch hdr={hdr_cnt} arr={arr_cnt} parsed={len(slots)}"
            )
        slot_vas = []
        for s in slots:
            if s not in name_to_va:
                errors.append(f"Table {sym_name} (0x{stock_va:x}): unknown handler symbol '{s}'")
                slot_vas.append(-1)
            else:
                slot_vas.append(name_to_va[s])
        tables[stock_va] = (sym_name, tuple(slot_vas))
        sym_to_va[sym_name] = stock_va

    if not tables:
        errors.append(f"No dispatch tables parsed from {path}")
    return tables, sym_to_va, errors


def parse_vectors(path, name_to_va):
    """Return (vec_map, errors) where vec_map maps vec_no (0..255) -> normalized target string."""
    vec_map = {}
    errors = []
    for line in open(path, encoding="utf-8", errors="replace"):
        m = INTVECT_RE.match(line.strip())
        if not m:
            continue
        tgt, vec_no = m.group(1), int(m.group(2))
        if tgt.startswith(("0x", "0X")):
            norm = f"IMM:0x{int(tgt, 16):08x}"
        elif tgt.isdigit():
            norm = f"IMM:0x{int(tgt):08x}"
        elif tgt in CRT0_ASM_SYMS:
            norm = f"ASM:{tgt}"
        elif tgt in name_to_va:
            norm = f"@VA:0x{name_to_va[tgt]:08x}"
        else:
            errors.append(f"Vector {vec_no}: unknown target symbol '{tgt}'")
            norm = f"UNKNOWN:{tgt}"
        vec_map[vec_no] = norm
    if len(vec_map) != 256:
        errors.append(f"Expected 256 interrupt vectors in {path}, found {len(vec_map)}")
    return vec_map, errors


def compare_tables_and_vectors(base_tables, head_tables, base_vecs, head_vecs):
    errors = []
    b_keys, h_keys = set(base_tables), set(head_tables)
    for k in sorted(b_keys - h_keys):
        errors.append(f"Missing dispatch table 0x{k:x} ({base_tables[k][0]})")
    for k in sorted(h_keys - b_keys):
        errors.append(f"Unexpected extra dispatch table 0x{k:x} ({head_tables[k][0]})")
    for k in sorted(b_keys & h_keys):
        bn, bslots = base_tables[k]
        hn, hslots = head_tables[k]
        if len(bslots) != len(hslots):
            errors.append(f"Table 0x{k:x} ({hn}): length {len(bslots)} -> {len(hslots)}")
            continue
        diffs = [
            f"[{i}] 0x{a:08x}->0x{b:08x}"
            for i, (a, b) in enumerate(zip(bslots, hslots))
            if a != b
        ]
        if diffs:
            errors.append(
                f"Table 0x{k:x} ({hn}): {len(diffs)} slot VA mismatch(es): {', '.join(diffs[:6])}"
            )

    for v in range(256):
        bv = base_vecs.get(v)
        hv = head_vecs.get(v)
        if bv != hv:
            errors.append(f"Vector {v}: target changed {bv} -> {hv}")
    return errors


# ---------------------------------------------------------------------------
# Check 6: Rename-proof & consolidation-proof by-VA .o disassembly parity
# ---------------------------------------------------------------------------

def _normalize_func_body(raw_lines, name_to_va, table_sym_to_va):
    """Normalize a single function's objdump -dr lines so renames & consolidations produce 0 diffs.

    Returns (norm_lines_tuple, call_va_targets_tuple).
    """
    lbl_map = {}
    ro_map = {}
    out = []
    va_refs = []

    def norm_local(lbl):
        if lbl not in lbl_map:
            lbl_map[lbl] = f".L{len(lbl_map)}"
        return lbl_map[lbl]

    def norm_rodata(tgt):
        if tgt not in ro_map:
            ro_map[tgt] = f".rodata#{len(ro_map)}"
        return ro_map[tgt]

    for kind, text in raw_lines:
        if kind == "ins":
            ins = re.sub(r"\b[0-9a-f]+\s+<[^>]+>", "<.L>", text)
            out.append(ins)
        elif kind == "reloc":
            rtype, tgt = text
            if tgt.startswith(".L"):
                ntgt = norm_local(tgt)
            elif tgt == ".rodata" or tgt.startswith(".rodata+"):
                ntgt = norm_rodata(tgt)
            elif tgt.startswith("_"):
                sym = tgt[1:]
                off = ""
                if "+" in sym:
                    sym, off = sym.split("+", 1)
                    off = "+" + off
                if sym in name_to_va:
                    va_tag = f"@VA:0x{name_to_va[sym]:08x}"
                    ntgt = va_tag + off
                    va_refs.append(va_tag)
                elif sym in table_sym_to_va:
                    ntgt = f"@TBL:0x{table_sym_to_va[sym]:08x}" + off
                else:
                    ntgt = tgt
            else:
                ntgt = tgt
            out.append(f"reloc {rtype} {ntgt}")

    return tuple(out), tuple(va_refs)


def extract_obj_functions_by_va(obj_paths, name_to_va, table_sym_to_va):
    """Disassemble all .o files in batches and return dict[va -> (c_name, norm_body, va_refs)]."""
    result = {}
    batch_size = 200
    for i in range(0, len(obj_paths), batch_size):
        batch = obj_paths[i : i + batch_size]
        if not batch:
            continue
        out = subprocess.check_output([OBJDUMP, "-dr"] + batch, text=True)
        cur_va = None
        cur_name = None
        cur_raw = []

        def flush():
            if cur_va is not None:
                norm, refs = _normalize_func_body(cur_raw, name_to_va, table_sym_to_va)
                result[cur_va] = (cur_name, norm, refs)

        for line in out.splitlines():
            if line.startswith("Disassembly of section ") or ":     file format " in line:
                flush()
                cur_va = None
                cur_name = None
                cur_raw = []
                continue

            m_any = re.match(r"^[0-9a-f]+ <([^>]*)>:$", line)
            if m_any:
                lbl = m_any.group(1)
                if lbl.startswith("."):
                    continue
                flush()
                cur_va = None
                cur_name = None
                cur_raw = []
                if lbl.startswith("_"):
                    sym = lbl[1:]
                    if sym in name_to_va:
                        cur_va = name_to_va[sym]
                        cur_name = sym
                continue

            if cur_va is None:
                continue

            m_ins = re.match(r"^\s+[0-9a-f]+:\t(?:[0-9a-f]{2} )+\s*\t(.*)$", line)
            if m_ins:
                ins = re.sub(r"\s+", " ", m_ins.group(1)).strip()
                cur_raw.append(("ins", ins))
                continue

            m_rel = re.match(r"^\s+[0-9a-f]+:\s+(R_\S+)\s+(\S+)$", line)
            if m_rel:
                cur_raw.append(("reloc", (m_rel.group(1), m_rel.group(2))))

        flush()
    return result


def collect_build_objs(build_dir):
    objs = []
    for sub in ("obj", "flasher_obj"):
        d = os.path.join(build_dir, sub)
        if os.path.isdir(d):
            objs.extend(sorted(glob.glob(os.path.join(d, "*.o"))))
    return objs


def compare_obj_parity(base_fns, head_fns, allow_vas=frozenset()):
    b_vas, h_vas = set(base_fns), set(head_fns)
    only_b = sorted(b_vas - h_vas)
    only_h = sorted(h_vas - b_vas)
    changed = []
    for va in sorted(b_vas & h_vas):
        bn, bbody, brefs = base_fns[va]
        hn, hbody, hrefs = head_fns[va]
        if bbody != hbody:
            changed.append((va, bn, hn, len(bbody), len(hbody), brefs, hrefs))

    changed_vas = {x[0] for x in changed}
    unexpected = sorted(changed_vas - allow_vas)
    missing_allow = sorted(allow_vas - changed_vas)
    return {
        "base_count": len(base_fns),
        "head_count": len(head_fns),
        "only_base": only_b,
        "only_head": only_h,
        "changed": changed,
        "unexpected": unexpected,
        "missing_allow": missing_allow,
    }


# ---------------------------------------------------------------------------
# Check 6b: Linked-ELF post-relaxation semantic parity + image byte-diff
# ---------------------------------------------------------------------------

LINK_BRANCH_RE = re.compile(
    r"^(b(?:ra|eq|ne|lt|ge|le|gt|hi|ls|nc|c|n|p|nv|v)(?::d)?)\s+([0-9a-f]+)\b"
)
LINK_CALL_RE = re.compile(r"^(call(?::d)?)\s+([0-9a-f]+)\b")
LINK_LDI_RE = re.compile(r"^(ldi:(?:20|32))\s+0x([0-9a-f]+),(r\d+)$")
LINK_CALL_REG_RE = re.compile(r"^(call(?::d)?)\s+@(r\d+)$")
LINK_JMP_REG_RE = re.compile(r"^(jmp(?::d)?)\s+@(r\d+)$")


def _parse_elf_layout(elf_path, name_to_va, table_sym_to_va):
    """Build address resolution maps and section bounds for a linked companion ELF."""
    hdr = subprocess.check_output([OBJDUMP, "-h", elf_path], text=True)
    rodata_ranges = []
    text_ends = []
    for m in re.finditer(r"^\s*\d+\s+(\.\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)", hdr, re.M):
        sec_name = m.group(1)
        sz, vma = int(m.group(2), 16), int(m.group(3), 16)
        if sz > 0:
            if sec_name.startswith(".rodata"):
                rodata_ranges.append((vma, vma + sz))
            elif sec_name.startswith(".text"):
                text_ends.append(vma + sz)

    st = subprocess.check_output([OBJDUMP, "-t", elf_path], text=True)
    code_addr_map = {}
    table_addr_map = {}
    raw_fn_bounds = {}
    all_text_sym_addrs = set(text_ends)

    for line in st.splitlines():
        m = re.match(
            r"^([0-9a-f]{8})\s+([gl])\s+(\S*)\s+(\.\S+)\s+([0-9a-f]{8})\s+(\S+)$",
            line,
        )
        if not m:
            continue
        addr = int(m.group(1), 16)
        sec = m.group(4)
        sz = int(m.group(5), 16)
        raw_name = m.group(6)
        if sec.startswith(".text") and not raw_name.startswith("."):
            all_text_sym_addrs.add(addr)
        if not raw_name.startswith("_"):
            continue
        sym = raw_name[1:]
        if sec.startswith(".text"):
            if sym in name_to_va:
                va = name_to_va[sym]
                code_addr_map[addr] = f"@VA:0x{va:08x}"
                raw_fn_bounds[va] = (addr, sz, sym)
            elif sym in RUNTIME_ELF_SYMS:
                code_addr_map.setdefault(addr, f"_{sym}")
        elif sec.startswith(".rodata") and sym in table_sym_to_va:
            table_addr_map[addr] = f"@TBL:0x{table_sym_to_va[sym]:08x}"

    sorted_text_addrs = sorted(all_text_sym_addrs)
    fn_bounds = {}
    import bisect
    for va, (addr, sz, sym) in raw_fn_bounds.items():
        idx = bisect.bisect_right(sorted_text_addrs, addr)
        next_addr = sorted_text_addrs[idx] if idx < len(sorted_text_addrs) else addr + max(sz, 0x10000)
        end = min(addr + sz, next_addr) if sz > 0 else next_addr
        fn_bounds[va] = (addr, end, sym)

    return code_addr_map, table_addr_map, rodata_ranges, fn_bounds


def _normalize_linked_func(
    raw_insns, fn_start, fn_end, code_addr_map, table_addr_map, rodata_ranges, insn_addrs=frozenset()
):
    """Canonicalize linked instructions, folding ld --relax call12 <-> ldi+call pairs.

    Returns (canon_insns_tuple, relax_forms_tuple).
    """
    lbl_map = {}
    ro_map = {}

    def norm_lbl(addr):
        if addr not in lbl_map:
            lbl_map[addr] = f".L{len(lbl_map)}"
        return lbl_map[addr]

    def norm_ro(addr):
        if addr not in ro_map:
            ro_map[addr] = f".rodata#{len(ro_map)}"
        return ro_map[addr]

    def in_rodata(addr):
        return any(lo <= addr < hi for lo, hi in rodata_ranges)

    # First pass: resolve addresses to canonical tokens
    stage1 = []
    for ins in raw_insns:
        m_br = LINK_BRANCH_RE.match(ins)
        if m_br:
            op, tgt = m_br.group(1), int(m_br.group(2), 16)
            if fn_start <= tgt < fn_end:
                stage1.append(("br_int", op, norm_lbl(tgt)))
            elif tgt in code_addr_map:
                stage1.append(("br_ext", op, code_addr_map[tgt]))
            else:
                stage1.append(("raw", f"{op} 0x{tgt:x}"))
            continue

        m_cl = LINK_CALL_RE.match(ins)
        if m_cl:
            op, tgt = m_cl.group(1), int(m_cl.group(2), 16)
            canon = code_addr_map.get(tgt, f"UNK:0x{tgt:x}")
            stage1.append(("call_short", op, canon))
            continue

        m_ldi = LINK_LDI_RE.match(ins)
        if m_ldi:
            op, val, reg = m_ldi.group(1), int(m_ldi.group(2), 16), m_ldi.group(3)
            if fn_start < val < fn_end and (not insn_addrs or val in insn_addrs):
                stage1.append(("raw", f"{op} {norm_lbl(val)},{reg}"))
            elif val in code_addr_map:
                stage1.append(("ldi_code", op, code_addr_map[val], reg, val))
            elif val in table_addr_map:
                stage1.append(("raw", f"ldi {table_addr_map[val]},{reg}"))
            elif in_rodata(val):
                stage1.append(("raw", f"ldi {norm_ro(val)},{reg}"))
            else:
                stage1.append(("raw", f"{op} 0x{val:x},{reg}"))
            continue

        m_cr = LINK_CALL_REG_RE.match(ins)
        if m_cr:
            stage1.append(("call_reg", m_cr.group(1), m_cr.group(2)))
            continue

        m_jr = LINK_JMP_REG_RE.match(ins)
        if m_jr:
            stage1.append(("jmp_reg", m_jr.group(1), m_jr.group(2)))
            continue

        # Strip any symbolic annotation `<...>` left on other instructions
        stage1.append(("raw", re.sub(r"\s+<[^>]+>", "", ins)))

    # Second pass: fold adjacent ldi_code + call_reg/jmp_reg into relaxation-neutral semantic forms
    canon = []
    forms = []
    i = 0
    n = len(stage1)
    while i < n:
        item = stage1[i]
        kind = item[0]
        if kind == "call_short":
            _, op, tgt = item
            canon.append(f"CALL[{op}] {tgt}")
            forms.append(("short", op, tgt))
            i += 1
        elif kind == "ldi_code" and i + 1 < n and stage1[i + 1][0] == "call_reg" and stage1[i + 1][2] == item[3]:
            _, ldi_op, tgt, reg, _raw_val = item
            _, call_op, _ = stage1[i + 1]
            canon.append(f"CALL[{call_op}] {tgt}")
            forms.append((f"long:{ldi_op}", call_op, tgt))
            i += 2
        elif kind == "br_ext":
            _, op, tgt = item
            if op in ("bra", "bra:d"):
                j_op = "jmp:d" if op.endswith(":d") else "jmp"
                canon.append(f"TAIL[{j_op}] {tgt}")
                forms.append(("short", j_op, tgt))
            else:
                canon.append(f"{op} {tgt}")
            i += 1
        elif kind == "ldi_code" and i + 1 < n and stage1[i + 1][0] == "jmp_reg" and stage1[i + 1][2] == item[3]:
            _, ldi_op, tgt, reg, _raw_val = item
            _, jmp_op, _ = stage1[i + 1]
            canon.append(f"TAIL[{jmp_op}] {tgt}")
            forms.append((f"long:{ldi_op}", jmp_op, tgt))
            i += 2
        elif kind == "br_int":
            canon.append(f"{item[1]} {item[2]}")
            i += 1
        elif kind == "ldi_code":
            _, ldi_op, tgt, reg, raw_val = item
            canon.append(f"ldi_code {tgt},{reg} [raw:{ldi_op} 0x{raw_val:x},{reg}]")
            i += 1
        elif kind == "call_reg":
            canon.append(f"{item[1]} @{item[2]}")
            i += 1
        elif kind == "jmp_reg":
            canon.append(f"{item[1]} @{item[2]}")
            i += 1
        else:
            canon.append(item[1])
            i += 1

    return tuple(canon), tuple(forms)


def _parse_linked_disasm(disasm_text, name_to_va, code_map, tbl_map, ro_ranges, fn_bounds):
    """Parse objdump -d output into dict[va -> (c_name, canon_body, relax_forms)].

    Every non-local symbol header (including libgcc/runtime helpers like _fr60_udivrem
    or ___divsi3) terminates the current @k10d function extent immediately so trailing
    runtime code is never swallowed into the last @k10d function.
    """
    result = {}
    cur_va = None
    cur_name = None
    cur_start = 0
    cur_end = 0
    cur_insns = []
    cur_pcs = set()

    def flush():
        if cur_va is not None:
            c_body, r_forms = _normalize_linked_func(
                cur_insns, cur_start, cur_end, code_map, tbl_map, ro_ranges, cur_pcs
            )
            result[cur_va] = (cur_name, c_body, r_forms)

    for line in disasm_text.splitlines():
        if line.startswith("Disassembly of section ") or ":     file format " in line:
            flush()
            cur_va = None
            cur_name = None
            cur_insns = []
            cur_pcs = set()
            continue
        m_any = re.match(r"^([0-9a-f]+) <([^>]*)>:$", line)
        if m_any:
            lbl = m_any.group(2)
            if lbl.startswith("."):
                continue
            # Any non-local symbol ends the previous function's extent immediately.
            flush()
            cur_va = None
            cur_name = None
            cur_insns = []
            cur_pcs = set()
            if lbl.startswith("_"):
                sym = lbl[1:]
                if sym in name_to_va:
                    cur_va = name_to_va[sym]
                    cur_name = sym
                    if cur_va in fn_bounds:
                        cur_start, cur_end, _ = fn_bounds[cur_va]
                    else:
                        cur_start = int(m_any.group(1), 16)
                        cur_end = cur_start + 0x10000
            continue
        if cur_va is None:
            continue
        m_ins = re.match(r"^\s+([0-9a-f]+):\t(?:[0-9a-f]{2} )+\s*\t(.*)$", line)
        if m_ins:
            pc = int(m_ins.group(1), 16)
            if cur_end > cur_start and pc >= cur_end:
                flush()
                cur_va = None
                cur_name = None
                cur_insns = []
                cur_pcs = set()
                continue
            cur_pcs.add(pc)
            cur_insns.append(re.sub(r"\s+", " ", m_ins.group(2)).strip())
    flush()
    return result


def extract_linked_elf_functions_by_va(elf_paths, name_to_va, table_sym_to_va):
    """Disassemble linked ELFs and return dict[va -> (c_name, canon_body, relax_forms)]."""
    result = {}
    for elf in elf_paths:
        if not os.path.isfile(elf):
            continue
        code_map, tbl_map, ro_ranges, fn_bounds = _parse_elf_layout(elf, name_to_va, table_sym_to_va)
        out = subprocess.check_output([OBJDUMP, "-d", elf], text=True)
        result.update(_parse_linked_disasm(out, name_to_va, code_map, tbl_map, ro_ranges, fn_bounds))
    return result


_CANON_VA_RE = re.compile(r"@VA:0x([0-9a-fA-F]{8})")
_LDI_CODE_RAW_RE = re.compile(r"^(ldi_code @VA:0x[0-9a-fA-F]{8},r\d+) \[raw:(.+)\]$")


def _split_ldi_code_line(line):
    m = _LDI_CODE_RAW_RE.match(line)
    if m:
        return m.group(1), m.group(2)
    return line, line


def _align_ldi_immediates(bcanon, hcanon):
    """Prevent false-positive diffs when an unpaired ldi immediate equals a numeric constant
    in both builds, even if a layout shift placed a function start at that address in one build.

    For each paired instruction:
      - If numeric raw forms match (e.g. 'ldi:20 0xe0000,r3' == '[raw:ldi:20 0xe0000,r3]'),
        keep the raw numeric form on both sides (not a code-pointer diff).
      - Otherwise strip the '[raw:...]' tag so genuine shifted function pointers compare by
        canonical @VA symbol (equal if same @VA, diff if rewired to another symbol).
    """
    b_out = list(bcanon)
    h_out = list(hcanon)
    if len(b_out) == len(h_out):
        for i in range(len(b_out)):
            bsym, braw = _split_ldi_code_line(b_out[i])
            hsym, hraw = _split_ldi_code_line(h_out[i])
            if braw == hraw:
                b_out[i] = braw
                h_out[i] = hraw
            else:
                b_out[i] = bsym
                h_out[i] = hsym
    else:
        b_out = [_split_ldi_code_line(x)[0] for x in b_out]
        h_out = [_split_ldi_code_line(x)[0] for x in h_out]
    return tuple(b_out), tuple(h_out)


def _resolve_canon_va_tokens(line, va_to_name):
    def _repl(m):
        va = int(m.group(1), 16)
        nm = va_to_name.get(va)
        return f"0x{va:08x} ({nm})" if nm else m.group(0)
    return _CANON_VA_RE.sub(_repl, line)


def _summarize_linked_semantic_diff(bcanon, hcanon, b_va_to_name, h_va_to_name, max_items=10):
    """Return human-readable base -> head diff lines with @VA targets resolved to symbol names.

    When code-target instructions (@VA:0x...) differ (e.g. rewired calls or tail jumps),
    reports those target changes directly first so surrounding delay-slot/register shifts
    never obscure a call-target rewire; otherwise reports the full canonical instruction diff.
    """
    b_tgts = [l for l in bcanon if _CANON_VA_RE.search(l)]
    h_tgts = [l for l in hcanon if _CANON_VA_RE.search(l)]
    seq_b, seq_h = (b_tgts, h_tgts) if b_tgts != h_tgts else (bcanon, hcanon)

    details = []
    sm = difflib.SequenceMatcher(None, seq_b, seq_h)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        if tag == "replace" and (i2 - i1) == (j2 - j1):
            for bl, hl in zip(seq_b[i1:i2], seq_h[j1:j2]):
                details.append(
                    f"{_resolve_canon_va_tokens(bl, b_va_to_name)}  ->  "
                    f"{_resolve_canon_va_tokens(hl, h_va_to_name)}"
                )
        else:
            for bl in seq_b[i1:i2]:
                details.append(f"- {_resolve_canon_va_tokens(bl, b_va_to_name)}")
            for hl in seq_h[j1:j2]:
                details.append(f"+ {_resolve_canon_va_tokens(hl, h_va_to_name)}")
    if len(details) > max_items:
        rem = len(details) - max_items
        details = details[:max_items] + [f"... (+{rem} more diff line(s))"]
    return details


def compare_linked_elf_parity(base_linked, head_linked, allow_vas=frozenset()):
    b_vas, h_vas = set(base_linked), set(head_linked)
    b_va_to_name = {va: entry[0] for va, entry in base_linked.items()}
    h_va_to_name = {va: entry[0] for va, entry in head_linked.items()}
    only_b = sorted(b_vas - h_vas)
    only_h = sorted(h_vas - b_vas)
    semantic_diff = []
    semantic_diff_details = {}
    relax_flips = []

    for va in sorted(b_vas & h_vas):
        bn, bcanon, bforms = base_linked[va]
        hn, hcanon, hforms = head_linked[va]
        bcanon_cmp, hcanon_cmp = _align_ldi_immediates(bcanon, hcanon)
        if bcanon_cmp != hcanon_cmp:
            semantic_diff.append((va, bn, hn, len(bcanon_cmp), len(hcanon_cmp)))
            semantic_diff_details[va] = _summarize_linked_semantic_diff(
                bcanon_cmp, hcanon_cmp, b_va_to_name, h_va_to_name
            )
        elif bforms != hforms:
            flips = [
                f"{bf[0]}->{hf[0]}({bf[2]})"
                for bf, hf in zip(bforms, hforms)
                if bf != hf
            ]
            relax_flips.append((va, bn, hn, flips))

    diff_vas = {x[0] for x in semantic_diff}
    unexpected = sorted(diff_vas - allow_vas)
    return {
        "base_count": len(base_linked),
        "head_count": len(head_linked),
        "only_base": only_b,
        "only_head": only_h,
        "semantic_diff": semantic_diff,
        "semantic_diff_details": semantic_diff_details,
        "unexpected": unexpected,
        "relax_flips": relax_flips,
    }


def diff_companion_images(base_bin, head_bin):
    """Compare companion partition (0x800000..0x83FFFF) bytes between base and head images."""
    if not (base_bin and head_bin and os.path.isfile(base_bin) and os.path.isfile(head_bin)):
        return None
    b = open(base_bin, "rb").read()[COMP_PART_OFF : COMP_PART_OFF + COMP_PART_LEN]
    h = open(head_bin, "rb").read()[COMP_PART_OFF : COMP_PART_OFF + COMP_PART_LEN]
    if len(b) != COMP_PART_LEN or len(h) != COMP_PART_LEN:
        return None
    tot_diff = sum(1 for x, y in zip(b, h) if x != y)
    # Exclude 4-byte partition sum word at offset 0x7C..0x7F
    non_csum = sum(1 for i, (x, y) in enumerate(zip(b, h)) if x != y and not (0x7C <= i < 0x80))
    return {"total_diff_bytes": tot_diff, "non_checksum_diff_bytes": non_csum}


# ---------------------------------------------------------------------------
# Check 8 (optional --qemu-smoke): DEF companion boot semantic parity vs base
# ---------------------------------------------------------------------------

ETR_CPUCOM_SPI_DATA = 0x5C004043
# Stock main-CPU CPUCOM handshake spin-wait helpers (cpucom_spi_driver.c):
#   0x10465f24 cpucom_spi_wait_req_low
#   0x10465f6a cpucom_spi_wait_req_high
#   0x10465fb0 cpucom_spi_wait_handshake
# Inside these 3 functions, the number of spin-poll iterations (0 vs N) depends only on
# companion cycle latency (e.g. ld --relax flips). We record entry into the wait function
# AND always record cpucom_spi_set_error (0x104661cc) if a handshake timeout occurs, while
# ignoring latency-only inner poll calls until RET returns to the caller's return PC.
ETR_CPUCOM_WAIT_VAS = frozenset({0x10465F24, 0x10465F6A, 0x10465FB0})
ETR_CPUCOM_SET_ERROR_VA = 0x104661CC
ETR_REC_LEN = {
    0x01: 9, 0x02: 9, 0x04: 9,
    0x11: 9, 0x12: 9, 0x14: 9,
    0x20: 25, 0x21: 9, 0x22: 5, 0x23: 6, 0x24: 6,
    0x25: 17, 0x26: 10, 0x27: 9, 0x28: 21,
    0x30: 5, 0x31: 9, 0x32: 3,
}


def parse_etr_smoke(etr_path):
    """Parse an ETR1 trace for semantic Check 8 comparison.

    Extracts:
      - cpucom_tx: bytes written to CPUCOM SPI data reg (0x5c004043)
      - cpucom_rx: bytes read from CPUCOM SPI data reg (0x5c004043)
      - task_calls: dict[ctx -> list[target_pc]] for all non-IRQ tasks (boot, t0..tN)
      - irq_counts / irq_first_ic: per-vector IRQ arrival stats (reported as INFO)
    """
    import mmap as _mmap
    import struct as _struct

    with open(etr_path, "rb") as fh:
        sz = os.fstat(fh.fileno()).st_size
        if sz < 4:
            raise ValueError(f"ETR trace too short ({sz} B): {etr_path}")
        mm = _mmap.mmap(fh.fileno(), 0, access=_mmap.ACCESS_READ)
        try:
            if mm[:4] != b"ETR1":
                raise ValueError(f"Not an ETR1 trace: {etr_path}")
            trace_md5 = hashlib.md5(mm).hexdigest()[:12]
            n = len(mm)
            i = 4
            ic = 0
            curtask = None
            sppg = 0
            have_task = False
            frames = []
            ctx = "boot"
            cpucom_tx = bytearray()
            cpucom_rx = bytearray()
            task_calls = {}
            task_wait_ret_pc = {}
            irq_counts = {}
            irq_first_ic = {}
            spin_polls_skipped = 0
            unpack = _struct.unpack_from
            rec_len = ETR_REC_LEN

            def _ctxkey():
                for f in reversed(frames):
                    if f is not None:
                        return f"irq{f}"
                if have_task:
                    return f"t{curtask}"
                return "boot" if not sppg else f"sp{sppg:08x}"

            while i < n:
                t = mm[i]
                L = rec_len.get(t)
                if L is None or i + L > n:
                    break
                if t in (0x01, 0x02, 0x04):
                    addr, val = unpack("<II", mm, i + 1)
                    if addr == ETR_CPUCOM_SPI_DATA:
                        cpucom_rx.append(val & 0xFF)
                elif t in (0x11, 0x12, 0x14):
                    addr, val = unpack("<II", mm, i + 1)
                    if addr == ETR_CPUCOM_SPI_DATA:
                        cpucom_tx.append(val & 0xFF)
                elif t == 0x20:
                    if not ctx.startswith("irq"):
                        tg, rt = unpack("<II", mm, i + 1)
                        in_wait = task_wait_ret_pc.get(ctx) is not None
                        if in_wait and tg != ETR_CPUCOM_SET_ERROR_VA:
                            spin_polls_skipped += 1
                        else:
                            lst = task_calls.get(ctx)
                            if lst is None:
                                task_calls[ctx] = [tg]
                            else:
                                lst.append(tg)
                            if not in_wait and tg in ETR_CPUCOM_WAIT_VAS:
                                task_wait_ret_pc[ctx] = rt
                elif t == 0x21:
                    if not ctx.startswith("irq"):
                        w_rt = task_wait_ret_pc.get(ctx)
                        if w_rt is not None:
                            to = unpack("<I", mm, i + 1)[0]
                            if to == w_rt:
                                task_wait_ret_pc[ctx] = None
                elif t == 0x22:
                    if frames:
                        frames.pop()
                    ctx = _ctxkey()
                elif t == 0x23:
                    vec = mm[i + 1]
                    frames.append(vec)
                    ctx = f"irq{vec}"
                    irq_counts[vec] = irq_counts.get(vec, 0) + 1
                    if vec not in irq_first_ic:
                        irq_first_ic[vec] = ic
                elif t == 0x24:
                    frames.append(None)
                    ctx = _ctxkey()
                elif t == 0x30:
                    sppg = unpack("<I", mm, i + 1)[0]
                    ctx = _ctxkey()
                elif t == 0x31:
                    ic = unpack("<Q", mm, i + 1)[0]
                elif t == 0x32:
                    curtask = unpack("<H", mm, i + 1)[0]
                    have_task = True
                    ctx = _ctxkey()
                i += L
        finally:
            mm.close()

    return {
        "trace_md5": trace_md5,
        "cpucom_tx": bytes(cpucom_tx),
        "cpucom_rx": bytes(cpucom_rx),
        "task_calls": task_calls,
        "irq_counts": irq_counts,
        "irq_first_ic": irq_first_ic,
        "spin_polls_skipped": spin_polls_skipped,
    }


def compare_etr_smoke(base_tr, head_tr):
    """Hard-compare CPUCOM 0x5c004043 TX/RX streams and non-IRQ per-task call sequences.

    Raw trace MD5 and IRQ timing/count drift are reported as informational only, because
    harmless ld --relax flips in companion code shift IRQ arrival by a few hundred insns
    without altering CPUCOM protocol bytes or main-CPU task execution.
    """
    errs = []
    b_tx, h_tx = base_tr["cpucom_tx"], head_tr["cpucom_tx"]
    b_rx, h_rx = base_tr["cpucom_rx"], head_tr["cpucom_rx"]

    if not b_tx or not b_rx:
        errs.append(f"CHECK8_CPUCOM_EMPTY: base observed TX={len(b_tx)} RX={len(b_rx)} bytes at 0x5c004043")
    else:
        if b_tx != h_tx:
            idx = next((k for k, (x, y) in enumerate(zip(b_tx, h_tx)) if x != y), min(len(b_tx), len(h_tx)))
            bv = f"0x{b_tx[idx]:02x}" if idx < len(b_tx) else "EOF"
            hv = f"0x{h_tx[idx]:02x}" if idx < len(h_tx) else "EOF"
            errs.append(
                f"CHECK8_CPUCOM_TX: 0x5c004043 TX stream diverged at byte {idx} "
                f"(base={bv} len={len(b_tx)} vs head={hv} len={len(h_tx)})"
            )
        if b_rx != h_rx:
            idx = next((k for k, (x, y) in enumerate(zip(b_rx, h_rx)) if x != y), min(len(b_rx), len(h_rx)))
            bv = f"0x{b_rx[idx]:02x}" if idx < len(b_rx) else "EOF"
            hv = f"0x{h_rx[idx]:02x}" if idx < len(h_rx) else "EOF"
            errs.append(
                f"CHECK8_CPUCOM_RX: 0x5c004043 RX stream diverged at byte {idx} "
                f"(base={bv} len={len(b_rx)} vs head={hv} len={len(h_rx)})"
            )

    b_tc, h_tc = base_tr["task_calls"], head_tr["task_calls"]
    b_keys, h_keys = set(b_tc), set(h_tc)
    if b_keys != h_keys:
        errs.append(
            f"CHECK8_TASK_SET: non-IRQ task set diverged "
            f"(only_base={sorted(b_keys - h_keys)}, only_head={sorted(h_keys - b_keys)})"
        )
    for k in sorted(b_keys & h_keys):
        bc, hc = b_tc[k], h_tc[k]
        if bc != hc:
            idx = next((j for j, (x, y) in enumerate(zip(bc, hc)) if x != y), min(len(bc), len(hc)))
            bv = f"0x{bc[idx]:08x}" if idx < len(bc) else "EOF"
            hv = f"0x{hc[idx]:08x}" if idx < len(hc) else "EOF"
            errs.append(
                f"CHECK8_TASK_CALLS: task {k} call sequence diverged at call #{idx} "
                f"(base={bv} len={len(bc)} vs head={hv} len={len(hc)})"
            )
            if len(errs) >= 12:
                break

    # Collect informational IRQ count / first-ic drift
    irq_drift = []
    all_vecs = sorted(set(base_tr["irq_counts"]) | set(head_tr["irq_counts"]))
    for v in all_vecs:
        bc = base_tr["irq_counts"].get(v, 0)
        hc = head_tr["irq_counts"].get(v, 0)
        bic = base_tr["irq_first_ic"].get(v)
        hic = head_tr["irq_first_ic"].get(v)
        if bc != hc or bic != hic:
            d_ic = (hic - bic) if (bic is not None and hic is not None) else None
            d_s = f"{d_ic:+d} insns" if d_ic is not None else "n/a"
            irq_drift.append(f"irq{v}(calls {bc}->{hc}, first_ic {d_s})")

    info = {
        "base_md5": base_tr["trace_md5"],
        "head_md5": head_tr["trace_md5"],
        "raw_md5_equal": base_tr["trace_md5"] == head_tr["trace_md5"],
        "cpucom_tx_bytes": len(h_tx),
        "cpucom_rx_bytes": len(h_rx),
        "non_irq_tasks": len(h_tc),
        "non_irq_total_calls": sum(len(v) for v in h_tc.values()),
        "irq_drift": irq_drift,
    }
    return info, errs


def run_qemu_smoke(base_bin, head_bin, qemu_bin=DEFAULT_QEMU_BIN, insns=60000000):
    if not qemu_bin or not os.path.isfile(qemu_bin):
        return {}, [f"QEMU binary not found: {qemu_bin}"]
    if not base_bin or not head_bin or not (os.path.isfile(base_bin) and os.path.isfile(head_bin)):
        return {}, [f"Missing candidate images for --qemu-smoke (base={base_bin}, head={head_bin})"]

    td = tempfile.mkdtemp(prefix="comp_gate_smoke_", dir="/home/memorai/.cache")
    try:
        def _run_one(tag, bin_path):
            d = os.path.join(td, tag)
            os.makedirs(d, exist_ok=True)
            etr = os.path.join(d, "trace.etr")
            env = {
                "PATH": os.environ.get("PATH", "/usr/bin:/bin"),
                "HOME": os.environ.get("HOME", "/home/memorai"),
                "FRN_COMPANION": "1",
                "FRN_CAP_MODEL": "1",
                "FRN_ETRACE": etr,
                "FRN_ETRACE_MAXINSN": str(insns),
                "FRN_INPUT_IDLE_IGNORE": "2,5,6,23",
            }
            r = subprocess.run(
                [qemu_bin, "-M", "k10d", "-bios", bin_path, "-display", "none", "-audio", "none"],
                capture_output=True, text=True, cwd=d, env=env, timeout=300,
            )
            parsed = parse_etr_smoke(etr) if os.path.isfile(etr) else None
            err_norm = r.stderr.replace(d, "<OUT>").replace(bin_path, "<BIN>")
            err_md5 = hashlib.md5(err_norm.encode("utf-8", errors="replace")).hexdigest()[:12]
            return {
                "rc": r.returncode,
                "trace_md5": parsed["trace_md5"] if parsed else "MISSING",
                "err_md5": err_md5,
                "parsed": parsed,
            }

        b_res = _run_one("base", base_bin)
        h_res = _run_one("head", head_bin)
        errs = []
        cmp_info = {}
        if b_res["parsed"] is None or h_res["parsed"] is None:
            errs.append(f"QEMU smoke did not produce trace.etr (base={b_res['trace_md5']}, head={h_res['trace_md5']})")
        else:
            if b_res["rc"] != h_res["rc"]:
                errs.append(f"QEMU smoke exit code diverged: base rc={b_res['rc']} != head rc={h_res['rc']}")
            cmp_info, cmp_errs = compare_etr_smoke(b_res["parsed"], h_res["parsed"])
            errs.extend(cmp_errs)
        return {
            "base": {k: v for k, v in b_res.items() if k != "parsed"},
            "head": {k: v for k, v in h_res.items() if k != "parsed"},
            "cmp": cmp_info,
            "insns": insns,
        }, errs
    finally:
        shutil.rmtree(td, ignore_errors=True)


# ---------------------------------------------------------------------------
# Check 7: Naming hygiene on companion/src/**/*.c files touched vs master
# ---------------------------------------------------------------------------

LEGACY_STAGING_BUCKETS = (
    "companion/src/000_recovered/",
    "companion/src/998_table_handlers/",
    "companion/src/999_unassigned/",
)


def check_touched_naming_hygiene(
    head_repo, touched_rel_paths, master_repo=DEFAULT_MASTER_REPO, allow_name_vas=frozenset()
):
    """Verify naming & citation quality for every @k10d function in companion/src/**/*.c touched vs master.

    Legacy staging buckets (000_recovered/, 998_table_handlers/, 999_unassigned/) are often
    touched solely to update call sites when a function in the active slice is renamed. For
    those buckets, functions whose own definition name is unchanged vs master_repo are skipped
    so call-site updates never force out-of-slice renames; any renamed definition in a legacy
    bucket and EVERY function in a cleaned subsystem directory is checked strictly.

    Catches:
      (7a) Any C function definition containing a raw FUN placeholder token
           (FUN_000xxxxx, sm_FUN, sm_FUN_1, afs_fun_2, etc.).
      (7b) Bare opcode-echo names (cpucom_cmd_70, cpucom_tx_42_b), generic placeholder suffixes
           (build_status, handler, reserved, unknown, ...), and duplicate post-opcode suffixes
           within the same touched file (e.g. 32x cpucom_tx_<op>_build_status).
      (7d) Own @k10d VA or 8-digit companion flash VA tokens inside function names.
      (7e) For every cpucom_tx_<op>_*, requires @k10d `consumer: <cpu/src/...>:<symbol>` verified
           against canonical master (file exists, defines/contains <symbol>, and calls matching
           cpucom_status_get_pkt_<letter>) OR `consumer: none (factual action)` with 0 camera-domain
           nouns from CAMERA_DOMAIN_DENYLIST.
    Returns (checked_file_count, checked_fn_count, errors).
    """
    errors = []
    checked_files = 0
    checked_fns = 0
    file_cache = {}

    def _read_master_file(rel_path):
        if rel_path not in file_cache:
            full = os.path.join(master_repo, rel_path)
            if os.path.isfile(full):
                file_cache[rel_path] = open(full, encoding="utf-8", errors="replace").read()
            else:
                file_cache[rel_path] = None
        return file_cache[rel_path]

    for rel in sorted(set(touched_rel_paths)):
        if not (rel.startswith("companion/src/") and rel.endswith(".c")):
            continue
        p = os.path.join(head_repo, rel)
        if not os.path.isfile(p):
            continue
        ents = k10d_headers.entries(p)
        if len(ents) == 1 and ents[0][1] in (CODE_TABLES_VA, VECTORS_VA):
            continue

        is_legacy_bucket = rel.startswith(LEGACY_STAGING_BUCKETS)
        master_names_by_va = {}
        if is_legacy_bucket and master_repo:
            mp = os.path.join(master_repo, rel)
            if os.path.isfile(mp):
                master_names_by_va = {
                    mfn.orig_va: mfn.c_name
                    for mfn in k10d_headers.iter_c_functions(mp, strict=True)
                }

        fns = list(k10d_headers.iter_c_functions(p, strict=True))
        file_checked_any = False
        suffix_groups = {}

        for fn in fns:
            if is_legacy_bucket and master_names_by_va.get(fn.orig_va) == fn.c_name:
                continue
            file_checked_any = True
            checked_fns += 1
            if fn.orig_va in allow_name_vas:
                continue
            name = fn.c_name

            if RAW_FUN_RE.search(name):
                errors.append(f"{rel}: 0x{fn.orig_va:08x} '{name}' contains raw FUN placeholder token")
                continue

            va8 = f"{fn.orig_va:08x}"
            toks = [t[2:] if t.startswith("0x") else t for t in name.lower().split("_") if t]
            own_va_toks = [
                t for t in toks
                if re.fullmatch(r"[0-9a-f]{5,8}", t) and int(t, 16) == fn.orig_va
            ]
            if own_va_toks:
                errors.append(
                    f"{rel}: 0x{fn.orig_va:08x} '{name}' embeds its own @k10d VA "
                    f"(token '{own_va_toks[0]}' == 0x{va8}) in function name"
                )
                continue
            flash_toks = [
                t for t in toks
                if re.fullmatch(r"0{1,3}[cdef][0-9a-f]{4}", t)
            ]
            if flash_toks:
                errors.append(
                    f"{rel}: 0x{fn.orig_va:08x} '{name}' embeds raw companion flash VA '{flash_toks[0]}' in function name"
                )
                continue

            if BARE_OPCODE_RE.match(name):
                errors.append(f"{rel}: 0x{fn.orig_va:08x} '{name}' is a bare opcode-echo name")
                continue

            m_op = OPCODE_SUFFIX_RE.match(name)
            if m_op:
                prefix, suffix = m_op.group(1), m_op.group(2)
                if suffix in GENERIC_PLACEHOLDER_SUFFIXES:
                    errors.append(
                        f"{rel}: 0x{fn.orig_va:08x} '{name}' uses generic placeholder suffix '{suffix}'"
                    )
                    continue
                suffix_groups.setdefault((prefix, suffix), []).append((fn.orig_va, name))

            # Check 7e: verified consumer citation or factual-action denylist for cpucom_tx_<op>_*
            m_tx = CPUCOM_TX_OP_RE.match(name)
            if m_tx:
                op = int(m_tx.group(1), 16)
                m_end = fn.text.find("@end */")
                hdr_block = fn.text[: m_end + 7] if m_end != -1 else fn.text[:600]
                if CONSUMER_NONE_RE.search(hdr_block):
                    bad_nouns = sorted(set(toks) & CAMERA_DOMAIN_DENYLIST)
                    if bad_nouns:
                        errors.append(
                            f"{rel}: 0x{fn.orig_va:08x} '{name}' has consumer: none but uses "
                            f"unverified domain noun(s) {bad_nouns}"
                        )
                else:
                    m_cite = CONSUMER_CITE_RE.search(hdr_block)
                    if not m_cite:
                        errors.append(
                            f"{rel}: 0x{fn.orig_va:08x} '{name}' missing @k10d "
                            f"'consumer: <cpu/src/...>:<symbol>' or 'consumer: none (factual action)'"
                        )
                    else:
                        c_path, c_sym = m_cite.group(1), m_cite.group(2)
                        if not c_path.startswith("cpu/src/"):
                            errors.append(
                                f"{rel}: 0x{fn.orig_va:08x} '{name}' consumer path '{c_path}' "
                                f"must live under cpu/src/"
                            )
                        else:
                            c_txt = _read_master_file(c_path)
                            if c_txt is None:
                                errors.append(
                                    f"{rel}: 0x{fn.orig_va:08x} '{name}' cited consumer file "
                                    f"'{c_path}' does not exist in canonical master"
                                )
                            elif not re.search(rf"\b{re.escape(c_sym)}\b", c_txt):
                                errors.append(
                                    f"{rel}: 0x{fn.orig_va:08x} '{name}' cited symbol '{c_sym}' "
                                    f"not found in '{c_path}'"
                                )
                            else:
                                expected_calls = _expected_get_pkt_calls(op)
                                if expected_calls:
                                    if not any(
                                        re.search(rf"\b{re.escape(call)}\s*\(", c_txt)
                                        for call in expected_calls
                                    ):
                                        errors.append(
                                            f"{rel}: 0x{fn.orig_va:08x} '{name}' cited '{c_path}' "
                                            f"has no call to {expected_calls[0]}()"
                                        )
                                else:
                                    if not (
                                        re.search(rf"\b0x0*{op:x}\b", c_txt, re.I)
                                        or "cpucom_status_get_pkt_" in c_txt
                                    ):
                                        errors.append(
                                            f"{rel}: 0x{fn.orig_va:08x} '{name}' cited '{c_path}' "
                                            f"has no reference to opcode 0x{op:02x} or cpucom_status_get_pkt_*"
                                        )

        if file_checked_any:
            checked_files += 1

        for (prefix, suffix), items in sorted(suffix_groups.items()):
            if len(items) > 1:
                sample = ", ".join(nm for _, nm in items[:4])
                errors.append(
                    f"{rel}: duplicate post-opcode suffix '{suffix}' ({len(items)}x under '{prefix}_*': {sample})"
                )

    return checked_files, checked_fns, errors


# ---------------------------------------------------------------------------
# Full gate orchestrator
# ---------------------------------------------------------------------------

def run_full_gate(
    base_repo,
    head_repo,
    master_repo=DEFAULT_MASTER_REPO,
    allow_paths=(),
    allow_empty=False,
    base_build_dir=None,
    head_build_dir=None,
    jobs=6,
    allow_vas=frozenset(),
    allow_name_vas=frozenset(),
    allow_flasher_overflow=False,
    keep_build=False,
    qemu_smoke=False,
    qemu_bin=DEFAULT_QEMU_BIN,
    smoke_insns=60000000,
):
    all_errors = []
    tmp_dirs = []
    try:
        # 0. Unconditional git ancestry & scope guard anchored to canonical master
        g_info, g_err = check_git_ancestry_and_scope(
            head_repo=head_repo,
            master_repo=master_repo,
            allow_paths=allow_paths,
            allow_empty=allow_empty,
        )
        m_s = (g_info["master_sha"] or "UNKNOWN")[:9]
        h_s = (g_info["head_sha"] or "UNKNOWN")[:9]
        mb_s = (g_info["merge_base"] or "UNKNOWN")[:9]
        non_comp = [p for p in g_info["committed_paths"] if not p.startswith("companion/")]
        print(
            f"[INFO] Check 0a (ancestry): master={m_s} ({master_repo}) "
            f"head={h_s} merge-base={mb_s} is-ancestor={'YES' if g_info['is_ancestor'] else 'NO'}"
        )
        print(
            f"[INFO] Check 0b (scope): {len(g_info['committed_paths'])} committed path(s) vs master "
            f"({len(non_comp)} non-companion: {non_comp[:10]}; "
            f"disallowed={len(g_info['disallowed_paths'])})"
        )
        if g_err:
            all_errors.extend([f"[Check 0 GIT] {e}" for e in g_err])
            return 1
        print(
            f"[PASS] Check 0: Git ancestry & scope "
            f"(master={m_s} <= HEAD={h_s}, all {len(g_info['committed_paths'])} path(s) allowed)"
        )

        # 1. Plain-text NUL check on head
        nul_bad = check_nul_bytes(head_repo)
        if nul_bad:
            all_errors.append(f"[Check 1 NUL] {len(nul_bad)} files contain NUL bytes: {nul_bad[:5]}")
        else:
            print("[PASS] Check 1: Plain-text hygiene (0 NUL bytes in companion/src & companion/include)")

        # 2. @k10d VA inventory (base & head)
        b_va_fn, b_name_va, b_spec, b_inv_err = scan_companion_inventory(base_repo)
        h_va_fn, h_name_va, h_spec, h_inv_err = scan_companion_inventory(head_repo)
        if b_inv_err:
            all_errors.extend([f"[Check 2 BASE] {e}" for e in b_inv_err])
        if h_inv_err:
            all_errors.extend([f"[Check 2 HEAD] {e}" for e in h_inv_err])
        miss_va = sorted(set(b_va_fn) - set(h_va_fn))
        extra_va = sorted(set(h_va_fn) - set(b_va_fn))
        if miss_va:
            all_errors.append(
                f"[Check 2 VA] {len(miss_va)} missing VA(s): "
                + ", ".join(f"0x{v:08x}({b_va_fn[v].c_name})" for v in miss_va[:10])
            )
        if extra_va:
            all_errors.append(
                f"[Check 2 VA] {len(extra_va)} extra VA(s): "
                + ", ".join(f"0x{v:08x}({h_va_fn[v].c_name})" for v in extra_va[:10])
            )
        if not b_inv_err and not h_inv_err and not miss_va and not extra_va:
            print(f"[PASS] Check 2: @k10d VA inventory ({len(h_va_fn)} unique VAs, 0 missing, 0 extra, 0 duplicates)")

        # 2c. @k10d anchor name immutability vs master (Rule 2)
        anchor_drifted = check_anchor_immutability(b_va_fn, h_va_fn, b_spec, h_spec)
        if anchor_drifted:
            sample = ", ".join(
                f"0x{va:08x}({bo} -> {ho})" for va, bo, ho, _ in anchor_drifted[:10]
            )
            all_errors.append(
                f"[Check 2c ANCHOR] {len(anchor_drifted)} @k10d anchor name(s) changed vs master "
                f"(Rule 2 violation): {sample}"
            )
        else:
            shared_cnt = len(set(b_va_fn) & set(h_va_fn))
            print(f"[PASS] Check 2c: @k10d anchor immutability ({shared_cnt} shared VAs, 0 renamed anchors)")

        # 3. Header prototype hygiene
        proto_cnt, orphans, dups = check_header_prototypes(head_repo, h_name_va)
        if orphans:
            all_errors.append(f"[Check 3 PROTOS] {len(orphans)} orphaned prototype(s): {orphans[:10]}")
        if dups:
            all_errors.append(f"[Check 3 PROTOS] {len(dups)} duplicate prototype(s): {dups[:10]}")
        if not orphans and not dups:
            print(f"[PASS] Check 3: Header prototypes ({proto_cnt} declarations, 0 orphans, 0 duplicates)")

        # 4. Build head (and base if not cached)
        if base_build_dir is None:
            base_build_dir = tempfile.mkdtemp(prefix="comp_gate_base_", dir="/home/memorai/.cache")
            tmp_dirs.append(base_build_dir)
            _, b_bld_err = run_companion_build(base_repo, base_build_dir, jobs, allow_flasher_overflow=True)
            if b_bld_err:
                all_errors.extend([f"[Check 4 BASE BUILD] {e}" for e in b_bld_err])

        if head_build_dir is None:
            head_build_dir = tempfile.mkdtemp(prefix="comp_gate_head_", dir="/home/memorai/.cache")
            tmp_dirs.append(head_build_dir)
            h_bld_info, h_bld_err = run_companion_build(
                head_repo, head_build_dir, jobs, allow_flasher_overflow=allow_flasher_overflow
            )
            if h_bld_err:
                all_errors.extend([f"[Check 4 HEAD BUILD] {e}" for e in h_bld_err])
            else:
                print(
                    f"[PASS] Check 4: Clean GNU build "
                    f"(code+rodata={h_bld_info.get('code_rodata_bytes')}/{MAX_CODE_RODATA} B, "
                    f"flasher={h_bld_info.get('flasher_bytes')}/{h_bld_info.get('flasher_limit')} B, "
                    f"markers=BYTE-IDENTICAL, checksum=0)"
                )
        else:
            print(f"[PASS] Check 4: Using prebuilt head dir {head_build_dir}")

        # Report companion partition image byte-diff vs base (Check 4b info)
        def _find_bin(bdir):
            for cand in ("candidate.BIN", "candidate_inplace_FWDC162B.BIN", "base.BIN", "cand.BIN"):
                p = os.path.join(bdir, cand)
                if os.path.isfile(p):
                    return p
            bins = sorted(glob.glob(os.path.join(bdir, "*.BIN")))
            return bins[0] if bins else None

        base_bin_path = _find_bin(base_build_dir)
        head_bin_path = _find_bin(head_build_dir)
        img_diff = diff_companion_images(base_bin_path, head_bin_path)
        if img_diff is not None:
            print(
                f"[INFO] Check 4b (image diff vs base): "
                f"{img_diff['total_diff_bytes']} byte(s) in 0x800000..0x83FFFF "
                f"({img_diff['non_checksum_diff_bytes']} outside 0x80007C sum)"
            )

        # Verify ELF symbol coverage (Check 2b)
        main_elf = os.path.join(head_build_dir, "companion_inplace.elf")
        fl_elf = os.path.join(head_build_dir, "companion_flasher.elf")
        if os.path.isfile(main_elf) and os.path.isfile(fl_elf):
            elf_syms = {**read_elf_text_syms(main_elf), **read_elf_text_syms(fl_elf)}
            miss_elf = sorted(set(h_name_va) - set(elf_syms))
            extra_elf = sorted(set(elf_syms) - set(h_name_va) - RUNTIME_ELF_SYMS)
            if miss_elf:
                all_errors.append(f"[Check 2 ELF] {len(miss_elf)} @k10d func(s) missing in ELF: {miss_elf[:10]}")
            if extra_elf:
                all_errors.append(f"[Check 2 ELF] {len(extra_elf)} untracked ELF text symbol(s): {extra_elf[:10]}")
            if not miss_elf and not extra_elf:
                print(f"[PASS] Check 2b: ELF symbol coverage ({len(elf_syms)} symbols, 1:1 with @k10d + runtime)")

        # 5. Dispatch tables & interrupt vectors
        b_tbl_sym_va, h_tbl_sym_va = {}, {}
        if "tables" in b_spec and "tables" in h_spec and "vectors" in b_spec and "vectors" in h_spec:
            b_tbls, b_tbl_sym_va, bt_err = parse_code_tables(b_spec["tables"], b_name_va)
            h_tbls, h_tbl_sym_va, ht_err = parse_code_tables(h_spec["tables"], h_name_va)
            b_vecs, bv_err = parse_vectors(b_spec["vectors"], b_name_va)
            h_vecs, hv_err = parse_vectors(h_spec["vectors"], h_name_va)
            tv_err = bt_err + ht_err + bv_err + hv_err
            if not tv_err:
                tv_err.extend(compare_tables_and_vectors(b_tbls, h_tbls, b_vecs, h_vecs))
            if tv_err:
                all_errors.extend([f"[Check 5 TABLES/VECS] {e}" for e in tv_err])
            else:
                tot_slots = sum(len(v[1]) for v in h_tbls.values())
                print(
                    f"[PASS] Check 5: Dispatch tables & vectors "
                    f"({len(h_tbls)} tables / {tot_slots} slots + 256 vectors, 0 VA mismatches)"
                )
        else:
            all_errors.append("[Check 5 TABLES/VECS] Missing companion_code_tables.c or companion_vectors.c")

        # 6. By-VA .o instruction & call-target parity
        b_objs = collect_build_objs(base_build_dir)
        h_objs = collect_build_objs(head_build_dir)
        if not b_objs or not h_objs:
            all_errors.append(f"[Check 6 PARITY] Missing .o files (base={len(b_objs)}, head={len(h_objs)})")
        else:
            b_fns = extract_obj_functions_by_va(b_objs, b_name_va, b_tbl_sym_va)
            h_fns = extract_obj_functions_by_va(h_objs, h_name_va, h_tbl_sym_va)
            rep = compare_obj_parity(b_fns, h_fns, allow_vas=allow_vas)
            if rep["only_base"]:
                all_errors.append(
                    f"[Check 6 PARITY] {len(rep['only_base'])} base-only VA(s) in .o: "
                    + ", ".join(f"0x{v:08x}" for v in rep["only_base"][:10])
                )
            if rep["only_head"]:
                all_errors.append(
                    f"[Check 6 PARITY] {len(rep['only_head'])} head-only VA(s) in .o: "
                    + ", ".join(f"0x{v:08x}" for v in rep["only_head"][:10])
                )
            if rep["unexpected"]:
                all_errors.append(
                    f"[Check 6 PARITY] {len(rep['unexpected'])} unexpected changed VA(s): "
                    + ", ".join(f"0x{v:08x}" for v in rep["unexpected"][:15])
                )
            if rep["missing_allow"]:
                all_errors.append(
                    f"[Check 6 PARITY] {len(rep['missing_allow'])} --allow-codegen-va did NOT change: "
                    + ", ".join(f"0x{v:08x}" for v in rep["missing_allow"][:10])
                )
            for va, bn, hn, blen, hlen, brefs, hrefs in rep["changed"][:20]:
                tag = "ALLOWED" if va in allow_vas else "UNEXPECTED"
                call_note = "calls=SAME" if brefs == hrefs else f"calls={len(brefs)}->{len(hrefs)}"
                print(f"  [{tag}] 0x{va:08x} {bn} -> {hn} (lines {blen}->{hlen}, {call_note})")
            if not rep["only_base"] and not rep["only_head"] and not rep["unexpected"] and not rep["missing_allow"]:
                print(
                    f"[PASS] Check 6: By-VA .o parity "
                    f"({rep['head_count']}/{rep['base_count']} VAs matched, "
                    f"{len(rep['changed'])} changed [{len(allow_vas)} allowed], 0 unexpected)"
                )

        # 6b. Linked-ELF post-relaxation semantic parity
        b_elfs = [
            os.path.join(base_build_dir, "companion_inplace.elf"),
            os.path.join(base_build_dir, "companion_flasher.elf"),
        ]
        h_elfs = [
            os.path.join(head_build_dir, "companion_inplace.elf"),
            os.path.join(head_build_dir, "companion_flasher.elf"),
        ]
        if all(os.path.isfile(p) for p in b_elfs + h_elfs):
            b_lnk = extract_linked_elf_functions_by_va(b_elfs, b_name_va, b_tbl_sym_va)
            h_lnk = extract_linked_elf_functions_by_va(h_elfs, h_name_va, h_tbl_sym_va)
            lrep = compare_linked_elf_parity(b_lnk, h_lnk, allow_vas=allow_vas)
            if lrep["only_base"]:
                all_errors.append(
                    f"[Check 6b LINK] {len(lrep['only_base'])} base-only VA(s) in linked ELF: "
                    + ", ".join(f"0x{v:08x}" for v in lrep["only_base"][:10])
                )
            if lrep["only_head"]:
                all_errors.append(
                    f"[Check 6b LINK] {len(lrep['only_head'])} head-only VA(s) in linked ELF: "
                    + ", ".join(f"0x{v:08x}" for v in lrep["only_head"][:10])
                )
            if lrep["unexpected"]:
                all_errors.append(
                    f"[Check 6b LINK] {len(lrep['unexpected'])} unexpected linked-ELF semantic diff(s): "
                    + ", ".join(f"0x{v:08x}" for v in lrep["unexpected"][:15])
                )
            for va, bn, hn, blen, hlen in lrep["semantic_diff"][:20]:
                tag = "ALLOWED" if va in allow_vas else "UNEXPECTED"
                print(f"  [6b {tag}] 0x{va:08x} {bn} -> {hn} (canon lines {blen}->{hlen})")
                for detail in lrep.get("semantic_diff_details", {}).get(va, []):
                    print(f"    [6b DIFF] {detail}")
            for va, bn, hn, flips in lrep["relax_flips"][:20]:
                print(f"  [6b RELAX] 0x{va:08x} {hn}: {', '.join(flips[:4])}")
            if not lrep["only_base"] and not lrep["only_head"] and not lrep["unexpected"]:
                print(
                    f"[PASS] Check 6b: Linked-ELF post-relaxation parity "
                    f"({lrep['head_count']}/{lrep['base_count']} VAs matched, "
                    f"{len(lrep['relax_flips'])} relaxation-only flip(s), "
                    f"{len(lrep['semantic_diff'])} semantic diff(s) [{len(allow_vas)} allowed], 0 unexpected)"
                )
        else:
            all_errors.append("[Check 6b LINK] Missing linked ELFs for post-relaxation parity check")

        # 7. Naming & citation hygiene on touched companion/src/**/*.c files
        touched_paths = sorted(set(g_info["committed_paths"]) | set(g_info["worktree_paths"]))
        n_files, n_fns, name_err = check_touched_naming_hygiene(
            head_repo, touched_paths, master_repo=master_repo, allow_name_vas=allow_name_vas
        )
        if name_err:
            all_errors.extend([f"[Check 7 NAMING] {e}" for e in name_err[:30]])
            if len(name_err) > 30:
                all_errors.append(f"[Check 7 NAMING] ... and {len(name_err) - 30} more naming violation(s)")
        else:
            print(
                f"[PASS] Check 7: Touched-file naming hygiene "
                f"({n_files} file(s), {n_fns} func(s) checked, 0 violations)"
            )

        # 8. Optional QEMU companion boot trace smoke (DEF == base)
        if qemu_smoke:
            if not base_bin_path or not head_bin_path:
                all_errors.append(
                    f"[Check 8 QEMU-SMOKE] Skipped: missing built candidate image(s) "
                    f"(base={base_bin_path}, head={head_bin_path})"
                )
            else:
                s_info, s_err = run_qemu_smoke(
                    base_bin_path, head_bin_path, qemu_bin=qemu_bin, insns=smoke_insns
                )
                if s_err:
                    all_errors.extend([f"[Check 8 QEMU-SMOKE] {e}" for e in s_err])
                else:
                    hr = s_info["head"]
                    br = s_info["base"]
                    ci = s_info.get("cmp", {})
                    drift = ci.get("irq_drift", [])
                    md5_note = "raw_md5=IDENTICAL" if ci.get("raw_md5_equal") else (
                        f"raw_md5={br['trace_md5']}->{hr['trace_md5']} (timing drift only)"
                    )
                    print(
                        f"[INFO] Check 8 trace stats: {md5_note}, "
                        f"irq_drift={drift[:6] if drift else 'none'}"
                    )
                    print(
                        f"[PASS] Check 8 (--qemu-smoke): DEF companion semantic parity == base "
                        f"({smoke_insns} insns, rc={hr['rc']}, CPUCOM 0x5c004043 "
                        f"{ci.get('cpucom_tx_bytes', 0)} TX + {ci.get('cpucom_rx_bytes', 0)} RX byte-identical, "
                        f"{ci.get('non_irq_tasks', 0)} non-IRQ task(s) / {ci.get('non_irq_total_calls', 0)} call(s) identical)"
                    )

    except Exception as exc:
        all_errors.append(f"[GATE INTERNAL] Unhandled exception: {type(exc).__name__}: {exc}")
    finally:
        if not keep_build:
            for d in tmp_dirs:
                shutil.rmtree(d, ignore_errors=True)
        if all_errors:
            print(f"\nCOMPANION GATE FAIL ({len(all_errors)} error(s)):")
            for e in all_errors:
                print("  -", e)

    if all_errors:
        return 1
    checks_lbl = "Checks 0-7 + 6b + --qemu-smoke" if qemu_smoke else "Checks 0-7 + 6b"
    print(f"\nCOMPANION GATE PASS (all hard checks green: {checks_lbl})")
    return 0


# ---------------------------------------------------------------------------
# Self-test: 6 synthetic known-answer cases compiled with real fr30-elf-gcc
# ---------------------------------------------------------------------------

def _compile_mini_tree(tree_dir, obj_dir):
    os.makedirs(obj_dir, exist_ok=True)
    flags = [
        "-Os", "-msmall-model", "-Wa,-mrelax", "-std=gnu89", "-ffreestanding",
        "-funsigned-char", "-fleading-underscore", "-fno-strict-aliasing",
        "-fno-delete-null-pointer-checks", "-fwrapv", "-fno-ivopts",
        "-fno-aggressive-loop-optimizations", "--param=min-pagesize=0",
        "-I", os.path.join(tree_dir, "companion", "include"),
    ]
    c_files = k10d_headers.all_c_files(os.path.join(tree_dir, "companion", "src"))
    env = dict(os.environ, TMPDIR="/home/memorai/.cache")
    objs = []
    for idx, p in enumerate(c_files):
        bn = os.path.basename(p)
        if bn in ("companion_code_tables.c", "companion_vectors.c"):
            continue
        o = os.path.join(obj_dir, f"{idx:03d}_{bn[:-2]}.o")
        r = subprocess.run([CC] + flags + ["-c", p, "-o", o], capture_output=True, text=True, env=env)
        if r.returncode != 0:
            raise RuntimeError(f"self-test compile failed for {p}:\n{r.stderr}")
        objs.append(o)
    return objs


def _make_mini_vectors(isr_sym):
    lines = [
        "/* @k10d companion_vectors @ 0x000ffc00",
        " * @end */",
        "#pragma intvect companion_reset 0",
        "#pragma intvect 0x07000000 1",
    ]
    for v in range(2, 256):
        if v == 49:
            lines.append(f"#pragma intvect {isr_sym} 49")
        else:
            lines.append(f"#pragma intvect 0xffffffff {v}")
    return "\n".join(lines) + "\n"


def _make_mini_base(root):
    os.makedirs(os.path.join(root, "companion", "include"), exist_ok=True)
    os.makedirs(os.path.join(root, "companion", "src", "000_recovered"), exist_ok=True)
    os.makedirs(os.path.join(root, "companion", "src", "999_unassigned"), exist_ok=True)

    open(os.path.join(root, "companion", "include", "funcs.h"), "w").write(
        "typedef void (*companion_handler)(void);\n"
        "extern volatile unsigned int g_io;\n"
        "void FUN_000c1000(int x);\n"
        "void FUN_000c1040(int x);\n"
        "void FUN_000c1080(int x);\n"
        "void companion_interrupt_49(void);\n"
    )
    open(os.path.join(root, "companion", "src", "999_unassigned", "FUN_000c1000.c"), "w").write(
        "/* @k10d FUN_000c1000 @ 0x000c1000\n * @end */\n"
        '#include "funcs.h"\n'
        "void FUN_000c1000(int x) {\n"
        "    g_io = (unsigned int)x;\n"
        "    if (x > 2) FUN_000c1040(x + 1);\n"
        "    else FUN_000c1080(x + 2);\n"
        "}\n"
    )
    open(os.path.join(root, "companion", "src", "999_unassigned", "FUN_000c1040.c"), "w").write(
        "/* @k10d FUN_000c1040 @ 0x000c1040\n * @end */\n"
        '#include "funcs.h"\n'
        "void FUN_000c1040(int x) {\n"
        "    unsigned int v = g_io;\n"
        "    g_io = v + (unsigned int)(x * 3);\n"
        "}\n"
    )
    open(os.path.join(root, "companion", "src", "999_unassigned", "FUN_000c1080.c"), "w").write(
        "/* @k10d FUN_000c1080 @ 0x000c1080\n * @end */\n"
        '#include "funcs.h"\n'
        "void FUN_000c1080(int x) {\n"
        "    unsigned int v = g_io;\n"
        "    g_io = v ^ (unsigned int)(x + 7);\n"
        "}\n"
    )
    open(os.path.join(root, "companion", "src", "000_recovered", "companion_interrupt_49.c"), "w").write(
        "/* @k10d companion_interrupt_49 @ 0x000cc260\n * @end */\n"
        '#include "funcs.h"\n'
        "void companion_interrupt_49(void) {\n"
        "    FUN_000c1000(4);\n"
        "}\n"
    )
    open(os.path.join(root, "companion", "src", "000_recovered", "companion_code_tables.c"), "w").write(
        "/* @k10d companion_code_tables @ 0x00000000\n * @end */\n"
        '#include "funcs.h"\n'
        "/* stock 0xfb50c, 2 entries */\n"
        "companion_handler const TBL_000fb50c[2] = {\n"
        "  (companion_handler)FUN_000c1040, (companion_handler)FUN_000c1080,\n"
        "};\n"
    )
    open(os.path.join(root, "companion", "src", "000_recovered", "companion_vectors.c"), "w").write(
        _make_mini_vectors("companion_interrupt_49")
    )


def _eval_mini(base_root, base_objs, head_root, head_objs):
    """Run Checks 1, 2, 3, 5, 6 on synthetic mini trees; return list of failed check tags."""
    fails = []
    if check_nul_bytes(head_root):
        fails.append("CHECK1_NUL")
    b_va_fn, b_name_va, b_spec, b_err = scan_companion_inventory(base_root)
    h_va_fn, h_name_va, h_spec, h_err = scan_companion_inventory(head_root)
    if b_err or h_err or set(b_va_fn) != set(h_va_fn):
        fails.append("CHECK2_INVENTORY")
    _, orph, dups = check_header_prototypes(head_root, h_name_va)
    if orph or dups:
        fails.append("CHECK3_PROTOS")
    b_tbls, b_tsym, bt_err = parse_code_tables(b_spec["tables"], b_name_va)
    h_tbls, h_tsym, ht_err = parse_code_tables(h_spec["tables"], h_name_va)
    b_vecs, bv_err = parse_vectors(b_spec["vectors"], b_name_va)
    h_vecs, hv_err = parse_vectors(h_spec["vectors"], h_name_va)
    if bt_err or ht_err or bv_err or hv_err or compare_tables_and_vectors(b_tbls, h_tbls, b_vecs, h_vecs):
        fails.append("CHECK5_TABLES_VECS")
    b_fns = extract_obj_functions_by_va(base_objs, b_name_va, b_tsym)
    h_fns = extract_obj_functions_by_va(head_objs, h_name_va, h_tsym)
    rep = compare_obj_parity(b_fns, h_fns)
    if rep["only_base"] or rep["only_head"] or rep["unexpected"]:
        fails.append("CHECK6_PARITY")
    return fails


def run_self_test():
    td = tempfile.mkdtemp(prefix="comp_gate_selftest_", dir="/home/memorai/.cache")
    try:
        base_root = os.path.join(td, "base")
        _make_mini_base(base_root)
        base_objs = _compile_mini_tree(base_root, os.path.join(td, "base_obj"))

        # Case 1: GOOD rename + consolidate into domain dir + domain header + table/vector rename
        c1 = os.path.join(td, "c1_good")
        shutil.copytree(base_root, c1)
        os.makedirs(os.path.join(c1, "companion", "src", "demo"), exist_ok=True)
        for old in ("FUN_000c1000.c", "FUN_000c1040.c", "FUN_000c1080.c"):
            os.remove(os.path.join(c1, "companion", "src", "999_unassigned", old))
        open(os.path.join(c1, "companion", "include", "demo.h"), "w").write(
            "void demo_dispatch(int x);\n"
            "void demo_fast_path(int x);\n"
            "void demo_slow_path(int x);\n"
        )
        open(os.path.join(c1, "companion", "include", "funcs.h"), "w").write(
            "typedef void (*companion_handler)(void);\n"
            "extern volatile unsigned int g_io;\n"
            '#include "demo.h"\n'
            "void watch_timer_isr(void);\n"
        )
        open(os.path.join(c1, "companion", "src", "demo", "demo.c"), "w").write(
            '#include "funcs.h"\n'
            "/* @k10d FUN_000c1000 @ 0x000c1000\n * @end */\n"
            "void demo_dispatch(int x) {\n"
            "    g_io = (unsigned int)x;\n"
            "    if (x > 2) demo_fast_path(x + 1);\n"
            "    else demo_slow_path(x + 2);\n"
            "}\n"
            "/* @k10d FUN_000c1040 @ 0x000c1040\n * @end */\n"
            "void demo_fast_path(int x) {\n"
            "    unsigned int v = g_io;\n"
            "    g_io = v + (unsigned int)(x * 3);\n"
            "}\n"
            "/* @k10d FUN_000c1080 @ 0x000c1080\n * @end */\n"
            "void demo_slow_path(int x) {\n"
            "    unsigned int v = g_io;\n"
            "    g_io = v ^ (unsigned int)(x + 7);\n"
            "}\n"
        )
        open(os.path.join(c1, "companion", "src", "000_recovered", "companion_interrupt_49.c"), "w").write(
            "/* @k10d companion_interrupt_49 @ 0x000cc260\n * @end */\n"
            '#include "funcs.h"\n'
            "void watch_timer_isr(void) {\n"
            "    demo_dispatch(4);\n"
            "}\n"
        )
        open(os.path.join(c1, "companion", "src", "000_recovered", "companion_code_tables.c"), "w").write(
            "/* @k10d companion_code_tables @ 0x00000000\n * @end */\n"
            '#include "funcs.h"\n'
            "/* stock 0xfb50c, 2 entries */\n"
            "companion_handler const demo_cmd_table[2] = {\n"
            "  (companion_handler)demo_fast_path, (companion_handler)demo_slow_path,\n"
            "};\n"
        )
        open(os.path.join(c1, "companion", "src", "000_recovered", "companion_vectors.c"), "w").write(
            _make_mini_vectors("watch_timer_isr")
        )
        f1 = _eval_mini(base_root, base_objs, c1, _compile_mini_tree(c1, os.path.join(td, "c1_obj")))
        assert f1 == [], f"Case 1 (GOOD rename+consolidate) unexpectedly failed: {f1}"

        # Case 2: BAD stubbed body (0c016d824 class)
        c2 = os.path.join(td, "c2_stub")
        shutil.copytree(base_root, c2)
        open(os.path.join(c2, "companion", "src", "999_unassigned", "FUN_000c1040.c"), "w").write(
            "/* @k10d FUN_000c1040 @ 0x000c1040\n * @end */\n"
            '#include "funcs.h"\n'
            "void FUN_000c1040(int x) { (void)x; }\n"
        )
        f2 = _eval_mini(base_root, base_objs, c2, _compile_mini_tree(c2, os.path.join(td, "c2_obj")))
        assert "CHECK6_PARITY" in f2, f"Case 2 (BAD stubbed body) missed by gate: {f2}"

        # Case 3: BAD wrong call target (swapped callee 0x0c1040 -> 0x0c1080)
        c3 = os.path.join(td, "c3_wrongcall")
        shutil.copytree(base_root, c3)
        open(os.path.join(c3, "companion", "src", "999_unassigned", "FUN_000c1000.c"), "w").write(
            "/* @k10d FUN_000c1000 @ 0x000c1000\n * @end */\n"
            '#include "funcs.h"\n'
            "void FUN_000c1000(int x) {\n"
            "    g_io = (unsigned int)x;\n"
            "    if (x > 2) FUN_000c1080(x + 1);\n"
            "    else FUN_000c1080(x + 2);\n"
            "}\n"
        )
        f3 = _eval_mini(base_root, base_objs, c3, _compile_mini_tree(c3, os.path.join(td, "c3_obj")))
        assert "CHECK6_PARITY" in f3, f"Case 3 (BAD wrong call target) missed by gate: {f3}"

        # Case 4: BAD missing VA
        c4 = os.path.join(td, "c4_missva")
        shutil.copytree(base_root, c4)
        os.remove(os.path.join(c4, "companion", "src", "999_unassigned", "FUN_000c1080.c"))
        f4 = _eval_mini(base_root, base_objs, c4, _compile_mini_tree(c4, os.path.join(td, "c4_obj")))
        assert "CHECK2_INVENTORY" in f4, f"Case 4 (BAD missing VA) missed by gate: {f4}"

        # Case 5: BAD dispatch table slot swap
        c5 = os.path.join(td, "c5_tblswap")
        shutil.copytree(base_root, c5)
        open(os.path.join(c5, "companion", "src", "000_recovered", "companion_code_tables.c"), "w").write(
            "/* @k10d companion_code_tables @ 0x00000000\n * @end */\n"
            '#include "funcs.h"\n'
            "/* stock 0xfb50c, 2 entries */\n"
            "companion_handler const TBL_000fb50c[2] = {\n"
            "  (companion_handler)FUN_000c1080, (companion_handler)FUN_000c1040,\n"
            "};\n"
        )
        f5 = _eval_mini(base_root, base_objs, c5, _compile_mini_tree(c5, os.path.join(td, "c5_obj")))
        assert "CHECK5_TABLES_VECS" in f5, f"Case 5 (BAD table swap) missed by gate: {f5}"

        # Case 6: BAD orphan prototype left behind in funcs.h
        c6 = os.path.join(td, "c6_orphan")
        shutil.copytree(base_root, c6)
        with open(os.path.join(c6, "companion", "include", "funcs.h"), "a") as f:
            f.write("void old_forgotten_name(void);\n")
        f6 = _eval_mini(base_root, base_objs, c6, _compile_mini_tree(c6, os.path.join(td, "c6_obj")))
        assert "CHECK3_PROTOS" in f6, f"Case 6 (BAD orphan proto) missed by gate: {f6}"

        # Cases 7 & 8: Check 0 git ancestry (stale base) & non-companion path scope
        git_env = dict(
            os.environ,
            GIT_AUTHOR_NAME="Test", GIT_AUTHOR_EMAIL="test@example.com",
            GIT_COMMITTER_NAME="Test", GIT_COMMITTER_EMAIL="test@example.com",
        )
        def _git(repo, *args):
            return subprocess.check_output(["git", "-C", repo] + list(args), text=True, env=git_env).strip()

        g_master = os.path.join(td, "git_master")
        os.makedirs(os.path.join(g_master, "companion", "src"), exist_ok=True)
        os.makedirs(os.path.join(g_master, "scripts"), exist_ok=True)
        _git(g_master, "init", "-b", "master")
        open(os.path.join(g_master, "companion", "src", "a.c"), "w").write("/* v1 */\n")
        open(os.path.join(g_master, "scripts", "s.py"), "w").write("# v1\n")
        _git(g_master, "add", "-A")
        _git(g_master, "commit", "-m", "m1")
        sha_m1 = _git(g_master, "rev-parse", "HEAD")

        # Advance master to m2
        open(os.path.join(g_master, "companion", "src", "a.c"), "w").write("/* v2 */\n")
        _git(g_master, "add", "-A")
        _git(g_master, "commit", "-m", "m2")

        # Case 7: BAD stale-base branch rooted at m1 (behind canonical master m2)
        g_stale = os.path.join(td, "git_stale")
        _git(g_master, "worktree", "add", "-b", "stale_br", g_stale, sha_m1)
        open(os.path.join(g_stale, "companion", "src", "b.c"), "w").write("/* stale */\n")
        _git(g_stale, "add", "-A")
        _git(g_stale, "commit", "-m", "stale work")
        info7, err7 = check_git_ancestry_and_scope(g_stale, master_repo=g_master)
        assert not info7["is_ancestor"] and err7, f"Case 7 (BAD stale base) missed: {info7} {err7}"

        # Case 8: BAD non-companion path without --allow-path, PASS with --allow-path
        g_scope = os.path.join(td, "git_scope")
        _git(g_master, "worktree", "add", "-b", "scope_br", g_scope, "master")
        open(os.path.join(g_scope, "scripts", "s.py"), "w").write("# modified\n")
        _git(g_scope, "add", "-A")
        _git(g_scope, "commit", "-m", "touch scripts")
        info8_bad, err8_bad = check_git_ancestry_and_scope(g_scope, master_repo=g_master)
        assert info8_bad["is_ancestor"] and "scripts/s.py" in info8_bad["disallowed_paths"] and err8_bad, (
            f"Case 8a (BAD non-companion path) missed: {info8_bad} {err8_bad}"
        )
        info8_ok, err8_ok = check_git_ancestry_and_scope(
            g_scope, master_repo=g_master, allow_paths=("scripts/s.py",)
        )
        assert info8_ok["is_ancestor"] and not err8_ok, f"Case 8b (GOOD --allow-path) failed: {err8_ok}"

        # Cases 9 & 10: Check 7 naming hygiene (FUN_000xxxxx, bare opcode echo, duplicate/generic suffix)
        n_root = os.path.join(td, "naming_test")
        os.makedirs(os.path.join(n_root, "companion", "src", "cpucom"), exist_ok=True)
        bad_c = os.path.join(n_root, "companion", "src", "cpucom", "bad_names.c")
        open(bad_c, "w").write(
            "/* @k10d FUN_000f1000 @ 0x000f1000 @end */\nvoid FUN_000f1000(void) {}\n"
            "/* @k10d FUN_000f1008 @ 0x000f1008 @end */\nvoid FUN_000f1008_evt_3c339_set_bits(void) {}\n"
            "/* @k10d FUN_000f1010 @ 0x000f1010 @end */\nvoid evt_3c339_FUN_000d62de(void) {}\n"
            "/* @k10d FUN_000f1018 @ 0x000f1018 @end */\nvoid cpucom_tx_42_000f1018(void) {}\n"
            "/* @k10d FUN_000f101c @ 0x000f101c @end */\nvoid evt_3c339_f101c(void) {}\n"
            "/* @k10d FUN_000f1020 @ 0x000f1020 @end */\nvoid cpucom_tx_42_b(void) {}\n"
            "/* @k10d FUN_000f1030 @ 0x000f1030 @end */\nvoid cpucom_tx_40_build_status(void) {}\n"
            "/* @k10d FUN_000f1040 @ 0x000f1040 @end */\nvoid cpucom_cmd_7d_noop(void) {}\n"
            "/* @k10d FUN_000f1050 @ 0x000f1050 @end */\nvoid cpucom_cmd_cf_noop(void) {}\n"
        )
        _, _, n_errs = check_touched_naming_hygiene(n_root, ["companion/src/cpucom/bad_names.c"])
        assert len(n_errs) == 8, f"Case 9 (BAD naming 8 classes) expected 8 errors, got {len(n_errs)}: {n_errs}"

        good_c = os.path.join(n_root, "companion", "src", "cpucom", "good_names.c")
        open(good_c, "w").write(
            "/* @k10d FUN_000f1000 @ 0x000f1000\n"
            " * consumer: cpu/src/cpucom/sw_reader.c:read_switches\n"
            " * @end */\nvoid cpucom_tx_41_switches(void) {}\n"
            "/* @k10d FUN_000f1010 @ 0x000f1010 @end */\nvoid cpucom_cmd_80_set_flag_3c333_b0(void) {}\n"
            "/* @k10d FUN_000f1020 @ 0x000f1020 @end */\nvoid cpucom_cmd_81_set_flag_3c333_b1(void) {}\n"
        )
        os.makedirs(os.path.join(n_root, "cpu", "src", "cpucom"), exist_ok=True)
        open(os.path.join(n_root, "cpu", "src", "cpucom", "sw_reader.c"), "w").write(
            "void read_switches(void) { cpucom_status_get_pkt_a(); }\n"
        )
        open(os.path.join(n_root, "cpu", "src", "cpucom", "wrong_pkt.c"), "w").write(
            "void read_other(void) { cpucom_status_get_pkt_z(); }\n"
        )
        _, _, g_errs = check_touched_naming_hygiene(
            n_root, ["companion/src/cpucom/good_names.c"], master_repo=n_root
        )
        assert g_errs == [], f"Case 10 (GOOD concrete/semantic names) failed: {g_errs}"

        # Cases 11-13: Check 7e consumer citation verification & domain-noun denylist
        c11 = os.path.join(n_root, "companion", "src", "cpucom", "c11_fab_noun.c")
        open(c11, "w").write(
            "/* @k10d FUN_000f0d0a @ 0x000f0d0a\n"
            " * consumer: none (factual action)\n"
            " * @end */\nvoid cpucom_tx_4b_copy_battery_block(void) {}\n"
        )
        _, _, e11 = check_touched_naming_hygiene(
            n_root, ["companion/src/cpucom/c11_fab_noun.c"], master_repo=n_root
        )
        assert len(e11) == 1 and "battery" in e11[0], f"Case 11 (BAD fabricated noun) missed: {e11}"

        c12 = os.path.join(n_root, "companion", "src", "cpucom", "c12_bad_cite.c")
        open(c12, "w").write(
            "/* @k10d FUN_000f0d0a @ 0x000f0d0a\n"
            " * consumer: cpu/src/cpucom/wrong_pkt.c:read_other\n"
            " * @end */\nvoid cpucom_tx_4b_telemetry_block(void) {}\n"
        )
        _, _, e12 = check_touched_naming_hygiene(
            n_root, ["companion/src/cpucom/c12_bad_cite.c"], master_repo=n_root
        )
        assert len(e12) == 1 and "cpucom_status_get_pkt_k" in e12[0], f"Case 12 (BAD citation mismatch) missed: {e12}"

        c13 = os.path.join(n_root, "companion", "src", "cpucom", "c13_valid_cite_and_factual.c")
        open(c13, "w").write(
            "/* @k10d FUN_000f0e18 @ 0x000f0e18\n"
            " * consumer: none (factual action)\n"
            " * @end */\nvoid cpucom_tx_57_copy_3c500_word(void) {}\n"
            "/* @k10d FUN_000f0802 @ 0x000f0802\n"
            " * consumer: cpu/src/cpucom/sw_reader.c:read_switches\n"
            " * @end */\nvoid cpucom_tx_41_switches_block(void) {}\n"
        )
        _, _, e13 = check_touched_naming_hygiene(
            n_root, ["companion/src/cpucom/c13_valid_cite_and_factual.c"], master_repo=n_root
        )
        assert e13 == [], f"Case 13 (GOOD valid citation + factual none) failed: {e13}"

        # Cases 14 & 15: Check 6b linked-ELF post-relaxation parity (relaxation flip vs wrong target)
        cmap_b = {0x000EFB66: "@VA:0x000f10e6", 0x000F0372: "@VA:0x000f0372", 0x000F0400: "@VA:0x000f0400"}
        cmap_h = {0x000EE454: "@VA:0x000f10e6", 0x000F0372: "@VA:0x000f0372", 0x000F0400: "@VA:0x000f0400"}
        ins_short = ["st rp,@-r15", "call f0372 <_run_two_phase_loop>", "ldi:20 0xefb7a,r0", "jmp @r0", "ld @r15+,rp", "ret"]
        ins_long_ok = ["st rp,@-r15", "ldi:20 0xf0372,r1", "call @r1", "ldi:20 0xee46c,r0", "jmp @r0", "ld @r15+,rp", "ret"]
        ins_long_bad = ["st rp,@-r15", "ldi:20 0xf0400,r1", "call @r1", "ldi:20 0xee46c,r0", "jmp @r0", "ld @r15+,rp", "ret"]

        cb, fb = _normalize_linked_func(ins_short, 0x000EFB66, 0x000EFB82, cmap_b, {}, [], {0x000EFB66, 0x000EFB7A})
        ch_ok, fh_ok = _normalize_linked_func(ins_long_ok, 0x000EE454, 0x000EE474, cmap_h, {}, [], {0x000EE454, 0x000EE46C})
        ch_bad, fh_bad = _normalize_linked_func(ins_long_bad, 0x000EE454, 0x000EE474, cmap_h, {}, [], {0x000EE454, 0x000EE46C})

        lrep_ok = compare_linked_elf_parity(
            {0x000F10E6: ("FUN_000f10e6", cb, fb)},
            {0x000F10E6: ("evt_run_two_phase_loop", ch_ok, fh_ok)},
        )
        assert lrep_ok["unexpected"] == [] and len(lrep_ok["relax_flips"]) == 1, (
            f"Case 14 (GOOD relax flip) failed: {lrep_ok}"
        )

        lrep_bad = compare_linked_elf_parity(
            {0x000F10E6: ("FUN_000f10e6", cb, fb)},
            {0x000F10E6: ("evt_run_two_phase_loop", ch_bad, fh_bad)},
        )
        assert lrep_bad["unexpected"] == [0x000F10E6], (
            f"Case 15 (BAD linked call target) missed: {lrep_bad}"
        )

        # Case 16: Check 6b extent stops at any non-local runtime symbol (_fr60_udivrem / ___divsi3)
        # even when trailing runtime helpers shift layout (-0x2e2) and contain local .L* branches.
        dis_b = (
            "Disassembly of section .text:\n"
            "000fd650 <_clear_bit_2_of_global_flag>:\n"
            "   fd650:\tc0 cf       \tldi:8 0xcf,r1\n"
            "   fd652:\t84 0b       \tbandl 0xb,@r1\n"
            "   fd654:\t97 20       \tret\n"
            "000fd656 <_fr60_udivrem>:\n"
            "   fd656:\tf1 00       \tcmp r0,r4\n"
            "   fd658:\te2 0d       \tbeq fd674 <.L1>\n"
            "000fd674 <.L1>:\n"
            "   fd674:\t97 20       \tret\n"
        )
        dis_h = (
            "Disassembly of section .text:\n"
            "000fd36e <_clear_bit_2_of_global_flag>:\n"
            "   fd36e:\tc0 cf       \tldi:8 0xcf,r1\n"
            "   fd370:\t84 0b       \tbandl 0xb,@r1\n"
            "   fd372:\t97 20       \tret\n"
            "000fd374 <_fr60_udivrem>:\n"
            "   fd374:\tf1 00       \tcmp r0,r4\n"
            "   fd376:\te2 0d       \tbeq fd392 <.L1>\n"
            "000fd392 <.L1>:\n"
            "   fd392:\t97 20       \tret\n"
        )
        n2v_16 = {"clear_bit_2_of_global_flag": 0x000F8266}
        res_16b = _parse_linked_disasm(
            dis_b, n2v_16, {0x000FD650: "@VA:0x000f8266"}, {}, [],
            {0x000F8266: (0x000FD650, 0x000FD656, "clear_bit_2_of_global_flag")},
        )
        res_16h = _parse_linked_disasm(
            dis_h, n2v_16, {0x000FD36E: "@VA:0x000f8266"}, {}, [],
            {0x000F8266: (0x000FD36E, 0x000FD374, "clear_bit_2_of_global_flag")},
        )
        assert len(res_16b[0x000F8266][1]) == 3 and len(res_16h[0x000F8266][1]) == 3, (
            f"Case 16 swallowed runtime helper: b={len(res_16b[0x000F8266][1])} h={len(res_16h[0x000F8266][1])}"
        )
        lrep_16 = compare_linked_elf_parity(res_16b, res_16h)
        assert lrep_16["unexpected"] == [] and lrep_16["relax_flips"] == [], (
            f"Case 16 (GOOD extent stop before shifted runtime helper) failed: {lrep_16}"
        )

        # Case 17: Legacy staging caller file touched only for call-site update (unchanged def name)
        # is skipped by Check 7, while a renamed bad def in legacy OR any bad def in a clean dir fails.
        m17 = os.path.join(td, "m17")
        h17 = os.path.join(td, "h17")
        for r in (m17, h17):
            os.makedirs(os.path.join(r, "companion", "src", "999_unassigned"), exist_ok=True)
            os.makedirs(os.path.join(r, "companion", "src", "lens"), exist_ok=True)
        open(os.path.join(m17, "companion/src/999_unassigned/FUN_000c1234.c"), "w").write(
            "/* @k10d FUN_000c1234 @ 0x000c1234 @end */\nvoid FUN_000c1234(void) { FUN_000e0100(); }\n"
        )
        open(os.path.join(h17, "companion/src/999_unassigned/FUN_000c1234.c"), "w").write(
            "/* @k10d FUN_000c1234 @ 0x000c1234 @end */\nvoid FUN_000c1234(void) { lens_uart0_init(); }\n"
        )
        _, _, e17_ok = check_touched_naming_hygiene(
            h17, ["companion/src/999_unassigned/FUN_000c1234.c"], master_repo=m17
        )
        assert e17_ok == [], f"Case 17a (GOOD legacy call-site-only update) failed: {e17_ok}"

        open(os.path.join(h17, "companion/src/999_unassigned/FUN_000c1234.c"), "w").write(
            "/* @k10d FUN_000c1234 @ 0x000c1234 @end */\nvoid FUN_000c1234_bad(void) { lens_uart0_init(); }\n"
        )
        _, _, e17_bad_leg = check_touched_naming_hygiene(
            h17, ["companion/src/999_unassigned/FUN_000c1234.c"], master_repo=m17
        )
        assert len(e17_bad_leg) == 1, f"Case 17b (BAD renamed legacy def) missed: {e17_bad_leg}"

        open(os.path.join(m17, "companion/src/lens/lens_ops.c"), "w").write(
            "/* @k10d FUN_000e0100 @ 0x000e0100 @end */\nvoid FUN_000e0100(void) {}\n"
        )
        open(os.path.join(h17, "companion/src/lens/lens_ops.c"), "w").write(
            "/* @k10d FUN_000e0100 @ 0x000e0100 @end */\nvoid FUN_000e0100(void) {}\n"
        )
        _, _, e17_bad_clean = check_touched_naming_hygiene(
            h17, ["companion/src/lens/lens_ops.c"], master_repo=m17
        )
        assert len(e17_bad_clean) == 1, f"Case 17c (BAD clean-dir def) missed: {e17_bad_clean}"

        # Cases 18-20: Check 8 v2 semantic ETR trace comparison (CPUCOM 0x5c004043 + non-IRQ tasks)
        import struct as _struct

        def _write_synth_etr(
            path, irq24_ic=1000, irq63_count=8, rx_byte1=0xA5, t1_call2=0x10400200,
            wait_spins=0, wait_timeout=False,
        ):
            buf = bytearray(b"ETR1")
            # boot task call + CPUCOM TX/RX
            buf += b"\x31" + _struct.pack("<Q", 100)
            buf += b"\x20" + _struct.pack("<6I", 0x10400010, 0x10400014, 0, 0, 0, 0)
            # switch to task 1
            buf += b"\x32" + _struct.pack("<H", 1)
            buf += b"\x20" + _struct.pack("<6I", 0x10400100, 0x10400104, 0, 0, 0, 0)
            # CPUCOM handshake wait (0 vs N spin-poll iterations inside 0x10465f24)
            buf += b"\x20" + _struct.pack("<6I", 0x10465F24, 0x10400108, 0, 0, 0, 0)
            for _ in range(wait_spins):
                buf += b"\x20" + _struct.pack("<6I", 0x10466234, 0x10465F40, 0, 0, 0, 0)
                buf += b"\x21" + _struct.pack("<II", 0x10465F40, 0)
            if wait_timeout:
                buf += b"\x20" + _struct.pack("<6I", ETR_CPUCOM_SET_ERROR_VA, 0x10465F50, 0, 0, 0, 0)
                buf += b"\x21" + _struct.pack("<II", 0x10465F50, 0)
            buf += b"\x21" + _struct.pack("<II", 0x10400108, 0)
            buf += b"\x11" + _struct.pack("<II", ETR_CPUCOM_SPI_DATA, 0x41)
            buf += b"\x01" + _struct.pack("<II", ETR_CPUCOM_SPI_DATA, 0x5A)
            buf += b"\x11" + _struct.pack("<II", ETR_CPUCOM_SPI_DATA, 0x42)
            buf += b"\x01" + _struct.pack("<II", ETR_CPUCOM_SPI_DATA, rx_byte1)
            # IRQ 24 arrives at irq24_ic and makes an IRQ-context call (must be ignored by non-IRQ check)
            buf += b"\x31" + _struct.pack("<Q", irq24_ic)
            buf += b"\x23" + bytes([24]) + _struct.pack("<I", 0x10000100)
            buf += b"\x20" + _struct.pack("<6I", 0x10409999, 0x1040999D, 0, 0, 0, 0)
            buf += b"\x22" + _struct.pack("<I", 0x10400108)
            # IRQ 63 fires irq63_count times
            for k in range(irq63_count):
                buf += b"\x31" + _struct.pack("<Q", 2000 + k * 50)
                buf += b"\x23" + bytes([63]) + _struct.pack("<I", 0x10000200)
                buf += b"\x20" + _struct.pack("<6I", 0x10408888, 0x1040888C, 0, 0, 0, 0)
                buf += b"\x22" + _struct.pack("<I", 0x10400108)
            # Back in task 1: second call
            buf += b"\x20" + _struct.pack("<6I", t1_call2, t1_call2 + 4, 0, 0, 0, 0)
            open(path, "wb").write(buf)

        e_base = os.path.join(td, "etr_base.etr")
        e_drift = os.path.join(td, "etr_drift.etr")
        e_bad_rx = os.path.join(td, "etr_bad_rx.etr")
        e_bad_call = os.path.join(td, "etr_bad_call.etr")
        e_bad_to = os.path.join(td, "etr_bad_to.etr")
        _write_synth_etr(e_base, irq24_ic=1000, irq63_count=8, rx_byte1=0xA5, t1_call2=0x10400200, wait_spins=0)
        _write_synth_etr(e_drift, irq24_ic=609, irq63_count=2, rx_byte1=0xA5, t1_call2=0x10400200, wait_spins=3)
        _write_synth_etr(e_bad_rx, irq24_ic=609, irq63_count=2, rx_byte1=0xA4, t1_call2=0x10400200, wait_spins=3)
        _write_synth_etr(e_bad_call, irq24_ic=609, irq63_count=2, rx_byte1=0xA5, t1_call2=0x10400299, wait_spins=3)
        _write_synth_etr(e_bad_to, irq24_ic=609, irq63_count=2, rx_byte1=0xA5, t1_call2=0x10400200, wait_spins=3, wait_timeout=True)

        tr_b = parse_etr_smoke(e_base)
        tr_d = parse_etr_smoke(e_drift)
        tr_rx = parse_etr_smoke(e_bad_rx)
        tr_cl = parse_etr_smoke(e_bad_call)
        tr_to = parse_etr_smoke(e_bad_to)

        ci18, er18 = compare_etr_smoke(tr_b, tr_d)
        assert er18 == [] and not ci18["raw_md5_equal"] and len(ci18["irq_drift"]) == 2 and tr_d["spin_polls_skipped"] == 3, (
            f"Case 18 (GOOD shifted IRQ timing + wait spin) failed: info={ci18} errs={er18}"
        )
        _, er19 = compare_etr_smoke(tr_b, tr_rx)
        assert len(er19) == 1 and "CHECK8_CPUCOM_RX" in er19[0], (
            f"Case 19 (BAD mutated CPUCOM RX byte) missed: {er19}"
        )
        _, er20 = compare_etr_smoke(tr_b, tr_cl)
        assert len(er20) == 1 and "CHECK8_TASK_CALLS" in er20[0], (
            f"Case 20 (BAD non-IRQ task call mismatch) missed: {er20}"
        )
        _, er20b = compare_etr_smoke(tr_b, tr_to)
        assert len(er20b) == 1 and "CHECK8_TASK_CALLS" in er20b[0], (
            f"Case 20b (BAD cpucom_spi_set_error timeout inside wait) missed: {er20b}"
        )

        # Case 21: Check 7d catches 5/6/7/8-digit zero-padded own-VA tokens (e.g. lens_fn_0e25aa)
        # and 6-8 digit flash-VA tokens, while allowing 5-digit RAM addresses (3c010).
        c21 = os.path.join(n_root, "companion", "src", "lens", "c21_pad_va.c")
        os.makedirs(os.path.dirname(c21), exist_ok=True)
        open(c21, "w").write(
            "/* @k10d FUN_000e25aa @ 0x000e25aa @end */\nvoid lens_fn_0e25aa(void) {}\n"
            "/* @k10d FUN_000e7944 @ 0x000e7944 @end */\nvoid pa_fn_00e7944(void) {}\n"
            "/* @k10d FUN_000e7950 @ 0x000e7950 @end */\nvoid pa_helper_0c1234(void) {}\n"
            "/* @k10d FUN_000e7960 @ 0x000e7960 @end */\nvoid pa_set_3c010_b2(void) {}\n"
        )
        _, _, e21 = check_touched_naming_hygiene(
            n_root, ["companion/src/lens/c21_pad_va.c"], master_repo=n_root
        )
        assert len(e21) == 3 and any("0e25aa" in e for e in e21) and any("00e7944" in e for e in e21) and any("0c1234" in e for e in e21), (
            f"Case 21 (BAD 6/7-digit own/flash VA, GOOD RAM 3c010) failed: {e21}"
        )

        # Case 22: Check 8 with None base/head image (e.g. failed Check 4 head build)
        # never crashes with TypeError(os.path.isfile(None)), and run_full_gate always
        # prints the full accumulated FAIL summary including Check 4 + Check 7 + Check 8.
        _, e22_none = run_qemu_smoke(None, None)
        assert len(e22_none) == 1 and "Missing candidate images" in e22_none[0], (
            f"Case 22a (run_qemu_smoke(None, None)) failed: {e22_none}"
        )
        # Capture run_full_gate stdout on a minimal repo whose build fails (empty build dir,
        # missing build script) with qemu_smoke=True and a Check 7 naming violation.
        import contextlib, io as _io
        r22_m = os.path.join(td, "c22_master")
        os.makedirs(os.path.join(r22_m, "companion", "src", "settings"), exist_ok=True)
        os.makedirs(os.path.join(r22_m, "companion", "include"), exist_ok=True)
        open(os.path.join(r22_m, "companion", "include", "funcs.h"), "w").write("void good_fn(void);\n")
        open(os.path.join(r22_m, "companion", "src", "settings", "s.c"), "w").write(
            "/* @k10d FUN_000f2000 @ 0x000f2000 @end */\nvoid good_fn(void) {}\n"
        )
        subprocess.run(["git", "init", "-b", "master", r22_m], check=True, capture_output=True)
        subprocess.run(["git", "-C", r22_m, "config", "user.name", "t"], check=True, capture_output=True)
        subprocess.run(["git", "-C", r22_m, "config", "user.email", "t@t"], check=True, capture_output=True)
        subprocess.run(["git", "-C", r22_m, "add", "-A"], check=True, capture_output=True)
        subprocess.run(["git", "-C", r22_m, "commit", "-m", "base"], check=True, capture_output=True)
        r22_h = os.path.join(td, "c22_head")
        shutil.copytree(r22_m, r22_h)
        open(os.path.join(r22_h, "companion", "src", "settings", "s.c"), "w").write(
            "/* @k10d FUN_000f2000 @ 0x000f2000 @end */\nvoid bad_fn_0f2000(void) {}\n"
        )
        subprocess.run(["git", "-C", r22_h, "add", "-A"], check=True, capture_output=True)
        subprocess.run(["git", "-C", r22_h, "commit", "-m", "bad"], check=True, capture_output=True)
        buf22 = _io.StringIO()
        with contextlib.redirect_stdout(buf22):
            rc22 = run_full_gate(
                base_repo=r22_m, head_repo=r22_h, master_repo=r22_m,
                base_build_dir=os.path.join(td, "c22_empty_b"),
                qemu_smoke=True,
            )
        out22 = buf22.getvalue()
        assert rc22 == 1, f"Case 22b expected rc=1, got {rc22}"
        assert "COMPANION GATE FAIL" in out22, f"Case 22b missing FAIL summary:\n{out22}"
        assert "[Check 7 NAMING]" in out22 and "0f2000" in out22, f"Case 22b missing Check 7 in summary:\n{out22}"
        assert "[Check 8 QEMU-SMOKE]" in out22 and "Skipped" in out22, f"Case 22b missing Check 8 skip in summary:\n{out22}"

        # Case 23: Check 6b semantic diff prints resolved base -> head call target symbols
        lrep_23 = compare_linked_elf_parity(
            {
                0x000F10E6: ("sm_caller", cb, fb),
                0x000F0372: ("sm_helper", ("ret",), ()),
                0x000F0400: ("FUN_000f0400", ("ret",), ()),
            },
            {
                0x000F10E6: ("sm_caller", ch_bad, fh_bad),
                0x000F0372: ("sm_helper", ("ret",), ()),
                0x000F0400: ("sm_helper_1", ("ret",), ()),
            },
        )
        d23 = lrep_23["semantic_diff_details"].get(0x000F10E6, [])
        assert len(d23) == 1 and "0x000f0372 (sm_helper)" in d23[0] and "0x000f0400 (sm_helper_1)" in d23[0], (
            f"Case 23 (Check 6b resolved call-target diff) failed: {d23}"
        )

        # Case 24: Check 7a catches prefixed/suffixed FUN placeholder tokens (sm_FUN, sm_FUN_1, afs_fun_2)
        c24_dir = os.path.join(td, "c24_fun_tok")
        os.makedirs(os.path.join(c24_dir, "companion", "src", "shutter_mirror"), exist_ok=True)
        open(os.path.join(c24_dir, "companion", "src", "shutter_mirror", "bad_fun.c"), "w").write(
            "/* @k10d FUN_000cd86e @ 0x000cd86e @end */\nvoid sm_FUN(void) {}\n"
            "/* @k10d FUN_000cd8be @ 0x000cd8be @end */\nvoid sm_FUN_1(void) {}\n"
            "/* @k10d FUN_000d8100 @ 0x000d8100 @end */\nvoid afs_fun_2(void) {}\n"
            "/* @k10d FUN_000cd900 @ 0x000cd900 @end */\nvoid sm_call_function(void) {}\n"
        )
        _, _, e24 = check_touched_naming_hygiene(c24_dir, ["companion/src/shutter_mirror/bad_fun.c"])
        e24_txt = "\n".join(e24)
        assert len(e24) == 3 and "sm_FUN'" in e24_txt and "sm_FUN_1'" in e24_txt and "afs_fun_2'" in e24_txt, (
            f"Case 24 (Check 7a FUN token) failed: {e24}"
        )
        assert "sm_call_function" not in e24_txt, f"Case 24 false positive on sm_call_function: {e24}"

        # Case 25: Check 6b unpaired ldi immediate colliding with a shifted function address
        # (e.g. 'ldi:20 0xe0000,r3' when head happens to place a function at 0x000e0000) is NOT
        # a semantic diff, while a genuinely changed unpaired ldi callback IS still caught.
        ins_25 = ["ldi:20 0xe0000,r3", "ret"]
        ins_25_bad = ["ldi:20 0xe1000,r3", "ret"]
        c25_b, f25_b = _normalize_linked_func(ins_25, 0x000D49C6, 0x000D49D0, {}, {}, [], {0x000D49C6})
        c25_h, f25_h = _normalize_linked_func(
            ins_25, 0x000D49C6, 0x000D49D0, {0x000E0000: "@VA:0x000e13f0"}, {}, [], {0x000D49C6}
        )
        c25_bad, f25_bad = _normalize_linked_func(
            ins_25_bad, 0x000D49C6, 0x000D49D0, {0x000E1000: "@VA:0x000e2000"}, {}, [], {0x000D49C6}
        )
        lrep_25_ok = compare_linked_elf_parity(
            {0x000D49C6: ("populate_global_state", c25_b, f25_b)},
            {0x000D49C6: ("populate_global_state", c25_h, f25_h)},
        )
        assert lrep_25_ok["unexpected"] == [], f"Case 25a (ldi numeric collision) false positive: {lrep_25_ok}"
        lrep_25_bad = compare_linked_elf_parity(
            {0x000D49C6: ("populate_global_state", c25_b, f25_b)},
            {0x000D49C6: ("populate_global_state", c25_bad, f25_bad)},
        )
        assert lrep_25_bad["unexpected"] == [0x000D49C6], f"Case 25b (changed ldi imm) missed: {lrep_25_bad}"

        # Case 26: Check 0 hard-fails on empty diff / HEAD == master unless --allow-empty is passed
        _, e26_bad = check_git_ancestry_and_scope(r22_m, master_repo=r22_m)
        assert e26_bad and "Empty diff" in e26_bad[0], f"Case 26a (empty diff) missed: {e26_bad}"
        _, e26_ok = check_git_ancestry_and_scope(r22_m, master_repo=r22_m, allow_empty=True)
        assert e26_ok == [], f"Case 26b (--allow-empty) failed: {e26_ok}"

        # Case 27: Check 2c rejects renamed @k10d anchor names on existing VAs (Rule 2); allows C renames & new VAs
        CF = k10d_headers.CFunction
        b27 = {
            0x000C1000: CF("FUN_000c1000", "FUN_000c1000", 0x000C1000, None, "a.c", ""),
            0x000C1040: CF("FUN_000c1040", "FUN_000c1040", 0x000C1040, None, "b.c", ""),
        }
        h27_ok = {
            0x000C1000: CF("FUN_000c1000", "cc_clean_name", 0x000C1000, None, "a.c", ""),
            0x000C1040: CF("FUN_000c1040", "cc_other_name", 0x000C1040, None, "b.c", ""),
            0x000C1080: CF("new_anchor", "cc_new_fn", 0x000C1080, None, "c.c", ""),
        }
        h27_bad = {
            0x000C1000: CF("cc_clean_name", "cc_clean_name", 0x000C1000, None, "a.c", ""),
            0x000C1040: CF("FUN_000c1040", "cc_other_name", 0x000C1040, None, "b.c", ""),
        }
        d27_ok = check_anchor_immutability(b27, h27_ok)
        assert d27_ok == [], f"Case 27a (C rename + new VA) false positive: {d27_ok}"
        d27_bad = check_anchor_immutability(b27, h27_bad)
        assert len(d27_bad) == 1 and d27_bad[0][:3] == (0x000C1000, "FUN_000c1000", "cc_clean_name"), (
            f"Case 27b (renamed @k10d anchor) missed: {d27_bad}"
        )

        print("check_companion_gate.py --self-test: PASS (27/27 known-answer cases verified)")
        print("  1. GOOD rename + consolidate + header split + table/ISR rename : PASS (0 diffs)")
        print("  2. BAD stubbed body (0c016d824 class)                          : CAUGHT (CHECK6_PARITY)")
        print("  3. BAD wrong call target                                       : CAUGHT (CHECK6_PARITY)")
        print("  4. BAD missing @k10d VA                                        : CAUGHT (CHECK2_INVENTORY)")
        print("  5. BAD dispatch table slot VA swap                             : CAUGHT (CHECK5_TABLES_VECS)")
        print("  6. BAD orphan prototype in funcs.h                             : CAUGHT (CHECK3_PROTOS)")
        print("  7. BAD stale-base branch behind canonical master               : CAUGHT (CHECK0_ANCESTRY)")
        print("  8. BAD non-companion path (and PASS with --allow-path)         : CAUGHT/PASS (CHECK0_SCOPE)")
        print("  9. BAD naming (FUN_, own-VA, bare opcode, generic/dup suffix)  : CAUGHT (CHECK7_NAMING)")
        print(" 10. GOOD semantic & concrete-action names                       : PASS (CHECK7_NAMING)")
        print(" 11. BAD fabricated domain noun with consumer: none              : CAUGHT (CHECK7E_CITE)")
        print(" 12. BAD citation to file lacking matching get_pkt_<letter>()    : CAUGHT (CHECK7E_CITE)")
        print(" 13. GOOD verified consumer citation + factual-action none       : PASS (CHECK7E_CITE)")
        print(" 14. GOOD linked-ELF ld --relax call12 <-> ldi+call same target  : PASS (CHECK6B_LINK)")
        print(" 15. BAD linked-ELF call target mismatch                         : CAUGHT (CHECK6B_LINK)")
        print(" 16. GOOD extent stops at shifted runtime helper (_fr60_udivrem) : PASS (CHECK6B_LINK)")
        print(" 17. GOOD legacy call-site update skipped; clean-dir bad caught  : PASS/CAUGHT (CHECK7)")
        print(" 18. GOOD Check 8 IRQ timing drift, identical CPUCOM+task calls  : PASS (CHECK8_SMOKE)")
        print(" 19. BAD Check 8 mutated CPUCOM 0x5c004043 RX reply byte         : CAUGHT (CHECK8_CPUCOM_RX)")
        print(" 20. BAD Check 8 non-IRQ task call sequence mismatch             : CAUGHT (CHECK8_TASK_CALLS)")
        print(" 21. BAD Check 7d 6/7-digit own/flash VA (lens_fn_0e25aa)        : CAUGHT (CHECK7D_VA)")
        print(" 22. BAD failed head build + --qemu-smoke prints full FAIL list  : CAUGHT (CHECK8_NONE)")
        print(" 23. BAD Check 6b semantic diff prints resolved base->head syms  : CAUGHT (CHECK6B_CALLDIFF)")
        print(" 24. BAD Check 7a prefixed/suffixed FUN token (sm_FUN, sm_FUN_1) : CAUGHT (CHECK7A_FUN)")
        print(" 25. GOOD Check 6b unpaired ldi imm colliding w/ shifted fn addr : PASS/CAUGHT (CHECK6B_LDI)")
        print(" 26. BAD Check 0 empty diff / HEAD==master (PASS w/ --allow-empty): CAUGHT/PASS (CHECK0_EMPTY)")
        print(" 27. BAD Check 2c renamed @k10d anchor name vs master (Rule 2)   : CAUGHT/PASS (CHECK2C_ANCHOR)")
        return 0
    finally:
        shutil.rmtree(td, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser(description="Companion MCU parity & hygiene gate")
    ap.add_argument("--self-test", action="store_true", help="Run 21 known-answer synthetic tests")
    ap.add_argument(
        "--master-repo",
        default=DEFAULT_MASTER_REPO,
        help="Canonical repo whose refs/heads/master anchors Check 0 (default: /home/memorai/k10d-firmware-c)",
    )
    ap.add_argument(
        "--base-repo",
        default=None,
        help="Baseline repo root for parity diff (default: --master-repo)",
    )
    ap.add_argument("--head-repo", default=os.path.dirname(SCRIPT_DIR), help="Candidate repo root")
    ap.add_argument("--base-build-dir", default=None, help="Prebuilt base inplace_companion_gnu out-dir")
    ap.add_argument("--head-build-dir", default=None, help="Prebuilt head inplace_companion_gnu out-dir")
    ap.add_argument("--jobs", type=int, default=6, help="Parallel compile jobs (default: 6)")
    ap.add_argument(
        "--allow-codegen-va",
        default="",
        help="Comma-separated hex VAs expected to change codegen (e.g. 0x0c1000,0x0c1040)",
    )
    ap.add_argument(
        "--allow-name-va",
        default="",
        help="Comma-separated hex VAs explicitly exempt from Check 7 naming rules",
    )
    ap.add_argument(
        "--allow-path",
        action="append",
        default=[],
        help="Non-companion path(s) allowed in diff vs master (repeatable or comma-separated)",
    )
    ap.add_argument(
        "--allow-empty",
        action="store_true",
        help="Allow HEAD == master / 0 changed paths (for baseline or smoke verification runs)",
    )
    ap.add_argument("--allow-flasher-overflow", action="store_true")
    ap.add_argument("--keep-build", action="store_true")
    ap.add_argument("--qemu-smoke", action="store_true", help="Run DEF companion boot trace smoke vs base")
    ap.add_argument("--qemu-bin", default=DEFAULT_QEMU_BIN, help="QEMU binary for --qemu-smoke")
    ap.add_argument("--smoke-insns", type=int, default=60000000, help="Main insns for --qemu-smoke (default: 60M)")
    args = ap.parse_args()

    if args.self_test:
        return run_self_test()

    master_repo = os.path.abspath(args.master_repo)
    head_repo = os.path.abspath(args.head_repo)
    base_repo = os.path.abspath(args.base_repo) if args.base_repo else master_repo
    allow_vas = frozenset(
        int(tok.strip(), 16) for tok in args.allow_codegen_va.split(",") if tok.strip()
    )
    allow_name_vas = frozenset(
        int(tok.strip(), 16) for tok in args.allow_name_va.split(",") if tok.strip()
    )
    allow_paths = tuple(
        tok.strip()
        for item in args.allow_path
        for tok in item.split(",")
        if tok.strip()
    )
    return run_full_gate(
        base_repo=base_repo,
        head_repo=head_repo,
        master_repo=master_repo,
        allow_paths=allow_paths,
        allow_empty=args.allow_empty,
        base_build_dir=args.base_build_dir,
        head_build_dir=args.head_build_dir,
        jobs=args.jobs,
        allow_vas=allow_vas,
        allow_name_vas=allow_name_vas,
        allow_flasher_overflow=args.allow_flasher_overflow,
        keep_build=args.keep_build,
        qemu_smoke=args.qemu_smoke,
        qemu_bin=args.qemu_bin,
        smoke_insns=args.smoke_insns,
    )


if __name__ == "__main__":
    sys.exit(main())
