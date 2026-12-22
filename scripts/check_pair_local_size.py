#!/usr/bin/env python3
"""check_pair_local_size.py — HARD gate guard for undersized stack buffers,
shadowed _cfg_/frame_ locals, and pre-decrement off-by-4 copy loops.

Catches three static stack-corruption bug classes across all cpu/src/*/*.c:
  1. Undersized standalone local (<8B scalar passed by &var, or <8B array passed
     directly) given as arg0 to an 8-byte pair struct helper (or <16B to 16B).
  2. Pre-decrement (`idx -= 4;` / `idx += -4;`) immediately before a 32-bit
     reverse copy loop `*(uint32_t *)(...) = *(uint32_t *)(...)` (off-by-4 /
     4x pointer-scaling bug from LLM cleanup passes).
  3. Standalone local variable shadowing a `_cfg_*` / `frame_` struct member.

Exit 0 iff 0 findings; exit 1 otherwise.
"""
import glob, os, re, sys

PAIR_FNS_8 = (
    "return_first_word_1045c514",
    "read_first_word_1045bd4c",
    "store_value_to_pointer_1045c510",
    "store_word_to_pointer_1045bd48",
    "alloc_two_word_pair_1045bc2e",
    "alloc_two_word_pair_1045c3dc",
    "free_heap_block_if_flagged_1045bc54",
    "free_heap_if_flagged_1045c402",
    "read_struct_field_at_offset_4",
    "get_second_word_of_struct",
    "store_two_words_to_memory",
    "write_field_at_offset_four_1045bd50",
    "write_field_at_offset_four_1045c518",
    "copy_two_words_from_param2",
    "gui_point_new_default",
    "gui_point_new",
    "gui_point_delete",
    "gui_point_set",
    "gui_point_set_x",
    "gui_point_get_x",
    "gui_point_set_y",
    "gui_point_get_y",
    "gui_size_new_default",
    "gui_size_new",
    "gui_size_delete",
    "gui_size_set",
    "gui_size_set_width",
    "gui_size_get_width",
    "gui_size_set_height",
    "gui_size_get_height",
)
PAIR_FNS_16 = (
    "cpucom_be16_req_new",
    "cpucom_be16_req_delete",
)

ESIZE = {
    "uint8_t": 1, "int8_t": 1, "byte": 1, "char": 1,
    "uint16_t": 2, "int16_t": 2, "short": 2, "ushort": 2,
    "uint32_t": 4, "int32_t": 4, "int": 4, "uint": 4,
}

STRUCT_BLK_RE = re.compile(r"struct\s*\{.*?\}\s*(?:_cfg_\w+|frame_)\s*;", re.S)
DECL_RE = re.compile(
    r"^\s+(uint8_t|int8_t|byte|char|uint16_t|int16_t|short|ushort|uint32_t|int32_t|int|uint)\s+(\w+)\s*(?:\[\s*(\d+)\s*\])?\s*;",
    re.M,
)
FN8_RE = re.compile(r"\b(" + "|".join(PAIR_FNS_8) + r")\s*\(\s*(?:\([^)]*\)\s*)*(&?)([A-Za-z_]\w*)\b")
FN16_RE = re.compile(r"\b(" + "|".join(PAIR_FNS_16) + r")\s*\(\s*(?:\([^)]*\)\s*)*(&?)([A-Za-z_]\w*)\b")
SHADOW_DECL_RE_TMPL = r"^\s+(?:uint\d+_t|int\d*_t|uint|int|byte|char|short|ushort|void\s*\*|cls_\w+\s*\*)\s+\*?\b{mem}\b"


def _strip_comments_and_strings(txt):
    """Return a same-length string with C comments and string/char literals replaced by spaces
    (preserving newlines) so brace depth and header parsing are immune to `{`/`}` in comments/strings."""
    out = []
    i = 0
    n = len(txt)
    while i < n:
        c = txt[i]
        if c == "/" and i + 1 < n and txt[i + 1] == "/":
            out.append("  ")
            i += 2
            while i < n and txt[i] != "\n":
                out.append(" ")
                i += 1
        elif c == "/" and i + 1 < n and txt[i + 1] == "*":
            out.append("  ")
            i += 2
            while i < n:
                if txt[i] == "*" and i + 1 < n and txt[i + 1] == "/":
                    out.append("  ")
                    i += 2
                    break
                out.append("\n" if txt[i] == "\n" else " ")
                i += 1
        elif c in ('"', "'"):
            q = c
            out.append(" ")
            i += 1
            while i < n:
                ch = txt[i]
                if ch == "\\" and i + 1 < n:
                    out.append("  ")
                    i += 2
                    continue
                out.append("\n" if ch == "\n" else " ")
                i += 1
                if ch == q:
                    break
        else:
            out.append(c)
            i += 1
    return "".join(out)


def _iter_function_bodies(txt):
    """Yield (name, body-including-braces) for each top-level C function in txt.
    Handles `__attribute__((...))`, multi-line signatures, and newline before `{`.
    Skips top-level struct/union/enum/initializer brace blocks."""
    clean = _strip_comments_and_strings(txt)
    n = len(clean)
    depth = 0
    prev_end = 0
    i = 0
    while i < n:
        c = clean[i]
        if c == "{":
            if depth == 0:
                brace_start = i
            depth += 1
        elif c == "}":
            if depth > 0:
                depth -= 1
                if depth == 0:
                    pre = clean[prev_end:brace_start].strip()
                    # Take text after the last top-level semicolon or preprocessor directive
                    last_semi = pre.rfind(";")
                    if last_semi != -1:
                        pre = pre[last_semi + 1:].strip()
                    # Drop preprocessor lines before the signature
                    pre_lines = [ln for ln in pre.splitlines() if not ln.lstrip().startswith("#")]
                    sig = " ".join(pre_lines).strip()
                    # A function definition ends with `)` before `{` and has no `=` at top level
                    if sig.endswith(")") and "=" not in sig:
                        # Strip `__attribute__((...))` so we extract the real function name
                        sig_no_attr = re.sub(r"__attribute__\s*\(\([^)]*\)\)", "", sig)
                        # Find the parameter list matching the final `)`
                        pdepth = 0
                        open_p = -1
                        for k in range(len(sig_no_attr) - 1, -1, -1):
                            if sig_no_attr[k] == ")":
                                pdepth += 1
                            elif sig_no_attr[k] == "(":
                                pdepth -= 1
                                if pdepth == 0:
                                    open_p = k
                                    break
                        if open_p != -1:
                            before_params = sig_no_attr[:open_p].strip()
                            nm_m = re.search(r"([A-Za-z_]\w*)\s*$", before_params)
                            if nm_m and nm_m.group(1) not in ("struct", "union", "enum"):
                                yield nm_m.group(1), txt[brace_start:i + 1]
                    prev_end = i + 1
        i += 1


def check_source(txt, rel):
    findings = []

    # 2. Pre-decrement -= 4 / += -4 immediately before *(uint32_t *) copy
    if "-= 4;" in txt or "+= -4;" in txt:
        lines = txt.splitlines()
        for i, line in enumerate(lines):
            if ("-= 4;" in line or "+= -4;" in line) and i + 1 < len(lines) and "*(uint32_t *)" in lines[i + 1]:
                findings.append(f"  {rel}:{i+1}: pre-decrement 32-bit copy loop: {line.strip()} | {lines[i+1].strip()}")

    # Checks 1, 3, and 4 MUST be scoped PER FUNCTION: after class-per-file
    # consolidation a single .c holds dozens of functions that independently reuse
    # Ghidra names like `auStack_18`, `local_10`, `param_2`. File-wide scanning both
    # false-flags cross-function pairs AND can mask real bugs via dict shadowing.
    for fn_name, body in _iter_function_bodies(txt):
        body_stripped = STRUCT_BLK_RE.sub("", body)

        # 1. Undersized standalone locals passed to 8B / 16B helpers
        locals_info = {}
        for m in DECL_RE.finditer(body_stripped):
            ty, name, cnt = m.group(1), m.group(2), m.group(3)
            is_arr = cnt is not None
            sz = ESIZE[ty] * (int(cnt) if is_arr else 1)
            locals_info[name] = (sz, is_arr, f"{ty}[{cnt}]" if is_arr else ty)

        seen = set()
        for rx, need in ((FN8_RE, 8), (FN16_RE, 16)):
            for m in rx.finditer(body):
                fn, amp, var = m.group(1), m.group(2), m.group(3)
                if var not in locals_info:
                    continue
                sz, is_arr, desc = locals_info[var]
                # For scalars, only flag when address-of (&var) is passed (bare uint32_t may hold a pointer)
                if sz < need and (is_arr or amp == "&"):
                    key = (fn_name, var, need)
                    if key not in seen:
                        seen.add(key)
                        findings.append(
                            f"  {rel}: undersized local {var} ({desc}, {sz}B < {need}B) passed to {fn} (in {fn_name})"
                        )

        # 3. Shadowed _cfg_ / frame_ struct members
        if "_cfg_" in body or "frame_" in body:
            members = set()
            for m in STRUCT_BLK_RE.finditer(body):
                for fm in re.finditer(r"\b([A-Za-z_]\w*Stack_[0-9a-fA-F]+)\b", m.group(0)):
                    members.add(fm.group(1))
            for mem in sorted(members):
                if re.search(SHADOW_DECL_RE_TMPL.format(mem=re.escape(mem)), body_stripped, re.M):
                    findings.append(f"  {rel}: shadow local {mem} duplicates _cfg_/frame_ member (in {fn_name})")

        # 4. Backwards-decrementing pointer into a small (<=64B) standalone stack array
        #    (catches split buffers like gnu-compat/runtime/format_value_into_buffer.c where
        #    local_52[6] was split from local_250[510] and %d/%x walked backwards smashing stack).
        if "+ -1;" in body or "-= 1;" in body:
            for nm, (sz, is_arr, desc) in locals_info.items():
                if not is_arr or sz > 64:
                    continue
                ptrs = set(re.findall(
                    rf"\b(\w+(?:\.\w+)?)\s*=\s*(?:\([^)]*\)\s*)?{re.escape(nm)}(?:\s*\+\s*(?:0x[0-9a-fA-F]+|\d+))?\s*;",
                    body,
                ))
                for p1 in list(ptrs):
                    ptrs |= set(re.findall(rf"\b(\w+(?:\.\w+)?)\s*=\s*{re.escape(p1)}\s*;", body))
                for pv in sorted(ptrs):
                    if re.search(rf"\b{re.escape(pv)}\s*=\s*{re.escape(pv)}\s*\+\s*-1\s*;", body) or re.search(
                        rf"\b{re.escape(pv)}\s*-=\s*1\s*;", body
                    ):
                        findings.append(
                            f"  {rel}: backwards-decrementing pointer {pv} into small standalone array "
                            f"{nm} ({desc}, {sz}B) — must be grouped in frame_ struct with lower neighbor (in {fn_name})"
                        )

    return findings


def run_self_test():
    cases = [
        (
            "undersized single-func BAD",
            """
void fn_a(void)
{
  uint8_t local_10[4];
  gui_point_new_default(local_10);
}
""",
            True,
        ),
        (
            "undersized multi-func shadowing BAD (later fn must not mask earlier fn)",
            """
void fn_a(void)
{
  uint8_t local_10[4];
  gui_point_new_default(local_10);
}
void fn_b(void)
{
  uint8_t local_10[16];
  gui_point_new_default(local_10);
}
""",
            True,
        ),
        (
            "undersized multi-func cross-scope GOOD",
            """
void fn_a(void)
{
  uint8_t local_10[4];
  local_10[0] = 1;
}
void fn_b(void)
{
  uint8_t local_10[16];
  gui_point_new_default(local_10);
}
""",
            False,
        ),
        (
            "shadowed _cfg_ member with noinline+noipa and newline brace BAD",
            """
__attribute__((noinline, noipa)) void fn_attr(void)

{
  struct { uint32_t uStack_10; } frame_;
  uint32_t uStack_10;
  frame_.uStack_10 = uStack_10;
}
""",
            True,
        ),
        (
            "shadowed _cfg_ cross-func GOOD",
            """
__attribute__((noinline, noipa)) void fn_a(void)

{
  struct { uint32_t uStack_10; } frame_;
  frame_.uStack_10 = 1;
}
void fn_b(void)
{
  uint32_t uStack_10;
  uStack_10 = 2;
}
""",
            False,
        ),
        (
            "backwards-decrementing pointer same-func BAD",
            """
void fn_rev(uint8_t *param_2)

{
  uint8_t auStack_18[8];
  param_2 = auStack_18 + 7;
  param_2 = param_2 + -1;
}
""",
            True,
        ),
        (
            "backwards-decrementing pointer cross-func GOOD (#243 regression)",
            """
void fn_a(uint8_t *param_2)

{
  uint8_t auStack_18[8];
  param_2 = auStack_18;
  auStack_18[0] = *param_2;
}
void fn_b(uint8_t *param_2)

{
  param_2 = param_2 + -1;
}
""",
            False,
        ),
        (
            "pre-decrement 32-bit copy loop BAD",
            """
void fn_copy(int idx, void *dst, void *src)
{
  idx -= 4;
  *(uint32_t *)((int)dst + idx) = *(uint32_t *)((int)src + idx);
}
""",
            True,
        ),
    ]
    ok = True
    for name, src, expect_fail in cases:
        hits = check_source(src, name + ".c")
        got = len(hits) > 0
        if got == expect_fail:
            print(f"SELF-TEST PASS [{name}]: fail={got} ({len(hits)} hit(s))")
        else:
            print(f"SELF-TEST FAIL [{name}]: expected fail={expect_fail}, got {hits}")
            ok = False
    return ok


def check_tree(root):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = sorted(
        k10d_headers.all_c_files(os.path.join(root, "cpu", "src"))
        + glob.glob(os.path.join(root, "gnu-compat", "runtime", "*.c"))
    )
    if not files:
        print(f"ERROR: check_pair_local_size: scanned 0 files under {root!r} (wrong root?)")
        return 1
    findings = []
    files_with_hits = set()

    for p in files:
        txt = open(p, errors="replace").read()
        rel = os.path.relpath(p, root)
        hits = check_source(txt, rel)
        if hits:
            files_with_hits.add(rel)
            findings.extend(hits)

    print(
        f"check_pair_local_size: {len(findings)} stack-local hazard(s) in {len(files_with_hits)} file(s) across {len(files)} files"
    )
    for f in findings[:40]:
        print(f)
    if len(findings) > 40:
        print(f"  ... (+{len(findings) - 40} more)")
    return 1 if findings else 0


if __name__ == "__main__":
    if "--self-test" in sys.argv:
        if not run_self_test():
            sys.exit(1)
        sys.exit(0)
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    sys.exit(check_tree(root))
